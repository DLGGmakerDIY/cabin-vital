/**
 * M5Stack Unit CO2（Sensirion SCD40，SKU:U103）极简驱动 —— 不引第三方库
 *
 * 总线：Core2 的 PORT.A（HY2.0-4P）→ SDA = G32 / SCL = G33，
 *       挂 M5Unified 的 Ex_I2C（M5.begin() 只 setPort、不会 begin，需自己调用）。
 * 协议：命令 16bit 大端；每个数据字 2 字节 + 1 字节 CRC8（poly 0x31 / init 0xFF）。
 * 节奏：周期模式下每 5s 出一帧；先问 data-ready，就绪了再读，避免读到旧值。
 *
 * 典型用法：
 *     if (scd4x_begin()) { ... }              // 上电调一次（内部带重试）
 *     if (scd4x_data_ready()) { scd4x_read(&s); }   // 在循环里按 200ms 左右问
 *
 * 本文件只在实机构建里编译（native_sdl 仿真没有这条 I2C 总线，整份留空）。
 */
#ifndef SCD4X_H
#define SCD4X_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>

typedef struct
{
    int32_t co2_ppm; /* 400 ~ 2000 ppm（受传感器量程限制） */
    float temp_c;    /* 摄氏度 */
    float rh_pct;    /* 相对湿度 % */
} scd4x_sample_t;

/* 探测 + 启动周期测量。上电后传感器约 1s 才应答，内部带重试，全部失败返回 false。
   注意：传感器不在线时整段会阻塞 ~1.2s（12 次 ×100ms），只适合上电时调一次。 */
bool scd4x_begin(void);

/* 单次探测（不重试）：给"掉线后定期重连"用 —— 传感器不在线时几乎立刻返回，
   不会把主循环卡住；在线时长同上（stop ≤500ms + start）。 */
bool scd4x_probe(void);

/* 探测是否成功（scd4x_begin 或 scd4x_restart_measurement 之后有效） */
bool scd4x_is_online(void);

/* 有没有新的一帧 */
bool scd4x_data_ready(void);

/* 读一帧；链路错误或 CRC 校验失败返回 false（并计入错误数） */
bool scd4x_read(scd4x_sample_t *out);

/* 停止 + 重新启动周期测量（想重来一遍时用，内部会阻塞约 0.5s） */
bool scd4x_restart_measurement(void);

/* 读序列号（诊断用，可传 NULL 忽略某一段） */
bool scd4x_get_serial(uint16_t *w0, uint16_t *w1, uint16_t *w2);

/* ---- 校准（都是 SCD40 自己的命令，写进芯片 EEPROM，掉电还在）----
 *
 * 温度偏移 0x2318 / 0x241D：出厂约 4 ℃。输出温度 = 测量 - 偏移。
 *   湿度没有单独的校准，芯片用修正后的温度重算相对湿度。
 *   偏移只能 ≥ 0。读数偏低就把偏移减小；减到 0 还偏低，就不是偏移能补的了。
 * 海拔 0x2322 / 0x2427：默认 0 m。不在海平面又不设，CO2 会偏低。
 * 自动基线 ASC 0x2313 / 0x2416：出厂是开的。它假设每周能见到约 400 ppm 的新鲜空气，
 *   长期密闭时会把最低读数慢慢拉到 400，舱内建议关掉。
 * CO2 强制校准 FRC 0x362F：在已知浓度里连续周期测量满 3 分钟后，把当前读数校准到目标 ppm。
 *   中途停过测量就要重新计时。目标允许 400~2000。
 * 恢复出厂 0x3632：清掉温度偏移、海拔、ASC 开关和 FRC 历史。
 *
 * 读偏移/海拔/ASC 只能在空闲时做，所以开机读一次放进缓存。
 * 写偏移、海拔、ASC、恢复出厂都会停测再开，之后第一帧又要约 5 秒。
 * 以前开机会在出厂偏移上再加 6 ℃；scd4x_begin 现在只把那一档减回去。
 */
typedef struct
{
    float temp_offset_c;
    uint16_t altitude_m;
    bool asc_enabled;
    bool has_offset;
    bool has_altitude;
    bool has_asc;
} scd4x_cal_t;

bool scd4x_get_temperature_offset(float *out_c);
bool scd4x_set_temperature_offset(float offset_c);
void scd4x_get_calibration(scd4x_cal_t *out);
bool scd4x_set_asc_enabled(bool on);
bool scd4x_set_altitude(uint16_t altitude_m);
/* correction_ppm 可传 NULL。失败（不满 3 分钟、目标非法、通信失败）返回 false。 */
bool scd4x_force_recalibrate(uint16_t target_ppm, int16_t *correction_ppm);
bool scd4x_factory_reset(void);

/* 统计：成功读到的帧数 / 出错的次数 */
uint32_t scd4x_read_count(void);
uint32_t scd4x_error_count(void);

#ifdef __cplusplus
}
#endif

#endif /* SCD4X_H */
