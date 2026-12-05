/*
 * splash.h  —  cabin-vital stickC+ 开机动画(展示作者)
 *
 * 主界面顶行是品牌字和电池, 没有位置常驻作者 logo, 所以作者信息在开机动画里展示。
 * 画面与时间线沿用 dBMeter 的清爽版(头像扫描 + "DLGG" / "创客DIY" 打字机)。
 *
 * 动画时间线(按 UI_SPLASH_MS = 2400ms 比例, UI_SPLASH_EXTRA=0 清爽版):
 *   0.10 ~ 0.52  头像(RGB565)逐行扫描显示 + 外框
 *   0.56 ~ 0.68  品牌第一行(如 "DLGG")逐字符打出(ASCII 2x 大字)
 *   0.70 ~ 0.94  品牌第二行: 内嵌汉字"创客"字模 + ASCII(如 "DIY")逐字符打出
 *   +UI_SPLASH_HOLD_MS(默认 1000ms) 文字全部出现后定格, 然后切到测量页
 * UI_SPLASH_EXTRA=1 时恢复旧版: 装饰线/A=SKIP/进度条/工程名版本/标定提示,
 * 且两行品牌文字提前到 0.54~0.62 / 0.64~0.82 结束(见 splash.cpp 的 T_* 常量)。
 * 汉字"创客"为 32x32 内嵌字模(splash_res.cpp), 内置点阵字体不含汉字。
 * 全程只做"增量绘制"(只增不减), 所以直绘到屏幕也不会闪。
 */
#ifndef _VITAL_SPLASH_H_
#define _VITAL_SPLASH_H_

/* 参数原先在 dBMeter 的 config.h, 这里收拢, 避免再引一份无关配置。 */
#define UI_SPLASH_ENABLE     1
#define UI_SPLASH_MS         2400
#define UI_SPLASH_HOLD_MS    1000
#define UI_SPLASH_EXTRA      0       /* 0=清爽版; 1=旧版装饰线/进度条 */
#define UI_SPLASH_BRAND1     "DLGG"
#define UI_SPLASH_BRAND2     "DIY"
#define UI_SPLASH_PROJECT    "Vital"
/* 固件版本唯一来源：开机动画右下角显示，同时打一条串口 [BOOT] 行。
 * 发布新固件时只改这里（merged bin 的文件名按它命名）。 */
#define UI_SPLASH_VERSION    "V1.1"
#define UI_SPLASH_SKIP_HINT  1
#define UI_SPLASH_SKIP_BTN_A 1
/* 屏幕旋转不在这里定: 由 screen_orient.{h,cpp} 统一管理(设计朝向 = UI_ROT_DESIGN = 横屏,
 * 倒着拿时自动转 180°)。splash 只沿用 setup() 已经设好的 rotation。 */

namespace splash {

/* 播放开机动画(阻塞, 约 UI_SPLASH_MS + UI_SPLASH_HOLD_MS 毫秒)。
 * 需要先完成 M5.begin(); 结束后由 uiBegin() 接管屏幕。
 * 返回 true = 用户按 A 跳过了, false = 正常播完。 */
bool show();

}  // namespace splash

#endif /* _VITAL_SPLASH_H_ */
