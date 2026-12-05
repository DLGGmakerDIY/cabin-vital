#ifndef GUIGUIDER_DISPLAY_H
#define GUIGUIDER_DISPLAY_H

#include "display/lcd_display.h"

/**
 * GuiGuiderDisplay
 *
 * 把 GUI Guider 导出的界面（main/display/guiguider/generated）接入 XiaoZhi。
 *
 * 设计要点：
 * - 硬件初始化（MIPI DSI、面板探测、触摸）完全复用 LcdDisplay，不重复造轮子。
 * - SetupUI() 先调用 LcdDisplay::SetupUI() 构建 XiaoZhi 原生 UI，再叠加 GuiGuider
 *   界面。顺序不能颠倒：container_ 与 status/mute/battery/network/notification/
 *   emoji 等控件都在 LcdDisplay::SetupUI() 内部创建，缺失会让 SetTheme() 等
 *   路径解引用空指针直接 panic（assets 加载字体 → SetTextFont → SetTheme）。
 * - GuiGuider 界面作为 container_ 的子节点存在，创建早于后来贴在 screen 上的
 *   顶栏 / 状态栏 / 底栏 / 表情。那些兄弟节点会画在 P1 上面。浅色主题下顶栏和
 *   底栏就是盖住仪表盘的白框。SetupUI() 末尾把这两条藏起来，把状态、通知、字幕
 *   挪进 P1 自己的顶栏胶囊和底部「播报」条。屏幕正中的表情（含 GIF）不再显示。
 *   P1 挂到容器上之后不再是 screen，默认主题会给它套上浅色描边、圆角和内边距，
 *   背后的浅色屏幕就露成一圈白边；SetupUI() 里把这些清掉。
 *
 * 当前挂载的界面：cabin-vital 的 P1–P7（1280x720）。开机只建 P1，其余页在
 * 导航点击时创建，全部作为 container_ 的子节点用显隐切换。
 * 业务逻辑在 custom/custom.c 和 main/cabin/。状态文字、时钟、电量和字幕
 * 跟当前页的胶囊、播报条走。
 *
 * 换用新导出的界面时（重要，逐条做；GuiGuider 覆盖导出会冲掉所有 patch）：
 * 1. 用 GuiGuider 的 generated/ 覆盖同目录，custom/ 只合并、不要整目录覆盖。
 * 2. 【必须重打 patch】generated/gui_guider.h：加 gg_set_host_parent() /
 *    gg_get_host_parent() 的声明。
 * 3. 【必须重打 patch】generated/gui_guider.c：加这两个函数的定义（一个 static
 *    的宿主父对象指针），并把 setup_ui() 里的 lv_screen_load() 用
 *    `if (gg_get_host_parent() == NULL)` 包起来 —— 注入了父对象时界面是宿主
 *    容器的子节点，不能再当 screen 加载。
 * 4. 【必须重打 patch】新的 setup_scr_<界面名>.c 里，根对象要改成
 *    `lv_obj_create(gg_get_host_parent())`（默认导出是 `lv_obj_create(NULL)`）。
 *    原因：GuiGuider 默认导出的是 screen，而 lv_obj_set_parent() 拒绝给 screen
 *    换父节点，所以「先建再挂」的方案不成立，必须在创建时就指定父对象。
 * 5. 跟随改动三处「目录之外」的文件（导出不会覆盖，但最容易漏提交）：
 *    - main/display/guiguider_display.h（本文件，注释里的界面名）
 *    - main/display/guiguider_display.cc（guider_ui.<新界面名>）
 *    - main/CMakeLists.txt（setup_scr_<界面名>.c，以及 guider_fonts / images
 *      清单必须与新的 fonts_list.mk / images_list.mk 对齐，否则字体、图片只
 *      声明不定义，链接期 undefined reference）
 */
class GuiGuiderDisplay : public MipiLcdDisplay {
public:
    GuiGuiderDisplay(esp_lcd_panel_io_handle_t panel_io, esp_lcd_panel_handle_t panel, int width,
                     int height, int offset_x, int offset_y, bool mirror_x, bool mirror_y,
                     bool swap_xy);

    ~GuiGuiderDisplay() override;

    // 先建原生控件，再把 GuiGuider 叠上去，最后把顶栏和底栏收进当前页
    void SetupUI() override;
    // 导航切到某一页之后调用：把状态、字幕挪到这一页的胶囊和播报条
    void OnCabinPage(int page_index);
    // 语音/MCP 改了亮度或音量之后，把 P7 的滑条和百分比文字拉成一致
    //（MCP 回调不在 LVGL 线程，加锁由这两个方法内部处理）
    void SyncBrightnessSlider(int percent);
    void SyncVolumeSlider(int percent);
    void SetStatus(const char* status) override;
    void UpdateStatusBar(bool update_all = false) override;
    void SetChatMessage(const char* role, const char* content) override;
    void SetHideSubtitle(bool hide) override;
    void SetEmotion(const char* emotion) override;
    void SetPreviewImage(std::unique_ptr<LvglImage> image) override;
    void SetTheme(Theme* theme) override;

protected:
    // GuiGuider 根对象，作为宿主容器的子节点存在
    void* guider_root_ = nullptr;
    bool guider_ui_built_ = false;
    // 右上角时钟上次刷新到的分钟，-1 表示还没写过。
    int p1_clock_min_ = -1;

    // 把原生顶栏 / 底栏收进 P1。generated/ 重导出会换控件指针，这里每次按名字重挂。
    void FuseNativeChrome();
    void HideNativeOverlay();
    void HideEmotion();
    void StripOuterFrame();
    void StyleFusedLabels();
    void SyncHeaderIcons();
    void SyncClock();
    void ApplySubtitleVisibility();
    static bool IsClockText(const char* text);
};

#endif  // GUIGUIDER_DISPLAY_H
