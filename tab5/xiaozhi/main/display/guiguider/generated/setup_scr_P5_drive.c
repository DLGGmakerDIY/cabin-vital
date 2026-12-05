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



void setup_scr_P5_drive(lv_ui *ui)
{
    //Write codes P5_drive
    /* 小智融合：根对象必须在创建时挂到宿主容器，不能再当独立 screen。 */
    ui->P5_drive = lv_obj_create(gg_get_host_parent());
    lv_obj_set_size(ui->P5_drive, 1280, 720);
    lv_obj_set_scrollbar_mode(ui->P5_drive, LV_SCROLLBAR_MODE_OFF);

    //Write style for P5_drive, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P5_drive, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P5_drive, lv_color_hex(0x0D1117), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P5_drive, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_hdr_bg
    ui->P5_drive_hdr_bg = lv_obj_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_hdr_bg, 0, 0);
    lv_obj_set_size(ui->P5_drive_hdr_bg, 1280, 64);
    lv_obj_set_scrollbar_mode(ui->P5_drive_hdr_bg, LV_SCROLLBAR_MODE_OFF);

    //Write style for P5_drive_hdr_bg, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_hdr_bg, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P5_drive_hdr_bg, lv_color_hex(0x12171E), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P5_drive_hdr_bg, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_hdr_sep
    ui->P5_drive_hdr_sep = lv_obj_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_hdr_sep, 0, 63);
    lv_obj_set_size(ui->P5_drive_hdr_sep, 1280, 1);
    lv_obj_set_scrollbar_mode(ui->P5_drive_hdr_sep, LV_SCROLLBAR_MODE_OFF);

    //Write style for P5_drive_hdr_sep, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_hdr_sep, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P5_drive_hdr_sep, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P5_drive_hdr_sep, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_lbl_brand
    ui->P5_drive_lbl_brand = lv_label_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_lbl_brand, 28, 18);
    lv_obj_set_size(ui->P5_drive_lbl_brand, 180, 28);
    lv_label_set_text(ui->P5_drive_lbl_brand, "cabin-vital");
    lv_label_set_long_mode(ui->P5_drive_lbl_brand, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_lbl_brand, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_lbl_brand, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_lbl_brand, &lv_font_montserratMedium_24, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_lbl_brand, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_lbl_brand, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_lbl_sub
    ui->P5_drive_lbl_sub = lv_label_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_lbl_sub, 176, 22);
    lv_obj_set_size(ui->P5_drive_lbl_sub, 260, 24);
    lv_label_set_text(ui->P5_drive_lbl_sub, "座舱生命体征监护主机");
    lv_label_set_long_mode(ui->P5_drive_lbl_sub, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_lbl_sub, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_lbl_sub, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_lbl_sub, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_lbl_sub, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_lbl_sub, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_xg_capsule
    ui->P5_drive_xg_capsule = lv_obj_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_xg_capsule, 810, 12);
    lv_obj_set_size(ui->P5_drive_xg_capsule, 320, 40);
    lv_obj_set_scrollbar_mode(ui->P5_drive_xg_capsule, LV_SCROLLBAR_MODE_OFF);

    //Write style for P5_drive_xg_capsule, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_xg_capsule, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P5_drive_xg_capsule, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P5_drive_xg_capsule, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P5_drive_xg_capsule, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_xg_capsule, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_xg_capsule, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P5_drive_xg_capsule, lv_color_hex(0x141C22), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P5_drive_xg_capsule, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_xg_dot
    ui->P5_drive_xg_dot = lv_obj_create(ui->P5_drive_xg_capsule);
    lv_obj_set_pos(ui->P5_drive_xg_dot, 14, 14);
    lv_obj_set_size(ui->P5_drive_xg_dot, 12, 12);
    lv_obj_set_scrollbar_mode(ui->P5_drive_xg_dot, LV_SCROLLBAR_MODE_OFF);

    //Write style for P5_drive_xg_dot, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_xg_dot, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_xg_dot, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P5_drive_xg_dot, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P5_drive_xg_dot, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_xg_state
    ui->P5_drive_xg_state = lv_label_create(ui->P5_drive_xg_capsule);
    lv_obj_set_pos(ui->P5_drive_xg_state, 34, 8);
    lv_obj_set_size(ui->P5_drive_xg_state, 140, 24);
    lv_label_set_text(ui->P5_drive_xg_state, "小智 · 待命");
    lv_label_set_long_mode(ui->P5_drive_xg_state, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_xg_state, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_xg_state, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_xg_state, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_xg_state, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_xg_state, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_xg_wifi
    ui->P5_drive_xg_wifi = lv_image_create(ui->P5_drive_xg_capsule);
    lv_obj_set_pos(ui->P5_drive_xg_wifi, 154, 8);
    lv_obj_set_size(ui->P5_drive_xg_wifi, 24, 24);
    lv_obj_add_flag(ui->P5_drive_xg_wifi, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P5_drive_xg_wifi, &_ic_wifi_green_RGB565A8_24x24);
    lv_image_set_pivot(ui->P5_drive_xg_wifi, 50,50);
    lv_image_set_rotation(ui->P5_drive_xg_wifi, 0);

    //Write style for P5_drive_xg_wifi, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P5_drive_xg_wifi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P5_drive_xg_wifi, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_xg_mute
    ui->P5_drive_xg_mute = lv_image_create(ui->P5_drive_xg_capsule);
    lv_obj_set_pos(ui->P5_drive_xg_mute, 190, 8);
    lv_obj_set_size(ui->P5_drive_xg_mute, 24, 24);
    lv_obj_add_flag(ui->P5_drive_xg_mute, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P5_drive_xg_mute, &_ic_mute_gray_RGB565A8_24x24);
    lv_image_set_pivot(ui->P5_drive_xg_mute, 50,50);
    lv_image_set_rotation(ui->P5_drive_xg_mute, 0);

    //Write style for P5_drive_xg_mute, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P5_drive_xg_mute, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P5_drive_xg_mute, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_xg_batt
    ui->P5_drive_xg_batt = lv_image_create(ui->P5_drive_xg_capsule);
    lv_obj_set_pos(ui->P5_drive_xg_batt, 234, 8);
    lv_obj_set_size(ui->P5_drive_xg_batt, 24, 24);
    lv_obj_add_flag(ui->P5_drive_xg_batt, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P5_drive_xg_batt, &_ic_batt_green_RGB565A8_24x24);
    lv_image_set_pivot(ui->P5_drive_xg_batt, 50,50);
    lv_image_set_rotation(ui->P5_drive_xg_batt, 0);

    //Write style for P5_drive_xg_batt, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P5_drive_xg_batt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P5_drive_xg_batt, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_xg_pct
    ui->P5_drive_xg_pct = lv_label_create(ui->P5_drive_xg_capsule);
    lv_obj_set_pos(ui->P5_drive_xg_pct, 258, 8);
    lv_obj_set_size(ui->P5_drive_xg_pct, 52, 24);
    lv_label_set_text(ui->P5_drive_xg_pct, "86%");
    lv_label_set_long_mode(ui->P5_drive_xg_pct, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_xg_pct, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_xg_pct, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_xg_pct, &lv_font_montserratMedium_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_xg_pct, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_xg_pct, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_lbl_time
    ui->P5_drive_lbl_time = lv_label_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_lbl_time, 1130, 12);
    lv_obj_set_size(ui->P5_drive_lbl_time, 120, 40);
    lv_label_set_text(ui->P5_drive_lbl_time, "10:24");
    lv_label_set_long_mode(ui->P5_drive_lbl_time, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_lbl_time, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_lbl_time, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_lbl_time, &lv_font_montserratMedium_36, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_lbl_time, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_lbl_time, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_lbl_title
    ui->P5_drive_lbl_title = lv_label_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_lbl_title, 24, 78);
    lv_obj_set_size(ui->P5_drive_lbl_title, 520, 30);
    lv_label_set_text(ui->P5_drive_lbl_title, "智能行车分析");
    lv_label_set_long_mode(ui->P5_drive_lbl_title, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_lbl_title, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_lbl_title, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_lbl_title, &lv_font_SourceHanSerifSC_Regular_22, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_lbl_title, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_lbl_title, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_card_state
    ui->P5_drive_card_state = lv_obj_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_card_state, 24, 120);
    lv_obj_set_size(ui->P5_drive_card_state, 596, 500);
    lv_obj_set_scrollbar_mode(ui->P5_drive_card_state, LV_SCROLLBAR_MODE_OFF);

    //Write style for P5_drive_card_state, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_card_state, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P5_drive_card_state, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P5_drive_card_state, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P5_drive_card_state, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_card_state, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_card_state, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P5_drive_card_state, lv_color_hex(0x181E27), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P5_drive_card_state, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_card_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_card_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_card_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_card_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_card_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_an_t
    ui->P5_drive_an_t = lv_label_create(ui->P5_drive_card_state);
    lv_obj_set_pos(ui->P5_drive_an_t, 28, 11);
    lv_obj_set_size(ui->P5_drive_an_t, 420, 27);
    lv_label_set_text(ui->P5_drive_an_t, "实时状态研判 · 行车数据模型");
    lv_label_set_long_mode(ui->P5_drive_an_t, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_an_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_an_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_an_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_an_t, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_an_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_an_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_an_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_an_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_an_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_an_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_an_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_an_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_an_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_an_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_an_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_an_state
    ui->P5_drive_an_state = lv_label_create(ui->P5_drive_card_state);
    lv_obj_set_pos(ui->P5_drive_an_state, 138, 121);
    lv_obj_set_size(ui->P5_drive_an_state, 320, 98);
    lv_label_set_text(ui->P5_drive_an_state, "状态正常");
    lv_label_set_long_mode(ui->P5_drive_an_state, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_an_state, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_an_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_an_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_an_state, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_an_state, &lv_font_SourceHanSerifSC_Regular_64, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_an_state, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_an_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_an_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_an_state, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_an_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_an_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_an_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_an_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_an_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_an_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_an_sub
    ui->P5_drive_an_sub = lv_label_create(ui->P5_drive_card_state);
    lv_obj_set_pos(ui->P5_drive_an_sub, 78, 227);
    lv_obj_set_size(ui->P5_drive_an_sub, 440, 27);
    lv_label_set_text(ui->P5_drive_an_sub, "未检测到缺氧 / 心率异常 / 疲劳风险");
    lv_label_set_long_mode(ui->P5_drive_an_sub, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_an_sub, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_an_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_an_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_an_sub, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_an_sub, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_an_sub, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_an_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_an_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_an_sub, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_an_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_an_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_an_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_an_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_an_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_an_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_an_c0
    ui->P5_drive_an_c0 = lv_obj_create(ui->P5_drive_card_state);
    lv_obj_set_pos(ui->P5_drive_an_c0, 32, 290);
    lv_obj_set_size(ui->P5_drive_an_c0, 120, 60);
    lv_obj_set_scrollbar_mode(ui->P5_drive_an_c0, LV_SCROLLBAR_MODE_OFF);

    //Write style for P5_drive_an_c0, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_an_c0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_an_c0, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_an_c0, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P5_drive_an_c0, lv_color_hex(0x1E2631), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P5_drive_an_c0, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_an_c0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_an_c0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_an_c0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_an_c0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_an_c0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_an_k0
    ui->P5_drive_an_k0 = lv_label_create(ui->P5_drive_an_c0);
    lv_obj_set_pos(ui->P5_drive_an_k0, 2, 11);
    lv_obj_set_size(ui->P5_drive_an_k0, 116, 23);
    lv_label_set_text(ui->P5_drive_an_k0, "缺氧风险");
    lv_label_set_long_mode(ui->P5_drive_an_k0, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_an_k0, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_an_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_an_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_an_k0, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_an_k0, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_an_k0, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_an_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_an_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_an_k0, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_an_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_an_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_an_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_an_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_an_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_an_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_an_v0
    ui->P5_drive_an_v0 = lv_label_create(ui->P5_drive_an_c0);
    lv_obj_set_pos(ui->P5_drive_an_v0, 2, 32);
    lv_obj_set_size(ui->P5_drive_an_v0, 116, 24);
    lv_label_set_text(ui->P5_drive_an_v0, "正常");
    lv_label_set_long_mode(ui->P5_drive_an_v0, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_an_v0, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_an_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_an_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_an_v0, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_an_v0, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_an_v0, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_an_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_an_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_an_v0, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_an_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_an_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_an_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_an_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_an_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_an_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_an_c1
    ui->P5_drive_an_c1 = lv_obj_create(ui->P5_drive_card_state);
    lv_obj_set_pos(ui->P5_drive_an_c1, 168, 290);
    lv_obj_set_size(ui->P5_drive_an_c1, 120, 60);
    lv_obj_set_scrollbar_mode(ui->P5_drive_an_c1, LV_SCROLLBAR_MODE_OFF);

    //Write style for P5_drive_an_c1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_an_c1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_an_c1, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_an_c1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P5_drive_an_c1, lv_color_hex(0x1E2631), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P5_drive_an_c1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_an_c1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_an_c1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_an_c1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_an_c1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_an_c1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_an_k1
    ui->P5_drive_an_k1 = lv_label_create(ui->P5_drive_an_c1);
    lv_obj_set_pos(ui->P5_drive_an_k1, 2, 11);
    lv_obj_set_size(ui->P5_drive_an_k1, 116, 23);
    lv_label_set_text(ui->P5_drive_an_k1, "心率异常");
    lv_label_set_long_mode(ui->P5_drive_an_k1, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_an_k1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_an_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_an_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_an_k1, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_an_k1, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_an_k1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_an_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_an_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_an_k1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_an_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_an_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_an_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_an_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_an_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_an_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_an_v1
    ui->P5_drive_an_v1 = lv_label_create(ui->P5_drive_an_c1);
    lv_obj_set_pos(ui->P5_drive_an_v1, 2, 32);
    lv_obj_set_size(ui->P5_drive_an_v1, 116, 24);
    lv_label_set_text(ui->P5_drive_an_v1, "正常");
    lv_label_set_long_mode(ui->P5_drive_an_v1, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_an_v1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_an_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_an_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_an_v1, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_an_v1, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_an_v1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_an_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_an_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_an_v1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_an_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_an_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_an_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_an_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_an_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_an_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_an_c2
    ui->P5_drive_an_c2 = lv_obj_create(ui->P5_drive_card_state);
    lv_obj_set_pos(ui->P5_drive_an_c2, 304, 290);
    lv_obj_set_size(ui->P5_drive_an_c2, 120, 60);
    lv_obj_set_scrollbar_mode(ui->P5_drive_an_c2, LV_SCROLLBAR_MODE_OFF);

    //Write style for P5_drive_an_c2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_an_c2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_an_c2, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_an_c2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P5_drive_an_c2, lv_color_hex(0x1E2631), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P5_drive_an_c2, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_an_c2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_an_c2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_an_c2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_an_c2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_an_c2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_an_k2
    ui->P5_drive_an_k2 = lv_label_create(ui->P5_drive_an_c2);
    lv_obj_set_pos(ui->P5_drive_an_k2, 2, 11);
    lv_obj_set_size(ui->P5_drive_an_k2, 116, 23);
    lv_label_set_text(ui->P5_drive_an_k2, "身体疲惫");
    lv_label_set_long_mode(ui->P5_drive_an_k2, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_an_k2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_an_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_an_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_an_k2, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_an_k2, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_an_k2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_an_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_an_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_an_k2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_an_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_an_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_an_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_an_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_an_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_an_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_an_v2
    ui->P5_drive_an_v2 = lv_label_create(ui->P5_drive_an_c2);
    lv_obj_set_pos(ui->P5_drive_an_v2, 2, 32);
    lv_obj_set_size(ui->P5_drive_an_v2, 116, 24);
    lv_label_set_text(ui->P5_drive_an_v2, "正常");
    lv_label_set_long_mode(ui->P5_drive_an_v2, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_an_v2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_an_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_an_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_an_v2, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_an_v2, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_an_v2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_an_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_an_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_an_v2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_an_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_an_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_an_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_an_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_an_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_an_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_an_c3
    ui->P5_drive_an_c3 = lv_obj_create(ui->P5_drive_card_state);
    lv_obj_set_pos(ui->P5_drive_an_c3, 440, 290);
    lv_obj_set_size(ui->P5_drive_an_c3, 120, 60);
    lv_obj_set_scrollbar_mode(ui->P5_drive_an_c3, LV_SCROLLBAR_MODE_OFF);

    //Write style for P5_drive_an_c3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_an_c3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_an_c3, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_an_c3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P5_drive_an_c3, lv_color_hex(0x1E2631), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P5_drive_an_c3, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_an_c3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_an_c3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_an_c3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_an_c3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_an_c3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_an_k3
    ui->P5_drive_an_k3 = lv_label_create(ui->P5_drive_an_c3);
    lv_obj_set_pos(ui->P5_drive_an_k3, 2, 11);
    lv_obj_set_size(ui->P5_drive_an_k3, 116, 23);
    lv_label_set_text(ui->P5_drive_an_k3, "精力不足");
    lv_label_set_long_mode(ui->P5_drive_an_k3, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_an_k3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_an_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_an_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_an_k3, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_an_k3, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_an_k3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_an_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_an_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_an_k3, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_an_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_an_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_an_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_an_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_an_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_an_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_an_v3
    ui->P5_drive_an_v3 = lv_label_create(ui->P5_drive_an_c3);
    lv_obj_set_pos(ui->P5_drive_an_v3, 2, 32);
    lv_obj_set_size(ui->P5_drive_an_v3, 116, 24);
    lv_label_set_text(ui->P5_drive_an_v3, "注意");
    lv_label_set_long_mode(ui->P5_drive_an_v3, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_an_v3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_an_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_an_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_an_v3, lv_color_hex(0xFFB22C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_an_v3, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_an_v3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_an_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_an_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_an_v3, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_an_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_an_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_an_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_an_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_an_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_an_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_card_trend
    ui->P5_drive_card_trend = lv_obj_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_card_trend, 644, 120);
    lv_obj_set_size(ui->P5_drive_card_trend, 612, 250);
    lv_obj_set_scrollbar_mode(ui->P5_drive_card_trend, LV_SCROLLBAR_MODE_OFF);

    //Write style for P5_drive_card_trend, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_card_trend, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P5_drive_card_trend, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P5_drive_card_trend, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P5_drive_card_trend, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_card_trend, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_card_trend, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P5_drive_card_trend, lv_color_hex(0x181E27), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P5_drive_card_trend, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_card_trend, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_card_trend, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_card_trend, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_card_trend, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_card_trend, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_tr_t
    ui->P5_drive_tr_t = lv_label_create(ui->P5_drive_card_trend);
    lv_obj_set_pos(ui->P5_drive_tr_t, 28, 11);
    lv_obj_set_size(ui->P5_drive_tr_t, 420, 27);
    lv_label_set_text(ui->P5_drive_tr_t, "近 10 分钟心率走势");
    lv_label_set_long_mode(ui->P5_drive_tr_t, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_tr_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_tr_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_tr_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_tr_t, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_tr_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_tr_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_tr_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_tr_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_tr_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_tr_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_tr_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_tr_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_tr_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_tr_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_tr_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_tr_avg
    ui->P5_drive_tr_avg = lv_label_create(ui->P5_drive_card_trend);
    lv_obj_set_pos(ui->P5_drive_tr_avg, 408, 12);
    lv_obj_set_size(ui->P5_drive_tr_avg, 200, 24);
    lv_label_set_text(ui->P5_drive_tr_avg, "均值 74 bpm");
    lv_label_set_long_mode(ui->P5_drive_tr_avg, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_tr_avg, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_tr_avg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_tr_avg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_tr_avg, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_tr_avg, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_tr_avg, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_tr_avg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_tr_avg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_tr_avg, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_tr_avg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_tr_avg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_tr_avg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_tr_avg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_tr_avg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_tr_avg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_tr_img
    ui->P5_drive_tr_img = lv_image_create(ui->P5_drive_card_trend);
    lv_obj_set_pos(ui->P5_drive_tr_img, 28, 60);
    lv_obj_set_size(ui->P5_drive_tr_img, 540, 130);
    lv_obj_add_flag(ui->P5_drive_tr_img, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P5_drive_tr_img, &_trend_hr_540x130_RGB565A8_540x130);
    lv_image_set_pivot(ui->P5_drive_tr_img, 50,50);
    lv_image_set_rotation(ui->P5_drive_tr_img, 0);

    //Write style for P5_drive_tr_img, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P5_drive_tr_img, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P5_drive_tr_img, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_tr_hi
    ui->P5_drive_tr_hi = lv_label_create(ui->P5_drive_card_trend);
    lv_obj_set_pos(ui->P5_drive_tr_hi, 414, 59);
    lv_obj_set_size(ui->P5_drive_tr_hi, 140, 23);
    lv_label_set_text(ui->P5_drive_tr_hi, "上限 120");
    lv_label_set_long_mode(ui->P5_drive_tr_hi, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_tr_hi, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_tr_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_tr_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_tr_hi, lv_color_hex(0xFF4757), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_tr_hi, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_tr_hi, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_tr_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_tr_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_tr_hi, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_tr_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_tr_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_tr_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_tr_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_tr_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_tr_hi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_tr_lo
    ui->P5_drive_tr_lo = lv_label_create(ui->P5_drive_card_trend);
    lv_obj_set_pos(ui->P5_drive_tr_lo, 414, 165);
    lv_obj_set_size(ui->P5_drive_tr_lo, 140, 23);
    lv_label_set_text(ui->P5_drive_tr_lo, "下限 50");
    lv_label_set_long_mode(ui->P5_drive_tr_lo, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_tr_lo, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_tr_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_tr_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_tr_lo, lv_color_hex(0xFF4757), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_tr_lo, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_tr_lo, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_tr_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_tr_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_tr_lo, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_tr_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_tr_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_tr_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_tr_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_tr_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_tr_lo, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_card_scene
    ui->P5_drive_card_scene = lv_obj_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_card_scene, 644, 388);
    lv_obj_set_size(ui->P5_drive_card_scene, 612, 232);
    lv_obj_set_scrollbar_mode(ui->P5_drive_card_scene, LV_SCROLLBAR_MODE_OFF);

    //Write style for P5_drive_card_scene, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_card_scene, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P5_drive_card_scene, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P5_drive_card_scene, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P5_drive_card_scene, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_card_scene, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_card_scene, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P5_drive_card_scene, lv_color_hex(0x181E27), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P5_drive_card_scene, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_card_scene, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_card_scene, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_card_scene, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_card_scene, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_card_scene, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_sc_t
    ui->P5_drive_sc_t = lv_label_create(ui->P5_drive_card_scene);
    lv_obj_set_pos(ui->P5_drive_sc_t, 28, 11);
    lv_obj_set_size(ui->P5_drive_sc_t, 420, 27);
    lv_label_set_text(ui->P5_drive_sc_t, "行车场景模型");
    lv_label_set_long_mode(ui->P5_drive_sc_t, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_sc_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_sc_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_sc_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_sc_t, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_sc_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_sc_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_sc_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_sc_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_sc_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_sc_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_sc_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_sc_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_sc_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_sc_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_sc_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_sc_0
    ui->P5_drive_sc_0 = lv_obj_create(ui->P5_drive_card_scene);
    lv_obj_set_pos(ui->P5_drive_sc_0, 28, 50);
    lv_obj_set_size(ui->P5_drive_sc_0, 126, 38);
    lv_obj_set_scrollbar_mode(ui->P5_drive_sc_0, LV_SCROLLBAR_MODE_OFF);

    //Write style for P5_drive_sc_0, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_sc_0, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P5_drive_sc_0, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P5_drive_sc_0, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P5_drive_sc_0, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_sc_0, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_sc_0, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P5_drive_sc_0, lv_color_hex(0x172C2F), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P5_drive_sc_0, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_sc_0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_sc_0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_sc_0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_sc_0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_sc_0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_sc_t0
    ui->P5_drive_sc_t0 = lv_label_create(ui->P5_drive_sc_0);
    lv_obj_set_pos(ui->P5_drive_sc_t0, 2, 8);
    lv_obj_set_size(ui->P5_drive_sc_t0, 122, 23);
    lv_label_set_text(ui->P5_drive_sc_t0, "高速巡航");
    lv_label_set_long_mode(ui->P5_drive_sc_t0, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_sc_t0, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_sc_t0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_sc_t0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_sc_t0, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_sc_t0, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_sc_t0, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_sc_t0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_sc_t0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_sc_t0, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_sc_t0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_sc_t0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_sc_t0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_sc_t0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_sc_t0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_sc_t0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_sc_1
    ui->P5_drive_sc_1 = lv_obj_create(ui->P5_drive_card_scene);
    lv_obj_set_pos(ui->P5_drive_sc_1, 170, 50);
    lv_obj_set_size(ui->P5_drive_sc_1, 126, 38);
    lv_obj_set_scrollbar_mode(ui->P5_drive_sc_1, LV_SCROLLBAR_MODE_OFF);

    //Write style for P5_drive_sc_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_sc_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_sc_1, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_sc_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P5_drive_sc_1, lv_color_hex(0x1E2631), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P5_drive_sc_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_sc_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_sc_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_sc_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_sc_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_sc_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_sc_t1
    ui->P5_drive_sc_t1 = lv_label_create(ui->P5_drive_sc_1);
    lv_obj_set_pos(ui->P5_drive_sc_t1, 2, 8);
    lv_obj_set_size(ui->P5_drive_sc_t1, 122, 23);
    lv_label_set_text(ui->P5_drive_sc_t1, "密闭车厢");
    lv_label_set_long_mode(ui->P5_drive_sc_t1, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_sc_t1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_sc_t1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_sc_t1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_sc_t1, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_sc_t1, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_sc_t1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_sc_t1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_sc_t1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_sc_t1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_sc_t1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_sc_t1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_sc_t1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_sc_t1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_sc_t1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_sc_t1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_sc_2
    ui->P5_drive_sc_2 = lv_obj_create(ui->P5_drive_card_scene);
    lv_obj_set_pos(ui->P5_drive_sc_2, 312, 50);
    lv_obj_set_size(ui->P5_drive_sc_2, 126, 38);
    lv_obj_set_scrollbar_mode(ui->P5_drive_sc_2, LV_SCROLLBAR_MODE_OFF);

    //Write style for P5_drive_sc_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_sc_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_sc_2, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_sc_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P5_drive_sc_2, lv_color_hex(0x1E2631), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P5_drive_sc_2, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_sc_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_sc_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_sc_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_sc_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_sc_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_sc_t2
    ui->P5_drive_sc_t2 = lv_label_create(ui->P5_drive_sc_2);
    lv_obj_set_pos(ui->P5_drive_sc_t2, 2, 8);
    lv_obj_set_size(ui->P5_drive_sc_t2, 122, 23);
    lv_label_set_text(ui->P5_drive_sc_t2, "长途驾驶");
    lv_label_set_long_mode(ui->P5_drive_sc_t2, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_sc_t2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_sc_t2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_sc_t2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_sc_t2, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_sc_t2, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_sc_t2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_sc_t2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_sc_t2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_sc_t2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_sc_t2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_sc_t2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_sc_t2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_sc_t2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_sc_t2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_sc_t2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_sc_3
    ui->P5_drive_sc_3 = lv_obj_create(ui->P5_drive_card_scene);
    lv_obj_set_pos(ui->P5_drive_sc_3, 454, 50);
    lv_obj_set_size(ui->P5_drive_sc_3, 126, 38);
    lv_obj_set_scrollbar_mode(ui->P5_drive_sc_3, LV_SCROLLBAR_MODE_OFF);

    //Write style for P5_drive_sc_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_sc_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_sc_3, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_sc_3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P5_drive_sc_3, lv_color_hex(0x1E2631), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P5_drive_sc_3, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_sc_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_sc_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_sc_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_sc_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_sc_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_sc_t3
    ui->P5_drive_sc_t3 = lv_label_create(ui->P5_drive_sc_3);
    lv_obj_set_pos(ui->P5_drive_sc_t3, 2, 8);
    lv_obj_set_size(ui->P5_drive_sc_t3, 122, 23);
    lv_label_set_text(ui->P5_drive_sc_t3, "城市通勤");
    lv_label_set_long_mode(ui->P5_drive_sc_t3, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_sc_t3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_sc_t3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_sc_t3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_sc_t3, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_sc_t3, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_sc_t3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_sc_t3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_sc_t3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_sc_t3, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_sc_t3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_sc_t3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_sc_t3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_sc_t3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_sc_t3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_sc_t3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_sc_cur
    ui->P5_drive_sc_cur = lv_label_create(ui->P5_drive_card_scene);
    lv_obj_set_pos(ui->P5_drive_sc_cur, 28, 121);
    lv_obj_set_size(ui->P5_drive_sc_cur, 460, 23);
    lv_label_set_text(ui->P5_drive_sc_cur, "当前判定标准：高速巡航 · 连续驾驶 1h 42min");
    lv_label_set_long_mode(ui->P5_drive_sc_cur, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_sc_cur, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_sc_cur, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_sc_cur, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_sc_cur, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_sc_cur, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_sc_cur, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_sc_cur, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_sc_cur, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_sc_cur, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_sc_cur, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_sc_cur, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_sc_cur, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_sc_cur, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_sc_cur, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_sc_cur, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_sc_adv
    ui->P5_drive_sc_adv = lv_label_create(ui->P5_drive_card_scene);
    lv_obj_set_pos(ui->P5_drive_sc_adv, 28, 149);
    lv_obj_set_size(ui->P5_drive_sc_adv, 460, 23);
    lv_label_set_text(ui->P5_drive_sc_adv, "建议：每 2 小时进入服务区休息，保持舱内通风");
    lv_label_set_long_mode(ui->P5_drive_sc_adv, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_sc_adv, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_sc_adv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_sc_adv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_sc_adv, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_sc_adv, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_sc_adv, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_sc_adv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_sc_adv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_sc_adv, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_sc_adv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_sc_adv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_sc_adv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_sc_adv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_sc_adv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_sc_adv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_nav_bg
    ui->P5_drive_nav_bg = lv_obj_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_nav_bg, 0, 632);
    lv_obj_set_size(ui->P5_drive_nav_bg, 1280, 88);
    lv_obj_set_scrollbar_mode(ui->P5_drive_nav_bg, LV_SCROLLBAR_MODE_OFF);

    //Write style for P5_drive_nav_bg, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_nav_bg, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P5_drive_nav_bg, lv_color_hex(0x12171E), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P5_drive_nav_bg, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_nav_sep
    ui->P5_drive_nav_sep = lv_obj_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_nav_sep, 0, 632);
    lv_obj_set_size(ui->P5_drive_nav_sep, 1280, 1);
    lv_obj_set_scrollbar_mode(ui->P5_drive_nav_sep, LV_SCROLLBAR_MODE_OFF);

    //Write style for P5_drive_nav_sep, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_nav_sep, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P5_drive_nav_sep, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P5_drive_nav_sep, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_ic_nav_overview
    ui->P5_drive_ic_nav_overview = lv_image_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_ic_nav_overview, 75, 650);
    lv_obj_set_size(ui->P5_drive_ic_nav_overview, 32, 32);
    lv_obj_add_flag(ui->P5_drive_ic_nav_overview, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P5_drive_ic_nav_overview, &_ic_home_teal_RGB565A8_32x32);
    lv_image_set_pivot(ui->P5_drive_ic_nav_overview, 50,50);
    lv_image_set_rotation(ui->P5_drive_ic_nav_overview, 0);

    //Write style for P5_drive_ic_nav_overview, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P5_drive_ic_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P5_drive_ic_nav_overview, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_lbl_nav_overview
    ui->P5_drive_lbl_nav_overview = lv_label_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_lbl_nav_overview, 31, 689);
    lv_obj_set_size(ui->P5_drive_lbl_nav_overview, 120, 22);
    lv_label_set_text(ui->P5_drive_lbl_nav_overview, "总览");
    lv_label_set_long_mode(ui->P5_drive_lbl_nav_overview, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_lbl_nav_overview, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_lbl_nav_overview, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_lbl_nav_overview, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_lbl_nav_overview, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_lbl_nav_overview, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_ic_nav_wired
    ui->P5_drive_ic_nav_wired = lv_image_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_ic_nav_wired, 258, 650);
    lv_obj_set_size(ui->P5_drive_ic_nav_wired, 32, 32);
    lv_obj_add_flag(ui->P5_drive_ic_nav_wired, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P5_drive_ic_nav_wired, &_ic_usb_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P5_drive_ic_nav_wired, 50,50);
    lv_image_set_rotation(ui->P5_drive_ic_nav_wired, 0);

    //Write style for P5_drive_ic_nav_wired, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P5_drive_ic_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P5_drive_ic_nav_wired, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_lbl_nav_wired
    ui->P5_drive_lbl_nav_wired = lv_label_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_lbl_nav_wired, 214, 689);
    lv_obj_set_size(ui->P5_drive_lbl_nav_wired, 120, 22);
    lv_label_set_text(ui->P5_drive_lbl_nav_wired, "有线体征");
    lv_label_set_long_mode(ui->P5_drive_lbl_nav_wired, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_lbl_nav_wired, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_lbl_nav_wired, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_lbl_nav_wired, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_lbl_nav_wired, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_lbl_nav_wired, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_ic_nav_wless
    ui->P5_drive_ic_nav_wless = lv_image_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_ic_nav_wless, 441, 650);
    lv_obj_set_size(ui->P5_drive_ic_nav_wless, 32, 32);
    lv_obj_add_flag(ui->P5_drive_ic_nav_wless, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P5_drive_ic_nav_wless, &_ic_wifi_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P5_drive_ic_nav_wless, 50,50);
    lv_image_set_rotation(ui->P5_drive_ic_nav_wless, 0);

    //Write style for P5_drive_ic_nav_wless, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P5_drive_ic_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P5_drive_ic_nav_wless, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_lbl_nav_wless
    ui->P5_drive_lbl_nav_wless = lv_label_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_lbl_nav_wless, 397, 689);
    lv_obj_set_size(ui->P5_drive_lbl_nav_wless, 120, 22);
    lv_label_set_text(ui->P5_drive_lbl_nav_wless, "无线体征");
    lv_label_set_long_mode(ui->P5_drive_lbl_nav_wless, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_lbl_nav_wless, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_lbl_nav_wless, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_lbl_nav_wless, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_lbl_nav_wless, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_lbl_nav_wless, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_ic_nav_env
    ui->P5_drive_ic_nav_env = lv_image_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_ic_nav_env, 624, 650);
    lv_obj_set_size(ui->P5_drive_ic_nav_env, 32, 32);
    lv_obj_add_flag(ui->P5_drive_ic_nav_env, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P5_drive_ic_nav_env, &_ic_co2_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P5_drive_ic_nav_env, 50,50);
    lv_image_set_rotation(ui->P5_drive_ic_nav_env, 0);

    //Write style for P5_drive_ic_nav_env, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P5_drive_ic_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P5_drive_ic_nav_env, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_lbl_nav_env
    ui->P5_drive_lbl_nav_env = lv_label_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_lbl_nav_env, 580, 689);
    lv_obj_set_size(ui->P5_drive_lbl_nav_env, 120, 22);
    lv_label_set_text(ui->P5_drive_lbl_nav_env, "舱内环境");
    lv_label_set_long_mode(ui->P5_drive_lbl_nav_env, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_lbl_nav_env, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_lbl_nav_env, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_lbl_nav_env, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_lbl_nav_env, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_lbl_nav_env, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_nav_pill
    ui->P5_drive_nav_pill = lv_obj_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_nav_pill, 756, 642);
    lv_obj_set_size(ui->P5_drive_nav_pill, 132, 68);
    lv_obj_set_scrollbar_mode(ui->P5_drive_nav_pill, LV_SCROLLBAR_MODE_OFF);

    //Write style for P5_drive_nav_pill, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_nav_pill, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_nav_pill, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P5_drive_nav_pill, lv_color_hex(0x172C2F), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P5_drive_nav_pill, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_nav_ind
    ui->P5_drive_nav_ind = lv_obj_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_nav_ind, 792, 632);
    lv_obj_set_size(ui->P5_drive_nav_ind, 60, 3);
    lv_obj_set_scrollbar_mode(ui->P5_drive_nav_ind, LV_SCROLLBAR_MODE_OFF);

    //Write style for P5_drive_nav_ind, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_nav_ind, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P5_drive_nav_ind, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P5_drive_nav_ind, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_ic_nav_drive
    ui->P5_drive_ic_nav_drive = lv_image_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_ic_nav_drive, 806, 650);
    lv_obj_set_size(ui->P5_drive_ic_nav_drive, 32, 32);
    lv_obj_add_flag(ui->P5_drive_ic_nav_drive, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P5_drive_ic_nav_drive, &_ic_brain_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P5_drive_ic_nav_drive, 50,50);
    lv_image_set_rotation(ui->P5_drive_ic_nav_drive, 0);

    //Write style for P5_drive_ic_nav_drive, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P5_drive_ic_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P5_drive_ic_nav_drive, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_lbl_nav_drive
    ui->P5_drive_lbl_nav_drive = lv_label_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_lbl_nav_drive, 762, 689);
    lv_obj_set_size(ui->P5_drive_lbl_nav_drive, 120, 22);
    lv_label_set_text(ui->P5_drive_lbl_nav_drive, "行车分析");
    lv_label_set_long_mode(ui->P5_drive_lbl_nav_drive, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_lbl_nav_drive, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_lbl_nav_drive, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_lbl_nav_drive, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_lbl_nav_drive, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_lbl_nav_drive, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_ic_nav_alarm
    ui->P5_drive_ic_nav_alarm = lv_image_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_ic_nav_alarm, 989, 650);
    lv_obj_set_size(ui->P5_drive_ic_nav_alarm, 32, 32);
    lv_obj_add_flag(ui->P5_drive_ic_nav_alarm, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P5_drive_ic_nav_alarm, &_ic_bell_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P5_drive_ic_nav_alarm, 50,50);
    lv_image_set_rotation(ui->P5_drive_ic_nav_alarm, 0);

    //Write style for P5_drive_ic_nav_alarm, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P5_drive_ic_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P5_drive_ic_nav_alarm, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_lbl_nav_alarm
    ui->P5_drive_lbl_nav_alarm = lv_label_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_lbl_nav_alarm, 945, 689);
    lv_obj_set_size(ui->P5_drive_lbl_nav_alarm, 120, 22);
    lv_label_set_text(ui->P5_drive_lbl_nav_alarm, "智能预警");
    lv_label_set_long_mode(ui->P5_drive_lbl_nav_alarm, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_lbl_nav_alarm, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_lbl_nav_alarm, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_lbl_nav_alarm, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_lbl_nav_alarm, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_lbl_nav_alarm, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_ic_nav_setting
    ui->P5_drive_ic_nav_setting = lv_image_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_ic_nav_setting, 1172, 650);
    lv_obj_set_size(ui->P5_drive_ic_nav_setting, 32, 32);
    lv_obj_add_flag(ui->P5_drive_ic_nav_setting, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P5_drive_ic_nav_setting, &_ic_sliders_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P5_drive_ic_nav_setting, 50,50);
    lv_image_set_rotation(ui->P5_drive_ic_nav_setting, 0);

    //Write style for P5_drive_ic_nav_setting, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P5_drive_ic_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P5_drive_ic_nav_setting, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P5_drive_lbl_nav_setting
    ui->P5_drive_lbl_nav_setting = lv_label_create(ui->P5_drive);
    lv_obj_set_pos(ui->P5_drive_lbl_nav_setting, 1128, 689);
    lv_obj_set_size(ui->P5_drive_lbl_nav_setting, 120, 22);
    lv_label_set_text(ui->P5_drive_lbl_nav_setting, "设置");
    lv_label_set_long_mode(ui->P5_drive_lbl_nav_setting, LV_LABEL_LONG_WRAP);

    //Write style for P5_drive_lbl_nav_setting, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P5_drive_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P5_drive_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P5_drive_lbl_nav_setting, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P5_drive_lbl_nav_setting, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P5_drive_lbl_nav_setting, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P5_drive_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P5_drive_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P5_drive_lbl_nav_setting, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P5_drive_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P5_drive_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P5_drive_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P5_drive_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P5_drive_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P5_drive_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of P5_drive.


    //Update current screen layout.
    lv_obj_update_layout(ui->P5_drive);

}
