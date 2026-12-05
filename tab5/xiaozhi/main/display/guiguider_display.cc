#include "guiguider_display.h"

#include "board.h"
#include "audio/audio_codec.h"
#include "cabin/cabin_links.h"
#include "cabin/ui_bind.h"
#include "cabin/vital_model.h"
#include "guiguider/custom/custom.h"
#include "guiguider/generated/gui_guider.h"

#include <material_symbols.h>

// Tab5 主题字是 30px。胶囊只有 40px 高，旁边 WiFi 图标是 24px，30 的状态字显得过大。
LV_FONT_DECLARE(font_noto_sans_basic_20_4);

#include <esp_log.h>

#include <cstdio>
#include <cstring>
#include <ctime>

#define TAG "GuiGuiderDisplay"

// GuiGuider 界面实例定义。
// 原 PIO 工程把 `lv_ui guider_ui;` 放在 main.cpp 里，而 custom/generated
// 两个文件夹中只有 extern 声明（gui_guider.h），没有定义，直接搬过来会
// 产生 undefined reference。这里由本文件持有该实例。
// 必须放在 extern "C" 中：events_init.c 等按 C 编译，符号不带 C++ 名字修饰。
extern "C" {
lv_ui guider_ui;
}

static GuiGuiderDisplay* s_display = nullptr;
static int s_active_page = 0;

struct PageChrome {
    lv_obj_t* root;
    lv_obj_t* capsule;
    lv_obj_t* state;
    lv_obj_t* sub_bar;
    lv_obj_t* sub_txt;
    lv_obj_t* clock;
    lv_obj_t* wifi;
    lv_obj_t* batt;
    lv_obj_t* pct;
};

static PageChrome PageAt(int idx) {
    PageChrome p{};
    switch (idx) {
        case 0:
            p.root = guider_ui.P1_overview;
            p.capsule = guider_ui.P1_overview_xg_capsule;
            p.state = guider_ui.P1_overview_xg_state;
            p.sub_bar = guider_ui.P1_overview_sub_bar;
            p.sub_txt = guider_ui.P1_overview_sub_txt;
            p.clock = guider_ui.P1_overview_lbl_time;
            p.wifi = guider_ui.P1_overview_xg_wifi;
            p.batt = guider_ui.P1_overview_xg_batt;
            p.pct = guider_ui.P1_overview_xg_pct;
            break;
        case 1:
            p.root = guider_ui.P2_wired;
            p.capsule = guider_ui.P2_wired_xg_capsule;
            p.state = guider_ui.P2_wired_xg_state;
            p.clock = guider_ui.P2_wired_lbl_time;
            p.sub_bar = nullptr;
            p.sub_txt = nullptr;
            p.wifi = guider_ui.P2_wired_xg_wifi;
            p.batt = guider_ui.P2_wired_xg_batt;
            p.pct = guider_ui.P2_wired_xg_pct;
            break;
        case 2:
            p.root = guider_ui.P3_wless;
            p.capsule = guider_ui.P3_wless_xg_capsule;
            p.state = guider_ui.P3_wless_xg_state;
            p.clock = guider_ui.P3_wless_lbl_time;
            p.sub_bar = nullptr;
            p.sub_txt = nullptr;
            p.wifi = guider_ui.P3_wless_xg_wifi;
            p.batt = guider_ui.P3_wless_xg_batt;
            p.pct = guider_ui.P3_wless_xg_pct;
            break;
        case 3:
            p.root = guider_ui.P4_env;
            p.capsule = guider_ui.P4_env_xg_capsule;
            p.state = guider_ui.P4_env_xg_state;
            p.sub_bar = guider_ui.P4_env_sub_bar;
            p.sub_txt = guider_ui.P4_env_sub_txt;
            p.clock = guider_ui.P4_env_lbl_time;
            p.wifi = guider_ui.P4_env_xg_wifi;
            p.batt = guider_ui.P4_env_xg_batt;
            p.pct = guider_ui.P4_env_xg_pct;
            break;
        case 4:
            p.root = guider_ui.P5_drive;
            p.capsule = guider_ui.P5_drive_xg_capsule;
            p.state = guider_ui.P5_drive_xg_state;
            p.clock = guider_ui.P5_drive_lbl_time;
            p.sub_bar = nullptr;
            p.sub_txt = nullptr;
            p.wifi = guider_ui.P5_drive_xg_wifi;
            p.batt = guider_ui.P5_drive_xg_batt;
            p.pct = guider_ui.P5_drive_xg_pct;
            break;
        case 5:
            p.root = guider_ui.P6_alarm;
            p.capsule = guider_ui.P6_alarm_xg_capsule;
            p.state = guider_ui.P6_alarm_xg_state;
            p.clock = guider_ui.P6_alarm_lbl_time;
            p.sub_bar = nullptr;
            p.sub_txt = nullptr;
            p.wifi = guider_ui.P6_alarm_xg_wifi;
            p.batt = guider_ui.P6_alarm_xg_batt;
            p.pct = guider_ui.P6_alarm_xg_pct;
            break;
        case 6:
            p.root = guider_ui.P7_setting;
            p.capsule = guider_ui.P7_setting_xg_capsule;
            p.state = guider_ui.P7_setting_xg_state;
            p.clock = guider_ui.P7_setting_lbl_time;
            p.sub_bar = nullptr;
            p.sub_txt = nullptr;
            p.wifi = guider_ui.P7_setting_xg_wifi;
            p.batt = guider_ui.P7_setting_xg_batt;
            p.pct = guider_ui.P7_setting_xg_pct;
            break;
        default:
            break;
    }
    return p;
}

// 顶栏不放电池，和 cabin_vital 口径一致（ui_bind.c::hide_battery：电量先不显示，读到再开）。
// 生成代码里七页的 xg_batt/xg_pct 都是可见的静态占位（86%），所以换页后必须马上再藏一次，
// 否则会闪现占位。
static void HideBattery(const PageChrome& page) {
    if (page.batt != nullptr) {
        lv_obj_add_flag(page.batt, LV_OBJ_FLAG_HIDDEN);
    }
    if (page.pct != nullptr) {
        lv_obj_add_flag(page.pct, LV_OBJ_FLAG_HIDDEN);
    }
}

extern "C" void cv_backlight_set(int percent) {
    if (percent < 0) {
        percent = 0;
    }
    if (percent > 100) {
        percent = 100;
    }
    auto backlight = Board::GetInstance().GetBacklight();
    if (backlight == nullptr) {
        return;
    }
    backlight->SetBrightness(static_cast<uint8_t>(percent), true);
}

extern "C" int cv_backlight_get(void) {
    auto backlight = Board::GetInstance().GetBacklight();
    if (backlight == nullptr) {
        return -1;
    }
    return backlight->target_brightness();
}

extern "C" void cv_volume_set(int percent) {
    if (percent < 0) {
        percent = 0;
    }
    if (percent > 100) {
        percent = 100;
    }
    auto codec = Board::GetInstance().GetAudioCodec();
    if (codec == nullptr) {
        return;
    }
    // Tab5 只有 ES8388 这一路输出，语音报警和对话共用同一档音量。
    codec->SetOutputVolume(percent);
}

extern "C" int cv_volume_get(void) {
    auto codec = Board::GetInstance().GetAudioCodec();
    if (codec == nullptr) {
        return -1;
    }
    return codec->output_volume();
}

// 语音/MCP 调亮度后，把 P7 设置页的亮度滑条和「xx%」文字拉成一致。
// P7 的滑条事件（custom.c 的 cv_brightness_changed）只覆盖手指拖动这条路，
// 语音这条路不经它，滑条会停在旧位置 —— 这里补上。
void GuiGuiderDisplay::SyncBrightnessSlider(int percent) {
    if (!guider_ui_built_) {
        return;
    }
    if (percent < 0) {
        percent = 0;
    }
    if (percent > 100) {
        percent = 100;
    }
    DisplayLockGuard lock(this);
    if (guider_ui.P7_setting_sl0 != nullptr) {
        lv_slider_set_value(guider_ui.P7_setting_sl0, percent, LV_ANIM_OFF);
    }
    if (guider_ui.P7_setting_sl0_v != nullptr) {
        lv_label_set_text_fmt(guider_ui.P7_setting_sl0_v, "%d%%", percent);
    }
}

extern "C" void cv_brightness_ui_sync(int percent) {
    if (s_display != nullptr) {
        s_display->SyncBrightnessSlider(percent);
    }
}

// 和亮度同一条路：语音改音量不经过滑条的 VALUE_CHANGED，这里把滑条和文字拉齐。
void GuiGuiderDisplay::SyncVolumeSlider(int percent) {
    if (!guider_ui_built_) {
        return;
    }
    if (percent < 0) {
        percent = 0;
    }
    if (percent > 100) {
        percent = 100;
    }
    DisplayLockGuard lock(this);
    if (guider_ui.P7_setting_sl1 != nullptr) {
        lv_slider_set_value(guider_ui.P7_setting_sl1, percent, LV_ANIM_OFF);
    }
    if (guider_ui.P7_setting_sl1_v != nullptr) {
        lv_label_set_text_fmt(guider_ui.P7_setting_sl1_v, "%d%%", percent);
    }
}

extern "C" void cv_volume_ui_sync(int percent) {
    if (s_display != nullptr) {
        s_display->SyncVolumeSlider(percent);
    }
}

extern "C" void cv_xiaozhi_on_page(int idx) {
    if (s_display == nullptr) {
        return;
    }
    s_display->OnCabinPage(idx);
}

// ---------------------------------------------------------------------------
// 界面引用只有一处：guider_ui.P1_overview —— GuiGuider 导出的界面根对象。
// 换导出界面时，本文件要改的就是这个成员名，以及 main/CMakeLists.txt 里的
// setup_scr_*.c / guider_fonts / images 清单（两处都在
// main/display/guiguider/ 目录之外，提交时容易漏）。
//
// 旧界面的「屏幕亮度」桥接（gg_brightness_step / gg_brightness_refresh、
// custom.c 里的 200ms 轮询定时器、blueCounter_counter 大数字）随 blueCounter
// 界面一起被新导出替换掉了：P1_overview 上没有对应的 +/- 按键与大数字控件。
// 需要时从 git 历史（提交 a7c8d42）取回，把控件名换成新界面的即可 ——
// 界面按钮和语音指令 self.screen.set_brightness（mcp_server.cc）操作的是
// 同一个 Board::GetBacklight()，这条链路本身没变。
// ---------------------------------------------------------------------------

GuiGuiderDisplay::GuiGuiderDisplay(esp_lcd_panel_io_handle_t panel_io, esp_lcd_panel_handle_t panel,
                                   int width, int height, int offset_x, int offset_y, bool mirror_x,
                                   bool mirror_y, bool swap_xy)
    : MipiLcdDisplay(panel_io, panel, width, height, offset_x, offset_y, mirror_x, mirror_y,
                     swap_xy) {
    s_display = this;
}

GuiGuiderDisplay::~GuiGuiderDisplay() {
    if (guider_root_ != nullptr) {
        DisplayLockGuard lock(this);
        guider_ui_built_ = false;
        // 状态、通知、字幕已经挂到 P1 上。先交还原生栏，再删界面，
        // 否则基类析构会再次 lv_obj_del 这些控件。
        if (status_label_ != nullptr && status_bar_ != nullptr) {
            lv_obj_set_parent(status_label_, status_bar_);
        }
        if (notification_label_ != nullptr && status_bar_ != nullptr) {
            lv_obj_set_parent(notification_label_, status_bar_);
        }
        if (chat_message_label_ != nullptr && bottom_bar_ != nullptr) {
            lv_obj_set_parent(chat_message_label_, bottom_bar_);
        }
        lv_obj_t* pages[] = {
            guider_ui.P1_overview, guider_ui.P2_wired, guider_ui.P3_wless, guider_ui.P4_env,
            guider_ui.P5_drive,    guider_ui.P6_alarm, guider_ui.P7_setting,
        };
        for (lv_obj_t* page : pages) {
            if (page != nullptr && lv_obj_is_valid(page)) {
                lv_obj_del(page);
            }
        }
        guider_root_ = nullptr;
        guider_ui.P1_overview = nullptr;
        guider_ui.P2_wired = nullptr;
        guider_ui.P3_wless = nullptr;
        guider_ui.P4_env = nullptr;
        guider_ui.P5_drive = nullptr;
        guider_ui.P6_alarm = nullptr;
        guider_ui.P7_setting = nullptr;
    }
}

void GuiGuiderDisplay::SetupUI() {
    if (guider_ui_built_) {
        ESP_LOGW(TAG, "SetupUI() called multiple times, skipping duplicate call");
        return;
    }
    if (setup_ui_called_) {
        ESP_LOGW(TAG, "SetupUI() was already called by base class, skipping");
        return;
    }

    // 第一步：先构建 XiaoZhi 原生 UI。
    // container_ 以及 mute / battery / network / status / notification / emoji 等
    // 控件都是在 LcdDisplay::SetupUI() 内部创建的；跳过它会导致这些成员全为
    // nullptr，之后的 SetTheme()（例：assets 加载字体时经 LvglDisplay::SetTextFont
    // 触发）会解引用空指针直接 panic。顶栏和底栏是 screen 上后创建的兄弟节点，
    // 会盖在 P1 上面；本函数末尾再把它们收进 P1 自己的顶栏和字幕条。
    LcdDisplay::SetupUI();

    DisplayLockGuard lock(this);

    // 第二步：宿主父对象复用 XiaoZhi 原生布局的 container_。
    lv_obj_t* host_parent = container_;
    if (host_parent == nullptr) {
        host_parent = lv_screen_active();
        ESP_LOGW(TAG, "container_ is null, falling back to active screen as host parent");
    }

    // 第三步：注入宿主父对象。
    // 注意：注入后 setup_scr_xxx() 必须「在创建时就」把界面建成该父对象的子节点
    // （见 generated/setup_scr_*.c 里的 XiaoZhi patch）。不能建完再挂：
    // GuiGuider 的根对象默认是 lv_obj_create(NULL) 的 screen，而
    // lv_obj_set_parent() 对 screen 会直接打 warning 返回（obj->parent == NULL）。
    gg_set_host_parent(host_parent);

    // 构建 GuiGuider 界面。宿主父对象留着不撤：后六页要点导航才创建，还得挂到同一个容器。
    setup_ui(&guider_ui);

    guider_root_ = guider_ui.P1_overview;
    guider_ui_built_ = true;
    setup_ui_called_ = true;

    // custom_init 里会 cv_xiaozhi_on_page()，把状态和字幕收进当前页。
    custom_init(&guider_ui);
    // 界面刷新马上会读体征锁。锁要先建好，否则 xSemaphoreTake(NULL) 直接断言重启。
    vital_model_init();
    ui_bind_start(&guider_ui);
    cabin_links_start();

    ESP_LOGI(TAG, "GuiGuider UI built on host parent %p, root=%p", host_parent, guider_root_);
}

void GuiGuiderDisplay::OnCabinPage(int page_index) {
    if (page_index < 0 || page_index > 6) {
        return;
    }
    s_active_page = page_index;
    if (!guider_ui_built_) {
        return;
    }
    // 换页后时钟控件换了一份，分钟没变也要重写一次。
    p1_clock_min_ = -1;
    FuseNativeChrome();
}

bool GuiGuiderDisplay::IsClockText(const char* text) {
    // 空闲时基类把状态改写成 HH:MM。这个字符串属于右上角时钟，不能盖掉胶囊里的状态。
    if (text == nullptr) {
        return false;
    }
    int i = 0;
    if (text[i] < '0' || text[i] > '9') {
        return false;
    }
    i++;
    if (text[i] >= '0' && text[i] <= '9') {
        i++;
    }
    if (text[i] != ':') {
        return false;
    }
    i++;
    if (text[i] < '0' || text[i] > '9' || text[i + 1] < '0' || text[i + 1] > '9') {
        return false;
    }
    return text[i + 2] == '\0';
}

void GuiGuiderDisplay::HideNativeOverlay() {
    auto hide = [](lv_obj_t* obj) {
        if (obj != nullptr) {
            lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
        }
    };
    // 顶栏、底栏用主题背景（浅色主题下是白的），又画在 P1 之上。
    hide(top_bar_);
    hide(status_bar_);
    hide(bottom_bar_);
    HideEmotion();
}

void GuiGuiderDisplay::HideEmotion() {
    // 正中的表情画在 screen 上，盖住仪表盘。停掉 GIF，标签和图片都保持隐藏。
    if (gif_controller_) {
        gif_controller_->Stop();
        gif_controller_.reset();
    }
    if (emoji_box_ != nullptr) {
        lv_obj_add_flag(emoji_box_, LV_OBJ_FLAG_HIDDEN);
    }
    if (emoji_label_ != nullptr) {
        lv_obj_add_flag(emoji_label_, LV_OBJ_FLAG_HIDDEN);
    }
    if (emoji_image_ != nullptr) {
        lv_obj_add_flag(emoji_image_, LV_OBJ_FLAG_HIDDEN);
    }
}

void GuiGuiderDisplay::StyleFusedLabels() {
    const PageChrome page = PageAt(s_active_page);
    const lv_color_t text = lv_color_hex(0xF0F4F8);
    auto place_in_capsule = [&](lv_obj_t* label) {
        if (label == nullptr || page.capsule == nullptr) {
            return;
        }
        lv_obj_set_parent(label, page.capsule);
        lv_obj_align(label, LV_ALIGN_LEFT_MID, 34, 0);
        lv_obj_set_width(label, 114);
        lv_label_set_long_mode(label, LV_LABEL_LONG_SCROLL_CIRCULAR);
        lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_LEFT, 0);
        lv_obj_set_style_text_font(label, &font_noto_sans_basic_20_4, 0);
        lv_obj_set_style_text_color(label, text, 0);
        lv_obj_set_style_bg_opa(label, LV_OPA_TRANSP, 0);
    };
    // 静态「小智 · 待命」是设计稿占位。活的状态走主题字体，字库覆盖全部状态文案。
    if (page.state != nullptr) {
        lv_obj_add_flag(page.state, LV_OBJ_FLAG_HIDDEN);
    }
    place_in_capsule(status_label_);
    place_in_capsule(notification_label_);

    if (chat_message_label_ != nullptr && page.sub_bar != nullptr) {
        lv_obj_set_parent(chat_message_label_, page.sub_bar);
        lv_obj_align(chat_message_label_, LV_ALIGN_LEFT_MID, 90, 0);
        lv_obj_set_width(chat_message_label_, 450);
        lv_label_set_long_mode(chat_message_label_, LV_LABEL_LONG_SCROLL_CIRCULAR);
        lv_obj_set_style_text_align(chat_message_label_, LV_TEXT_ALIGN_LEFT, 0);
        lv_obj_set_style_text_color(chat_message_label_, text, 0);
        lv_obj_set_style_bg_opa(chat_message_label_, LV_OPA_TRANSP, 0);
    }
    // 设计稿里的假体征文案让位给真实字幕。
    if (page.sub_txt != nullptr) {
        lv_obj_add_flag(page.sub_txt, LV_OBJ_FLAG_HIDDEN);
    }
}

void GuiGuiderDisplay::ApplySubtitleVisibility() {
    if (chat_message_label_ == nullptr) {
        return;
    }
    const char* text = lv_label_get_text(chat_message_label_);
    const bool has_text = text != nullptr && text[0] != '\0' && !hide_subtitle_;
    if (has_text) {
        lv_obj_remove_flag(chat_message_label_, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_add_flag(chat_message_label_, LV_OBJ_FLAG_HIDDEN);
    }
}

void GuiGuiderDisplay::StripOuterFrame() {
    // P1 本该是一块 screen（没有描边和内边距）。改挂到 container_ 之后，
    // 默认主题把它当成普通卡片：浅灰描边画在子控件上面，圆角漏出白色屏幕，
    // 四周还有大约 20px 内边距，顶栏和底栏会被挤偏、裁切。
    lv_obj_t* root = PageAt(s_active_page).root;
    const lv_color_t bg =
        root != nullptr ? lv_obj_get_style_bg_color(root, LV_PART_MAIN) : lv_color_hex(0x0D1117);

    lv_obj_t* screen = lv_screen_active();
    if (screen != nullptr) {
        lv_obj_set_style_bg_color(screen, bg, 0);
        lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, 0);
        lv_obj_set_style_border_width(screen, 0, 0);
        lv_obj_set_style_pad_all(screen, 0, 0);
        lv_obj_set_style_radius(screen, 0, 0);
    }
    if (container_ != nullptr) {
        lv_obj_set_style_bg_color(container_, bg, 0);
        lv_obj_set_style_bg_opa(container_, LV_OPA_COVER, 0);
        lv_obj_set_style_border_width(container_, 0, 0);
        lv_obj_set_style_outline_width(container_, 0, 0);
        lv_obj_set_style_pad_all(container_, 0, 0);
        lv_obj_set_style_radius(container_, 0, 0);
    }
    if (root == nullptr) {
        return;
    }
    lv_obj_set_style_border_width(root, 0, 0);
    lv_obj_set_style_outline_width(root, 0, 0);
    lv_obj_set_style_radius(root, 0, 0);
    lv_obj_set_style_pad_all(root, 0, 0);
    lv_obj_set_style_pad_row(root, 0, 0);
    lv_obj_set_style_pad_column(root, 0, 0);
    lv_obj_align(root, LV_ALIGN_TOP_LEFT, 0, 0);
}

void GuiGuiderDisplay::FuseNativeChrome() {
    StripOuterFrame();
    StyleFusedLabels();
    HideNativeOverlay();
    HideBattery(PageAt(s_active_page));
    ApplySubtitleVisibility();

    time_t now = time(nullptr);
    struct tm tm_now;
    localtime_r(&now, &tm_now);
    const PageChrome page = PageAt(s_active_page);
    if (tm_now.tm_year < 2025 - 1900 && page.clock != nullptr) {
        lv_label_set_text(page.clock, "--:--");
    } else {
        SyncClock();
    }
}

void GuiGuiderDisplay::SetStatus(const char* status) {
    // 空闲时钟由 UpdateStatusBar 写进右上角，不能把胶囊里的状态换成时间。
    if (IsClockText(status)) {
        return;
    }
    LvglDisplay::SetStatus(status);
}

void GuiGuiderDisplay::UpdateStatusBar(bool update_all) {
    LvglDisplay::UpdateStatusBar(update_all);
    if (!guider_ui_built_) {
        return;
    }
    SyncClock();
    SyncHeaderIcons();
}

void GuiGuiderDisplay::SyncClock() {
    const PageChrome page = PageAt(s_active_page);
    if (page.clock == nullptr) {
        return;
    }
    time_t now = time(nullptr);
    struct tm tm_now;
    localtime_r(&now, &tm_now);
    if (tm_now.tm_year < 2025 - 1900) {
        return;
    }
    const int cur_min = tm_now.tm_hour * 60 + tm_now.tm_min;
    if (cur_min == p1_clock_min_) {
        return;
    }
    p1_clock_min_ = cur_min;
    char buf[8];
    strftime(buf, sizeof(buf), "%H:%M", &tm_now);
    DisplayLockGuard lock(this);
    lv_label_set_text(page.clock, buf);
}

void GuiGuiderDisplay::SyncHeaderIcons() {
    DisplayLockGuard lock(this);

    const PageChrome page = PageAt(s_active_page);
    // 静音图标留给体征页的报警开关（custom.c 叠了绿色声音图）。这里不再改它。
    if (page.wifi != nullptr && network_icon_ != nullptr) {
        lv_obj_t* wifi = page.wifi;
        if (strcmp(network_icon_, MATERIAL_SYMBOLS_WIFI_OFF) == 0) {
            lv_obj_set_style_image_recolor(wifi, lv_color_hex(0x94A0AC), 0);
            lv_obj_set_style_image_recolor_opa(wifi, LV_OPA_COVER, 0);
            lv_obj_set_style_image_opa(wifi, LV_OPA_COVER, 0);
        } else {
            lv_obj_set_style_image_recolor_opa(wifi, LV_OPA_TRANSP, 0);
            lv_opa_t opa = LV_OPA_COVER;
            if (strcmp(network_icon_, MATERIAL_SYMBOLS_WIFI_1_BAR) == 0) {
                opa = LV_OPA_60;
            } else if (strcmp(network_icon_, MATERIAL_SYMBOLS_WIFI_2_BAR) == 0) {
                opa = LV_OPA_80;
            }
            lv_obj_set_style_image_opa(wifi, opa, 0);
        }
    }

    // 电池图标和百分比：按 cabin_vital 的口径始终隐藏（Tab5 的真实电量不再上屏）。
    // 换页时 FuseNativeChrome() 里也会藏一次，这里每次状态栏刷新兜底。
    HideBattery(page);
}

void GuiGuiderDisplay::SetChatMessage(const char* role, const char* content) {
    LcdDisplay::SetChatMessage(role, content);
    if (!guider_ui_built_) {
        return;
    }
    DisplayLockGuard lock(this);
    // SetChatMessage 会把底栏重新显示出来，白条就又盖住导航栏。
    HideNativeOverlay();
    ApplySubtitleVisibility();
}

void GuiGuiderDisplay::SetHideSubtitle(bool hide) {
    LcdDisplay::SetHideSubtitle(hide);
    if (!guider_ui_built_) {
        return;
    }
    DisplayLockGuard lock(this);
    HideNativeOverlay();
    ApplySubtitleVisibility();
}

void GuiGuiderDisplay::SetEmotion(const char* emotion) {
    // 不调用基类：基类会把表情画出来并启动 GIF。这里直接丢掉。
    (void)emotion;
    DisplayLockGuard lock(this);
    HideEmotion();
}

void GuiGuiderDisplay::SetPreviewImage(std::unique_ptr<LvglImage> image) {
    LcdDisplay::SetPreviewImage(std::move(image));
    if (!guider_ui_built_) {
        return;
    }
    // 预览结束时基类会把表情重新显示到仪表盘中间。
    DisplayLockGuard lock(this);
    HideEmotion();
}

void GuiGuiderDisplay::SetTheme(Theme* theme) {
    LcdDisplay::SetTheme(theme);
    if (!guider_ui_built_) {
        return;
    }
    // 换主题会把屏幕和容器刷回白色，状态、字幕也会回到主题字色。
    DisplayLockGuard lock(this);
    StripOuterFrame();
    StyleFusedLabels();
    HideNativeOverlay();
    ApplySubtitleVisibility();
}
