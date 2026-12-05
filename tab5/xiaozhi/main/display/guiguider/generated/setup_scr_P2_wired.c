/*
* Copyright 2026 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#include "lvgl.h"
#include <stdio.h>
#include "gui_guider.h"
#include "events_init.h"
#include "widgets_init.h"
#include "custom.h"



void setup_scr_P2_wired(lv_ui *ui)
{
    //Write codes P2_wired
    /* 小智融合：根对象必须在创建时挂到宿主容器，不能再当独立 screen。 */
    ui->P2_wired = lv_obj_create(gg_get_host_parent());
    lv_obj_set_size(ui->P2_wired, 1280, 720);
    lv_obj_set_scrollbar_mode(ui->P2_wired, LV_SCROLLBAR_MODE_OFF);

    //Write style for P2_wired, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P2_wired, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P2_wired, lv_color_hex(0x0D1117), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P2_wired, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_hdr_bg
    ui->P2_wired_hdr_bg = lv_obj_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_hdr_bg, 0, 0);
    lv_obj_set_size(ui->P2_wired_hdr_bg, 1280, 64);
    lv_obj_set_scrollbar_mode(ui->P2_wired_hdr_bg, LV_SCROLLBAR_MODE_OFF);

    //Write style for P2_wired_hdr_bg, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_hdr_bg, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P2_wired_hdr_bg, lv_color_hex(0x12171E), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P2_wired_hdr_bg, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_hdr_sep
    ui->P2_wired_hdr_sep = lv_obj_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_hdr_sep, 0, 63);
    lv_obj_set_size(ui->P2_wired_hdr_sep, 1280, 1);
    lv_obj_set_scrollbar_mode(ui->P2_wired_hdr_sep, LV_SCROLLBAR_MODE_OFF);

    //Write style for P2_wired_hdr_sep, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_hdr_sep, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P2_wired_hdr_sep, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P2_wired_hdr_sep, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_lbl_brand
    ui->P2_wired_lbl_brand = lv_label_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_lbl_brand, 28, 18);
    lv_obj_set_size(ui->P2_wired_lbl_brand, 180, 28);
    lv_label_set_text(ui->P2_wired_lbl_brand, "cabin-vital");
    lv_label_set_long_mode(ui->P2_wired_lbl_brand, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_lbl_brand, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_lbl_brand, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_lbl_brand, &lv_font_montserratMedium_24, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_lbl_brand, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_lbl_brand, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_lbl_sub
    ui->P2_wired_lbl_sub = lv_label_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_lbl_sub, 176, 22);
    lv_obj_set_size(ui->P2_wired_lbl_sub, 260, 24);
    lv_label_set_text(ui->P2_wired_lbl_sub, "座舱生命体征监护主机");
    lv_label_set_long_mode(ui->P2_wired_lbl_sub, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_lbl_sub, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_lbl_sub, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_lbl_sub, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_lbl_sub, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_lbl_sub, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_xg_capsule
    ui->P2_wired_xg_capsule = lv_obj_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_xg_capsule, 810, 12);
    lv_obj_set_size(ui->P2_wired_xg_capsule, 320, 40);
    lv_obj_set_scrollbar_mode(ui->P2_wired_xg_capsule, LV_SCROLLBAR_MODE_OFF);

    //Write style for P2_wired_xg_capsule, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_xg_capsule, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P2_wired_xg_capsule, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P2_wired_xg_capsule, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P2_wired_xg_capsule, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_xg_capsule, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_xg_capsule, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P2_wired_xg_capsule, lv_color_hex(0x141C22), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P2_wired_xg_capsule, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_xg_dot
    ui->P2_wired_xg_dot = lv_obj_create(ui->P2_wired_xg_capsule);
    lv_obj_set_pos(ui->P2_wired_xg_dot, 14, 14);
    lv_obj_set_size(ui->P2_wired_xg_dot, 12, 12);
    lv_obj_set_scrollbar_mode(ui->P2_wired_xg_dot, LV_SCROLLBAR_MODE_OFF);

    //Write style for P2_wired_xg_dot, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_xg_dot, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_xg_dot, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P2_wired_xg_dot, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P2_wired_xg_dot, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_xg_state
    ui->P2_wired_xg_state = lv_label_create(ui->P2_wired_xg_capsule);
    lv_obj_set_pos(ui->P2_wired_xg_state, 34, 8);
    lv_obj_set_size(ui->P2_wired_xg_state, 140, 24);
    lv_label_set_text(ui->P2_wired_xg_state, "小智 · 待命");
    lv_label_set_long_mode(ui->P2_wired_xg_state, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_xg_state, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_xg_state, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_xg_state, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_xg_state, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_xg_state, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_xg_wifi
    ui->P2_wired_xg_wifi = lv_image_create(ui->P2_wired_xg_capsule);
    lv_obj_set_pos(ui->P2_wired_xg_wifi, 154, 8);
    lv_obj_set_size(ui->P2_wired_xg_wifi, 24, 24);
    lv_obj_add_flag(ui->P2_wired_xg_wifi, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P2_wired_xg_wifi, &_ic_wifi_green_RGB565A8_24x24);
    lv_image_set_pivot(ui->P2_wired_xg_wifi, 50,50);
    lv_image_set_rotation(ui->P2_wired_xg_wifi, 0);

    //Write style for P2_wired_xg_wifi, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P2_wired_xg_wifi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P2_wired_xg_wifi, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_xg_mute
    ui->P2_wired_xg_mute = lv_image_create(ui->P2_wired_xg_capsule);
    lv_obj_set_pos(ui->P2_wired_xg_mute, 190, 8);
    lv_obj_set_size(ui->P2_wired_xg_mute, 24, 24);
    lv_obj_add_flag(ui->P2_wired_xg_mute, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P2_wired_xg_mute, &_ic_mute_gray_RGB565A8_24x24);
    lv_image_set_pivot(ui->P2_wired_xg_mute, 50,50);
    lv_image_set_rotation(ui->P2_wired_xg_mute, 0);

    //Write style for P2_wired_xg_mute, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P2_wired_xg_mute, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P2_wired_xg_mute, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_xg_batt
    ui->P2_wired_xg_batt = lv_image_create(ui->P2_wired_xg_capsule);
    lv_obj_set_pos(ui->P2_wired_xg_batt, 234, 8);
    lv_obj_set_size(ui->P2_wired_xg_batt, 24, 24);
    lv_obj_add_flag(ui->P2_wired_xg_batt, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P2_wired_xg_batt, &_ic_batt_green_RGB565A8_24x24);
    lv_image_set_pivot(ui->P2_wired_xg_batt, 50,50);
    lv_image_set_rotation(ui->P2_wired_xg_batt, 0);

    //Write style for P2_wired_xg_batt, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P2_wired_xg_batt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P2_wired_xg_batt, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_xg_pct
    ui->P2_wired_xg_pct = lv_label_create(ui->P2_wired_xg_capsule);
    lv_obj_set_pos(ui->P2_wired_xg_pct, 258, 8);
    lv_obj_set_size(ui->P2_wired_xg_pct, 52, 24);
    lv_label_set_text(ui->P2_wired_xg_pct, "86%");
    lv_label_set_long_mode(ui->P2_wired_xg_pct, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_xg_pct, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_xg_pct, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_xg_pct, &lv_font_montserratMedium_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_xg_pct, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_xg_pct, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_lbl_time
    ui->P2_wired_lbl_time = lv_label_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_lbl_time, 1130, 12);
    lv_obj_set_size(ui->P2_wired_lbl_time, 120, 40);
    lv_label_set_text(ui->P2_wired_lbl_time, "10:24");
    lv_label_set_long_mode(ui->P2_wired_lbl_time, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_lbl_time, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_lbl_time, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_lbl_time, &lv_font_montserratMedium_36, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_lbl_time, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_lbl_time, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_lbl_title
    ui->P2_wired_lbl_title = lv_label_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_lbl_title, 24, 78);
    lv_obj_set_size(ui->P2_wired_lbl_title, 520, 30);
    lv_label_set_text(ui->P2_wired_lbl_title, "有线体征 · PICO (USB CDC)");
    lv_label_set_long_mode(ui->P2_wired_lbl_title, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_lbl_title, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_lbl_title, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_lbl_title, &lv_font_SourceHanSerifSC_Regular_22, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_lbl_title, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_lbl_title, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_card_read
    ui->P2_wired_card_read = lv_obj_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_card_read, 24, 120);
    lv_obj_set_size(ui->P2_wired_card_read, 616, 500);
    lv_obj_set_scrollbar_mode(ui->P2_wired_card_read, LV_SCROLLBAR_MODE_OFF);

    //Write style for P2_wired_card_read, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_card_read, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P2_wired_card_read, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P2_wired_card_read, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P2_wired_card_read, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_card_read, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_card_read, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P2_wired_card_read, lv_color_hex(0x181E27), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P2_wired_card_read, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_card_read, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_card_read, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_card_read, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_card_read, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_card_read, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_read_t
    ui->P2_wired_read_t = lv_label_create(ui->P2_wired_card_read);
    lv_obj_set_pos(ui->P2_wired_read_t, 28, 11);
    lv_obj_set_size(ui->P2_wired_read_t, 420, 27);
    lv_label_set_text(ui->P2_wired_read_t, "实时读数");
    lv_label_set_long_mode(ui->P2_wired_read_t, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_read_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_read_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_read_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_read_t, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_read_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_read_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_read_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_read_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_read_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_read_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_read_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_read_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_read_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_read_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_read_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_read_st
    ui->P2_wired_read_st = lv_label_create(ui->P2_wired_card_read);
    lv_obj_set_pos(ui->P2_wired_read_st, 404, 12);
    lv_obj_set_size(ui->P2_wired_read_st, 160, 24);
    lv_label_set_text(ui->P2_wired_read_st, "状态 正常");
    lv_label_set_long_mode(ui->P2_wired_read_st, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_read_st, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_read_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_read_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_read_st, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_read_st, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_read_st, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_read_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_read_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_read_st, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_read_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_read_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_read_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_read_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_read_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_read_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_read_hr_v
    ui->P2_wired_read_hr_v = lv_label_create(ui->P2_wired_card_read);
    lv_obj_set_pos(ui->P2_wired_read_hr_v, 42, 70);
    lv_obj_set_size(ui->P2_wired_read_hr_v, 180, 120);
    lv_label_set_text(ui->P2_wired_read_hr_v, "72");
    lv_label_set_long_mode(ui->P2_wired_read_hr_v, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_read_hr_v, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_read_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_read_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_read_hr_v, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_read_hr_v, &lv_font_montserratMedium_92, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_read_hr_v, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_read_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_read_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_read_hr_v, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_read_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_read_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_read_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_read_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_read_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_read_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_read_hr_u
    ui->P2_wired_read_hr_u = lv_label_create(ui->P2_wired_card_read);
    lv_obj_set_pos(ui->P2_wired_read_hr_u, 226, 122);
    lv_obj_set_size(ui->P2_wired_read_hr_u, 90, 53);
    lv_label_set_text(ui->P2_wired_read_hr_u, "bpm");
    lv_label_set_long_mode(ui->P2_wired_read_hr_u, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_read_hr_u, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_read_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_read_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_read_hr_u, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_read_hr_u, &lv_font_montserratMedium_34, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_read_hr_u, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_read_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_read_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_read_hr_u, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_read_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_read_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_read_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_read_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_read_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_read_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_read_hr_n
    ui->P2_wired_read_hr_n = lv_label_create(ui->P2_wired_card_read);
    lv_obj_set_pos(ui->P2_wired_read_hr_n, 46, 203);
    lv_obj_set_size(ui->P2_wired_read_hr_n, 280, 27);
    lv_label_set_text(ui->P2_wired_read_hr_n, "心率 HR · 50~120");
    lv_label_set_long_mode(ui->P2_wired_read_hr_n, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_read_hr_n, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_read_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_read_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_read_hr_n, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_read_hr_n, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_read_hr_n, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_read_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_read_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_read_hr_n, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_read_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_read_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_read_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_read_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_read_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_read_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_read_sep
    ui->P2_wired_read_sep = lv_obj_create(ui->P2_wired_card_read);
    lv_obj_set_pos(ui->P2_wired_read_sep, 316, 70);
    lv_obj_set_size(ui->P2_wired_read_sep, 1, 350);
    lv_obj_set_scrollbar_mode(ui->P2_wired_read_sep, LV_SCROLLBAR_MODE_OFF);

    //Write style for P2_wired_read_sep, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_read_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_read_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_read_sep, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P2_wired_read_sep, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P2_wired_read_sep, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_read_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_read_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_read_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_read_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_read_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_read_sp_v
    ui->P2_wired_read_sp_v = lv_label_create(ui->P2_wired_card_read);
    lv_obj_set_pos(ui->P2_wired_read_sp_v, 352, 70);
    lv_obj_set_size(ui->P2_wired_read_sp_v, 180, 120);
    lv_label_set_text(ui->P2_wired_read_sp_v, "98");
    lv_label_set_long_mode(ui->P2_wired_read_sp_v, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_read_sp_v, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_read_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_read_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_read_sp_v, lv_color_hex(0xFF8C42), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_read_sp_v, &lv_font_montserratMedium_92, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_read_sp_v, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_read_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_read_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_read_sp_v, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_read_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_read_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_read_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_read_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_read_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_read_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_read_sp_u
    ui->P2_wired_read_sp_u = lv_label_create(ui->P2_wired_card_read);
    lv_obj_set_pos(ui->P2_wired_read_sp_u, 512, 122);
    lv_obj_set_size(ui->P2_wired_read_sp_u, 60, 53);
    lv_label_set_text(ui->P2_wired_read_sp_u, "%");
    lv_label_set_long_mode(ui->P2_wired_read_sp_u, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_read_sp_u, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_read_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_read_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_read_sp_u, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_read_sp_u, &lv_font_montserratMedium_34, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_read_sp_u, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_read_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_read_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_read_sp_u, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_read_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_read_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_read_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_read_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_read_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_read_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_read_sp_n
    ui->P2_wired_read_sp_n = lv_label_create(ui->P2_wired_card_read);
    lv_obj_set_pos(ui->P2_wired_read_sp_n, 356, 203);
    lv_obj_set_size(ui->P2_wired_read_sp_n, 280, 27);
    lv_label_set_text(ui->P2_wired_read_sp_n, "血氧 SpO2 · ≥ 95");
    lv_label_set_long_mode(ui->P2_wired_read_sp_n, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_read_sp_n, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_read_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_read_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_read_sp_n, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_read_sp_n, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_read_sp_n, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_read_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_read_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_read_sp_n, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_read_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_read_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_read_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_read_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_read_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_read_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_read_box
    ui->P2_wired_read_box = lv_obj_create(ui->P2_wired_card_read);
    lv_obj_set_pos(ui->P2_wired_read_box, 28, 240);
    lv_obj_set_size(ui->P2_wired_read_box, 560, 56);
    lv_obj_set_scrollbar_mode(ui->P2_wired_read_box, LV_SCROLLBAR_MODE_OFF);

    //Write style for P2_wired_read_box, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_read_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_read_box, 12, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_read_box, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P2_wired_read_box, lv_color_hex(0x142A26), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P2_wired_read_box, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_read_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_read_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_read_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_read_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_read_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_read_box_dot
    ui->P2_wired_read_box_dot = lv_obj_create(ui->P2_wired_read_box);
    lv_obj_set_pos(ui->P2_wired_read_box_dot, 20, 20);
    lv_obj_set_size(ui->P2_wired_read_box_dot, 16, 16);
    lv_obj_set_scrollbar_mode(ui->P2_wired_read_box_dot, LV_SCROLLBAR_MODE_OFF);

    //Write style for P2_wired_read_box_dot, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_read_box_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_read_box_dot, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_read_box_dot, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P2_wired_read_box_dot, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P2_wired_read_box_dot, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_read_box_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_read_box_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_read_box_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_read_box_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_read_box_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_read_box_t
    ui->P2_wired_read_box_t = lv_label_create(ui->P2_wired_read_box);
    lv_obj_set_pos(ui->P2_wired_read_box_t, 56, 15);
    lv_obj_set_size(ui->P2_wired_read_box_t, 300, 27);
    lv_label_set_text(ui->P2_wired_read_box_t, "正常 · 阈值范围内");
    lv_label_set_long_mode(ui->P2_wired_read_box_t, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_read_box_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_read_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_read_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_read_box_t, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_read_box_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_read_box_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_read_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_read_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_read_box_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_read_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_read_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_read_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_read_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_read_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_read_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_read_rate
    ui->P2_wired_read_rate = lv_label_create(ui->P2_wired_read_box);
    lv_obj_set_pos(ui->P2_wired_read_rate, 452, 17);
    lv_obj_set_size(ui->P2_wired_read_rate, 80, 23);
    lv_label_set_text(ui->P2_wired_read_rate, "1 Hz");
    lv_label_set_long_mode(ui->P2_wired_read_rate, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_read_rate, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_read_rate, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_read_rate, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_read_rate, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_read_rate, &lv_font_montserratMedium_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_read_rate, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_read_rate, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_read_rate, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_read_rate, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_read_rate, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_read_rate, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_read_rate, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_read_rate, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_read_rate, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_read_rate, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_read_finger
    ui->P2_wired_read_finger = lv_label_create(ui->P2_wired_card_read);
    lv_obj_set_pos(ui->P2_wired_read_finger, 28, 325);
    lv_obj_set_size(ui->P2_wired_read_finger, 420, 27);
    lv_label_set_text(ui->P2_wired_read_finger, "手指检测：已佩戴 · 信号质量 良好");
    lv_label_set_long_mode(ui->P2_wired_read_finger, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_read_finger, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_read_finger, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_read_finger, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_read_finger, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_read_finger, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_read_finger, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_read_finger, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_read_finger, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_read_finger, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_read_finger, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_read_finger, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_read_finger, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_read_finger, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_read_finger, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_read_finger, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_card_trend
    ui->P2_wired_card_trend = lv_obj_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_card_trend, 664, 120);
    lv_obj_set_size(ui->P2_wired_card_trend, 592, 250);
    lv_obj_set_scrollbar_mode(ui->P2_wired_card_trend, LV_SCROLLBAR_MODE_OFF);

    //Write style for P2_wired_card_trend, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_card_trend, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P2_wired_card_trend, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P2_wired_card_trend, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P2_wired_card_trend, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_card_trend, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_card_trend, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P2_wired_card_trend, lv_color_hex(0x181E27), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P2_wired_card_trend, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_card_trend, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_card_trend, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_card_trend, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_card_trend, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_card_trend, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_trend_t
    ui->P2_wired_trend_t = lv_label_create(ui->P2_wired_card_trend);
    lv_obj_set_pos(ui->P2_wired_trend_t, 28, 11);
    lv_obj_set_size(ui->P2_wired_trend_t, 420, 27);
    lv_label_set_text(ui->P2_wired_trend_t, "心率 · 近 60 秒");
    lv_label_set_long_mode(ui->P2_wired_trend_t, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_trend_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_trend_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_trend_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_trend_t, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_trend_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_trend_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_trend_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_trend_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_trend_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_trend_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_trend_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_trend_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_trend_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_trend_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_trend_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_trend_avg
    ui->P2_wired_trend_avg = lv_label_create(ui->P2_wired_card_trend);
    lv_obj_set_pos(ui->P2_wired_trend_avg, 388, 12);
    lv_obj_set_size(ui->P2_wired_trend_avg, 200, 24);
    lv_label_set_text(ui->P2_wired_trend_avg, "均值 74 bpm");
    lv_label_set_long_mode(ui->P2_wired_trend_avg, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_trend_avg, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_trend_avg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_trend_avg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_trend_avg, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_trend_avg, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_trend_avg, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_trend_avg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_trend_avg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_trend_avg, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_trend_avg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_trend_avg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_trend_avg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_trend_avg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_trend_avg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_trend_avg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_trend_img
    ui->P2_wired_trend_img = lv_image_create(ui->P2_wired_card_trend);
    lv_obj_set_pos(ui->P2_wired_trend_img, 28, 56);
    lv_obj_set_size(ui->P2_wired_trend_img, 540, 150);
    lv_obj_add_flag(ui->P2_wired_trend_img, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P2_wired_trend_img, &_trend_hr_540x150_RGB565A8_540x150);
    lv_image_set_pivot(ui->P2_wired_trend_img, 50,50);
    lv_image_set_rotation(ui->P2_wired_trend_img, 0);

    //Write style for P2_wired_trend_img, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P2_wired_trend_img, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P2_wired_trend_img, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_trend_hi
    ui->P2_wired_trend_hi = lv_label_create(ui->P2_wired_card_trend);
    lv_obj_set_pos(ui->P2_wired_trend_hi, 414, 55);
    lv_obj_set_size(ui->P2_wired_trend_hi, 140, 23);
    lv_label_set_text(ui->P2_wired_trend_hi, "上限 120");
    lv_label_set_long_mode(ui->P2_wired_trend_hi, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_trend_hi, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_trend_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_trend_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_trend_hi, lv_color_hex(0xFF4757), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_trend_hi, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_trend_hi, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_trend_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_trend_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_trend_hi, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_trend_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_trend_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_trend_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_trend_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_trend_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_trend_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_trend_lo
    ui->P2_wired_trend_lo = lv_label_create(ui->P2_wired_card_trend);
    lv_obj_set_pos(ui->P2_wired_trend_lo, 414, 171);
    lv_obj_set_size(ui->P2_wired_trend_lo, 140, 23);
    lv_label_set_text(ui->P2_wired_trend_lo, "下限 50");
    lv_label_set_long_mode(ui->P2_wired_trend_lo, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_trend_lo, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_trend_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_trend_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_trend_lo, lv_color_hex(0xFF4757), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_trend_lo, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_trend_lo, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_trend_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_trend_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_trend_lo, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_trend_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_trend_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_trend_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_trend_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_trend_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_trend_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_card_diag
    ui->P2_wired_card_diag = lv_obj_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_card_diag, 664, 388);
    lv_obj_set_size(ui->P2_wired_card_diag, 592, 232);
    lv_obj_set_scrollbar_mode(ui->P2_wired_card_diag, LV_SCROLLBAR_MODE_OFF);

    //Write style for P2_wired_card_diag, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_card_diag, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P2_wired_card_diag, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P2_wired_card_diag, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P2_wired_card_diag, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_card_diag, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_card_diag, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P2_wired_card_diag, lv_color_hex(0x181E27), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P2_wired_card_diag, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_card_diag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_card_diag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_card_diag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_card_diag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_card_diag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_diag_t
    ui->P2_wired_diag_t = lv_label_create(ui->P2_wired_card_diag);
    lv_obj_set_pos(ui->P2_wired_diag_t, 28, 11);
    lv_obj_set_size(ui->P2_wired_diag_t, 420, 27);
    lv_label_set_text(ui->P2_wired_diag_t, "USB 链路诊断");
    lv_label_set_long_mode(ui->P2_wired_diag_t, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_diag_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_diag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_diag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_diag_t, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_diag_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_diag_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_diag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_diag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_diag_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_diag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_diag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_diag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_diag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_diag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_diag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_diag_st
    ui->P2_wired_diag_st = lv_label_create(ui->P2_wired_card_diag);
    lv_obj_set_pos(ui->P2_wired_diag_st, 388, 12);
    lv_obj_set_size(ui->P2_wired_diag_st, 200, 24);
    lv_label_set_text(ui->P2_wired_diag_st, "CDC 已连接");
    lv_label_set_long_mode(ui->P2_wired_diag_st, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_diag_st, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_diag_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_diag_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_diag_st, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_diag_st, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_diag_st, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_diag_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_diag_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_diag_st, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_diag_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_diag_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_diag_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_diag_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_diag_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_diag_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_diag_k0
    ui->P2_wired_diag_k0 = lv_label_create(ui->P2_wired_card_diag);
    lv_obj_set_pos(ui->P2_wired_diag_k0, 28, 49);
    lv_obj_set_size(ui->P2_wired_diag_k0, 220, 27);
    lv_label_set_text(ui->P2_wired_diag_k0, "接收帧率");
    lv_label_set_long_mode(ui->P2_wired_diag_k0, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_diag_k0, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_diag_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_diag_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_diag_k0, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_diag_k0, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_diag_k0, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_diag_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_diag_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_diag_k0, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_diag_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_diag_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_diag_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_diag_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_diag_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_diag_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_diag_v0
    ui->P2_wired_diag_v0 = lv_label_create(ui->P2_wired_card_diag);
    lv_obj_set_pos(ui->P2_wired_diag_v0, 360, 49);
    lv_obj_set_size(ui->P2_wired_diag_v0, 200, 27);
    lv_label_set_text(ui->P2_wired_diag_v0, "512 帧/s");
    lv_label_set_long_mode(ui->P2_wired_diag_v0, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_diag_v0, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_diag_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_diag_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_diag_v0, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_diag_v0, &lv_font_montserratMedium_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_diag_v0, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_diag_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_diag_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_diag_v0, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_diag_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_diag_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_diag_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_diag_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_diag_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_diag_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_diag_k1
    ui->P2_wired_diag_k1 = lv_label_create(ui->P2_wired_card_diag);
    lv_obj_set_pos(ui->P2_wired_diag_k1, 28, 85);
    lv_obj_set_size(ui->P2_wired_diag_k1, 220, 27);
    lv_label_set_text(ui->P2_wired_diag_k1, "缓冲溢出 ovf");
    lv_label_set_long_mode(ui->P2_wired_diag_k1, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_diag_k1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_diag_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_diag_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_diag_k1, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_diag_k1, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_diag_k1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_diag_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_diag_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_diag_k1, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_diag_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_diag_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_diag_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_diag_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_diag_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_diag_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_diag_v1
    ui->P2_wired_diag_v1 = lv_label_create(ui->P2_wired_card_diag);
    lv_obj_set_pos(ui->P2_wired_diag_v1, 360, 85);
    lv_obj_set_size(ui->P2_wired_diag_v1, 200, 27);
    lv_label_set_text(ui->P2_wired_diag_v1, "0");
    lv_label_set_long_mode(ui->P2_wired_diag_v1, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_diag_v1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_diag_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_diag_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_diag_v1, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_diag_v1, &lv_font_montserratMedium_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_diag_v1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_diag_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_diag_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_diag_v1, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_diag_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_diag_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_diag_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_diag_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_diag_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_diag_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_diag_k2
    ui->P2_wired_diag_k2 = lv_label_create(ui->P2_wired_card_diag);
    lv_obj_set_pos(ui->P2_wired_diag_k2, 28, 121);
    lv_obj_set_size(ui->P2_wired_diag_k2, 220, 27);
    lv_label_set_text(ui->P2_wired_diag_k2, "丢包 drop");
    lv_label_set_long_mode(ui->P2_wired_diag_k2, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_diag_k2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_diag_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_diag_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_diag_k2, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_diag_k2, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_diag_k2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_diag_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_diag_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_diag_k2, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_diag_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_diag_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_diag_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_diag_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_diag_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_diag_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_diag_v2
    ui->P2_wired_diag_v2 = lv_label_create(ui->P2_wired_card_diag);
    lv_obj_set_pos(ui->P2_wired_diag_v2, 360, 121);
    lv_obj_set_size(ui->P2_wired_diag_v2, 200, 27);
    lv_label_set_text(ui->P2_wired_diag_v2, "0");
    lv_label_set_long_mode(ui->P2_wired_diag_v2, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_diag_v2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_diag_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_diag_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_diag_v2, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_diag_v2, &lv_font_montserratMedium_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_diag_v2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_diag_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_diag_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_diag_v2, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_diag_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_diag_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_diag_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_diag_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_diag_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_diag_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_diag_k3
    ui->P2_wired_diag_k3 = lv_label_create(ui->P2_wired_card_diag);
    lv_obj_set_pos(ui->P2_wired_diag_k3, 28, 157);
    lv_obj_set_size(ui->P2_wired_diag_k3, 220, 27);
    lv_label_set_text(ui->P2_wired_diag_k3, "最后心跳");
    lv_label_set_long_mode(ui->P2_wired_diag_k3, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_diag_k3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_diag_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_diag_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_diag_k3, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_diag_k3, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_diag_k3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_diag_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_diag_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_diag_k3, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_diag_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_diag_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_diag_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_diag_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_diag_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_diag_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_diag_v3
    ui->P2_wired_diag_v3 = lv_label_create(ui->P2_wired_card_diag);
    lv_obj_set_pos(ui->P2_wired_diag_v3, 360, 157);
    lv_obj_set_size(ui->P2_wired_diag_v3, 200, 27);
    lv_label_set_text(ui->P2_wired_diag_v3, "0.3s 前");
    lv_label_set_long_mode(ui->P2_wired_diag_v3, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_diag_v3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_diag_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_diag_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_diag_v3, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_diag_v3, &lv_font_montserratMedium_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_diag_v3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_diag_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_diag_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_diag_v3, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_diag_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_diag_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_diag_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_diag_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_diag_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_diag_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_nav_bg
    ui->P2_wired_nav_bg = lv_obj_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_nav_bg, 0, 632);
    lv_obj_set_size(ui->P2_wired_nav_bg, 1280, 88);
    lv_obj_set_scrollbar_mode(ui->P2_wired_nav_bg, LV_SCROLLBAR_MODE_OFF);

    //Write style for P2_wired_nav_bg, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_nav_bg, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P2_wired_nav_bg, lv_color_hex(0x12171E), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P2_wired_nav_bg, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_nav_sep
    ui->P2_wired_nav_sep = lv_obj_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_nav_sep, 0, 632);
    lv_obj_set_size(ui->P2_wired_nav_sep, 1280, 1);
    lv_obj_set_scrollbar_mode(ui->P2_wired_nav_sep, LV_SCROLLBAR_MODE_OFF);

    //Write style for P2_wired_nav_sep, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_nav_sep, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P2_wired_nav_sep, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P2_wired_nav_sep, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_ic_nav_overview
    ui->P2_wired_ic_nav_overview = lv_image_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_ic_nav_overview, 75, 650);
    lv_obj_set_size(ui->P2_wired_ic_nav_overview, 32, 32);
    lv_obj_add_flag(ui->P2_wired_ic_nav_overview, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P2_wired_ic_nav_overview, &_ic_home_teal_RGB565A8_32x32);
    lv_image_set_pivot(ui->P2_wired_ic_nav_overview, 50,50);
    lv_image_set_rotation(ui->P2_wired_ic_nav_overview, 0);

    //Write style for P2_wired_ic_nav_overview, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P2_wired_ic_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P2_wired_ic_nav_overview, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_lbl_nav_overview
    ui->P2_wired_lbl_nav_overview = lv_label_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_lbl_nav_overview, 31, 689);
    lv_obj_set_size(ui->P2_wired_lbl_nav_overview, 120, 22);
    lv_label_set_text(ui->P2_wired_lbl_nav_overview, "总览");
    lv_label_set_long_mode(ui->P2_wired_lbl_nav_overview, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_lbl_nav_overview, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_lbl_nav_overview, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_lbl_nav_overview, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_lbl_nav_overview, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_lbl_nav_overview, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_nav_pill
    ui->P2_wired_nav_pill = lv_obj_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_nav_pill, 208, 642);
    lv_obj_set_size(ui->P2_wired_nav_pill, 132, 68);
    lv_obj_set_scrollbar_mode(ui->P2_wired_nav_pill, LV_SCROLLBAR_MODE_OFF);

    //Write style for P2_wired_nav_pill, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_nav_pill, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_nav_pill, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P2_wired_nav_pill, lv_color_hex(0x172C2F), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P2_wired_nav_pill, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_nav_ind
    ui->P2_wired_nav_ind = lv_obj_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_nav_ind, 244, 632);
    lv_obj_set_size(ui->P2_wired_nav_ind, 60, 3);
    lv_obj_set_scrollbar_mode(ui->P2_wired_nav_ind, LV_SCROLLBAR_MODE_OFF);

    //Write style for P2_wired_nav_ind, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_nav_ind, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P2_wired_nav_ind, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P2_wired_nav_ind, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_ic_nav_wired
    ui->P2_wired_ic_nav_wired = lv_image_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_ic_nav_wired, 258, 650);
    lv_obj_set_size(ui->P2_wired_ic_nav_wired, 32, 32);
    lv_obj_add_flag(ui->P2_wired_ic_nav_wired, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P2_wired_ic_nav_wired, &_ic_usb_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P2_wired_ic_nav_wired, 50,50);
    lv_image_set_rotation(ui->P2_wired_ic_nav_wired, 0);

    //Write style for P2_wired_ic_nav_wired, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P2_wired_ic_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P2_wired_ic_nav_wired, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_lbl_nav_wired
    ui->P2_wired_lbl_nav_wired = lv_label_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_lbl_nav_wired, 214, 689);
    lv_obj_set_size(ui->P2_wired_lbl_nav_wired, 120, 22);
    lv_label_set_text(ui->P2_wired_lbl_nav_wired, "有线体征");
    lv_label_set_long_mode(ui->P2_wired_lbl_nav_wired, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_lbl_nav_wired, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_lbl_nav_wired, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_lbl_nav_wired, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_lbl_nav_wired, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_lbl_nav_wired, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_ic_nav_wless
    ui->P2_wired_ic_nav_wless = lv_image_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_ic_nav_wless, 441, 650);
    lv_obj_set_size(ui->P2_wired_ic_nav_wless, 32, 32);
    lv_obj_add_flag(ui->P2_wired_ic_nav_wless, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P2_wired_ic_nav_wless, &_ic_wifi_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P2_wired_ic_nav_wless, 50,50);
    lv_image_set_rotation(ui->P2_wired_ic_nav_wless, 0);

    //Write style for P2_wired_ic_nav_wless, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P2_wired_ic_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P2_wired_ic_nav_wless, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_lbl_nav_wless
    ui->P2_wired_lbl_nav_wless = lv_label_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_lbl_nav_wless, 397, 689);
    lv_obj_set_size(ui->P2_wired_lbl_nav_wless, 120, 22);
    lv_label_set_text(ui->P2_wired_lbl_nav_wless, "无线体征");
    lv_label_set_long_mode(ui->P2_wired_lbl_nav_wless, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_lbl_nav_wless, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_lbl_nav_wless, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_lbl_nav_wless, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_lbl_nav_wless, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_lbl_nav_wless, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_ic_nav_env
    ui->P2_wired_ic_nav_env = lv_image_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_ic_nav_env, 624, 650);
    lv_obj_set_size(ui->P2_wired_ic_nav_env, 32, 32);
    lv_obj_add_flag(ui->P2_wired_ic_nav_env, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P2_wired_ic_nav_env, &_ic_co2_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P2_wired_ic_nav_env, 50,50);
    lv_image_set_rotation(ui->P2_wired_ic_nav_env, 0);

    //Write style for P2_wired_ic_nav_env, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P2_wired_ic_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P2_wired_ic_nav_env, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_lbl_nav_env
    ui->P2_wired_lbl_nav_env = lv_label_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_lbl_nav_env, 580, 689);
    lv_obj_set_size(ui->P2_wired_lbl_nav_env, 120, 22);
    lv_label_set_text(ui->P2_wired_lbl_nav_env, "舱内环境");
    lv_label_set_long_mode(ui->P2_wired_lbl_nav_env, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_lbl_nav_env, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_lbl_nav_env, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_lbl_nav_env, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_lbl_nav_env, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_lbl_nav_env, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_ic_nav_drive
    ui->P2_wired_ic_nav_drive = lv_image_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_ic_nav_drive, 806, 650);
    lv_obj_set_size(ui->P2_wired_ic_nav_drive, 32, 32);
    lv_obj_add_flag(ui->P2_wired_ic_nav_drive, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P2_wired_ic_nav_drive, &_ic_brain_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P2_wired_ic_nav_drive, 50,50);
    lv_image_set_rotation(ui->P2_wired_ic_nav_drive, 0);

    //Write style for P2_wired_ic_nav_drive, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P2_wired_ic_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P2_wired_ic_nav_drive, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_lbl_nav_drive
    ui->P2_wired_lbl_nav_drive = lv_label_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_lbl_nav_drive, 762, 689);
    lv_obj_set_size(ui->P2_wired_lbl_nav_drive, 120, 22);
    lv_label_set_text(ui->P2_wired_lbl_nav_drive, "行车分析");
    lv_label_set_long_mode(ui->P2_wired_lbl_nav_drive, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_lbl_nav_drive, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_lbl_nav_drive, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_lbl_nav_drive, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_lbl_nav_drive, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_lbl_nav_drive, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_ic_nav_alarm
    ui->P2_wired_ic_nav_alarm = lv_image_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_ic_nav_alarm, 989, 650);
    lv_obj_set_size(ui->P2_wired_ic_nav_alarm, 32, 32);
    lv_obj_add_flag(ui->P2_wired_ic_nav_alarm, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P2_wired_ic_nav_alarm, &_ic_bell_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P2_wired_ic_nav_alarm, 50,50);
    lv_image_set_rotation(ui->P2_wired_ic_nav_alarm, 0);

    //Write style for P2_wired_ic_nav_alarm, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P2_wired_ic_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P2_wired_ic_nav_alarm, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_lbl_nav_alarm
    ui->P2_wired_lbl_nav_alarm = lv_label_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_lbl_nav_alarm, 945, 689);
    lv_obj_set_size(ui->P2_wired_lbl_nav_alarm, 120, 22);
    lv_label_set_text(ui->P2_wired_lbl_nav_alarm, "智能预警");
    lv_label_set_long_mode(ui->P2_wired_lbl_nav_alarm, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_lbl_nav_alarm, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_lbl_nav_alarm, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_lbl_nav_alarm, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_lbl_nav_alarm, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_lbl_nav_alarm, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_ic_nav_setting
    ui->P2_wired_ic_nav_setting = lv_image_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_ic_nav_setting, 1172, 650);
    lv_obj_set_size(ui->P2_wired_ic_nav_setting, 32, 32);
    lv_obj_add_flag(ui->P2_wired_ic_nav_setting, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P2_wired_ic_nav_setting, &_ic_sliders_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P2_wired_ic_nav_setting, 50,50);
    lv_image_set_rotation(ui->P2_wired_ic_nav_setting, 0);

    //Write style for P2_wired_ic_nav_setting, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P2_wired_ic_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P2_wired_ic_nav_setting, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P2_wired_lbl_nav_setting
    ui->P2_wired_lbl_nav_setting = lv_label_create(ui->P2_wired);
    lv_obj_set_pos(ui->P2_wired_lbl_nav_setting, 1128, 689);
    lv_obj_set_size(ui->P2_wired_lbl_nav_setting, 120, 22);
    lv_label_set_text(ui->P2_wired_lbl_nav_setting, "设置");
    lv_label_set_long_mode(ui->P2_wired_lbl_nav_setting, LV_LABEL_LONG_WRAP);

    //Write style for P2_wired_lbl_nav_setting, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P2_wired_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P2_wired_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P2_wired_lbl_nav_setting, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P2_wired_lbl_nav_setting, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P2_wired_lbl_nav_setting, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P2_wired_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P2_wired_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P2_wired_lbl_nav_setting, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P2_wired_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P2_wired_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P2_wired_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P2_wired_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P2_wired_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P2_wired_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of P2_wired.


    //Update current screen layout.
    lv_obj_update_layout(ui->P2_wired);

}
