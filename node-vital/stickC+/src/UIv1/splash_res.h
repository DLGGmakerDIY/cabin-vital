/*
 * splash_res.h  —  开机动画的静态资源(由工具生成, 不要手改)
 *
 * 从 dBMeter 原样拷来: 头像 RGB565 + "创"/"客" 32x32 字模。
 * 屏上内置点阵字体不含汉字, 汉字必须嵌字模。
 */
#ifndef _VITAL_SPLASH_RES_H_
#define _VITAL_SPLASH_RES_H_

#include <stdint.h>

#define AVATAR_W  99
#define AVATAR_H  107

/* RGB565 头像像素, 行主序, 共 AVATAR_W*AVATAR_H 个 */
extern const uint16_t kAvatar[AVATAR_W * AVATAR_H];

/* 汉字字模: 32x32, 行主序, 每行 32bit=4 字节 MSB 在左 */
#define GLYPH_W 32
#define GLYPH_H 32
extern const uint8_t kGlyphChuang[GLYPH_H * GLYPH_W / 8];  /* 创 */
extern const uint8_t kGlyphKe[GLYPH_H * GLYPH_W / 8];      /* 客 */

#endif /* _VITAL_SPLASH_RES_H_ */
