// 屏向自适配（BMI270 加速度）—— xiaozhi 版
//
// 人看着屏幕时，界面上沿要朝上、正对着人，不能朝地。
// 界面是按 90° 画的。上板实测两条长边朝下时重力在 X 上：
//   X >  0.8 g → 90°。这是设计朝向，上沿朝上。
//   X < -0.8 g → 270°。设备在屏幕平面里转了 180°，再转 180° 字才仍然朝上。
// 若这两边对调，两个姿态都会倒着看。
// 同一侧只设置一次。|X| ≤ 0.8（平放、斜靠、短边朝下）不改。
//
// 与主线 cabin_vital/main/screen_orient.c 的两处差异（2026-11-20 迁移适配）：
//   1. 锁：xiaozhi 不带 esp-bsp，LVGL 锁用 esp_lvgl_port 的 lvgl_port_lock/unlock。
//   2. I2C：xiaozhi 板级的 I2C 主总线由 m5stack_tab5.cc 创建并私有，从参数传入，
//      不存在 bsp_i2c_get_handle()。

#include <string.h>

#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "bmi270.h"
#include "esp_lvgl_port.h"

#include "screen_orient.h"

static const char *TAG = "屏向";

/* X>0.8 用设计朝向，上沿对着人。X<-0.8 转 180°，上沿仍对着人。对调则两边都倒。 */
#define CV_ORIENT_ROT_POS       LV_DISPLAY_ROTATION_90
#define CV_ORIENT_ROT_NEG       LV_DISPLAY_ROTATION_270

#define CV_ORIENT_PERIOD_MS     100     /* 采样周期 */
#define CV_ORIENT_LPF_ALPHA     0.30f   /* 一阶低通，压车震抖动 */
/* 越过 ±0.8 g 才算这条长边朝下。平放、斜靠、短边朝下都到不了。 */
#define CV_ORIENT_TRIP_G        0.80f
#define CV_ORIENT_CONFIRM       4       /* 连续 4 次（约 0.4s）才翻转一次 */
/* IMU / 屏向日志。默认关；排障时改成 1。 */
#define CV_ORIENT_DEBUG         0
#if CV_ORIENT_DEBUG
#define CV_ORIENT_LOGI(...) ESP_LOGI(__VA_ARGS__)
#define CV_ORIENT_LOGW(...) ESP_LOGW(__VA_ARGS__)
#else
#define CV_ORIENT_LOGI(...) do { if (0) ESP_LOGI(__VA_ARGS__); } while (0)
#define CV_ORIENT_LOGW(...) do { if (0) ESP_LOGW(__VA_ARGS__); } while (0)
#endif

/* 已经对哪一侧触发过。同一侧保持期间不再翻。 */
typedef enum {
    SIDE_NONE = 0,
    SIDE_POS,          /* 已经响应过 X > 0.8 */
    SIDE_NEG,          /* 已经响应过 X < -0.8 */
} side_t;

typedef struct {
    lv_display_t *disp;
    bmi270_handle_t *imu;
    side_t latched;  /* 当前锁住的那一侧 */
} orient_ctx_t;

static orient_ctx_t s_ctx;

static bool orient_set_rotation(orient_ctx_t *c, lv_display_rotation_t rot)
{
    if (!lvgl_port_lock(1000)) {
        CV_ORIENT_LOGW(TAG, "拿不到 LVGL 锁，这次不翻");
        return false;
    }
    /* 已经是目标朝向就别重设，避免上电在 X>0.8 时把正对着人的画面闪一下 */
    if (lv_display_get_rotation(c->disp) != rot) {
        lv_display_set_rotation(c->disp, rot);
    }
    lvgl_port_unlock();
    return true;
}

/* 上电打一条加速度，方便对「X>0.8 时应是 90°」。 */
static void log_boot_accel(void)
{
    float x, y, z;
    if (bmi270_get_acce_data(s_ctx.imu, &x, &y, &z) != ESP_OK) {
        CV_ORIENT_LOGW(TAG, "上电没读到加速度");
        return;
    }
    CV_ORIENT_LOGI(TAG, "上电加速度 X=%+.2fg Y=%+.2fg Z=%+.2fg（X>+%.2f→90° 对着人，X<-%.2f→270°）",
             x, y, z, CV_ORIENT_TRIP_G, CV_ORIENT_TRIP_G);
}

static void orient_task(void *arg)
{
    orient_ctx_t *c = arg;
    float p = 0.0f;
    bool p_valid = false;
    int cnt = 0;
    int read_fail = 0;      /* 连续读失败计数，静默失败最坑，每 ~5s 报一条 */
#if CV_ORIENT_DEBUG
    int tick = 0;
#endif

    CV_ORIENT_LOGI(TAG, "任务已启动（周期 %dms，|X|>%.2fg 时上沿对着人，确认 %d 次）",
             CV_ORIENT_PERIOD_MS, CV_ORIENT_TRIP_G, CV_ORIENT_CONFIRM);

    while (true) {
        float x, y, z;
        if (bmi270_get_acce_data(c->imu, &x, &y, &z) != ESP_OK) {
            if (++read_fail % 50 == 1) {
                CV_ORIENT_LOGW(TAG, "读加速度失败已累计 %d 次 —— IMU 没在出数据，屏向不会动", read_fail);
            }
            p_valid = false;
            cnt = 0;
            vTaskDelay(pdMS_TO_TICKS(CV_ORIENT_PERIOD_MS));
            continue;
        }
        if (read_fail != 0) {
            CV_ORIENT_LOGI(TAG, "加速度恢复正常（此前连败 %d 次）", read_fail);
            read_fail = 0;
        }
        const float a[3] = { x, y, z };

#if CV_ORIENT_DEBUG
        if (++tick >= 10) {
            tick = 0;
            CV_ORIENT_LOGI(TAG, "X=%+.2f Y=%+.2f Z=%+.2f | 侧%s",
                     x, y, z,
                     c->latched == SIDE_POS ? "+" : (c->latched == SIDE_NEG ? "-" : "无"));
        }
#endif

        const float v = a[0];
        if (!p_valid) {
            p = v;
            p_valid = true;
        } else {
            p += CV_ORIENT_LPF_ALPHA * (v - p);
        }

        /* 中间地带不触发，也不解除已经锁住的那一侧，避免在门限附近来回翻 */
        side_t side = SIDE_NONE;
        if (p > CV_ORIENT_TRIP_G) {
            side = SIDE_POS;
        } else if (p < -CV_ORIENT_TRIP_G) {
            side = SIDE_NEG;
        }

        if (side == SIDE_NONE || side == c->latched) {
            cnt = 0;
        } else if (++cnt >= CV_ORIENT_CONFIRM) {
            /* 正侧：上沿朝上。负侧：设备已转 180°，画面也转 180°，上沿仍朝上。 */
            const lv_display_rotation_t rot =
                (side == SIDE_POS) ? CV_ORIENT_ROT_POS : CV_ORIENT_ROT_NEG;
            if (orient_set_rotation(c, rot)) {
                cnt = 0;
                c->latched = side;
                CV_ORIENT_LOGI(TAG, "X %+.2f，%s长边朝下，界面上沿对着人（%s）",
                         p, side == SIDE_POS ? "这条" : "另一条",
                         rot == LV_DISPLAY_ROTATION_270 ? "270°" : "90°");
            }
        }

        vTaskDelay(pdMS_TO_TICKS(CV_ORIENT_PERIOD_MS));
    }
}

esp_err_t screen_orient_init(lv_display_t *disp, i2c_master_bus_handle_t i2c_bus)
{
    if (disp == NULL || i2c_bus == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    memset(&s_ctx, 0, sizeof(s_ctx));
    s_ctx.disp = disp;

    /* Tab5 的 IMU 与板级外设共用 m5stack_tab5.cc 创建的那条 I2C 主总线。
     * 地址由 SDO 决定：先 0x68，再试 0x69。 */
    esp_err_t err = ESP_FAIL;
    const uint8_t addrs[2] = { BMI270_I2C_ADDRESS_L, BMI270_I2C_ADDRESS_H };
    for (int i = 0; i < 2 && s_ctx.imu == NULL; i++) {
        const bmi270_driver_config_t driver_cfg = {
            .addr = addrs[i],
            .interface = BMI270_USE_I2C,
            .i2c_bus = i2c_bus,
        };
        err = bmi270_create(&driver_cfg, &s_ctx.imu);
        if (err == ESP_OK) {
            CV_ORIENT_LOGI(TAG, "BMI270 地址 0x%02X", addrs[i]);
        }
    }
    if (err != ESP_OK) {
        CV_ORIENT_LOGW(TAG, "BMI270 打不开（%s），屏向固定不跟随", esp_err_to_name(err));
        s_ctx.imu = NULL;
        return err;
    }

    const bmi270_config_t meas_cfg = {
        .acce_odr = BMI270_ACC_ODR_50_HZ,
        .acce_range = BMI270_ACC_RANGE_2_G,
        .gyro_odr = BMI270_GYR_ODR_50_HZ,
        .gyro_range = BMI270_GYR_RANGE_500_DPS,
    };
    err = bmi270_start(s_ctx.imu, &meas_cfg);
    if (err != ESP_OK) {
        CV_ORIENT_LOGW(TAG, "BMI270 启动失败（%s），屏向固定不跟随", esp_err_to_name(err));
        bmi270_delete(s_ctx.imu);
        s_ctx.imu = NULL;
        return err;
    }

    log_boot_accel();

    /* 朝向等任务里第一次越过 ±0.8 g 再翻，这里不动旋转 */
    if (xTaskCreate(orient_task, "screen_orient", 4096, &s_ctx, 3, NULL) != pdPASS) {
        CV_ORIENT_LOGW(TAG, "屏向任务创建失败，屏向固定不跟随");
        return ESP_ERR_NO_MEM;
    }

    return ESP_OK;
}
