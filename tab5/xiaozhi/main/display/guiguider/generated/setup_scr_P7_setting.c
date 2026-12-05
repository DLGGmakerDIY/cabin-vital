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
#include "cabin_version.h"



void setup_scr_P7_setting(lv_ui *ui)
{
    //Write codes P7_setting
    /* 小智融合：根对象必须在创建时挂到宿主容器，不能再当独立 screen。 */
    ui->P7_setting = lv_obj_create(gg_get_host_parent());
    lv_obj_set_size(ui->P7_setting, 1280, 720);
    lv_obj_set_scrollbar_mode(ui->P7_setting, LV_SCROLLBAR_MODE_OFF);

    //Write style for P7_setting, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P7_setting, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P7_setting, lv_color_hex(0x0D1117), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P7_setting, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_hdr_bg
    ui->P7_setting_hdr_bg = lv_obj_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_hdr_bg, 0, 0);
    lv_obj_set_size(ui->P7_setting_hdr_bg, 1280, 64);
    lv_obj_set_scrollbar_mode(ui->P7_setting_hdr_bg, LV_SCROLLBAR_MODE_OFF);

    //Write style for P7_setting_hdr_bg, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_hdr_bg, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P7_setting_hdr_bg, lv_color_hex(0x12171E), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P7_setting_hdr_bg, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_hdr_sep
    ui->P7_setting_hdr_sep = lv_obj_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_hdr_sep, 0, 63);
    lv_obj_set_size(ui->P7_setting_hdr_sep, 1280, 1);
    lv_obj_set_scrollbar_mode(ui->P7_setting_hdr_sep, LV_SCROLLBAR_MODE_OFF);

    //Write style for P7_setting_hdr_sep, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_hdr_sep, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P7_setting_hdr_sep, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P7_setting_hdr_sep, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_lbl_brand
    ui->P7_setting_lbl_brand = lv_label_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_lbl_brand, 28, 18);
    lv_obj_set_size(ui->P7_setting_lbl_brand, 180, 28);
    lv_label_set_text(ui->P7_setting_lbl_brand, "cabin-vital");
    lv_label_set_long_mode(ui->P7_setting_lbl_brand, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_lbl_brand, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_lbl_brand, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_lbl_brand, &lv_font_montserratMedium_24, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_lbl_brand, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_lbl_brand, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_lbl_sub
    ui->P7_setting_lbl_sub = lv_label_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_lbl_sub, 176, 22);
    lv_obj_set_size(ui->P7_setting_lbl_sub, 260, 24);
    lv_label_set_text(ui->P7_setting_lbl_sub, "座舱生命体征监护主机");
    lv_label_set_long_mode(ui->P7_setting_lbl_sub, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_lbl_sub, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_lbl_sub, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_lbl_sub, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_lbl_sub, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_lbl_sub, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_xg_capsule
    ui->P7_setting_xg_capsule = lv_obj_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_xg_capsule, 810, 12);
    lv_obj_set_size(ui->P7_setting_xg_capsule, 320, 40);
    lv_obj_set_scrollbar_mode(ui->P7_setting_xg_capsule, LV_SCROLLBAR_MODE_OFF);

    //Write style for P7_setting_xg_capsule, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_xg_capsule, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P7_setting_xg_capsule, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P7_setting_xg_capsule, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P7_setting_xg_capsule, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_xg_capsule, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_xg_capsule, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P7_setting_xg_capsule, lv_color_hex(0x141C22), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P7_setting_xg_capsule, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_xg_dot
    ui->P7_setting_xg_dot = lv_obj_create(ui->P7_setting_xg_capsule);
    lv_obj_set_pos(ui->P7_setting_xg_dot, 14, 14);
    lv_obj_set_size(ui->P7_setting_xg_dot, 12, 12);
    lv_obj_set_scrollbar_mode(ui->P7_setting_xg_dot, LV_SCROLLBAR_MODE_OFF);

    //Write style for P7_setting_xg_dot, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_xg_dot, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_xg_dot, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P7_setting_xg_dot, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P7_setting_xg_dot, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_xg_state
    ui->P7_setting_xg_state = lv_label_create(ui->P7_setting_xg_capsule);
    lv_obj_set_pos(ui->P7_setting_xg_state, 34, 8);
    lv_obj_set_size(ui->P7_setting_xg_state, 140, 24);
    lv_label_set_text(ui->P7_setting_xg_state, "小智 · 待命");
    lv_label_set_long_mode(ui->P7_setting_xg_state, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_xg_state, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_xg_state, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_xg_state, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_xg_state, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_xg_state, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_xg_wifi
    ui->P7_setting_xg_wifi = lv_image_create(ui->P7_setting_xg_capsule);
    lv_obj_set_pos(ui->P7_setting_xg_wifi, 154, 8);
    lv_obj_set_size(ui->P7_setting_xg_wifi, 24, 24);
    lv_obj_add_flag(ui->P7_setting_xg_wifi, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P7_setting_xg_wifi, &_ic_wifi_green_RGB565A8_24x24);
    lv_image_set_pivot(ui->P7_setting_xg_wifi, 50,50);
    lv_image_set_rotation(ui->P7_setting_xg_wifi, 0);

    //Write style for P7_setting_xg_wifi, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P7_setting_xg_wifi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P7_setting_xg_wifi, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_xg_mute
    ui->P7_setting_xg_mute = lv_image_create(ui->P7_setting_xg_capsule);
    lv_obj_set_pos(ui->P7_setting_xg_mute, 190, 8);
    lv_obj_set_size(ui->P7_setting_xg_mute, 24, 24);
    lv_obj_add_flag(ui->P7_setting_xg_mute, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P7_setting_xg_mute, &_ic_mute_gray_RGB565A8_24x24);
    lv_image_set_pivot(ui->P7_setting_xg_mute, 50,50);
    lv_image_set_rotation(ui->P7_setting_xg_mute, 0);

    //Write style for P7_setting_xg_mute, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P7_setting_xg_mute, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P7_setting_xg_mute, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_xg_batt
    ui->P7_setting_xg_batt = lv_image_create(ui->P7_setting_xg_capsule);
    lv_obj_set_pos(ui->P7_setting_xg_batt, 234, 8);
    lv_obj_set_size(ui->P7_setting_xg_batt, 24, 24);
    lv_obj_add_flag(ui->P7_setting_xg_batt, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P7_setting_xg_batt, &_ic_batt_green_RGB565A8_24x24);
    lv_image_set_pivot(ui->P7_setting_xg_batt, 50,50);
    lv_image_set_rotation(ui->P7_setting_xg_batt, 0);

    //Write style for P7_setting_xg_batt, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P7_setting_xg_batt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P7_setting_xg_batt, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_xg_pct
    ui->P7_setting_xg_pct = lv_label_create(ui->P7_setting_xg_capsule);
    lv_obj_set_pos(ui->P7_setting_xg_pct, 258, 8);
    lv_obj_set_size(ui->P7_setting_xg_pct, 52, 24);
    lv_label_set_text(ui->P7_setting_xg_pct, "86%");
    lv_label_set_long_mode(ui->P7_setting_xg_pct, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_xg_pct, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_xg_pct, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_xg_pct, &lv_font_montserratMedium_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_xg_pct, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_xg_pct, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_lbl_time
    ui->P7_setting_lbl_time = lv_label_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_lbl_time, 1130, 12);
    lv_obj_set_size(ui->P7_setting_lbl_time, 120, 40);
    lv_label_set_text(ui->P7_setting_lbl_time, "10:24");
    lv_label_set_long_mode(ui->P7_setting_lbl_time, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_lbl_time, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_lbl_time, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_lbl_time, &lv_font_montserratMedium_36, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_lbl_time, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_lbl_time, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_lbl_title
    ui->P7_setting_lbl_title = lv_label_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_lbl_title, 24, 78);
    lv_obj_set_size(ui->P7_setting_lbl_title, 520, 30);
    lv_label_set_text(ui->P7_setting_lbl_title, "设置");
    lv_label_set_long_mode(ui->P7_setting_lbl_title, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_lbl_title, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_lbl_title, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_lbl_title, &lv_font_SourceHanSerifSC_Regular_22, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_lbl_title, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_lbl_title, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_card_av
    ui->P7_setting_card_av = lv_obj_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_card_av, 24, 120);
    lv_obj_set_size(ui->P7_setting_card_av, 676, 250);
    lv_obj_set_scrollbar_mode(ui->P7_setting_card_av, LV_SCROLLBAR_MODE_OFF);

    //Write style for P7_setting_card_av, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_card_av, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P7_setting_card_av, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P7_setting_card_av, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P7_setting_card_av, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_card_av, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_card_av, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P7_setting_card_av, lv_color_hex(0x181E27), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P7_setting_card_av, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_card_av, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_card_av, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_card_av, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_card_av, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_card_av, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_av_t
    ui->P7_setting_av_t = lv_label_create(ui->P7_setting_card_av);
    lv_obj_set_pos(ui->P7_setting_av_t, 28, 11);
    lv_obj_set_size(ui->P7_setting_av_t, 220, 27);
    lv_label_set_text(ui->P7_setting_av_t, "显示与声音");
    lv_label_set_long_mode(ui->P7_setting_av_t, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_av_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_av_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_av_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_av_t, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_av_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_av_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_av_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_av_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_av_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_av_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_av_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_av_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_av_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_av_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_av_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_sl0_t
    ui->P7_setting_sl0_t = lv_label_create(ui->P7_setting_card_av);
    lv_obj_set_pos(ui->P7_setting_sl0_t, 28, 57);
    lv_obj_set_size(ui->P7_setting_sl0_t, 220, 27);
    lv_label_set_text(ui->P7_setting_sl0_t, "屏幕亮度");
    lv_label_set_long_mode(ui->P7_setting_sl0_t, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_sl0_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_sl0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_sl0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_sl0_t, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_sl0_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_sl0_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_sl0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_sl0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_sl0_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_sl0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_sl0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_sl0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_sl0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_sl0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_sl0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_sl0_v
    ui->P7_setting_sl0_v = lv_label_create(ui->P7_setting_card_av);
    lv_obj_set_pos(ui->P7_setting_sl0_v, 528, 57);
    lv_obj_set_size(ui->P7_setting_sl0_v, 120, 27);
    lv_label_set_text(ui->P7_setting_sl0_v, "60%");
    lv_label_set_long_mode(ui->P7_setting_sl0_v, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_sl0_v, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_sl0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_sl0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_sl0_v, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_sl0_v, &lv_font_montserratMedium_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_sl0_v, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_sl0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_sl0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_sl0_v, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_sl0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_sl0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_sl0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_sl0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_sl0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_sl0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_sl0
    ui->P7_setting_sl0 = lv_slider_create(ui->P7_setting_card_av);
    lv_obj_set_pos(ui->P7_setting_sl0, 28, 89);
    lv_obj_set_size(ui->P7_setting_sl0, 508, 22);
    lv_slider_set_range(ui->P7_setting_sl0, 0, 100);
    lv_slider_set_mode(ui->P7_setting_sl0, LV_SLIDER_MODE_NORMAL);
    lv_slider_set_value(ui->P7_setting_sl0, 60, LV_ANIM_OFF);

    //Write style for P7_setting_sl0, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P7_setting_sl0, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P7_setting_sl0, lv_color_hex(0x2D3744), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P7_setting_sl0, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_sl0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui->P7_setting_sl0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_sl0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for P7_setting_sl0, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P7_setting_sl0, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P7_setting_sl0, lv_color_hex(0x00E0C8), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P7_setting_sl0, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_sl0, 0, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for P7_setting_sl0, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P7_setting_sl0, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P7_setting_sl0, lv_color_hex(0xF0F4F8), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P7_setting_sl0, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_sl0, 0, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes P7_setting_sl1_t
    ui->P7_setting_sl1_t = lv_label_create(ui->P7_setting_card_av);
    lv_obj_set_pos(ui->P7_setting_sl1_t, 28, 142);
    lv_obj_set_size(ui->P7_setting_sl1_t, 220, 27);
    lv_label_set_text(ui->P7_setting_sl1_t, "提示音量");
    lv_label_set_long_mode(ui->P7_setting_sl1_t, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_sl1_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_sl1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_sl1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_sl1_t, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_sl1_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_sl1_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_sl1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_sl1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_sl1_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_sl1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_sl1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_sl1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_sl1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_sl1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_sl1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_sl1_v
    ui->P7_setting_sl1_v = lv_label_create(ui->P7_setting_card_av);
    lv_obj_set_pos(ui->P7_setting_sl1_v, 528, 142);
    lv_obj_set_size(ui->P7_setting_sl1_v, 120, 27);
    lv_label_set_text(ui->P7_setting_sl1_v, "80%");
    lv_label_set_long_mode(ui->P7_setting_sl1_v, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_sl1_v, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_sl1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_sl1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_sl1_v, lv_color_hex(0x409CFF), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_sl1_v, &lv_font_montserratMedium_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_sl1_v, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_sl1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_sl1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_sl1_v, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_sl1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_sl1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_sl1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_sl1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_sl1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_sl1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_sl1
    ui->P7_setting_sl1 = lv_slider_create(ui->P7_setting_card_av);
    lv_obj_set_pos(ui->P7_setting_sl1, 28, 174);
    lv_obj_set_size(ui->P7_setting_sl1, 508, 22);
    lv_slider_set_range(ui->P7_setting_sl1, 0, 100);
    lv_slider_set_mode(ui->P7_setting_sl1, LV_SLIDER_MODE_NORMAL);
    lv_slider_set_value(ui->P7_setting_sl1, 80, LV_ANIM_OFF);

    //Write style for P7_setting_sl1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P7_setting_sl1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P7_setting_sl1, lv_color_hex(0x2D3744), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P7_setting_sl1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_sl1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui->P7_setting_sl1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_sl1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for P7_setting_sl1, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P7_setting_sl1, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P7_setting_sl1, lv_color_hex(0x409CFF), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P7_setting_sl1, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_sl1, 0, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for P7_setting_sl1, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P7_setting_sl1, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P7_setting_sl1, lv_color_hex(0xF0F4F8), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P7_setting_sl1, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_sl1, 0, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes P7_setting_av_note
    ui->P7_setting_av_note = lv_label_create(ui->P7_setting_card_av);
    lv_obj_set_pos(ui->P7_setting_av_note, 28, 223);
    lv_obj_set_size(ui->P7_setting_av_note, 460, 23);
    lv_label_set_text(ui->P7_setting_av_note, "亮度页复用已跑通的 GUI Guider 界面（+/- 可调）");
    lv_label_set_long_mode(ui->P7_setting_av_note, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_av_note, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_av_note, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_av_note, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_av_note, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_av_note, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_av_note, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_av_note, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_av_note, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_av_note, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_av_note, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_av_note, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_av_note, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_av_note, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_av_note, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_av_note, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_card_sys
    ui->P7_setting_card_sys = lv_obj_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_card_sys, 24, 388);
    lv_obj_set_size(ui->P7_setting_card_sys, 676, 232);
    lv_obj_set_scrollbar_mode(ui->P7_setting_card_sys, LV_SCROLLBAR_MODE_OFF);

    //Write style for P7_setting_card_sys, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_card_sys, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P7_setting_card_sys, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P7_setting_card_sys, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P7_setting_card_sys, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_card_sys, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_card_sys, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P7_setting_card_sys, lv_color_hex(0x181E27), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P7_setting_card_sys, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_card_sys, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_card_sys, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_card_sys, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_card_sys, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_card_sys, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_sys_t
    ui->P7_setting_sys_t = lv_label_create(ui->P7_setting_card_sys);
    lv_obj_set_pos(ui->P7_setting_sys_t, 28, 11);
    lv_obj_set_size(ui->P7_setting_sys_t, 220, 27);
    lv_label_set_text(ui->P7_setting_sys_t, "网络与系统");
    lv_label_set_long_mode(ui->P7_setting_sys_t, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_sys_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_sys_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_sys_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_sys_t, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_sys_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_sys_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_sys_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_sys_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_sys_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_sys_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_sys_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_sys_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_sys_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_sys_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_sys_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_sys_k0
    ui->P7_setting_sys_k0 = lv_label_create(ui->P7_setting_card_sys);
    lv_obj_set_pos(ui->P7_setting_sys_k0, 28, 49);
    lv_obj_set_size(ui->P7_setting_sys_k0, 220, 27);
    lv_label_set_text(ui->P7_setting_sys_k0, "WiFi");
    lv_label_set_long_mode(ui->P7_setting_sys_k0, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_sys_k0, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_sys_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_sys_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_sys_k0, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_sys_k0, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_sys_k0, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_sys_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_sys_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_sys_k0, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_sys_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_sys_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_sys_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_sys_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_sys_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_sys_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_sys_v0
    ui->P7_setting_sys_v0 = lv_label_create(ui->P7_setting_card_sys);
    lv_obj_set_pos(ui->P7_setting_sys_v0, 244, 49);
    lv_obj_set_size(ui->P7_setting_sys_v0, 380, 27);
    lv_label_set_text(ui->P7_setting_sys_v0, "已连接 · DLink-5G (-58dBm)");
    lv_label_set_long_mode(ui->P7_setting_sys_v0, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_sys_v0, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_sys_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_sys_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_sys_v0, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_sys_v0, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_sys_v0, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_sys_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_sys_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_sys_v0, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_sys_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_sys_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_sys_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_sys_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_sys_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_sys_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_sys_k1
    ui->P7_setting_sys_k1 = lv_label_create(ui->P7_setting_card_sys);
    lv_obj_set_pos(ui->P7_setting_sys_k1, 28, 87);
    lv_obj_set_size(ui->P7_setting_sys_k1, 220, 27);
    lv_label_set_text(ui->P7_setting_sys_k1, "NTP 时间同步");
    lv_label_set_long_mode(ui->P7_setting_sys_k1, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_sys_k1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_sys_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_sys_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_sys_k1, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_sys_k1, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_sys_k1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_sys_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_sys_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_sys_k1, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_sys_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_sys_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_sys_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_sys_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_sys_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_sys_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_sys_v1
    ui->P7_setting_sys_v1 = lv_label_create(ui->P7_setting_card_sys);
    lv_obj_set_pos(ui->P7_setting_sys_v1, 244, 87);
    lv_obj_set_size(ui->P7_setting_sys_v1, 380, 27);
    lv_label_set_text(ui->P7_setting_sys_v1, "未同步");
    lv_label_set_long_mode(ui->P7_setting_sys_v1, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_sys_v1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_sys_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_sys_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_sys_v1, lv_color_hex(0x606A76), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_sys_v1, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_sys_v1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_sys_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_sys_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_sys_v1, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_sys_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_sys_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_sys_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_sys_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_sys_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_sys_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_sys_k2
    ui->P7_setting_sys_k2 = lv_label_create(ui->P7_setting_card_sys);
    lv_obj_set_pos(ui->P7_setting_sys_k2, 28, 125);
    lv_obj_set_size(ui->P7_setting_sys_k2, 220, 27);
    lv_label_set_text(ui->P7_setting_sys_k2, "固件版本");
    lv_label_set_long_mode(ui->P7_setting_sys_k2, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_sys_k2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_sys_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_sys_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_sys_k2, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_sys_k2, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_sys_k2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_sys_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_sys_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_sys_k2, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_sys_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_sys_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_sys_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_sys_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_sys_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_sys_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_sys_v2
    ui->P7_setting_sys_v2 = lv_label_create(ui->P7_setting_card_sys);
    lv_obj_set_pos(ui->P7_setting_sys_v2, 244, 125);
    lv_obj_set_size(ui->P7_setting_sys_v2, 380, 27);
    lv_label_set_text(ui->P7_setting_sys_v2, CABIN_VER_STR);
    lv_label_set_long_mode(ui->P7_setting_sys_v2, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_sys_v2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_sys_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_sys_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_sys_v2, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_sys_v2, &lv_font_montserratMedium_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_sys_v2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_sys_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_sys_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_sys_v2, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_sys_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_sys_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_sys_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_sys_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_sys_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_sys_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_sys_k3
    ui->P7_setting_sys_k3 = lv_label_create(ui->P7_setting_card_sys);
    lv_obj_set_pos(ui->P7_setting_sys_k3, 28, 163);
    lv_obj_set_size(ui->P7_setting_sys_k3, 220, 27);
    lv_label_set_text(ui->P7_setting_sys_k3, "可用内部 RAM");
    lv_label_set_long_mode(ui->P7_setting_sys_k3, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_sys_k3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_sys_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_sys_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_sys_k3, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_sys_k3, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_sys_k3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_sys_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_sys_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_sys_k3, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_sys_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_sys_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_sys_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_sys_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_sys_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_sys_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_sys_v3
    ui->P7_setting_sys_v3 = lv_label_create(ui->P7_setting_card_sys);
    lv_obj_set_pos(ui->P7_setting_sys_v3, 244, 163);
    lv_obj_set_size(ui->P7_setting_sys_v3, 380, 27);
    lv_label_set_text(ui->P7_setting_sys_v3, "274 KB");
    lv_label_set_long_mode(ui->P7_setting_sys_v3, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_sys_v3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_sys_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_sys_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_sys_v3, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_sys_v3, &lv_font_montserratMedium_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_sys_v3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_sys_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_sys_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_sys_v3, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_sys_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_sys_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_sys_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_sys_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_sys_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_sys_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_card_dev
    ui->P7_setting_card_dev = lv_obj_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_card_dev, 724, 120);
    lv_obj_set_size(ui->P7_setting_card_dev, 532, 500);
    lv_obj_set_scrollbar_mode(ui->P7_setting_card_dev, LV_SCROLLBAR_MODE_OFF);

    //Write style for P7_setting_card_dev, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_card_dev, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P7_setting_card_dev, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P7_setting_card_dev, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P7_setting_card_dev, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_card_dev, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_card_dev, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P7_setting_card_dev, lv_color_hex(0x181E27), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P7_setting_card_dev, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_card_dev, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_card_dev, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_card_dev, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_card_dev, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_card_dev, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_dev_t
    ui->P7_setting_dev_t = lv_label_create(ui->P7_setting_card_dev);
    lv_obj_set_pos(ui->P7_setting_dev_t, 28, 11);
    lv_obj_set_size(ui->P7_setting_dev_t, 200, 27);
    lv_label_set_text(ui->P7_setting_dev_t, "设备清单");
    lv_label_set_long_mode(ui->P7_setting_dev_t, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_dev_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_dev_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_dev_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_dev_t, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_dev_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_dev_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_dev_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_dev_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_dev_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_dev_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_dev_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_dev_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_dev_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_dev_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_dev_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_dev_0
    ui->P7_setting_dev_0 = lv_obj_create(ui->P7_setting_card_dev);
    lv_obj_set_pos(ui->P7_setting_dev_0, 28, 70);
    lv_obj_set_size(ui->P7_setting_dev_0, 476, 80);
    lv_obj_set_scrollbar_mode(ui->P7_setting_dev_0, LV_SCROLLBAR_MODE_OFF);

    //Write style for P7_setting_dev_0, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_dev_0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_dev_0, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_dev_0, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P7_setting_dev_0, lv_color_hex(0x1E2631), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P7_setting_dev_0, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_dev_0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_dev_0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_dev_0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_dev_0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_dev_0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_dev0_n
    ui->P7_setting_dev0_n = lv_label_create(ui->P7_setting_dev_0);
    lv_obj_set_pos(ui->P7_setting_dev0_n, 20, 20);
    lv_obj_set_size(ui->P7_setting_dev0_n, 280, 24);
    lv_label_set_text(ui->P7_setting_dev0_n, "PICO");
    lv_label_set_long_mode(ui->P7_setting_dev0_n, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_dev0_n, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_dev0_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_dev0_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_dev0_n, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_dev0_n, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_dev0_n, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_dev0_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_dev0_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_dev0_n, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_dev0_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_dev0_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_dev0_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_dev0_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_dev0_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_dev0_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_dev0_d
    ui->P7_setting_dev0_d = lv_label_create(ui->P7_setting_dev_0);
    lv_obj_set_pos(ui->P7_setting_dev0_d, 20, 49);
    lv_obj_set_size(ui->P7_setting_dev0_d, 300, 23);
    lv_label_set_text(ui->P7_setting_dev0_d, "有线体征 (USB CDC)");
    lv_label_set_long_mode(ui->P7_setting_dev0_d, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_dev0_d, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_dev0_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_dev0_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_dev0_d, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_dev0_d, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_dev0_d, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_dev0_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_dev0_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_dev0_d, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_dev0_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_dev0_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_dev0_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_dev0_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_dev0_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_dev0_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_dev0_s
    ui->P7_setting_dev0_s = lv_label_create(ui->P7_setting_dev_0);
    lv_obj_set_pos(ui->P7_setting_dev0_s, 356, 28);
    lv_obj_set_size(ui->P7_setting_dev0_s, 100, 24);
    lv_label_set_text(ui->P7_setting_dev0_s, "离线");
    lv_label_set_long_mode(ui->P7_setting_dev0_s, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_dev0_s, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_dev0_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_dev0_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_dev0_s, lv_color_hex(0x606A76), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_dev0_s, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_dev0_s, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_dev0_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_dev0_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_dev0_s, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_dev0_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_dev0_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_dev0_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_dev0_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_dev0_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_dev0_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_dev_1
    ui->P7_setting_dev_1 = lv_obj_create(ui->P7_setting_card_dev);
    lv_obj_set_pos(ui->P7_setting_dev_1, 28, 210);
    lv_obj_set_size(ui->P7_setting_dev_1, 476, 80);
    lv_obj_set_scrollbar_mode(ui->P7_setting_dev_1, LV_SCROLLBAR_MODE_OFF);

    //Write style for P7_setting_dev_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_dev_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_dev_1, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_dev_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P7_setting_dev_1, lv_color_hex(0x1E2631), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P7_setting_dev_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_dev_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_dev_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_dev_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_dev_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_dev_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_dev1_n
    ui->P7_setting_dev1_n = lv_label_create(ui->P7_setting_dev_1);
    lv_obj_set_pos(ui->P7_setting_dev1_n, 20, 20);
    lv_obj_set_size(ui->P7_setting_dev1_n, 280, 24);
    lv_label_set_text(ui->P7_setting_dev1_n, "StickC S3");
    lv_label_set_long_mode(ui->P7_setting_dev1_n, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_dev1_n, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_dev1_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_dev1_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_dev1_n, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_dev1_n, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_dev1_n, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_dev1_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_dev1_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_dev1_n, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_dev1_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_dev1_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_dev1_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_dev1_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_dev1_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_dev1_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_dev1_d
    ui->P7_setting_dev1_d = lv_label_create(ui->P7_setting_dev_1);
    lv_obj_set_pos(ui->P7_setting_dev1_d, 20, 49);
    lv_obj_set_size(ui->P7_setting_dev1_d, 300, 23);
    lv_label_set_text(ui->P7_setting_dev1_d, "无线体征 (ESP-NOW)");
    lv_label_set_long_mode(ui->P7_setting_dev1_d, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_dev1_d, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_dev1_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_dev1_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_dev1_d, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_dev1_d, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_dev1_d, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_dev1_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_dev1_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_dev1_d, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_dev1_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_dev1_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_dev1_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_dev1_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_dev1_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_dev1_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_dev1_s
    ui->P7_setting_dev1_s = lv_label_create(ui->P7_setting_dev_1);
    lv_obj_set_pos(ui->P7_setting_dev1_s, 356, 28);
    lv_obj_set_size(ui->P7_setting_dev1_s, 100, 24);
    lv_label_set_text(ui->P7_setting_dev1_s, "离线");
    lv_label_set_long_mode(ui->P7_setting_dev1_s, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_dev1_s, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_dev1_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_dev1_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_dev1_s, lv_color_hex(0x606A76), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_dev1_s, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_dev1_s, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_dev1_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_dev1_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_dev1_s, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_dev1_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_dev1_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_dev1_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_dev1_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_dev1_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_dev1_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_dev_2
    ui->P7_setting_dev_2 = lv_obj_create(ui->P7_setting_card_dev);
    lv_obj_set_pos(ui->P7_setting_dev_2, 28, 350);
    lv_obj_set_size(ui->P7_setting_dev_2, 476, 80);
    lv_obj_set_scrollbar_mode(ui->P7_setting_dev_2, LV_SCROLLBAR_MODE_OFF);

    //Write style for P7_setting_dev_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_dev_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_dev_2, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_dev_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P7_setting_dev_2, lv_color_hex(0x1E2631), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P7_setting_dev_2, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_dev_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_dev_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_dev_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_dev_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_dev_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_dev2_n
    ui->P7_setting_dev2_n = lv_label_create(ui->P7_setting_dev_2);
    lv_obj_set_pos(ui->P7_setting_dev2_n, 20, 20);
    lv_obj_set_size(ui->P7_setting_dev2_n, 280, 24);
    lv_label_set_text(ui->P7_setting_dev2_n, "Core2 + Unit CO2");
    lv_label_set_long_mode(ui->P7_setting_dev2_n, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_dev2_n, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_dev2_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_dev2_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_dev2_n, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_dev2_n, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_dev2_n, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_dev2_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_dev2_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_dev2_n, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_dev2_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_dev2_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_dev2_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_dev2_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_dev2_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_dev2_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_dev2_d
    ui->P7_setting_dev2_d = lv_label_create(ui->P7_setting_dev_2);
    lv_obj_set_pos(ui->P7_setting_dev2_d, 20, 49);
    lv_obj_set_size(ui->P7_setting_dev2_d, 300, 23);
    lv_label_set_text(ui->P7_setting_dev2_d, "舱内环境网关");
    lv_label_set_long_mode(ui->P7_setting_dev2_d, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_dev2_d, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_dev2_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_dev2_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_dev2_d, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_dev2_d, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_dev2_d, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_dev2_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_dev2_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_dev2_d, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_dev2_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_dev2_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_dev2_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_dev2_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_dev2_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_dev2_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_dev2_s
    ui->P7_setting_dev2_s = lv_label_create(ui->P7_setting_dev_2);
    lv_obj_set_pos(ui->P7_setting_dev2_s, 356, 28);
    lv_obj_set_size(ui->P7_setting_dev2_s, 100, 24);
    lv_label_set_text(ui->P7_setting_dev2_s, "离线");
    lv_label_set_long_mode(ui->P7_setting_dev2_s, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_dev2_s, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_dev2_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_dev2_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_dev2_s, lv_color_hex(0x606A76), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_dev2_s, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_dev2_s, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_dev2_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_dev2_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_dev2_s, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_dev2_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_dev2_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_dev2_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_dev2_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_dev2_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_dev2_s, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_nav_bg
    ui->P7_setting_nav_bg = lv_obj_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_nav_bg, 0, 632);
    lv_obj_set_size(ui->P7_setting_nav_bg, 1280, 88);
    lv_obj_set_scrollbar_mode(ui->P7_setting_nav_bg, LV_SCROLLBAR_MODE_OFF);

    //Write style for P7_setting_nav_bg, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_nav_bg, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P7_setting_nav_bg, lv_color_hex(0x12171E), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P7_setting_nav_bg, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_nav_sep
    ui->P7_setting_nav_sep = lv_obj_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_nav_sep, 0, 632);
    lv_obj_set_size(ui->P7_setting_nav_sep, 1280, 1);
    lv_obj_set_scrollbar_mode(ui->P7_setting_nav_sep, LV_SCROLLBAR_MODE_OFF);

    //Write style for P7_setting_nav_sep, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_nav_sep, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P7_setting_nav_sep, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P7_setting_nav_sep, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_ic_nav_overview
    ui->P7_setting_ic_nav_overview = lv_image_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_ic_nav_overview, 75, 650);
    lv_obj_set_size(ui->P7_setting_ic_nav_overview, 32, 32);
    lv_obj_add_flag(ui->P7_setting_ic_nav_overview, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P7_setting_ic_nav_overview, &_ic_home_teal_RGB565A8_32x32);
    lv_image_set_pivot(ui->P7_setting_ic_nav_overview, 50,50);
    lv_image_set_rotation(ui->P7_setting_ic_nav_overview, 0);

    //Write style for P7_setting_ic_nav_overview, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P7_setting_ic_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P7_setting_ic_nav_overview, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_lbl_nav_overview
    ui->P7_setting_lbl_nav_overview = lv_label_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_lbl_nav_overview, 31, 689);
    lv_obj_set_size(ui->P7_setting_lbl_nav_overview, 120, 22);
    lv_label_set_text(ui->P7_setting_lbl_nav_overview, "总览");
    lv_label_set_long_mode(ui->P7_setting_lbl_nav_overview, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_lbl_nav_overview, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_lbl_nav_overview, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_lbl_nav_overview, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_lbl_nav_overview, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_lbl_nav_overview, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_ic_nav_wired
    ui->P7_setting_ic_nav_wired = lv_image_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_ic_nav_wired, 258, 650);
    lv_obj_set_size(ui->P7_setting_ic_nav_wired, 32, 32);
    lv_obj_add_flag(ui->P7_setting_ic_nav_wired, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P7_setting_ic_nav_wired, &_ic_usb_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P7_setting_ic_nav_wired, 50,50);
    lv_image_set_rotation(ui->P7_setting_ic_nav_wired, 0);

    //Write style for P7_setting_ic_nav_wired, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P7_setting_ic_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P7_setting_ic_nav_wired, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_lbl_nav_wired
    ui->P7_setting_lbl_nav_wired = lv_label_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_lbl_nav_wired, 214, 689);
    lv_obj_set_size(ui->P7_setting_lbl_nav_wired, 120, 22);
    lv_label_set_text(ui->P7_setting_lbl_nav_wired, "有线体征");
    lv_label_set_long_mode(ui->P7_setting_lbl_nav_wired, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_lbl_nav_wired, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_lbl_nav_wired, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_lbl_nav_wired, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_lbl_nav_wired, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_lbl_nav_wired, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_ic_nav_wless
    ui->P7_setting_ic_nav_wless = lv_image_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_ic_nav_wless, 441, 650);
    lv_obj_set_size(ui->P7_setting_ic_nav_wless, 32, 32);
    lv_obj_add_flag(ui->P7_setting_ic_nav_wless, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P7_setting_ic_nav_wless, &_ic_wifi_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P7_setting_ic_nav_wless, 50,50);
    lv_image_set_rotation(ui->P7_setting_ic_nav_wless, 0);

    //Write style for P7_setting_ic_nav_wless, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P7_setting_ic_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P7_setting_ic_nav_wless, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_lbl_nav_wless
    ui->P7_setting_lbl_nav_wless = lv_label_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_lbl_nav_wless, 397, 689);
    lv_obj_set_size(ui->P7_setting_lbl_nav_wless, 120, 22);
    lv_label_set_text(ui->P7_setting_lbl_nav_wless, "无线体征");
    lv_label_set_long_mode(ui->P7_setting_lbl_nav_wless, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_lbl_nav_wless, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_lbl_nav_wless, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_lbl_nav_wless, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_lbl_nav_wless, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_lbl_nav_wless, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_ic_nav_env
    ui->P7_setting_ic_nav_env = lv_image_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_ic_nav_env, 624, 650);
    lv_obj_set_size(ui->P7_setting_ic_nav_env, 32, 32);
    lv_obj_add_flag(ui->P7_setting_ic_nav_env, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P7_setting_ic_nav_env, &_ic_co2_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P7_setting_ic_nav_env, 50,50);
    lv_image_set_rotation(ui->P7_setting_ic_nav_env, 0);

    //Write style for P7_setting_ic_nav_env, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P7_setting_ic_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P7_setting_ic_nav_env, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_lbl_nav_env
    ui->P7_setting_lbl_nav_env = lv_label_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_lbl_nav_env, 580, 689);
    lv_obj_set_size(ui->P7_setting_lbl_nav_env, 120, 22);
    lv_label_set_text(ui->P7_setting_lbl_nav_env, "舱内环境");
    lv_label_set_long_mode(ui->P7_setting_lbl_nav_env, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_lbl_nav_env, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_lbl_nav_env, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_lbl_nav_env, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_lbl_nav_env, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_lbl_nav_env, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_ic_nav_drive
    ui->P7_setting_ic_nav_drive = lv_image_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_ic_nav_drive, 806, 650);
    lv_obj_set_size(ui->P7_setting_ic_nav_drive, 32, 32);
    lv_obj_add_flag(ui->P7_setting_ic_nav_drive, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P7_setting_ic_nav_drive, &_ic_brain_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P7_setting_ic_nav_drive, 50,50);
    lv_image_set_rotation(ui->P7_setting_ic_nav_drive, 0);

    //Write style for P7_setting_ic_nav_drive, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P7_setting_ic_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P7_setting_ic_nav_drive, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_lbl_nav_drive
    ui->P7_setting_lbl_nav_drive = lv_label_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_lbl_nav_drive, 762, 689);
    lv_obj_set_size(ui->P7_setting_lbl_nav_drive, 120, 22);
    lv_label_set_text(ui->P7_setting_lbl_nav_drive, "行车分析");
    lv_label_set_long_mode(ui->P7_setting_lbl_nav_drive, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_lbl_nav_drive, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_lbl_nav_drive, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_lbl_nav_drive, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_lbl_nav_drive, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_lbl_nav_drive, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_ic_nav_alarm
    ui->P7_setting_ic_nav_alarm = lv_image_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_ic_nav_alarm, 989, 650);
    lv_obj_set_size(ui->P7_setting_ic_nav_alarm, 32, 32);
    lv_obj_add_flag(ui->P7_setting_ic_nav_alarm, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P7_setting_ic_nav_alarm, &_ic_bell_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P7_setting_ic_nav_alarm, 50,50);
    lv_image_set_rotation(ui->P7_setting_ic_nav_alarm, 0);

    //Write style for P7_setting_ic_nav_alarm, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P7_setting_ic_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P7_setting_ic_nav_alarm, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_lbl_nav_alarm
    ui->P7_setting_lbl_nav_alarm = lv_label_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_lbl_nav_alarm, 945, 689);
    lv_obj_set_size(ui->P7_setting_lbl_nav_alarm, 120, 22);
    lv_label_set_text(ui->P7_setting_lbl_nav_alarm, "智能预警");
    lv_label_set_long_mode(ui->P7_setting_lbl_nav_alarm, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_lbl_nav_alarm, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_lbl_nav_alarm, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_lbl_nav_alarm, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_lbl_nav_alarm, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_lbl_nav_alarm, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_nav_pill
    ui->P7_setting_nav_pill = lv_obj_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_nav_pill, 1122, 642);
    lv_obj_set_size(ui->P7_setting_nav_pill, 132, 68);
    lv_obj_set_scrollbar_mode(ui->P7_setting_nav_pill, LV_SCROLLBAR_MODE_OFF);

    //Write style for P7_setting_nav_pill, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_nav_pill, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_nav_pill, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P7_setting_nav_pill, lv_color_hex(0x172C2F), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P7_setting_nav_pill, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_nav_ind
    ui->P7_setting_nav_ind = lv_obj_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_nav_ind, 1158, 632);
    lv_obj_set_size(ui->P7_setting_nav_ind, 60, 3);
    lv_obj_set_scrollbar_mode(ui->P7_setting_nav_ind, LV_SCROLLBAR_MODE_OFF);

    //Write style for P7_setting_nav_ind, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_nav_ind, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P7_setting_nav_ind, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P7_setting_nav_ind, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_ic_nav_setting
    ui->P7_setting_ic_nav_setting = lv_image_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_ic_nav_setting, 1172, 650);
    lv_obj_set_size(ui->P7_setting_ic_nav_setting, 32, 32);
    lv_obj_add_flag(ui->P7_setting_ic_nav_setting, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P7_setting_ic_nav_setting, &_ic_sliders_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P7_setting_ic_nav_setting, 50,50);
    lv_image_set_rotation(ui->P7_setting_ic_nav_setting, 0);

    //Write style for P7_setting_ic_nav_setting, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P7_setting_ic_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P7_setting_ic_nav_setting, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P7_setting_lbl_nav_setting
    ui->P7_setting_lbl_nav_setting = lv_label_create(ui->P7_setting);
    lv_obj_set_pos(ui->P7_setting_lbl_nav_setting, 1128, 689);
    lv_obj_set_size(ui->P7_setting_lbl_nav_setting, 120, 22);
    lv_label_set_text(ui->P7_setting_lbl_nav_setting, "设置");
    lv_label_set_long_mode(ui->P7_setting_lbl_nav_setting, LV_LABEL_LONG_WRAP);

    //Write style for P7_setting_lbl_nav_setting, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P7_setting_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P7_setting_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P7_setting_lbl_nav_setting, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P7_setting_lbl_nav_setting, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P7_setting_lbl_nav_setting, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P7_setting_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P7_setting_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P7_setting_lbl_nav_setting, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P7_setting_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P7_setting_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P7_setting_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P7_setting_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P7_setting_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P7_setting_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of P7_setting.


    //Update current screen layout.
    lv_obj_update_layout(ui->P7_setting);

}
