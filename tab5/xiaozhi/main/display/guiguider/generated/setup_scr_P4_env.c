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



void setup_scr_P4_env(lv_ui *ui)
{
    //Write codes P4_env
    /* 小智融合：根对象必须在创建时挂到宿主容器，不能再当独立 screen。 */
    ui->P4_env = lv_obj_create(gg_get_host_parent());
    lv_obj_set_size(ui->P4_env, 1280, 720);
    lv_obj_set_scrollbar_mode(ui->P4_env, LV_SCROLLBAR_MODE_OFF);

    //Write style for P4_env, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P4_env, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P4_env, lv_color_hex(0x0D1117), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P4_env, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_hdr_bg
    ui->P4_env_hdr_bg = lv_obj_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_hdr_bg, 0, 0);
    lv_obj_set_size(ui->P4_env_hdr_bg, 1280, 64);
    lv_obj_set_scrollbar_mode(ui->P4_env_hdr_bg, LV_SCROLLBAR_MODE_OFF);

    //Write style for P4_env_hdr_bg, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_hdr_bg, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P4_env_hdr_bg, lv_color_hex(0x12171E), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P4_env_hdr_bg, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_hdr_sep
    ui->P4_env_hdr_sep = lv_obj_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_hdr_sep, 0, 63);
    lv_obj_set_size(ui->P4_env_hdr_sep, 1280, 1);
    lv_obj_set_scrollbar_mode(ui->P4_env_hdr_sep, LV_SCROLLBAR_MODE_OFF);

    //Write style for P4_env_hdr_sep, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_hdr_sep, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P4_env_hdr_sep, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P4_env_hdr_sep, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_lbl_brand
    ui->P4_env_lbl_brand = lv_label_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_lbl_brand, 28, 18);
    lv_obj_set_size(ui->P4_env_lbl_brand, 180, 28);
    lv_label_set_text(ui->P4_env_lbl_brand, "cabin-vital");
    lv_label_set_long_mode(ui->P4_env_lbl_brand, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_lbl_brand, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_lbl_brand, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_lbl_brand, &lv_font_montserratMedium_24, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_lbl_brand, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_lbl_brand, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_lbl_sub
    ui->P4_env_lbl_sub = lv_label_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_lbl_sub, 176, 22);
    lv_obj_set_size(ui->P4_env_lbl_sub, 260, 24);
    lv_label_set_text(ui->P4_env_lbl_sub, "座舱生命体征监护主机");
    lv_label_set_long_mode(ui->P4_env_lbl_sub, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_lbl_sub, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_lbl_sub, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_lbl_sub, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_lbl_sub, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_lbl_sub, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_xg_capsule
    ui->P4_env_xg_capsule = lv_obj_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_xg_capsule, 810, 12);
    lv_obj_set_size(ui->P4_env_xg_capsule, 320, 40);
    lv_obj_set_scrollbar_mode(ui->P4_env_xg_capsule, LV_SCROLLBAR_MODE_OFF);

    //Write style for P4_env_xg_capsule, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_xg_capsule, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P4_env_xg_capsule, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P4_env_xg_capsule, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P4_env_xg_capsule, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_xg_capsule, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_xg_capsule, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P4_env_xg_capsule, lv_color_hex(0x141C22), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P4_env_xg_capsule, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_xg_dot
    ui->P4_env_xg_dot = lv_obj_create(ui->P4_env_xg_capsule);
    lv_obj_set_pos(ui->P4_env_xg_dot, 14, 14);
    lv_obj_set_size(ui->P4_env_xg_dot, 12, 12);
    lv_obj_set_scrollbar_mode(ui->P4_env_xg_dot, LV_SCROLLBAR_MODE_OFF);

    //Write style for P4_env_xg_dot, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_xg_dot, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_xg_dot, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P4_env_xg_dot, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P4_env_xg_dot, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_xg_state
    ui->P4_env_xg_state = lv_label_create(ui->P4_env_xg_capsule);
    lv_obj_set_pos(ui->P4_env_xg_state, 34, 8);
    lv_obj_set_size(ui->P4_env_xg_state, 140, 24);
    lv_label_set_text(ui->P4_env_xg_state, "小智 · 待命");
    lv_label_set_long_mode(ui->P4_env_xg_state, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_xg_state, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_xg_state, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_xg_state, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_xg_state, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_xg_state, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_xg_wifi
    ui->P4_env_xg_wifi = lv_image_create(ui->P4_env_xg_capsule);
    lv_obj_set_pos(ui->P4_env_xg_wifi, 154, 8);
    lv_obj_set_size(ui->P4_env_xg_wifi, 24, 24);
    lv_obj_add_flag(ui->P4_env_xg_wifi, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P4_env_xg_wifi, &_ic_wifi_green_RGB565A8_24x24);
    lv_image_set_pivot(ui->P4_env_xg_wifi, 50,50);
    lv_image_set_rotation(ui->P4_env_xg_wifi, 0);

    //Write style for P4_env_xg_wifi, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P4_env_xg_wifi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P4_env_xg_wifi, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_xg_mute
    ui->P4_env_xg_mute = lv_image_create(ui->P4_env_xg_capsule);
    lv_obj_set_pos(ui->P4_env_xg_mute, 190, 8);
    lv_obj_set_size(ui->P4_env_xg_mute, 24, 24);
    lv_obj_add_flag(ui->P4_env_xg_mute, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P4_env_xg_mute, &_ic_mute_gray_RGB565A8_24x24);
    lv_image_set_pivot(ui->P4_env_xg_mute, 50,50);
    lv_image_set_rotation(ui->P4_env_xg_mute, 0);

    //Write style for P4_env_xg_mute, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P4_env_xg_mute, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P4_env_xg_mute, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_xg_batt
    ui->P4_env_xg_batt = lv_image_create(ui->P4_env_xg_capsule);
    lv_obj_set_pos(ui->P4_env_xg_batt, 234, 8);
    lv_obj_set_size(ui->P4_env_xg_batt, 24, 24);
    lv_obj_add_flag(ui->P4_env_xg_batt, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P4_env_xg_batt, &_ic_batt_green_RGB565A8_24x24);
    lv_image_set_pivot(ui->P4_env_xg_batt, 50,50);
    lv_image_set_rotation(ui->P4_env_xg_batt, 0);

    //Write style for P4_env_xg_batt, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P4_env_xg_batt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P4_env_xg_batt, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_xg_pct
    ui->P4_env_xg_pct = lv_label_create(ui->P4_env_xg_capsule);
    lv_obj_set_pos(ui->P4_env_xg_pct, 258, 8);
    lv_obj_set_size(ui->P4_env_xg_pct, 52, 24);
    lv_label_set_text(ui->P4_env_xg_pct, "86%");
    lv_label_set_long_mode(ui->P4_env_xg_pct, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_xg_pct, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_xg_pct, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_xg_pct, &lv_font_montserratMedium_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_xg_pct, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_xg_pct, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_lbl_time
    ui->P4_env_lbl_time = lv_label_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_lbl_time, 1130, 12);
    lv_obj_set_size(ui->P4_env_lbl_time, 120, 40);
    lv_label_set_text(ui->P4_env_lbl_time, "10:24");
    lv_label_set_long_mode(ui->P4_env_lbl_time, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_lbl_time, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_lbl_time, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_lbl_time, &lv_font_montserratMedium_36, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_lbl_time, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_lbl_time, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_lbl_title
    ui->P4_env_lbl_title = lv_label_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_lbl_title, 24, 78);
    lv_obj_set_size(ui->P4_env_lbl_title, 520, 30);
    lv_label_set_text(ui->P4_env_lbl_title, "舱内环境监测");
    lv_label_set_long_mode(ui->P4_env_lbl_title, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_lbl_title, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_lbl_title, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_lbl_title, &lv_font_SourceHanSerifSC_Regular_22, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_lbl_title, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_lbl_title, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_card_co2
    ui->P4_env_card_co2 = lv_obj_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_card_co2, 24, 120);
    lv_obj_set_size(ui->P4_env_card_co2, 476, 500);
    lv_obj_set_scrollbar_mode(ui->P4_env_card_co2, LV_SCROLLBAR_MODE_OFF);

    //Write style for P4_env_card_co2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_card_co2, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P4_env_card_co2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P4_env_card_co2, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P4_env_card_co2, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_card_co2, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_card_co2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P4_env_card_co2, lv_color_hex(0x181E27), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P4_env_card_co2, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_card_co2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_card_co2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_card_co2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_card_co2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_card_co2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_co2_t
    ui->P4_env_co2_t = lv_label_create(ui->P4_env_card_co2);
    lv_obj_set_pos(ui->P4_env_co2_t, 28, 11);
    lv_obj_set_size(ui->P4_env_co2_t, 380, 27);
    lv_label_set_text(ui->P4_env_co2_t, "CO2 浓度 · Unit CO2 (SCD40)");
    lv_label_set_long_mode(ui->P4_env_co2_t, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_co2_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_co2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_co2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_co2_t, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_co2_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_co2_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_co2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_co2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_co2_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_co2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_co2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_co2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_co2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_co2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_co2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_co2_arc
    ui->P4_env_co2_arc = lv_arc_create(ui->P4_env_card_co2);
    lv_obj_set_pos(ui->P4_env_co2_arc, 108, 80);
    lv_obj_set_size(ui->P4_env_co2_arc, 260, 260);
    lv_arc_set_mode(ui->P4_env_co2_arc, LV_ARC_MODE_NORMAL);
    lv_arc_set_range(ui->P4_env_co2_arc, 0, 100);
    lv_arc_set_bg_angles(ui->P4_env_co2_arc, 135, 45);
    lv_arc_set_value(ui->P4_env_co2_arc, 56);
    lv_arc_set_rotation(ui->P4_env_co2_arc, 0);

    //Write style for P4_env_co2_arc, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P4_env_co2_arc, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->P4_env_co2_arc, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_width(ui->P4_env_co2_arc, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_opa(ui->P4_env_co2_arc, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_color(ui->P4_env_co2_arc, lv_color_hex(0x2D3744), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_rounded(ui->P4_env_co2_arc, true, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_co2_arc, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_co2_arc, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_co2_arc, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_co2_arc, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_co2_arc, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_co2_arc, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for P4_env_co2_arc, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_arc_width(ui->P4_env_co2_arc, 14, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_opa(ui->P4_env_co2_arc, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_color(ui->P4_env_co2_arc, lv_color_hex(0xFFB22C), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_rounded(ui->P4_env_co2_arc, true, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for P4_env_co2_arc, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P4_env_co2_arc, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui->P4_env_co2_arc, 0, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes P4_env_co2_v
    ui->P4_env_co2_v = lv_label_create(ui->P4_env_card_co2);
    lv_obj_set_pos(ui->P4_env_co2_v, 148, 156);
    lv_obj_set_size(ui->P4_env_co2_v, 180, 88);
    lv_label_set_text(ui->P4_env_co2_v, "842");
    lv_label_set_long_mode(ui->P4_env_co2_v, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_co2_v, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_co2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_co2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_co2_v, lv_color_hex(0xFFB22C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_co2_v, &lv_font_montserratMedium_58, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_co2_v, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_co2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_co2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_co2_v, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_co2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_co2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_co2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_co2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_co2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_co2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_co2_u
    ui->P4_env_co2_u = lv_label_create(ui->P4_env_card_co2);
    lv_obj_set_pos(ui->P4_env_co2_u, 332, 187);
    lv_obj_set_size(ui->P4_env_co2_u, 60, 23);
    lv_label_set_text(ui->P4_env_co2_u, "ppm");
    lv_label_set_long_mode(ui->P4_env_co2_u, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_co2_u, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_co2_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_co2_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_co2_u, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_co2_u, &lv_font_montserratMedium_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_co2_u, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_co2_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_co2_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_co2_u, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_co2_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_co2_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_co2_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_co2_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_co2_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_co2_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_co2_n
    ui->P4_env_co2_n = lv_label_create(ui->P4_env_card_co2);
    lv_obj_set_pos(ui->P4_env_co2_n, 128, 253);
    lv_obj_set_size(ui->P4_env_co2_n, 220, 27);
    lv_label_set_text(ui->P4_env_co2_n, "舱内二氧化碳");
    lv_label_set_long_mode(ui->P4_env_co2_n, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_co2_n, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_co2_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_co2_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_co2_n, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_co2_n, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_co2_n, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_co2_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_co2_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_co2_n, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_co2_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_co2_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_co2_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_co2_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_co2_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_co2_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_co2_lv
    ui->P4_env_co2_lv = lv_label_create(ui->P4_env_card_co2);
    lv_obj_set_pos(ui->P4_env_co2_lv, 23, 359);
    lv_obj_set_size(ui->P4_env_co2_lv, 430, 23);
    lv_label_set_text(ui->P4_env_co2_lv, "良好 (<800) / 偏闷 (800~1500) / 超标 (>1500)");
    lv_label_set_long_mode(ui->P4_env_co2_lv, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_co2_lv, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_co2_lv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_co2_lv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_co2_lv, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_co2_lv, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_co2_lv, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_co2_lv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_co2_lv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_co2_lv, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_co2_lv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_co2_lv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_co2_lv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_co2_lv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_co2_lv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_co2_lv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_card_temp
    ui->P4_env_card_temp = lv_obj_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_card_temp, 524, 120);
    lv_obj_set_size(ui->P4_env_card_temp, 366, 232);
    lv_obj_set_scrollbar_mode(ui->P4_env_card_temp, LV_SCROLLBAR_MODE_OFF);

    //Write style for P4_env_card_temp, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_card_temp, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P4_env_card_temp, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P4_env_card_temp, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P4_env_card_temp, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_card_temp, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_card_temp, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P4_env_card_temp, lv_color_hex(0x181E27), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P4_env_card_temp, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_card_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_card_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_card_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_card_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_card_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_temp_t
    ui->P4_env_temp_t = lv_label_create(ui->P4_env_card_temp);
    lv_obj_set_pos(ui->P4_env_temp_t, 28, 11);
    lv_obj_set_size(ui->P4_env_temp_t, 120, 27);
    lv_label_set_text(ui->P4_env_temp_t, "温度");
    lv_label_set_long_mode(ui->P4_env_temp_t, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_temp_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_temp_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_temp_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_temp_t, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_temp_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_temp_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_temp_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_temp_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_temp_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_temp_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_temp_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_temp_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_temp_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_temp_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_temp_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_temp_v
    ui->P4_env_temp_v = lv_label_create(ui->P4_env_card_temp);
    lv_obj_set_pos(ui->P4_env_temp_v, 24, 62);
    lv_obj_set_size(ui->P4_env_temp_v, 220, 88);
    lv_label_set_text(ui->P4_env_temp_v, "26.5");
    lv_label_set_long_mode(ui->P4_env_temp_v, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_temp_v, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_temp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_temp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_temp_v, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_temp_v, &lv_font_montserratMedium_56, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_temp_v, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_temp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_temp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_temp_v, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_temp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_temp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_temp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_temp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_temp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_temp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_temp_u
    ui->P4_env_temp_u = lv_label_create(ui->P4_env_card_temp);
    lv_obj_set_pos(ui->P4_env_temp_u, 188, 80);
    lv_obj_set_size(ui->P4_env_temp_u, 60, 53);
    lv_label_set_text(ui->P4_env_temp_u, "℃");
    lv_label_set_long_mode(ui->P4_env_temp_u, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_temp_u, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_temp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_temp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_temp_u, lv_color_hex(0x409CFF), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_temp_u, &lv_font_SourceHanSerifSC_Regular_34, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_temp_u, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_temp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_temp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_temp_u, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_temp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_temp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_temp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_temp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_temp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_temp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_temp_sep
    ui->P4_env_temp_sep = lv_obj_create(ui->P4_env_card_temp);
    lv_obj_set_pos(ui->P4_env_temp_sep, 296, 40);
    lv_obj_set_size(ui->P4_env_temp_sep, 1, 160);
    lv_obj_set_scrollbar_mode(ui->P4_env_temp_sep, LV_SCROLLBAR_MODE_OFF);

    //Write style for P4_env_temp_sep, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_temp_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_temp_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_temp_sep, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P4_env_temp_sep, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P4_env_temp_sep, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_temp_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_temp_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_temp_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_temp_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_temp_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_temp_d
    ui->P4_env_temp_d = lv_label_create(ui->P4_env_card_temp);
    lv_obj_set_pos(ui->P4_env_temp_d, 28, 169);
    lv_obj_set_size(ui->P4_env_temp_d, 260, 23);
    lv_label_set_text(ui->P4_env_temp_d, "较 10 分钟前 +0.8 ℃");
    lv_label_set_long_mode(ui->P4_env_temp_d, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_temp_d, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_temp_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_temp_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_temp_d, lv_color_hex(0xFFB22C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_temp_d, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_temp_d, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_temp_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_temp_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_temp_d, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_temp_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_temp_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_temp_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_temp_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_temp_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_temp_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_card_hum
    ui->P4_env_card_hum = lv_obj_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_card_hum, 524, 370);
    lv_obj_set_size(ui->P4_env_card_hum, 366, 250);
    lv_obj_set_scrollbar_mode(ui->P4_env_card_hum, LV_SCROLLBAR_MODE_OFF);

    //Write style for P4_env_card_hum, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_card_hum, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P4_env_card_hum, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P4_env_card_hum, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P4_env_card_hum, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_card_hum, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_card_hum, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P4_env_card_hum, lv_color_hex(0x181E27), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P4_env_card_hum, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_card_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_card_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_card_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_card_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_card_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_hum_t
    ui->P4_env_hum_t = lv_label_create(ui->P4_env_card_hum);
    lv_obj_set_pos(ui->P4_env_hum_t, 28, 11);
    lv_obj_set_size(ui->P4_env_hum_t, 120, 27);
    lv_label_set_text(ui->P4_env_hum_t, "湿度");
    lv_label_set_long_mode(ui->P4_env_hum_t, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_hum_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_hum_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_hum_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_hum_t, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_hum_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_hum_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_hum_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_hum_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_hum_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_hum_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_hum_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_hum_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_hum_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_hum_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_hum_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_hum_v
    ui->P4_env_hum_v = lv_label_create(ui->P4_env_card_hum);
    lv_obj_set_pos(ui->P4_env_hum_v, 24, 62);
    lv_obj_set_size(ui->P4_env_hum_v, 220, 88);
    lv_label_set_text(ui->P4_env_hum_v, "45");
    lv_label_set_long_mode(ui->P4_env_hum_v, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_hum_v, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_hum_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_hum_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_hum_v, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_hum_v, &lv_font_montserratMedium_56, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_hum_v, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_hum_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_hum_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_hum_v, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_hum_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_hum_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_hum_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_hum_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_hum_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_hum_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_hum_u
    ui->P4_env_hum_u = lv_label_create(ui->P4_env_card_hum);
    lv_obj_set_pos(ui->P4_env_hum_u, 164, 80);
    lv_obj_set_size(ui->P4_env_hum_u, 60, 53);
    lv_label_set_text(ui->P4_env_hum_u, "%");
    lv_label_set_long_mode(ui->P4_env_hum_u, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_hum_u, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_hum_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_hum_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_hum_u, lv_color_hex(0x409CFF), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_hum_u, &lv_font_montserratMedium_34, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_hum_u, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_hum_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_hum_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_hum_u, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_hum_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_hum_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_hum_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_hum_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_hum_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_hum_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_hum_sep
    ui->P4_env_hum_sep = lv_obj_create(ui->P4_env_card_hum);
    lv_obj_set_pos(ui->P4_env_hum_sep, 296, 40);
    lv_obj_set_size(ui->P4_env_hum_sep, 1, 160);
    lv_obj_set_scrollbar_mode(ui->P4_env_hum_sep, LV_SCROLLBAR_MODE_OFF);

    //Write style for P4_env_hum_sep, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_hum_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_hum_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_hum_sep, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P4_env_hum_sep, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P4_env_hum_sep, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_hum_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_hum_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_hum_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_hum_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_hum_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_hum_d
    ui->P4_env_hum_d = lv_label_create(ui->P4_env_card_hum);
    lv_obj_set_pos(ui->P4_env_hum_d, 28, 199);
    lv_obj_set_size(ui->P4_env_hum_d, 240, 23);
    lv_label_set_text(ui->P4_env_hum_d, "舒适区间 40~60 %");
    lv_label_set_long_mode(ui->P4_env_hum_d, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_hum_d, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_hum_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_hum_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_hum_d, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_hum_d, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_hum_d, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_hum_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_hum_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_hum_d, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_hum_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_hum_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_hum_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_hum_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_hum_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_hum_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_card_trend
    ui->P4_env_card_trend = lv_obj_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_card_trend, 914, 120);
    lv_obj_set_size(ui->P4_env_card_trend, 342, 500);
    lv_obj_set_scrollbar_mode(ui->P4_env_card_trend, LV_SCROLLBAR_MODE_OFF);

    //Write style for P4_env_card_trend, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_card_trend, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P4_env_card_trend, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P4_env_card_trend, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P4_env_card_trend, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_card_trend, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_card_trend, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P4_env_card_trend, lv_color_hex(0x181E27), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P4_env_card_trend, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_card_trend, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_card_trend, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_card_trend, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_card_trend, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_card_trend, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_trend_t
    ui->P4_env_trend_t = lv_label_create(ui->P4_env_card_trend);
    lv_obj_set_pos(ui->P4_env_trend_t, 28, 11);
    lv_obj_set_size(ui->P4_env_trend_t, 240, 27);
    lv_label_set_text(ui->P4_env_trend_t, "CO2 · 近 60 分钟");
    lv_label_set_long_mode(ui->P4_env_trend_t, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_trend_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_trend_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_trend_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_trend_t, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_trend_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_trend_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_trend_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_trend_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_trend_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_trend_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_trend_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_trend_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_trend_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_trend_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_trend_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_trend_pk
    ui->P4_env_trend_pk = lv_label_create(ui->P4_env_card_trend);
    lv_obj_set_pos(ui->P4_env_trend_pk, 178, 12);
    lv_obj_set_size(ui->P4_env_trend_pk, 160, 24);
    lv_label_set_text(ui->P4_env_trend_pk, "峰值 968");
    lv_label_set_long_mode(ui->P4_env_trend_pk, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_trend_pk, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_trend_pk, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_trend_pk, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_trend_pk, lv_color_hex(0xFFB22C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_trend_pk, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_trend_pk, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_trend_pk, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_trend_pk, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_trend_pk, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_trend_pk, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_trend_pk, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_trend_pk, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_trend_pk, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_trend_pk, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_trend_pk, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_trend_img
    ui->P4_env_trend_img = lv_image_create(ui->P4_env_card_trend);
    lv_obj_set_pos(ui->P4_env_trend_img, 28, 60);
    lv_obj_set_size(ui->P4_env_trend_img, 286, 290);
    lv_obj_add_flag(ui->P4_env_trend_img, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P4_env_trend_img, &_trend_co2_286x290_RGB565A8_286x290);
    lv_image_set_pivot(ui->P4_env_trend_img, 50,50);
    lv_image_set_rotation(ui->P4_env_trend_img, 0);

    //Write style for P4_env_trend_img, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P4_env_trend_img, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P4_env_trend_img, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_trend_th
    ui->P4_env_trend_th = lv_label_create(ui->P4_env_card_trend);
    lv_obj_set_pos(ui->P4_env_trend_th, 160, 59);
    lv_obj_set_size(ui->P4_env_trend_th, 140, 23);
    lv_label_set_text(ui->P4_env_trend_th, "阈值 1500");
    lv_label_set_long_mode(ui->P4_env_trend_th, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_trend_th, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_trend_th, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_trend_th, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_trend_th, lv_color_hex(0xFF4757), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_trend_th, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_trend_th, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_trend_th, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_trend_th, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_trend_th, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_trend_th, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_trend_th, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_trend_th, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_trend_th, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_trend_th, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_trend_th, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_trend_x0
    ui->P4_env_trend_x0 = lv_label_create(ui->P4_env_card_trend);
    lv_obj_set_pos(ui->P4_env_trend_x0, 36, 353);
    lv_obj_set_size(ui->P4_env_trend_x0, 100, 23);
    lv_label_set_text(ui->P4_env_trend_x0, "-60min");
    lv_label_set_long_mode(ui->P4_env_trend_x0, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_trend_x0, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_trend_x0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_trend_x0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_trend_x0, lv_color_hex(0x606A76), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_trend_x0, &lv_font_montserratMedium_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_trend_x0, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_trend_x0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_trend_x0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_trend_x0, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_trend_x0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_trend_x0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_trend_x0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_trend_x0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_trend_x0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_trend_x0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_trend_x1
    ui->P4_env_trend_x1 = lv_label_create(ui->P4_env_card_trend);
    lv_obj_set_pos(ui->P4_env_trend_x1, 226, 353);
    lv_obj_set_size(ui->P4_env_trend_x1, 80, 23);
    lv_label_set_text(ui->P4_env_trend_x1, "现在");
    lv_label_set_long_mode(ui->P4_env_trend_x1, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_trend_x1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_trend_x1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_trend_x1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_trend_x1, lv_color_hex(0x606A76), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_trend_x1, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_trend_x1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_trend_x1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_trend_x1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_trend_x1, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_trend_x1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_trend_x1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_trend_x1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_trend_x1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_trend_x1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_trend_x1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_advice
    ui->P4_env_advice = lv_label_create(ui->P4_env_card_trend);
    lv_obj_set_pos(ui->P4_env_advice, 28, 403);
    lv_obj_set_size(ui->P4_env_advice, 260, 23);
    lv_label_set_text(ui->P4_env_advice, "通风建议：开启外循环");
    lv_label_set_long_mode(ui->P4_env_advice, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_advice, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_advice, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_advice, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_advice, lv_color_hex(0xFFB22C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_advice, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_advice, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_advice, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_advice, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_advice, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_advice, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_advice, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_advice, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_advice, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_advice, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_advice, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_sub_bar
    ui->P4_env_sub_bar = lv_obj_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_sub_bar, 696, 572);
    lv_obj_set_size(ui->P4_env_sub_bar, 560, 44);
    lv_obj_set_scrollbar_mode(ui->P4_env_sub_bar, LV_SCROLLBAR_MODE_OFF);

    //Write style for P4_env_sub_bar, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_sub_bar, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P4_env_sub_bar, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P4_env_sub_bar, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P4_env_sub_bar, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_sub_bar, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_sub_bar, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P4_env_sub_bar, lv_color_hex(0x12171E), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P4_env_sub_bar, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_sub_bar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_sub_bar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_sub_bar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_sub_bar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_sub_bar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_sub_tag
    ui->P4_env_sub_tag = lv_obj_create(ui->P4_env_sub_bar);
    lv_obj_set_pos(ui->P4_env_sub_tag, 8, 8);
    lv_obj_set_size(ui->P4_env_sub_tag, 70, 28);
    lv_obj_set_scrollbar_mode(ui->P4_env_sub_tag, LV_SCROLLBAR_MODE_OFF);

    //Write style for P4_env_sub_tag, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_sub_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_sub_tag, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_sub_tag, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P4_env_sub_tag, lv_color_hex(0x142A26), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P4_env_sub_tag, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_sub_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_sub_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_sub_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_sub_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_sub_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_sub_tag_t
    ui->P4_env_sub_tag_t = lv_label_create(ui->P4_env_sub_bar);
    lv_obj_set_pos(ui->P4_env_sub_tag_t, 8, 10);
    lv_obj_set_size(ui->P4_env_sub_tag_t, 70, 24);
    lv_label_set_text(ui->P4_env_sub_tag_t, "播报");
    lv_label_set_long_mode(ui->P4_env_sub_tag_t, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_sub_tag_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_sub_tag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_sub_tag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_sub_tag_t, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_sub_tag_t, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_sub_tag_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_sub_tag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_sub_tag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_sub_tag_t, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_sub_tag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_sub_tag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_sub_tag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_sub_tag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_sub_tag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_sub_tag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_sub_txt
    ui->P4_env_sub_txt = lv_label_create(ui->P4_env_sub_bar);
    lv_obj_set_pos(ui->P4_env_sub_txt, 90, 8);
    lv_obj_set_size(ui->P4_env_sub_txt, 460, 28);
    lv_label_set_text(ui->P4_env_sub_txt, "舱内二氧化碳 842 ppm，有点闷，建议通风");
    lv_label_set_long_mode(ui->P4_env_sub_txt, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_sub_txt, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_sub_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_sub_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_sub_txt, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_sub_txt, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_sub_txt, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_sub_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_sub_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_sub_txt, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_sub_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_sub_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_sub_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_sub_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_sub_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_sub_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_nav_bg
    ui->P4_env_nav_bg = lv_obj_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_nav_bg, 0, 632);
    lv_obj_set_size(ui->P4_env_nav_bg, 1280, 88);
    lv_obj_set_scrollbar_mode(ui->P4_env_nav_bg, LV_SCROLLBAR_MODE_OFF);

    //Write style for P4_env_nav_bg, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_nav_bg, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P4_env_nav_bg, lv_color_hex(0x12171E), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P4_env_nav_bg, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_nav_sep
    ui->P4_env_nav_sep = lv_obj_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_nav_sep, 0, 632);
    lv_obj_set_size(ui->P4_env_nav_sep, 1280, 1);
    lv_obj_set_scrollbar_mode(ui->P4_env_nav_sep, LV_SCROLLBAR_MODE_OFF);

    //Write style for P4_env_nav_sep, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_nav_sep, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P4_env_nav_sep, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P4_env_nav_sep, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_ic_nav_overview
    ui->P4_env_ic_nav_overview = lv_image_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_ic_nav_overview, 75, 650);
    lv_obj_set_size(ui->P4_env_ic_nav_overview, 32, 32);
    lv_obj_add_flag(ui->P4_env_ic_nav_overview, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P4_env_ic_nav_overview, &_ic_home_teal_RGB565A8_32x32);
    lv_image_set_pivot(ui->P4_env_ic_nav_overview, 50,50);
    lv_image_set_rotation(ui->P4_env_ic_nav_overview, 0);

    //Write style for P4_env_ic_nav_overview, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P4_env_ic_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P4_env_ic_nav_overview, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_lbl_nav_overview
    ui->P4_env_lbl_nav_overview = lv_label_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_lbl_nav_overview, 31, 689);
    lv_obj_set_size(ui->P4_env_lbl_nav_overview, 120, 22);
    lv_label_set_text(ui->P4_env_lbl_nav_overview, "总览");
    lv_label_set_long_mode(ui->P4_env_lbl_nav_overview, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_lbl_nav_overview, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_lbl_nav_overview, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_lbl_nav_overview, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_lbl_nav_overview, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_lbl_nav_overview, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_ic_nav_wired
    ui->P4_env_ic_nav_wired = lv_image_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_ic_nav_wired, 258, 650);
    lv_obj_set_size(ui->P4_env_ic_nav_wired, 32, 32);
    lv_obj_add_flag(ui->P4_env_ic_nav_wired, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P4_env_ic_nav_wired, &_ic_usb_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P4_env_ic_nav_wired, 50,50);
    lv_image_set_rotation(ui->P4_env_ic_nav_wired, 0);

    //Write style for P4_env_ic_nav_wired, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P4_env_ic_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P4_env_ic_nav_wired, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_lbl_nav_wired
    ui->P4_env_lbl_nav_wired = lv_label_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_lbl_nav_wired, 214, 689);
    lv_obj_set_size(ui->P4_env_lbl_nav_wired, 120, 22);
    lv_label_set_text(ui->P4_env_lbl_nav_wired, "有线体征");
    lv_label_set_long_mode(ui->P4_env_lbl_nav_wired, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_lbl_nav_wired, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_lbl_nav_wired, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_lbl_nav_wired, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_lbl_nav_wired, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_lbl_nav_wired, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_ic_nav_wless
    ui->P4_env_ic_nav_wless = lv_image_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_ic_nav_wless, 441, 650);
    lv_obj_set_size(ui->P4_env_ic_nav_wless, 32, 32);
    lv_obj_add_flag(ui->P4_env_ic_nav_wless, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P4_env_ic_nav_wless, &_ic_wifi_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P4_env_ic_nav_wless, 50,50);
    lv_image_set_rotation(ui->P4_env_ic_nav_wless, 0);

    //Write style for P4_env_ic_nav_wless, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P4_env_ic_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P4_env_ic_nav_wless, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_lbl_nav_wless
    ui->P4_env_lbl_nav_wless = lv_label_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_lbl_nav_wless, 397, 689);
    lv_obj_set_size(ui->P4_env_lbl_nav_wless, 120, 22);
    lv_label_set_text(ui->P4_env_lbl_nav_wless, "无线体征");
    lv_label_set_long_mode(ui->P4_env_lbl_nav_wless, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_lbl_nav_wless, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_lbl_nav_wless, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_lbl_nav_wless, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_lbl_nav_wless, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_lbl_nav_wless, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_nav_pill
    ui->P4_env_nav_pill = lv_obj_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_nav_pill, 574, 642);
    lv_obj_set_size(ui->P4_env_nav_pill, 132, 68);
    lv_obj_set_scrollbar_mode(ui->P4_env_nav_pill, LV_SCROLLBAR_MODE_OFF);

    //Write style for P4_env_nav_pill, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_nav_pill, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_nav_pill, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P4_env_nav_pill, lv_color_hex(0x172C2F), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P4_env_nav_pill, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_nav_ind
    ui->P4_env_nav_ind = lv_obj_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_nav_ind, 610, 632);
    lv_obj_set_size(ui->P4_env_nav_ind, 60, 3);
    lv_obj_set_scrollbar_mode(ui->P4_env_nav_ind, LV_SCROLLBAR_MODE_OFF);

    //Write style for P4_env_nav_ind, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_nav_ind, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P4_env_nav_ind, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P4_env_nav_ind, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_ic_nav_env
    ui->P4_env_ic_nav_env = lv_image_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_ic_nav_env, 624, 650);
    lv_obj_set_size(ui->P4_env_ic_nav_env, 32, 32);
    lv_obj_add_flag(ui->P4_env_ic_nav_env, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P4_env_ic_nav_env, &_ic_co2_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P4_env_ic_nav_env, 50,50);
    lv_image_set_rotation(ui->P4_env_ic_nav_env, 0);

    //Write style for P4_env_ic_nav_env, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P4_env_ic_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P4_env_ic_nav_env, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_lbl_nav_env
    ui->P4_env_lbl_nav_env = lv_label_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_lbl_nav_env, 580, 689);
    lv_obj_set_size(ui->P4_env_lbl_nav_env, 120, 22);
    lv_label_set_text(ui->P4_env_lbl_nav_env, "舱内环境");
    lv_label_set_long_mode(ui->P4_env_lbl_nav_env, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_lbl_nav_env, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_lbl_nav_env, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_lbl_nav_env, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_lbl_nav_env, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_lbl_nav_env, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_ic_nav_drive
    ui->P4_env_ic_nav_drive = lv_image_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_ic_nav_drive, 806, 650);
    lv_obj_set_size(ui->P4_env_ic_nav_drive, 32, 32);
    lv_obj_add_flag(ui->P4_env_ic_nav_drive, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P4_env_ic_nav_drive, &_ic_brain_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P4_env_ic_nav_drive, 50,50);
    lv_image_set_rotation(ui->P4_env_ic_nav_drive, 0);

    //Write style for P4_env_ic_nav_drive, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P4_env_ic_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P4_env_ic_nav_drive, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_lbl_nav_drive
    ui->P4_env_lbl_nav_drive = lv_label_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_lbl_nav_drive, 762, 689);
    lv_obj_set_size(ui->P4_env_lbl_nav_drive, 120, 22);
    lv_label_set_text(ui->P4_env_lbl_nav_drive, "行车分析");
    lv_label_set_long_mode(ui->P4_env_lbl_nav_drive, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_lbl_nav_drive, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_lbl_nav_drive, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_lbl_nav_drive, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_lbl_nav_drive, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_lbl_nav_drive, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_ic_nav_alarm
    ui->P4_env_ic_nav_alarm = lv_image_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_ic_nav_alarm, 989, 650);
    lv_obj_set_size(ui->P4_env_ic_nav_alarm, 32, 32);
    lv_obj_add_flag(ui->P4_env_ic_nav_alarm, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P4_env_ic_nav_alarm, &_ic_bell_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P4_env_ic_nav_alarm, 50,50);
    lv_image_set_rotation(ui->P4_env_ic_nav_alarm, 0);

    //Write style for P4_env_ic_nav_alarm, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P4_env_ic_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P4_env_ic_nav_alarm, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_lbl_nav_alarm
    ui->P4_env_lbl_nav_alarm = lv_label_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_lbl_nav_alarm, 945, 689);
    lv_obj_set_size(ui->P4_env_lbl_nav_alarm, 120, 22);
    lv_label_set_text(ui->P4_env_lbl_nav_alarm, "智能预警");
    lv_label_set_long_mode(ui->P4_env_lbl_nav_alarm, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_lbl_nav_alarm, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_lbl_nav_alarm, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_lbl_nav_alarm, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_lbl_nav_alarm, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_lbl_nav_alarm, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_ic_nav_setting
    ui->P4_env_ic_nav_setting = lv_image_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_ic_nav_setting, 1172, 650);
    lv_obj_set_size(ui->P4_env_ic_nav_setting, 32, 32);
    lv_obj_add_flag(ui->P4_env_ic_nav_setting, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P4_env_ic_nav_setting, &_ic_sliders_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P4_env_ic_nav_setting, 50,50);
    lv_image_set_rotation(ui->P4_env_ic_nav_setting, 0);

    //Write style for P4_env_ic_nav_setting, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P4_env_ic_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P4_env_ic_nav_setting, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P4_env_lbl_nav_setting
    ui->P4_env_lbl_nav_setting = lv_label_create(ui->P4_env);
    lv_obj_set_pos(ui->P4_env_lbl_nav_setting, 1128, 689);
    lv_obj_set_size(ui->P4_env_lbl_nav_setting, 120, 22);
    lv_label_set_text(ui->P4_env_lbl_nav_setting, "设置");
    lv_label_set_long_mode(ui->P4_env_lbl_nav_setting, LV_LABEL_LONG_WRAP);

    //Write style for P4_env_lbl_nav_setting, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P4_env_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P4_env_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P4_env_lbl_nav_setting, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P4_env_lbl_nav_setting, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P4_env_lbl_nav_setting, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P4_env_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P4_env_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P4_env_lbl_nav_setting, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P4_env_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P4_env_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P4_env_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P4_env_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P4_env_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P4_env_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of P4_env.


    //Update current screen layout.
    lv_obj_update_layout(ui->P4_env);

}
