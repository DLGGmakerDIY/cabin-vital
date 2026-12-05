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



void setup_scr_P6_alarm(lv_ui *ui)
{
    //Write codes P6_alarm
    /* 小智融合：根对象必须在创建时挂到宿主容器，不能再当独立 screen。 */
    ui->P6_alarm = lv_obj_create(gg_get_host_parent());
    lv_obj_set_size(ui->P6_alarm, 1280, 720);
    lv_obj_set_scrollbar_mode(ui->P6_alarm, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P6_alarm, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm, lv_color_hex(0x0D1117), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_hdr_bg
    ui->P6_alarm_hdr_bg = lv_obj_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_hdr_bg, 0, 0);
    lv_obj_set_size(ui->P6_alarm_hdr_bg, 1280, 64);
    lv_obj_set_scrollbar_mode(ui->P6_alarm_hdr_bg, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm_hdr_bg, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_hdr_bg, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_hdr_bg, lv_color_hex(0x12171E), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_hdr_bg, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_hdr_sep
    ui->P6_alarm_hdr_sep = lv_obj_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_hdr_sep, 0, 63);
    lv_obj_set_size(ui->P6_alarm_hdr_sep, 1280, 1);
    lv_obj_set_scrollbar_mode(ui->P6_alarm_hdr_sep, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm_hdr_sep, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_hdr_sep, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_hdr_sep, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_hdr_sep, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_lbl_brand
    ui->P6_alarm_lbl_brand = lv_label_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_lbl_brand, 28, 18);
    lv_obj_set_size(ui->P6_alarm_lbl_brand, 180, 28);
    lv_label_set_text(ui->P6_alarm_lbl_brand, "cabin-vital");
    lv_label_set_long_mode(ui->P6_alarm_lbl_brand, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_lbl_brand, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_lbl_brand, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_lbl_brand, &lv_font_montserratMedium_24, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_lbl_brand, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_lbl_brand, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_lbl_sub
    ui->P6_alarm_lbl_sub = lv_label_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_lbl_sub, 176, 22);
    lv_obj_set_size(ui->P6_alarm_lbl_sub, 260, 24);
    lv_label_set_text(ui->P6_alarm_lbl_sub, "座舱生命体征监护主机");
    lv_label_set_long_mode(ui->P6_alarm_lbl_sub, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_lbl_sub, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_lbl_sub, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_lbl_sub, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_lbl_sub, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_lbl_sub, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_xg_capsule
    ui->P6_alarm_xg_capsule = lv_obj_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_xg_capsule, 810, 12);
    lv_obj_set_size(ui->P6_alarm_xg_capsule, 320, 40);
    lv_obj_set_scrollbar_mode(ui->P6_alarm_xg_capsule, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm_xg_capsule, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_xg_capsule, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P6_alarm_xg_capsule, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P6_alarm_xg_capsule, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P6_alarm_xg_capsule, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_xg_capsule, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_xg_capsule, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_xg_capsule, lv_color_hex(0x141C22), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_xg_capsule, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_xg_dot
    ui->P6_alarm_xg_dot = lv_obj_create(ui->P6_alarm_xg_capsule);
    lv_obj_set_pos(ui->P6_alarm_xg_dot, 14, 14);
    lv_obj_set_size(ui->P6_alarm_xg_dot, 12, 12);
    lv_obj_set_scrollbar_mode(ui->P6_alarm_xg_dot, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm_xg_dot, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_xg_dot, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_xg_dot, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_xg_dot, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_xg_dot, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_xg_state
    ui->P6_alarm_xg_state = lv_label_create(ui->P6_alarm_xg_capsule);
    lv_obj_set_pos(ui->P6_alarm_xg_state, 34, 8);
    lv_obj_set_size(ui->P6_alarm_xg_state, 140, 24);
    lv_label_set_text(ui->P6_alarm_xg_state, "小智 · 待命");
    lv_label_set_long_mode(ui->P6_alarm_xg_state, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_xg_state, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_xg_state, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_xg_state, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_xg_state, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_xg_state, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_xg_wifi
    ui->P6_alarm_xg_wifi = lv_image_create(ui->P6_alarm_xg_capsule);
    lv_obj_set_pos(ui->P6_alarm_xg_wifi, 154, 8);
    lv_obj_set_size(ui->P6_alarm_xg_wifi, 24, 24);
    lv_obj_add_flag(ui->P6_alarm_xg_wifi, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P6_alarm_xg_wifi, &_ic_wifi_green_RGB565A8_24x24);
    lv_image_set_pivot(ui->P6_alarm_xg_wifi, 50,50);
    lv_image_set_rotation(ui->P6_alarm_xg_wifi, 0);

    //Write style for P6_alarm_xg_wifi, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P6_alarm_xg_wifi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P6_alarm_xg_wifi, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_xg_mute
    ui->P6_alarm_xg_mute = lv_image_create(ui->P6_alarm_xg_capsule);
    lv_obj_set_pos(ui->P6_alarm_xg_mute, 190, 8);
    lv_obj_set_size(ui->P6_alarm_xg_mute, 24, 24);
    lv_obj_add_flag(ui->P6_alarm_xg_mute, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P6_alarm_xg_mute, &_ic_mute_gray_RGB565A8_24x24);
    lv_image_set_pivot(ui->P6_alarm_xg_mute, 50,50);
    lv_image_set_rotation(ui->P6_alarm_xg_mute, 0);

    //Write style for P6_alarm_xg_mute, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P6_alarm_xg_mute, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P6_alarm_xg_mute, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_xg_batt
    ui->P6_alarm_xg_batt = lv_image_create(ui->P6_alarm_xg_capsule);
    lv_obj_set_pos(ui->P6_alarm_xg_batt, 234, 8);
    lv_obj_set_size(ui->P6_alarm_xg_batt, 24, 24);
    lv_obj_add_flag(ui->P6_alarm_xg_batt, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P6_alarm_xg_batt, &_ic_batt_green_RGB565A8_24x24);
    lv_image_set_pivot(ui->P6_alarm_xg_batt, 50,50);
    lv_image_set_rotation(ui->P6_alarm_xg_batt, 0);

    //Write style for P6_alarm_xg_batt, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P6_alarm_xg_batt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P6_alarm_xg_batt, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_xg_pct
    ui->P6_alarm_xg_pct = lv_label_create(ui->P6_alarm_xg_capsule);
    lv_obj_set_pos(ui->P6_alarm_xg_pct, 258, 8);
    lv_obj_set_size(ui->P6_alarm_xg_pct, 52, 24);
    lv_label_set_text(ui->P6_alarm_xg_pct, "86%");
    lv_label_set_long_mode(ui->P6_alarm_xg_pct, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_xg_pct, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_xg_pct, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_xg_pct, &lv_font_montserratMedium_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_xg_pct, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_xg_pct, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_lbl_time
    ui->P6_alarm_lbl_time = lv_label_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_lbl_time, 1130, 12);
    lv_obj_set_size(ui->P6_alarm_lbl_time, 120, 40);
    lv_label_set_text(ui->P6_alarm_lbl_time, "10:24");
    lv_label_set_long_mode(ui->P6_alarm_lbl_time, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_lbl_time, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_lbl_time, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_lbl_time, &lv_font_montserratMedium_36, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_lbl_time, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_lbl_time, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_lbl_title
    ui->P6_alarm_lbl_title = lv_label_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_lbl_title, 24, 78);
    lv_obj_set_size(ui->P6_alarm_lbl_title, 520, 30);
    lv_label_set_text(ui->P6_alarm_lbl_title, "智能预警 · 阈值与告警");
    lv_label_set_long_mode(ui->P6_alarm_lbl_title, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_lbl_title, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_lbl_title, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_lbl_title, &lv_font_SourceHanSerifSC_Regular_22, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_lbl_title, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_lbl_title, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_card_th
    ui->P6_alarm_card_th = lv_obj_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_card_th, 24, 120);
    lv_obj_set_size(ui->P6_alarm_card_th, 676, 500);
    lv_obj_set_scrollbar_mode(ui->P6_alarm_card_th, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm_card_th, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_card_th, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P6_alarm_card_th, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P6_alarm_card_th, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P6_alarm_card_th, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_card_th, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_card_th, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_card_th, lv_color_hex(0x181E27), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_card_th, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_card_th, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_card_th, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_card_th, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_card_th, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_card_th, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_th_t
    ui->P6_alarm_th_t = lv_label_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_th_t, 28, 11);
    lv_obj_set_size(ui->P6_alarm_th_t, 300, 27);
    lv_label_set_text(ui->P6_alarm_th_t, "车载安全阈值设置");
    lv_label_set_long_mode(ui->P6_alarm_th_t, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_th_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_th_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_th_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_th_t, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_th_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_th_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_th_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_th_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_th_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_th_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_th_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_th_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_th_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_th_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_th_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sl0_t
    ui->P6_alarm_sl0_t = lv_label_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_sl0_t, 28, 62);
    lv_obj_set_size(ui->P6_alarm_sl0_t, 300, 27);
    lv_label_set_text(ui->P6_alarm_sl0_t, "心率下限 (bpm)");
    lv_label_set_long_mode(ui->P6_alarm_sl0_t, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_sl0_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_sl0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_sl0_t, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_sl0_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_sl0_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_sl0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_sl0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_sl0_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_sl0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_sl0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_sl0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_sl0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sl0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sl0_v
    ui->P6_alarm_sl0_v = lv_label_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_sl0_v, 528, 62);
    lv_obj_set_size(ui->P6_alarm_sl0_v, 120, 27);
    lv_label_set_text(ui->P6_alarm_sl0_v, "50");
    lv_label_set_long_mode(ui->P6_alarm_sl0_v, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_sl0_v, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_sl0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_sl0_v, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_sl0_v, &lv_font_montserratMedium_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_sl0_v, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_sl0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_sl0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_sl0_v, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_sl0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_sl0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_sl0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_sl0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sl0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sl0
    ui->P6_alarm_sl0 = lv_slider_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_sl0, 28, 94);
    lv_obj_set_size(ui->P6_alarm_sl0, 508, 22);
    lv_slider_set_range(ui->P6_alarm_sl0, 40, 80);
    lv_slider_set_mode(ui->P6_alarm_sl0, LV_SLIDER_MODE_NORMAL);
    lv_slider_set_value(ui->P6_alarm_sl0, 50, LV_ANIM_OFF);

    //Write style for P6_alarm_sl0, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl0, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_sl0, lv_color_hex(0x2D3744), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_sl0, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui->P6_alarm_sl0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sl0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for P6_alarm_sl0, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl0, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_sl0, lv_color_hex(0x00E0C8), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_sl0, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl0, 0, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for P6_alarm_sl0, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl0, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_sl0, lv_color_hex(0xF0F4F8), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_sl0, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl0, 0, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sl0_lo
    ui->P6_alarm_sl0_lo = lv_label_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_sl0_lo, 28, 125);
    lv_obj_set_size(ui->P6_alarm_sl0_lo, 60, 23);
    lv_label_set_text(ui->P6_alarm_sl0_lo, "40");
    lv_label_set_long_mode(ui->P6_alarm_sl0_lo, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_sl0_lo, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_sl0_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl0_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_sl0_lo, lv_color_hex(0x606A76), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_sl0_lo, &lv_font_montserratMedium_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_sl0_lo, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_sl0_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_sl0_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_sl0_lo, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl0_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_sl0_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_sl0_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_sl0_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_sl0_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sl0_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sl0_hi
    ui->P6_alarm_sl0_hi = lv_label_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_sl0_hi, 476, 125);
    lv_obj_set_size(ui->P6_alarm_sl0_hi, 60, 23);
    lv_label_set_text(ui->P6_alarm_sl0_hi, "80");
    lv_label_set_long_mode(ui->P6_alarm_sl0_hi, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_sl0_hi, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_sl0_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl0_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_sl0_hi, lv_color_hex(0x606A76), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_sl0_hi, &lv_font_montserratMedium_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_sl0_hi, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_sl0_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_sl0_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_sl0_hi, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl0_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_sl0_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_sl0_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_sl0_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_sl0_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sl0_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sl1_t
    ui->P6_alarm_sl1_t = lv_label_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_sl1_t, 28, 147);
    lv_obj_set_size(ui->P6_alarm_sl1_t, 300, 27);
    lv_label_set_text(ui->P6_alarm_sl1_t, "心率上限 (bpm)");
    lv_label_set_long_mode(ui->P6_alarm_sl1_t, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_sl1_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_sl1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_sl1_t, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_sl1_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_sl1_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_sl1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_sl1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_sl1_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_sl1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_sl1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_sl1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_sl1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sl1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sl1_v
    ui->P6_alarm_sl1_v = lv_label_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_sl1_v, 528, 147);
    lv_obj_set_size(ui->P6_alarm_sl1_v, 120, 27);
    lv_label_set_text(ui->P6_alarm_sl1_v, "120");
    lv_label_set_long_mode(ui->P6_alarm_sl1_v, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_sl1_v, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_sl1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_sl1_v, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_sl1_v, &lv_font_montserratMedium_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_sl1_v, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_sl1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_sl1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_sl1_v, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_sl1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_sl1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_sl1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_sl1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sl1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sl1
    ui->P6_alarm_sl1 = lv_slider_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_sl1, 28, 179);
    lv_obj_set_size(ui->P6_alarm_sl1, 508, 22);
    lv_slider_set_range(ui->P6_alarm_sl1, 100, 160);
    lv_slider_set_mode(ui->P6_alarm_sl1, LV_SLIDER_MODE_NORMAL);
    lv_slider_set_value(ui->P6_alarm_sl1, 120, LV_ANIM_OFF);

    //Write style for P6_alarm_sl1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_sl1, lv_color_hex(0x2D3744), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_sl1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui->P6_alarm_sl1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sl1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for P6_alarm_sl1, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl1, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_sl1, lv_color_hex(0x00E0C8), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_sl1, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl1, 0, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for P6_alarm_sl1, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl1, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_sl1, lv_color_hex(0xF0F4F8), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_sl1, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl1, 0, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sl1_lo
    ui->P6_alarm_sl1_lo = lv_label_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_sl1_lo, 28, 210);
    lv_obj_set_size(ui->P6_alarm_sl1_lo, 60, 23);
    lv_label_set_text(ui->P6_alarm_sl1_lo, "100");
    lv_label_set_long_mode(ui->P6_alarm_sl1_lo, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_sl1_lo, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_sl1_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl1_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_sl1_lo, lv_color_hex(0x606A76), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_sl1_lo, &lv_font_montserratMedium_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_sl1_lo, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_sl1_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_sl1_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_sl1_lo, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl1_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_sl1_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_sl1_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_sl1_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_sl1_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sl1_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sl1_hi
    ui->P6_alarm_sl1_hi = lv_label_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_sl1_hi, 476, 210);
    lv_obj_set_size(ui->P6_alarm_sl1_hi, 60, 23);
    lv_label_set_text(ui->P6_alarm_sl1_hi, "160");
    lv_label_set_long_mode(ui->P6_alarm_sl1_hi, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_sl1_hi, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_sl1_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl1_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_sl1_hi, lv_color_hex(0x606A76), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_sl1_hi, &lv_font_montserratMedium_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_sl1_hi, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_sl1_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_sl1_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_sl1_hi, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl1_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_sl1_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_sl1_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_sl1_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_sl1_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sl1_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sl2_t
    ui->P6_alarm_sl2_t = lv_label_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_sl2_t, 28, 232);
    lv_obj_set_size(ui->P6_alarm_sl2_t, 300, 27);
    lv_label_set_text(ui->P6_alarm_sl2_t, "血氧下限 (%)");
    lv_label_set_long_mode(ui->P6_alarm_sl2_t, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_sl2_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_sl2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_sl2_t, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_sl2_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_sl2_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_sl2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_sl2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_sl2_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_sl2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_sl2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_sl2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_sl2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sl2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sl2_v
    ui->P6_alarm_sl2_v = lv_label_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_sl2_v, 528, 232);
    lv_obj_set_size(ui->P6_alarm_sl2_v, 120, 27);
    lv_label_set_text(ui->P6_alarm_sl2_v, "95");
    lv_label_set_long_mode(ui->P6_alarm_sl2_v, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_sl2_v, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_sl2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_sl2_v, lv_color_hex(0xFF8C42), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_sl2_v, &lv_font_montserratMedium_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_sl2_v, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_sl2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_sl2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_sl2_v, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_sl2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_sl2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_sl2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_sl2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sl2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sl2
    ui->P6_alarm_sl2 = lv_slider_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_sl2, 28, 264);
    lv_obj_set_size(ui->P6_alarm_sl2, 508, 22);
    lv_slider_set_range(ui->P6_alarm_sl2, 88, 99);
    lv_slider_set_mode(ui->P6_alarm_sl2, LV_SLIDER_MODE_NORMAL);
    lv_slider_set_value(ui->P6_alarm_sl2, 95, LV_ANIM_OFF);

    //Write style for P6_alarm_sl2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_sl2, lv_color_hex(0x2D3744), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_sl2, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui->P6_alarm_sl2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sl2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for P6_alarm_sl2, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl2, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_sl2, lv_color_hex(0xFF8C42), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_sl2, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl2, 0, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for P6_alarm_sl2, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl2, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_sl2, lv_color_hex(0xF0F4F8), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_sl2, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl2, 0, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sl2_lo
    ui->P6_alarm_sl2_lo = lv_label_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_sl2_lo, 28, 295);
    lv_obj_set_size(ui->P6_alarm_sl2_lo, 60, 23);
    lv_label_set_text(ui->P6_alarm_sl2_lo, "88");
    lv_label_set_long_mode(ui->P6_alarm_sl2_lo, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_sl2_lo, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_sl2_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl2_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_sl2_lo, lv_color_hex(0x606A76), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_sl2_lo, &lv_font_montserratMedium_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_sl2_lo, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_sl2_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_sl2_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_sl2_lo, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl2_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_sl2_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_sl2_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_sl2_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_sl2_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sl2_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sl2_hi
    ui->P6_alarm_sl2_hi = lv_label_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_sl2_hi, 476, 295);
    lv_obj_set_size(ui->P6_alarm_sl2_hi, 60, 23);
    lv_label_set_text(ui->P6_alarm_sl2_hi, "99");
    lv_label_set_long_mode(ui->P6_alarm_sl2_hi, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_sl2_hi, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_sl2_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl2_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_sl2_hi, lv_color_hex(0x606A76), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_sl2_hi, &lv_font_montserratMedium_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_sl2_hi, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_sl2_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_sl2_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_sl2_hi, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl2_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_sl2_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_sl2_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_sl2_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_sl2_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sl2_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sl3_t
    ui->P6_alarm_sl3_t = lv_label_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_sl3_t, 28, 317);
    lv_obj_set_size(ui->P6_alarm_sl3_t, 300, 27);
    lv_label_set_text(ui->P6_alarm_sl3_t, "CO2 上限 (ppm)");
    lv_label_set_long_mode(ui->P6_alarm_sl3_t, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_sl3_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_sl3_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl3_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_sl3_t, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_sl3_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_sl3_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_sl3_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_sl3_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_sl3_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl3_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_sl3_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_sl3_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_sl3_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_sl3_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sl3_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sl3_v
    ui->P6_alarm_sl3_v = lv_label_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_sl3_v, 528, 317);
    lv_obj_set_size(ui->P6_alarm_sl3_v, 120, 27);
    lv_label_set_text(ui->P6_alarm_sl3_v, "1500");
    lv_label_set_long_mode(ui->P6_alarm_sl3_v, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_sl3_v, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_sl3_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl3_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_sl3_v, lv_color_hex(0xFFB22C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_sl3_v, &lv_font_montserratMedium_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_sl3_v, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_sl3_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_sl3_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_sl3_v, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl3_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_sl3_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_sl3_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_sl3_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_sl3_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sl3_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sl3
    ui->P6_alarm_sl3 = lv_slider_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_sl3, 28, 349);
    lv_obj_set_size(ui->P6_alarm_sl3, 508, 22);
    lv_slider_set_range(ui->P6_alarm_sl3, 800, 2500);
    lv_slider_set_mode(ui->P6_alarm_sl3, LV_SLIDER_MODE_NORMAL);
    lv_slider_set_value(ui->P6_alarm_sl3, 1500, LV_ANIM_OFF);

    //Write style for P6_alarm_sl3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_sl3, lv_color_hex(0x2D3744), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_sl3, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui->P6_alarm_sl3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sl3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for P6_alarm_sl3, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl3, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_sl3, lv_color_hex(0xFFB22C), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_sl3, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl3, 0, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for P6_alarm_sl3, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl3, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_sl3, lv_color_hex(0xF0F4F8), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_sl3, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl3, 0, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sl3_lo
    ui->P6_alarm_sl3_lo = lv_label_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_sl3_lo, 28, 380);
    lv_obj_set_size(ui->P6_alarm_sl3_lo, 60, 23);
    lv_label_set_text(ui->P6_alarm_sl3_lo, "800");
    lv_label_set_long_mode(ui->P6_alarm_sl3_lo, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_sl3_lo, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_sl3_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl3_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_sl3_lo, lv_color_hex(0x606A76), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_sl3_lo, &lv_font_montserratMedium_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_sl3_lo, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_sl3_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_sl3_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_sl3_lo, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl3_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_sl3_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_sl3_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_sl3_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_sl3_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sl3_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sl3_hi
    ui->P6_alarm_sl3_hi = lv_label_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_sl3_hi, 476, 380);
    lv_obj_set_size(ui->P6_alarm_sl3_hi, 60, 23);
    lv_label_set_text(ui->P6_alarm_sl3_hi, "2500");
    lv_label_set_long_mode(ui->P6_alarm_sl3_hi, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_sl3_hi, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_sl3_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sl3_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_sl3_hi, lv_color_hex(0x606A76), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_sl3_hi, &lv_font_montserratMedium_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_sl3_hi, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_sl3_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_sl3_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_sl3_hi, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_sl3_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_sl3_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_sl3_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_sl3_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_sl3_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sl3_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sw0_t
    ui->P6_alarm_sw0_t = lv_label_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_sw0_t, 28, 401);
    lv_obj_set_size(ui->P6_alarm_sw0_t, 300, 27);
    lv_label_set_text(ui->P6_alarm_sw0_t, "声音告警 (蜂鸣)");
    lv_label_set_long_mode(ui->P6_alarm_sw0_t, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_sw0_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_sw0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sw0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_sw0_t, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_sw0_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_sw0_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_sw0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_sw0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_sw0_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_sw0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_sw0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_sw0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_sw0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_sw0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sw0_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sw0
    ui->P6_alarm_sw0 = lv_obj_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_sw0, 592, 400);
    lv_obj_set_size(ui->P6_alarm_sw0, 56, 28);
    lv_obj_set_scrollbar_mode(ui->P6_alarm_sw0, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm_sw0, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_sw0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sw0, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_sw0, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_sw0, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_sw0, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_sw0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_sw0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_sw0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_sw0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sw0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sw0_knob
    ui->P6_alarm_sw0_knob = lv_obj_create(ui->P6_alarm_sw0);
    lv_obj_set_pos(ui->P6_alarm_sw0_knob, 30, 2);
    lv_obj_set_size(ui->P6_alarm_sw0_knob, 24, 24);
    lv_obj_set_scrollbar_mode(ui->P6_alarm_sw0_knob, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm_sw0_knob, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_sw0_knob, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sw0_knob, 12, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_sw0_knob, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_sw0_knob, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_sw0_knob, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_sw0_knob, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_sw0_knob, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_sw0_knob, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_sw0_knob, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sw0_knob, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sw1_t
    ui->P6_alarm_sw1_t = lv_label_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_sw1_t, 28, 435);
    lv_obj_set_size(ui->P6_alarm_sw1_t, 300, 27);
    lv_label_set_text(ui->P6_alarm_sw1_t, "光告警 (屏幕红色)");
    lv_label_set_long_mode(ui->P6_alarm_sw1_t, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_sw1_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_sw1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sw1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_sw1_t, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_sw1_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_sw1_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_sw1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_sw1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_sw1_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_sw1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_sw1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_sw1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_sw1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_sw1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sw1_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sw1
    ui->P6_alarm_sw1 = lv_obj_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_sw1, 592, 434);
    lv_obj_set_size(ui->P6_alarm_sw1, 56, 28);
    lv_obj_set_scrollbar_mode(ui->P6_alarm_sw1, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm_sw1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_sw1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sw1, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_sw1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_sw1, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_sw1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_sw1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_sw1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_sw1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_sw1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sw1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sw1_knob
    ui->P6_alarm_sw1_knob = lv_obj_create(ui->P6_alarm_sw1);
    lv_obj_set_pos(ui->P6_alarm_sw1_knob, 30, 2);
    lv_obj_set_size(ui->P6_alarm_sw1_knob, 24, 24);
    lv_obj_set_scrollbar_mode(ui->P6_alarm_sw1_knob, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm_sw1_knob, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_sw1_knob, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sw1_knob, 12, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_sw1_knob, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_sw1_knob, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_sw1_knob, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_sw1_knob, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_sw1_knob, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_sw1_knob, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_sw1_knob, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sw1_knob, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sw2_t
    ui->P6_alarm_sw2_t = lv_label_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_sw2_t, 28, 469);
    lv_obj_set_size(ui->P6_alarm_sw2_t, 300, 27);
    lv_label_set_text(ui->P6_alarm_sw2_t, "联动车载提示");
    lv_label_set_long_mode(ui->P6_alarm_sw2_t, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_sw2_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_sw2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sw2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_sw2_t, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_sw2_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_sw2_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_sw2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_sw2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_sw2_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_sw2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_sw2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_sw2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_sw2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_sw2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sw2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sw2
    ui->P6_alarm_sw2 = lv_obj_create(ui->P6_alarm_card_th);
    lv_obj_set_pos(ui->P6_alarm_sw2, 592, 468);
    lv_obj_set_size(ui->P6_alarm_sw2, 56, 28);
    lv_obj_set_scrollbar_mode(ui->P6_alarm_sw2, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm_sw2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_sw2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sw2, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_sw2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_sw2, lv_color_hex(0x2D3744), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_sw2, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_sw2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_sw2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_sw2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_sw2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sw2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_sw2_knob
    ui->P6_alarm_sw2_knob = lv_obj_create(ui->P6_alarm_sw2);
    lv_obj_set_pos(ui->P6_alarm_sw2_knob, 2, 2);
    lv_obj_set_size(ui->P6_alarm_sw2_knob, 24, 24);
    lv_obj_set_scrollbar_mode(ui->P6_alarm_sw2_knob, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm_sw2_knob, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_sw2_knob, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_sw2_knob, 12, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_sw2_knob, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_sw2_knob, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_sw2_knob, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_sw2_knob, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_sw2_knob, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_sw2_knob, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_sw2_knob, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_sw2_knob, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_cur_box_card
    ui->P6_alarm_cur_box_card = lv_obj_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_cur_box_card, 724, 120);
    lv_obj_set_size(ui->P6_alarm_cur_box_card, 532, 190);
    lv_obj_set_scrollbar_mode(ui->P6_alarm_cur_box_card, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm_cur_box_card, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_cur_box_card, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P6_alarm_cur_box_card, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P6_alarm_cur_box_card, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P6_alarm_cur_box_card, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_cur_box_card, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_cur_box_card, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_cur_box_card, lv_color_hex(0x181E27), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_cur_box_card, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_cur_box_card, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_cur_box_card, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_cur_box_card, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_cur_box_card, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_cur_box_card, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_cur_box
    ui->P6_alarm_cur_box = lv_obj_create(ui->P6_alarm_cur_box_card);
    lv_obj_set_pos(ui->P6_alarm_cur_box, 28, 36);
    lv_obj_set_size(ui->P6_alarm_cur_box, 476, 122);
    lv_obj_set_scrollbar_mode(ui->P6_alarm_cur_box, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm_cur_box, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_cur_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_cur_box, 12, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_cur_box, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_cur_box, lv_color_hex(0x142A26), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_cur_box, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_cur_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_cur_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_cur_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_cur_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_cur_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_cur_bell
    ui->P6_alarm_cur_bell = lv_image_create(ui->P6_alarm_cur_box);
    lv_obj_set_pos(ui->P6_alarm_cur_bell, 32, 28);
    lv_obj_set_size(ui->P6_alarm_cur_bell, 32, 32);
    lv_obj_add_flag(ui->P6_alarm_cur_bell, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P6_alarm_cur_bell, &_ic_bell_green_RGB565A8_32x32);
    lv_image_set_pivot(ui->P6_alarm_cur_bell, 50,50);
    lv_image_set_rotation(ui->P6_alarm_cur_bell, 0);

    //Write style for P6_alarm_cur_bell, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P6_alarm_cur_bell, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P6_alarm_cur_bell, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_cur_t
    ui->P6_alarm_cur_t = lv_label_create(ui->P6_alarm_cur_box);
    lv_obj_set_pos(ui->P6_alarm_cur_t, 116, 22);
    lv_obj_set_size(ui->P6_alarm_cur_t, 260, 44);
    lv_label_set_text(ui->P6_alarm_cur_t, "当前无告警");
    lv_label_set_long_mode(ui->P6_alarm_cur_t, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_cur_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_cur_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_cur_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_cur_t, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_cur_t, &lv_font_SourceHanSerifSC_Regular_28, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_cur_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_cur_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_cur_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_cur_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_cur_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_cur_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_cur_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_cur_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_cur_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_cur_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_cur_d
    ui->P6_alarm_cur_d = lv_label_create(ui->P6_alarm_cur_box);
    lv_obj_set_pos(ui->P6_alarm_cur_d, 116, 75);
    lv_obj_set_size(ui->P6_alarm_cur_d, 320, 27);
    lv_label_set_text(ui->P6_alarm_cur_d, "体征与环境均在安全范围内");
    lv_label_set_long_mode(ui->P6_alarm_cur_d, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_cur_d, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_cur_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_cur_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_cur_d, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_cur_d, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_cur_d, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_cur_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_cur_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_cur_d, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_cur_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_cur_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_cur_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_cur_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_cur_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_cur_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_card_log
    ui->P6_alarm_card_log = lv_obj_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_card_log, 724, 328);
    lv_obj_set_size(ui->P6_alarm_card_log, 532, 292);
    lv_obj_set_scrollbar_mode(ui->P6_alarm_card_log, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm_card_log, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_card_log, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P6_alarm_card_log, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P6_alarm_card_log, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P6_alarm_card_log, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_card_log, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_card_log, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_card_log, lv_color_hex(0x181E27), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_card_log, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_card_log, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_card_log, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_card_log, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_card_log, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_card_log, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_log_t
    ui->P6_alarm_log_t = lv_label_create(ui->P6_alarm_card_log);
    lv_obj_set_pos(ui->P6_alarm_log_t, 28, 11);
    lv_obj_set_size(ui->P6_alarm_log_t, 240, 27);
    lv_label_set_text(ui->P6_alarm_log_t, "最近告警记录");
    lv_label_set_long_mode(ui->P6_alarm_log_t, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_log_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_log_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_log_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_log_t, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_log_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_log_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_log_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_log_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_log_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_log_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_log_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_log_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_log_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_log_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_log_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_log0_dot
    ui->P6_alarm_log0_dot = lv_obj_create(ui->P6_alarm_card_log);
    lv_obj_set_pos(ui->P6_alarm_log0_dot, 28, 60);
    lv_obj_set_size(ui->P6_alarm_log0_dot, 8, 8);
    lv_obj_set_scrollbar_mode(ui->P6_alarm_log0_dot, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm_log0_dot, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_log0_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_log0_dot, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_log0_dot, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_log0_dot, lv_color_hex(0xFF4757), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_log0_dot, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_log0_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_log0_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_log0_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_log0_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_log0_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_log0_v
    ui->P6_alarm_log0_v = lv_obj_create(ui->P6_alarm_card_log);
    lv_obj_set_pos(ui->P6_alarm_log0_v, 31, 68);
    lv_obj_set_size(ui->P6_alarm_log0_v, 1, 24);
    lv_obj_set_scrollbar_mode(ui->P6_alarm_log0_v, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm_log0_v, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_log0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_log0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_log0_v, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_log0_v, lv_color_hex(0xFF4757), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_log0_v, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_log0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_log0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_log0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_log0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_log0_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_log0_time
    ui->P6_alarm_log0_time = lv_label_create(ui->P6_alarm_card_log);
    lv_obj_set_pos(ui->P6_alarm_log0_time, 52, 65);
    lv_obj_set_size(ui->P6_alarm_log0_time, 90, 27);
    lv_label_set_text(ui->P6_alarm_log0_time, "09:12");
    lv_label_set_long_mode(ui->P6_alarm_log0_time, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_log0_time, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_log0_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_log0_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_log0_time, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_log0_time, &lv_font_montserratMedium_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_log0_time, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_log0_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_log0_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_log0_time, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_log0_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_log0_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_log0_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_log0_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_log0_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_log0_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_log0_msg
    ui->P6_alarm_log0_msg = lv_label_create(ui->P6_alarm_card_log);
    lv_obj_set_pos(ui->P6_alarm_log0_msg, 128, 65);
    lv_obj_set_size(ui->P6_alarm_log0_msg, 300, 27);
    lv_label_set_text(ui->P6_alarm_log0_msg, "HR > 120 · 心率过快");
    lv_label_set_long_mode(ui->P6_alarm_log0_msg, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_log0_msg, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_log0_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_log0_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_log0_msg, lv_color_hex(0xFF4757), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_log0_msg, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_log0_msg, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_log0_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_log0_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_log0_msg, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_log0_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_log0_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_log0_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_log0_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_log0_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_log0_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_log0_sep
    ui->P6_alarm_log0_sep = lv_obj_create(ui->P6_alarm_card_log);
    lv_obj_set_pos(ui->P6_alarm_log0_sep, 32, 108);
    lv_obj_set_size(ui->P6_alarm_log0_sep, 472, 1);
    lv_obj_set_scrollbar_mode(ui->P6_alarm_log0_sep, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm_log0_sep, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_log0_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_log0_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_log0_sep, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_log0_sep, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_log0_sep, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_log0_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_log0_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_log0_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_log0_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_log0_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_log1_dot
    ui->P6_alarm_log1_dot = lv_obj_create(ui->P6_alarm_card_log);
    lv_obj_set_pos(ui->P6_alarm_log1_dot, 28, 120);
    lv_obj_set_size(ui->P6_alarm_log1_dot, 8, 8);
    lv_obj_set_scrollbar_mode(ui->P6_alarm_log1_dot, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm_log1_dot, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_log1_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_log1_dot, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_log1_dot, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_log1_dot, lv_color_hex(0xFF8C42), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_log1_dot, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_log1_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_log1_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_log1_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_log1_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_log1_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_log1_v
    ui->P6_alarm_log1_v = lv_obj_create(ui->P6_alarm_card_log);
    lv_obj_set_pos(ui->P6_alarm_log1_v, 31, 128);
    lv_obj_set_size(ui->P6_alarm_log1_v, 1, 24);
    lv_obj_set_scrollbar_mode(ui->P6_alarm_log1_v, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm_log1_v, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_log1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_log1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_log1_v, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_log1_v, lv_color_hex(0xFF8C42), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_log1_v, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_log1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_log1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_log1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_log1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_log1_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_log1_time
    ui->P6_alarm_log1_time = lv_label_create(ui->P6_alarm_card_log);
    lv_obj_set_pos(ui->P6_alarm_log1_time, 52, 125);
    lv_obj_set_size(ui->P6_alarm_log1_time, 90, 27);
    lv_label_set_text(ui->P6_alarm_log1_time, "08:47");
    lv_label_set_long_mode(ui->P6_alarm_log1_time, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_log1_time, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_log1_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_log1_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_log1_time, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_log1_time, &lv_font_montserratMedium_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_log1_time, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_log1_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_log1_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_log1_time, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_log1_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_log1_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_log1_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_log1_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_log1_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_log1_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_log1_msg
    ui->P6_alarm_log1_msg = lv_label_create(ui->P6_alarm_card_log);
    lv_obj_set_pos(ui->P6_alarm_log1_msg, 128, 125);
    lv_obj_set_size(ui->P6_alarm_log1_msg, 300, 27);
    lv_label_set_text(ui->P6_alarm_log1_msg, "SpO2 < 95 · 血氧偏低");
    lv_label_set_long_mode(ui->P6_alarm_log1_msg, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_log1_msg, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_log1_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_log1_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_log1_msg, lv_color_hex(0xFF8C42), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_log1_msg, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_log1_msg, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_log1_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_log1_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_log1_msg, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_log1_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_log1_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_log1_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_log1_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_log1_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_log1_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_log1_sep
    ui->P6_alarm_log1_sep = lv_obj_create(ui->P6_alarm_card_log);
    lv_obj_set_pos(ui->P6_alarm_log1_sep, 32, 168);
    lv_obj_set_size(ui->P6_alarm_log1_sep, 472, 1);
    lv_obj_set_scrollbar_mode(ui->P6_alarm_log1_sep, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm_log1_sep, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_log1_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_log1_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_log1_sep, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_log1_sep, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_log1_sep, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_log1_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_log1_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_log1_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_log1_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_log1_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_log2_dot
    ui->P6_alarm_log2_dot = lv_obj_create(ui->P6_alarm_card_log);
    lv_obj_set_pos(ui->P6_alarm_log2_dot, 28, 180);
    lv_obj_set_size(ui->P6_alarm_log2_dot, 8, 8);
    lv_obj_set_scrollbar_mode(ui->P6_alarm_log2_dot, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm_log2_dot, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_log2_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_log2_dot, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_log2_dot, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_log2_dot, lv_color_hex(0xFFB22C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_log2_dot, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_log2_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_log2_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_log2_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_log2_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_log2_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_log2_v
    ui->P6_alarm_log2_v = lv_obj_create(ui->P6_alarm_card_log);
    lv_obj_set_pos(ui->P6_alarm_log2_v, 31, 188);
    lv_obj_set_size(ui->P6_alarm_log2_v, 1, 24);
    lv_obj_set_scrollbar_mode(ui->P6_alarm_log2_v, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm_log2_v, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_log2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_log2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_log2_v, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_log2_v, lv_color_hex(0xFFB22C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_log2_v, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_log2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_log2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_log2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_log2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_log2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_log2_time
    ui->P6_alarm_log2_time = lv_label_create(ui->P6_alarm_card_log);
    lv_obj_set_pos(ui->P6_alarm_log2_time, 52, 185);
    lv_obj_set_size(ui->P6_alarm_log2_time, 90, 27);
    lv_label_set_text(ui->P6_alarm_log2_time, "08:20");
    lv_label_set_long_mode(ui->P6_alarm_log2_time, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_log2_time, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_log2_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_log2_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_log2_time, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_log2_time, &lv_font_montserratMedium_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_log2_time, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_log2_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_log2_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_log2_time, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_log2_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_log2_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_log2_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_log2_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_log2_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_log2_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_log2_msg
    ui->P6_alarm_log2_msg = lv_label_create(ui->P6_alarm_card_log);
    lv_obj_set_pos(ui->P6_alarm_log2_msg, 128, 185);
    lv_obj_set_size(ui->P6_alarm_log2_msg, 300, 27);
    lv_label_set_text(ui->P6_alarm_log2_msg, "CO2 > 1500 ppm · 舱内闷");
    lv_label_set_long_mode(ui->P6_alarm_log2_msg, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_log2_msg, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_log2_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_log2_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_log2_msg, lv_color_hex(0xFFB22C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_log2_msg, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_log2_msg, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_log2_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_log2_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_log2_msg, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_log2_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_log2_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_log2_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_log2_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_log2_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_log2_msg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_log_note
    ui->P6_alarm_log_note = lv_label_create(ui->P6_alarm_card_log);
    lv_obj_set_pos(ui->P6_alarm_log_note, 28, 251);
    lv_obj_set_size(ui->P6_alarm_log_note, 420, 23);
    lv_label_set_text(ui->P6_alarm_log_note, "触发响应：双响蜂鸣 (1400/1800Hz) · 5 秒冷却");
    lv_label_set_long_mode(ui->P6_alarm_log_note, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_log_note, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_log_note, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_log_note, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_log_note, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_log_note, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_log_note, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_log_note, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_log_note, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_log_note, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_log_note, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_log_note, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_log_note, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_log_note, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_log_note, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_log_note, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_nav_bg
    ui->P6_alarm_nav_bg = lv_obj_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_nav_bg, 0, 632);
    lv_obj_set_size(ui->P6_alarm_nav_bg, 1280, 88);
    lv_obj_set_scrollbar_mode(ui->P6_alarm_nav_bg, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm_nav_bg, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_nav_bg, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_nav_bg, lv_color_hex(0x12171E), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_nav_bg, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_nav_sep
    ui->P6_alarm_nav_sep = lv_obj_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_nav_sep, 0, 632);
    lv_obj_set_size(ui->P6_alarm_nav_sep, 1280, 1);
    lv_obj_set_scrollbar_mode(ui->P6_alarm_nav_sep, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm_nav_sep, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_nav_sep, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_nav_sep, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_nav_sep, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_ic_nav_overview
    ui->P6_alarm_ic_nav_overview = lv_image_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_ic_nav_overview, 75, 650);
    lv_obj_set_size(ui->P6_alarm_ic_nav_overview, 32, 32);
    lv_obj_add_flag(ui->P6_alarm_ic_nav_overview, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P6_alarm_ic_nav_overview, &_ic_home_teal_RGB565A8_32x32);
    lv_image_set_pivot(ui->P6_alarm_ic_nav_overview, 50,50);
    lv_image_set_rotation(ui->P6_alarm_ic_nav_overview, 0);

    //Write style for P6_alarm_ic_nav_overview, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P6_alarm_ic_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P6_alarm_ic_nav_overview, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_lbl_nav_overview
    ui->P6_alarm_lbl_nav_overview = lv_label_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_lbl_nav_overview, 31, 689);
    lv_obj_set_size(ui->P6_alarm_lbl_nav_overview, 120, 22);
    lv_label_set_text(ui->P6_alarm_lbl_nav_overview, "总览");
    lv_label_set_long_mode(ui->P6_alarm_lbl_nav_overview, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_lbl_nav_overview, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_lbl_nav_overview, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_lbl_nav_overview, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_lbl_nav_overview, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_lbl_nav_overview, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_ic_nav_wired
    ui->P6_alarm_ic_nav_wired = lv_image_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_ic_nav_wired, 258, 650);
    lv_obj_set_size(ui->P6_alarm_ic_nav_wired, 32, 32);
    lv_obj_add_flag(ui->P6_alarm_ic_nav_wired, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P6_alarm_ic_nav_wired, &_ic_usb_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P6_alarm_ic_nav_wired, 50,50);
    lv_image_set_rotation(ui->P6_alarm_ic_nav_wired, 0);

    //Write style for P6_alarm_ic_nav_wired, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P6_alarm_ic_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P6_alarm_ic_nav_wired, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_lbl_nav_wired
    ui->P6_alarm_lbl_nav_wired = lv_label_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_lbl_nav_wired, 214, 689);
    lv_obj_set_size(ui->P6_alarm_lbl_nav_wired, 120, 22);
    lv_label_set_text(ui->P6_alarm_lbl_nav_wired, "有线体征");
    lv_label_set_long_mode(ui->P6_alarm_lbl_nav_wired, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_lbl_nav_wired, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_lbl_nav_wired, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_lbl_nav_wired, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_lbl_nav_wired, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_lbl_nav_wired, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_ic_nav_wless
    ui->P6_alarm_ic_nav_wless = lv_image_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_ic_nav_wless, 441, 650);
    lv_obj_set_size(ui->P6_alarm_ic_nav_wless, 32, 32);
    lv_obj_add_flag(ui->P6_alarm_ic_nav_wless, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P6_alarm_ic_nav_wless, &_ic_wifi_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P6_alarm_ic_nav_wless, 50,50);
    lv_image_set_rotation(ui->P6_alarm_ic_nav_wless, 0);

    //Write style for P6_alarm_ic_nav_wless, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P6_alarm_ic_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P6_alarm_ic_nav_wless, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_lbl_nav_wless
    ui->P6_alarm_lbl_nav_wless = lv_label_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_lbl_nav_wless, 397, 689);
    lv_obj_set_size(ui->P6_alarm_lbl_nav_wless, 120, 22);
    lv_label_set_text(ui->P6_alarm_lbl_nav_wless, "无线体征");
    lv_label_set_long_mode(ui->P6_alarm_lbl_nav_wless, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_lbl_nav_wless, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_lbl_nav_wless, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_lbl_nav_wless, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_lbl_nav_wless, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_lbl_nav_wless, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_ic_nav_env
    ui->P6_alarm_ic_nav_env = lv_image_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_ic_nav_env, 624, 650);
    lv_obj_set_size(ui->P6_alarm_ic_nav_env, 32, 32);
    lv_obj_add_flag(ui->P6_alarm_ic_nav_env, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P6_alarm_ic_nav_env, &_ic_co2_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P6_alarm_ic_nav_env, 50,50);
    lv_image_set_rotation(ui->P6_alarm_ic_nav_env, 0);

    //Write style for P6_alarm_ic_nav_env, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P6_alarm_ic_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P6_alarm_ic_nav_env, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_lbl_nav_env
    ui->P6_alarm_lbl_nav_env = lv_label_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_lbl_nav_env, 580, 689);
    lv_obj_set_size(ui->P6_alarm_lbl_nav_env, 120, 22);
    lv_label_set_text(ui->P6_alarm_lbl_nav_env, "舱内环境");
    lv_label_set_long_mode(ui->P6_alarm_lbl_nav_env, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_lbl_nav_env, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_lbl_nav_env, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_lbl_nav_env, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_lbl_nav_env, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_lbl_nav_env, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_ic_nav_drive
    ui->P6_alarm_ic_nav_drive = lv_image_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_ic_nav_drive, 806, 650);
    lv_obj_set_size(ui->P6_alarm_ic_nav_drive, 32, 32);
    lv_obj_add_flag(ui->P6_alarm_ic_nav_drive, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P6_alarm_ic_nav_drive, &_ic_brain_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P6_alarm_ic_nav_drive, 50,50);
    lv_image_set_rotation(ui->P6_alarm_ic_nav_drive, 0);

    //Write style for P6_alarm_ic_nav_drive, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P6_alarm_ic_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P6_alarm_ic_nav_drive, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_lbl_nav_drive
    ui->P6_alarm_lbl_nav_drive = lv_label_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_lbl_nav_drive, 762, 689);
    lv_obj_set_size(ui->P6_alarm_lbl_nav_drive, 120, 22);
    lv_label_set_text(ui->P6_alarm_lbl_nav_drive, "行车分析");
    lv_label_set_long_mode(ui->P6_alarm_lbl_nav_drive, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_lbl_nav_drive, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_lbl_nav_drive, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_lbl_nav_drive, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_lbl_nav_drive, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_lbl_nav_drive, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_nav_pill
    ui->P6_alarm_nav_pill = lv_obj_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_nav_pill, 939, 642);
    lv_obj_set_size(ui->P6_alarm_nav_pill, 132, 68);
    lv_obj_set_scrollbar_mode(ui->P6_alarm_nav_pill, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm_nav_pill, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_nav_pill, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_nav_pill, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_nav_pill, lv_color_hex(0x172C2F), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_nav_pill, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_nav_ind
    ui->P6_alarm_nav_ind = lv_obj_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_nav_ind, 975, 632);
    lv_obj_set_size(ui->P6_alarm_nav_ind, 60, 3);
    lv_obj_set_scrollbar_mode(ui->P6_alarm_nav_ind, LV_SCROLLBAR_MODE_OFF);

    //Write style for P6_alarm_nav_ind, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_nav_ind, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P6_alarm_nav_ind, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P6_alarm_nav_ind, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_ic_nav_alarm
    ui->P6_alarm_ic_nav_alarm = lv_image_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_ic_nav_alarm, 989, 650);
    lv_obj_set_size(ui->P6_alarm_ic_nav_alarm, 32, 32);
    lv_obj_add_flag(ui->P6_alarm_ic_nav_alarm, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P6_alarm_ic_nav_alarm, &_ic_bell_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P6_alarm_ic_nav_alarm, 50,50);
    lv_image_set_rotation(ui->P6_alarm_ic_nav_alarm, 0);

    //Write style for P6_alarm_ic_nav_alarm, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P6_alarm_ic_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P6_alarm_ic_nav_alarm, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_lbl_nav_alarm
    ui->P6_alarm_lbl_nav_alarm = lv_label_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_lbl_nav_alarm, 945, 689);
    lv_obj_set_size(ui->P6_alarm_lbl_nav_alarm, 120, 22);
    lv_label_set_text(ui->P6_alarm_lbl_nav_alarm, "智能预警");
    lv_label_set_long_mode(ui->P6_alarm_lbl_nav_alarm, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_lbl_nav_alarm, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_lbl_nav_alarm, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_lbl_nav_alarm, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_lbl_nav_alarm, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_lbl_nav_alarm, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_ic_nav_setting
    ui->P6_alarm_ic_nav_setting = lv_image_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_ic_nav_setting, 1172, 650);
    lv_obj_set_size(ui->P6_alarm_ic_nav_setting, 32, 32);
    lv_obj_add_flag(ui->P6_alarm_ic_nav_setting, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P6_alarm_ic_nav_setting, &_ic_sliders_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P6_alarm_ic_nav_setting, 50,50);
    lv_image_set_rotation(ui->P6_alarm_ic_nav_setting, 0);

    //Write style for P6_alarm_ic_nav_setting, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P6_alarm_ic_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P6_alarm_ic_nav_setting, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P6_alarm_lbl_nav_setting
    ui->P6_alarm_lbl_nav_setting = lv_label_create(ui->P6_alarm);
    lv_obj_set_pos(ui->P6_alarm_lbl_nav_setting, 1128, 689);
    lv_obj_set_size(ui->P6_alarm_lbl_nav_setting, 120, 22);
    lv_label_set_text(ui->P6_alarm_lbl_nav_setting, "设置");
    lv_label_set_long_mode(ui->P6_alarm_lbl_nav_setting, LV_LABEL_LONG_WRAP);

    //Write style for P6_alarm_lbl_nav_setting, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P6_alarm_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P6_alarm_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P6_alarm_lbl_nav_setting, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P6_alarm_lbl_nav_setting, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P6_alarm_lbl_nav_setting, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P6_alarm_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P6_alarm_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P6_alarm_lbl_nav_setting, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P6_alarm_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P6_alarm_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P6_alarm_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P6_alarm_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P6_alarm_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P6_alarm_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of P6_alarm.


    //Update current screen layout.
    lv_obj_update_layout(ui->P6_alarm);

}
