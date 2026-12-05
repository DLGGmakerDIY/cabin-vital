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



void setup_scr_P3_wless(lv_ui *ui)
{
    //Write codes P3_wless
    /* 小智融合：根对象必须在创建时挂到宿主容器，不能再当独立 screen。 */
    ui->P3_wless = lv_obj_create(gg_get_host_parent());
    lv_obj_set_size(ui->P3_wless, 1280, 720);
    lv_obj_set_scrollbar_mode(ui->P3_wless, LV_SCROLLBAR_MODE_OFF);

    //Write style for P3_wless, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P3_wless, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P3_wless, lv_color_hex(0x0D1117), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P3_wless, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_hdr_bg
    ui->P3_wless_hdr_bg = lv_obj_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_hdr_bg, 0, 0);
    lv_obj_set_size(ui->P3_wless_hdr_bg, 1280, 64);
    lv_obj_set_scrollbar_mode(ui->P3_wless_hdr_bg, LV_SCROLLBAR_MODE_OFF);

    //Write style for P3_wless_hdr_bg, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_hdr_bg, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P3_wless_hdr_bg, lv_color_hex(0x12171E), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P3_wless_hdr_bg, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_hdr_sep
    ui->P3_wless_hdr_sep = lv_obj_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_hdr_sep, 0, 63);
    lv_obj_set_size(ui->P3_wless_hdr_sep, 1280, 1);
    lv_obj_set_scrollbar_mode(ui->P3_wless_hdr_sep, LV_SCROLLBAR_MODE_OFF);

    //Write style for P3_wless_hdr_sep, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_hdr_sep, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P3_wless_hdr_sep, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P3_wless_hdr_sep, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_lbl_brand
    ui->P3_wless_lbl_brand = lv_label_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_lbl_brand, 28, 18);
    lv_obj_set_size(ui->P3_wless_lbl_brand, 180, 28);
    lv_label_set_text(ui->P3_wless_lbl_brand, "cabin-vital");
    lv_label_set_long_mode(ui->P3_wless_lbl_brand, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_lbl_brand, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_lbl_brand, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_lbl_brand, &lv_font_montserratMedium_24, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_lbl_brand, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_lbl_brand, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_lbl_sub
    ui->P3_wless_lbl_sub = lv_label_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_lbl_sub, 176, 22);
    lv_obj_set_size(ui->P3_wless_lbl_sub, 260, 24);
    lv_label_set_text(ui->P3_wless_lbl_sub, "座舱生命体征监护主机");
    lv_label_set_long_mode(ui->P3_wless_lbl_sub, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_lbl_sub, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_lbl_sub, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_lbl_sub, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_lbl_sub, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_lbl_sub, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_xg_capsule
    ui->P3_wless_xg_capsule = lv_obj_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_xg_capsule, 810, 12);
    lv_obj_set_size(ui->P3_wless_xg_capsule, 320, 40);
    lv_obj_set_scrollbar_mode(ui->P3_wless_xg_capsule, LV_SCROLLBAR_MODE_OFF);

    //Write style for P3_wless_xg_capsule, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_xg_capsule, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P3_wless_xg_capsule, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P3_wless_xg_capsule, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P3_wless_xg_capsule, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_xg_capsule, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_xg_capsule, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P3_wless_xg_capsule, lv_color_hex(0x141C22), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P3_wless_xg_capsule, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_xg_dot
    ui->P3_wless_xg_dot = lv_obj_create(ui->P3_wless_xg_capsule);
    lv_obj_set_pos(ui->P3_wless_xg_dot, 14, 14);
    lv_obj_set_size(ui->P3_wless_xg_dot, 12, 12);
    lv_obj_set_scrollbar_mode(ui->P3_wless_xg_dot, LV_SCROLLBAR_MODE_OFF);

    //Write style for P3_wless_xg_dot, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_xg_dot, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_xg_dot, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P3_wless_xg_dot, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P3_wless_xg_dot, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_xg_state
    ui->P3_wless_xg_state = lv_label_create(ui->P3_wless_xg_capsule);
    lv_obj_set_pos(ui->P3_wless_xg_state, 34, 8);
    lv_obj_set_size(ui->P3_wless_xg_state, 140, 24);
    lv_label_set_text(ui->P3_wless_xg_state, "小智 · 待命");
    lv_label_set_long_mode(ui->P3_wless_xg_state, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_xg_state, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_xg_state, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_xg_state, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_xg_state, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_xg_state, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_xg_wifi
    ui->P3_wless_xg_wifi = lv_image_create(ui->P3_wless_xg_capsule);
    lv_obj_set_pos(ui->P3_wless_xg_wifi, 154, 8);
    lv_obj_set_size(ui->P3_wless_xg_wifi, 24, 24);
    lv_obj_add_flag(ui->P3_wless_xg_wifi, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P3_wless_xg_wifi, &_ic_wifi_green_RGB565A8_24x24);
    lv_image_set_pivot(ui->P3_wless_xg_wifi, 50,50);
    lv_image_set_rotation(ui->P3_wless_xg_wifi, 0);

    //Write style for P3_wless_xg_wifi, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P3_wless_xg_wifi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P3_wless_xg_wifi, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_xg_mute
    ui->P3_wless_xg_mute = lv_image_create(ui->P3_wless_xg_capsule);
    lv_obj_set_pos(ui->P3_wless_xg_mute, 190, 8);
    lv_obj_set_size(ui->P3_wless_xg_mute, 24, 24);
    lv_obj_add_flag(ui->P3_wless_xg_mute, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P3_wless_xg_mute, &_ic_mute_gray_RGB565A8_24x24);
    lv_image_set_pivot(ui->P3_wless_xg_mute, 50,50);
    lv_image_set_rotation(ui->P3_wless_xg_mute, 0);

    //Write style for P3_wless_xg_mute, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P3_wless_xg_mute, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P3_wless_xg_mute, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_xg_batt
    ui->P3_wless_xg_batt = lv_image_create(ui->P3_wless_xg_capsule);
    lv_obj_set_pos(ui->P3_wless_xg_batt, 234, 8);
    lv_obj_set_size(ui->P3_wless_xg_batt, 24, 24);
    lv_obj_add_flag(ui->P3_wless_xg_batt, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P3_wless_xg_batt, &_ic_batt_green_RGB565A8_24x24);
    lv_image_set_pivot(ui->P3_wless_xg_batt, 50,50);
    lv_image_set_rotation(ui->P3_wless_xg_batt, 0);

    //Write style for P3_wless_xg_batt, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P3_wless_xg_batt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P3_wless_xg_batt, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_xg_pct
    ui->P3_wless_xg_pct = lv_label_create(ui->P3_wless_xg_capsule);
    lv_obj_set_pos(ui->P3_wless_xg_pct, 258, 8);
    lv_obj_set_size(ui->P3_wless_xg_pct, 52, 24);
    lv_label_set_text(ui->P3_wless_xg_pct, "86%");
    lv_label_set_long_mode(ui->P3_wless_xg_pct, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_xg_pct, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_xg_pct, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_xg_pct, &lv_font_montserratMedium_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_xg_pct, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_xg_pct, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_lbl_time
    ui->P3_wless_lbl_time = lv_label_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_lbl_time, 1130, 12);
    lv_obj_set_size(ui->P3_wless_lbl_time, 120, 40);
    lv_label_set_text(ui->P3_wless_lbl_time, "10:24");
    lv_label_set_long_mode(ui->P3_wless_lbl_time, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_lbl_time, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_lbl_time, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_lbl_time, &lv_font_montserratMedium_36, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_lbl_time, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_lbl_time, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_lbl_title
    ui->P3_wless_lbl_title = lv_label_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_lbl_title, 24, 78);
    lv_obj_set_size(ui->P3_wless_lbl_title, 520, 30);
    lv_label_set_text(ui->P3_wless_lbl_title, "无线体征 · StickC (ESP-NOW)");
    lv_label_set_long_mode(ui->P3_wless_lbl_title, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_lbl_title, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_lbl_title, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_lbl_title, &lv_font_SourceHanSerifSC_Regular_22, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_lbl_title, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_lbl_title, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_lbl_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_card_read
    ui->P3_wless_card_read = lv_obj_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_card_read, 24, 120);
    lv_obj_set_size(ui->P3_wless_card_read, 616, 500);
    lv_obj_set_scrollbar_mode(ui->P3_wless_card_read, LV_SCROLLBAR_MODE_OFF);

    //Write style for P3_wless_card_read, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_card_read, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P3_wless_card_read, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P3_wless_card_read, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P3_wless_card_read, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_card_read, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_card_read, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P3_wless_card_read, lv_color_hex(0x181E27), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P3_wless_card_read, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_card_read, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_card_read, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_card_read, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_card_read, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_card_read, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_read_t
    ui->P3_wless_read_t = lv_label_create(ui->P3_wless_card_read);
    lv_obj_set_pos(ui->P3_wless_read_t, 28, 11);
    lv_obj_set_size(ui->P3_wless_read_t, 420, 27);
    lv_label_set_text(ui->P3_wless_read_t, "实时读数");
    lv_label_set_long_mode(ui->P3_wless_read_t, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_read_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_read_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_read_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_read_t, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_read_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_read_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_read_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_read_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_read_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_read_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_read_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_read_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_read_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_read_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_read_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_read_st
    ui->P3_wless_read_st = lv_label_create(ui->P3_wless_card_read);
    lv_obj_set_pos(ui->P3_wless_read_st, 404, 12);
    lv_obj_set_size(ui->P3_wless_read_st, 160, 24);
    lv_label_set_text(ui->P3_wless_read_st, "状态 正常");
    lv_label_set_long_mode(ui->P3_wless_read_st, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_read_st, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_read_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_read_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_read_st, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_read_st, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_read_st, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_read_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_read_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_read_st, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_read_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_read_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_read_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_read_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_read_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_read_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_read_hr_v
    ui->P3_wless_read_hr_v = lv_label_create(ui->P3_wless_card_read);
    lv_obj_set_pos(ui->P3_wless_read_hr_v, 42, 70);
    lv_obj_set_size(ui->P3_wless_read_hr_v, 180, 120);
    lv_label_set_text(ui->P3_wless_read_hr_v, "68");
    lv_label_set_long_mode(ui->P3_wless_read_hr_v, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_read_hr_v, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_read_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_read_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_read_hr_v, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_read_hr_v, &lv_font_montserratMedium_92, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_read_hr_v, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_read_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_read_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_read_hr_v, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_read_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_read_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_read_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_read_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_read_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_read_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_read_hr_u
    ui->P3_wless_read_hr_u = lv_label_create(ui->P3_wless_card_read);
    lv_obj_set_pos(ui->P3_wless_read_hr_u, 226, 122);
    lv_obj_set_size(ui->P3_wless_read_hr_u, 90, 53);
    lv_label_set_text(ui->P3_wless_read_hr_u, "bpm");
    lv_label_set_long_mode(ui->P3_wless_read_hr_u, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_read_hr_u, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_read_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_read_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_read_hr_u, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_read_hr_u, &lv_font_montserratMedium_34, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_read_hr_u, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_read_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_read_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_read_hr_u, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_read_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_read_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_read_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_read_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_read_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_read_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_read_hr_n
    ui->P3_wless_read_hr_n = lv_label_create(ui->P3_wless_card_read);
    lv_obj_set_pos(ui->P3_wless_read_hr_n, 46, 203);
    lv_obj_set_size(ui->P3_wless_read_hr_n, 280, 27);
    lv_label_set_text(ui->P3_wless_read_hr_n, "心率 HR · 50~120");
    lv_label_set_long_mode(ui->P3_wless_read_hr_n, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_read_hr_n, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_read_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_read_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_read_hr_n, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_read_hr_n, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_read_hr_n, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_read_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_read_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_read_hr_n, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_read_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_read_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_read_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_read_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_read_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_read_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_read_sep
    ui->P3_wless_read_sep = lv_obj_create(ui->P3_wless_card_read);
    lv_obj_set_pos(ui->P3_wless_read_sep, 316, 70);
    lv_obj_set_size(ui->P3_wless_read_sep, 1, 350);
    lv_obj_set_scrollbar_mode(ui->P3_wless_read_sep, LV_SCROLLBAR_MODE_OFF);

    //Write style for P3_wless_read_sep, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_read_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_read_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_read_sep, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P3_wless_read_sep, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P3_wless_read_sep, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_read_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_read_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_read_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_read_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_read_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_read_sp_v
    ui->P3_wless_read_sp_v = lv_label_create(ui->P3_wless_card_read);
    lv_obj_set_pos(ui->P3_wless_read_sp_v, 352, 70);
    lv_obj_set_size(ui->P3_wless_read_sp_v, 180, 120);
    lv_label_set_text(ui->P3_wless_read_sp_v, "97");
    lv_label_set_long_mode(ui->P3_wless_read_sp_v, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_read_sp_v, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_read_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_read_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_read_sp_v, lv_color_hex(0xFF8C42), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_read_sp_v, &lv_font_montserratMedium_92, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_read_sp_v, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_read_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_read_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_read_sp_v, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_read_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_read_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_read_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_read_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_read_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_read_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_read_sp_u
    ui->P3_wless_read_sp_u = lv_label_create(ui->P3_wless_card_read);
    lv_obj_set_pos(ui->P3_wless_read_sp_u, 512, 122);
    lv_obj_set_size(ui->P3_wless_read_sp_u, 60, 53);
    lv_label_set_text(ui->P3_wless_read_sp_u, "%");
    lv_label_set_long_mode(ui->P3_wless_read_sp_u, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_read_sp_u, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_read_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_read_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_read_sp_u, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_read_sp_u, &lv_font_montserratMedium_34, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_read_sp_u, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_read_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_read_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_read_sp_u, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_read_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_read_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_read_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_read_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_read_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_read_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_read_sp_n
    ui->P3_wless_read_sp_n = lv_label_create(ui->P3_wless_card_read);
    lv_obj_set_pos(ui->P3_wless_read_sp_n, 356, 203);
    lv_obj_set_size(ui->P3_wless_read_sp_n, 280, 27);
    lv_label_set_text(ui->P3_wless_read_sp_n, "血氧 SpO2 · ≥ 95");
    lv_label_set_long_mode(ui->P3_wless_read_sp_n, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_read_sp_n, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_read_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_read_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_read_sp_n, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_read_sp_n, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_read_sp_n, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_read_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_read_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_read_sp_n, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_read_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_read_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_read_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_read_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_read_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_read_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_read_box
    ui->P3_wless_read_box = lv_obj_create(ui->P3_wless_card_read);
    lv_obj_set_pos(ui->P3_wless_read_box, 28, 240);
    lv_obj_set_size(ui->P3_wless_read_box, 560, 56);
    lv_obj_set_scrollbar_mode(ui->P3_wless_read_box, LV_SCROLLBAR_MODE_OFF);

    //Write style for P3_wless_read_box, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_read_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_read_box, 12, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_read_box, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P3_wless_read_box, lv_color_hex(0x142A26), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P3_wless_read_box, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_read_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_read_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_read_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_read_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_read_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_read_box_dot
    ui->P3_wless_read_box_dot = lv_obj_create(ui->P3_wless_read_box);
    lv_obj_set_pos(ui->P3_wless_read_box_dot, 20, 20);
    lv_obj_set_size(ui->P3_wless_read_box_dot, 16, 16);
    lv_obj_set_scrollbar_mode(ui->P3_wless_read_box_dot, LV_SCROLLBAR_MODE_OFF);

    //Write style for P3_wless_read_box_dot, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_read_box_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_read_box_dot, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_read_box_dot, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P3_wless_read_box_dot, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P3_wless_read_box_dot, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_read_box_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_read_box_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_read_box_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_read_box_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_read_box_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_read_box_t
    ui->P3_wless_read_box_t = lv_label_create(ui->P3_wless_read_box);
    lv_obj_set_pos(ui->P3_wless_read_box_t, 56, 15);
    lv_obj_set_size(ui->P3_wless_read_box_t, 300, 27);
    lv_label_set_text(ui->P3_wless_read_box_t, "正常 · 阈值范围内");
    lv_label_set_long_mode(ui->P3_wless_read_box_t, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_read_box_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_read_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_read_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_read_box_t, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_read_box_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_read_box_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_read_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_read_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_read_box_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_read_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_read_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_read_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_read_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_read_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_read_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_read_rate
    ui->P3_wless_read_rate = lv_label_create(ui->P3_wless_read_box);
    lv_obj_set_pos(ui->P3_wless_read_rate, 452, 17);
    lv_obj_set_size(ui->P3_wless_read_rate, 80, 23);
    lv_label_set_text(ui->P3_wless_read_rate, "1 Hz");
    lv_label_set_long_mode(ui->P3_wless_read_rate, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_read_rate, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_read_rate, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_read_rate, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_read_rate, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_read_rate, &lv_font_montserratMedium_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_read_rate, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_read_rate, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_read_rate, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_read_rate, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_read_rate, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_read_rate, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_read_rate, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_read_rate, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_read_rate, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_read_rate, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_read_wear
    ui->P3_wless_read_wear = lv_label_create(ui->P3_wless_card_read);
    lv_obj_set_pos(ui->P3_wless_read_wear, 28, 325);
    lv_obj_set_size(ui->P3_wless_read_wear, 420, 27);
    lv_label_set_text(ui->P3_wless_read_wear, "佩戴检测：已佩戴 · 电量 76%");
    lv_label_set_long_mode(ui->P3_wless_read_wear, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_read_wear, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_read_wear, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_read_wear, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_read_wear, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_read_wear, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_read_wear, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_read_wear, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_read_wear, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_read_wear, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_read_wear, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_read_wear, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_read_wear, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_read_wear, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_read_wear, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_read_wear, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_card_link
    ui->P3_wless_card_link = lv_obj_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_card_link, 664, 120);
    lv_obj_set_size(ui->P3_wless_card_link, 592, 250);
    lv_obj_set_scrollbar_mode(ui->P3_wless_card_link, LV_SCROLLBAR_MODE_OFF);

    //Write style for P3_wless_card_link, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_card_link, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P3_wless_card_link, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P3_wless_card_link, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P3_wless_card_link, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_card_link, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_card_link, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P3_wless_card_link, lv_color_hex(0x181E27), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P3_wless_card_link, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_card_link, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_card_link, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_card_link, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_card_link, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_card_link, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_link_t
    ui->P3_wless_link_t = lv_label_create(ui->P3_wless_card_link);
    lv_obj_set_pos(ui->P3_wless_link_t, 28, 11);
    lv_obj_set_size(ui->P3_wless_link_t, 420, 27);
    lv_label_set_text(ui->P3_wless_link_t, "ESP-NOW 链路");
    lv_label_set_long_mode(ui->P3_wless_link_t, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_link_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_link_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_link_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_link_t, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_link_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_link_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_link_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_link_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_link_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_link_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_link_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_link_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_link_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_link_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_link_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_link_st
    ui->P3_wless_link_st = lv_label_create(ui->P3_wless_card_link);
    lv_obj_set_pos(ui->P3_wless_link_st, 468, 12);
    lv_obj_set_size(ui->P3_wless_link_st, 120, 24);
    lv_label_set_text(ui->P3_wless_link_st, "在线");
    lv_label_set_long_mode(ui->P3_wless_link_st, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_link_st, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_link_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_link_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_link_st, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_link_st, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_link_st, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_link_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_link_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_link_st, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_link_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_link_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_link_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_link_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_link_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_link_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_link_k0
    ui->P3_wless_link_k0 = lv_label_create(ui->P3_wless_card_link);
    lv_obj_set_pos(ui->P3_wless_link_k0, 28, 57);
    lv_obj_set_size(ui->P3_wless_link_k0, 240, 27);
    lv_label_set_text(ui->P3_wless_link_k0, "信号强度 RSSI");
    lv_label_set_long_mode(ui->P3_wless_link_k0, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_link_k0, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_link_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_link_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_link_k0, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_link_k0, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_link_k0, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_link_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_link_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_link_k0, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_link_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_link_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_link_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_link_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_link_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_link_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_link_v0
    ui->P3_wless_link_v0 = lv_label_create(ui->P3_wless_card_link);
    lv_obj_set_pos(ui->P3_wless_link_v0, 340, 57);
    lv_obj_set_size(ui->P3_wless_link_v0, 220, 27);
    lv_label_set_text(ui->P3_wless_link_v0, "-62 dBm");
    lv_label_set_long_mode(ui->P3_wless_link_v0, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_link_v0, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_link_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_link_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_link_v0, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_link_v0, &lv_font_montserratMedium_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_link_v0, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_link_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_link_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_link_v0, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_link_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_link_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_link_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_link_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_link_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_link_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_link_k1
    ui->P3_wless_link_k1 = lv_label_create(ui->P3_wless_card_link);
    lv_obj_set_pos(ui->P3_wless_link_k1, 28, 99);
    lv_obj_set_size(ui->P3_wless_link_k1, 240, 27);
    lv_label_set_text(ui->P3_wless_link_k1, "最后上报");
    lv_label_set_long_mode(ui->P3_wless_link_k1, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_link_k1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_link_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_link_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_link_k1, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_link_k1, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_link_k1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_link_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_link_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_link_k1, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_link_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_link_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_link_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_link_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_link_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_link_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_link_v1
    ui->P3_wless_link_v1 = lv_label_create(ui->P3_wless_card_link);
    lv_obj_set_pos(ui->P3_wless_link_v1, 340, 99);
    lv_obj_set_size(ui->P3_wless_link_v1, 220, 27);
    lv_label_set_text(ui->P3_wless_link_v1, "2s 前");
    lv_label_set_long_mode(ui->P3_wless_link_v1, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_link_v1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_link_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_link_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_link_v1, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_link_v1, &lv_font_montserratMedium_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_link_v1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_link_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_link_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_link_v1, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_link_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_link_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_link_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_link_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_link_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_link_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_link_k2
    ui->P3_wless_link_k2 = lv_label_create(ui->P3_wless_card_link);
    lv_obj_set_pos(ui->P3_wless_link_k2, 28, 141);
    lv_obj_set_size(ui->P3_wless_link_k2, 240, 27);
    lv_label_set_text(ui->P3_wless_link_k2, "丢包");
    lv_label_set_long_mode(ui->P3_wless_link_k2, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_link_k2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_link_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_link_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_link_k2, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_link_k2, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_link_k2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_link_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_link_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_link_k2, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_link_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_link_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_link_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_link_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_link_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_link_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_link_v2
    ui->P3_wless_link_v2 = lv_label_create(ui->P3_wless_card_link);
    lv_obj_set_pos(ui->P3_wless_link_v2, 340, 141);
    lv_obj_set_size(ui->P3_wless_link_v2, 220, 27);
    lv_label_set_text(ui->P3_wless_link_v2, "0 / 1024");
    lv_label_set_long_mode(ui->P3_wless_link_v2, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_link_v2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_link_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_link_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_link_v2, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_link_v2, &lv_font_montserratMedium_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_link_v2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_link_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_link_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_link_v2, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_link_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_link_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_link_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_link_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_link_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_link_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_link_k3
    ui->P3_wless_link_k3 = lv_label_create(ui->P3_wless_card_link);
    lv_obj_set_pos(ui->P3_wless_link_k3, 28, 183);
    lv_obj_set_size(ui->P3_wless_link_k3, 240, 27);
    lv_label_set_text(ui->P3_wless_link_k3, "上报周期");
    lv_label_set_long_mode(ui->P3_wless_link_k3, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_link_k3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_link_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_link_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_link_k3, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_link_k3, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_link_k3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_link_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_link_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_link_k3, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_link_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_link_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_link_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_link_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_link_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_link_k3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_link_v3
    ui->P3_wless_link_v3 = lv_label_create(ui->P3_wless_card_link);
    lv_obj_set_pos(ui->P3_wless_link_v3, 340, 183);
    lv_obj_set_size(ui->P3_wless_link_v3, 220, 27);
    lv_label_set_text(ui->P3_wless_link_v3, "1s");
    lv_label_set_long_mode(ui->P3_wless_link_v3, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_link_v3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_link_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_link_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_link_v3, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_link_v3, &lv_font_montserratMedium_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_link_v3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_link_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_link_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_link_v3, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_link_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_link_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_link_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_link_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_link_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_link_v3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_card_off
    ui->P3_wless_card_off = lv_obj_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_card_off, 664, 388);
    lv_obj_set_size(ui->P3_wless_card_off, 592, 232);
    lv_obj_set_scrollbar_mode(ui->P3_wless_card_off, LV_SCROLLBAR_MODE_OFF);

    //Write style for P3_wless_card_off, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_card_off, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P3_wless_card_off, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P3_wless_card_off, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P3_wless_card_off, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_card_off, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_card_off, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P3_wless_card_off, lv_color_hex(0x181E27), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P3_wless_card_off, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_card_off, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_card_off, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_card_off, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_card_off, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_card_off, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_off_t
    ui->P3_wless_off_t = lv_label_create(ui->P3_wless_card_off);
    lv_obj_set_pos(ui->P3_wless_off_t, 28, 11);
    lv_obj_set_size(ui->P3_wless_off_t, 420, 27);
    lv_label_set_text(ui->P3_wless_off_t, "离线策略");
    lv_label_set_long_mode(ui->P3_wless_off_t, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_off_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_off_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_off_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_off_t, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_off_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_off_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_off_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_off_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_off_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_off_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_off_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_off_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_off_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_off_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_off_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_off_box
    ui->P3_wless_off_box = lv_obj_create(ui->P3_wless_card_off);
    lv_obj_set_pos(ui->P3_wless_off_box, 28, 50);
    lv_obj_set_size(ui->P3_wless_off_box, 532, 62);
    lv_obj_set_scrollbar_mode(ui->P3_wless_off_box, LV_SCROLLBAR_MODE_OFF);

    //Write style for P3_wless_off_box, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_off_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_off_box, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_off_box, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P3_wless_off_box, lv_color_hex(0x321E10), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P3_wless_off_box, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_off_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_off_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_off_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_off_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_off_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_off_dot
    ui->P3_wless_off_dot = lv_obj_create(ui->P3_wless_off_box);
    lv_obj_set_pos(ui->P3_wless_off_dot, 18, 22);
    lv_obj_set_size(ui->P3_wless_off_dot, 14, 14);
    lv_obj_set_scrollbar_mode(ui->P3_wless_off_dot, LV_SCROLLBAR_MODE_OFF);

    //Write style for P3_wless_off_dot, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_off_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_off_dot, 7, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_off_dot, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P3_wless_off_dot, lv_color_hex(0xFFB22C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P3_wless_off_dot, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_off_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_off_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_off_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_off_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_off_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_off_1
    ui->P3_wless_off_1 = lv_label_create(ui->P3_wless_off_box);
    lv_obj_set_pos(ui->P3_wless_off_1, 48, 12);
    lv_obj_set_size(ui->P3_wless_off_1, 320, 24);
    lv_label_set_text(ui->P3_wless_off_1, "超过 10s 未上报 → 判定离线");
    lv_label_set_long_mode(ui->P3_wless_off_1, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_off_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_off_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_off_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_off_1, lv_color_hex(0xFFB22C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_off_1, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_off_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_off_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_off_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_off_1, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_off_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_off_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_off_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_off_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_off_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_off_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_off_2
    ui->P3_wless_off_2 = lv_label_create(ui->P3_wless_off_box);
    lv_obj_set_pos(ui->P3_wless_off_2, 48, 37);
    lv_obj_set_size(ui->P3_wless_off_2, 320, 23);
    lv_label_set_text(ui->P3_wless_off_2, "显示「--」并提示检查设备");
    lv_label_set_long_mode(ui->P3_wless_off_2, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_off_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_off_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_off_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_off_2, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_off_2, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_off_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_off_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_off_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_off_2, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_off_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_off_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_off_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_off_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_off_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_off_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_off_3
    ui->P3_wless_off_3 = lv_label_create(ui->P3_wless_card_off);
    lv_obj_set_pos(ui->P3_wless_off_3, 28, 133);
    lv_obj_set_size(ui->P3_wless_off_3, 460, 23);
    lv_label_set_text(ui->P3_wless_off_3, "离线时数值显示 --（灰色），不显示最后缓存值");
    lv_label_set_long_mode(ui->P3_wless_off_3, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_off_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_off_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_off_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_off_3, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_off_3, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_off_3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_off_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_off_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_off_3, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_off_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_off_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_off_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_off_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_off_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_off_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_nav_bg
    ui->P3_wless_nav_bg = lv_obj_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_nav_bg, 0, 632);
    lv_obj_set_size(ui->P3_wless_nav_bg, 1280, 88);
    lv_obj_set_scrollbar_mode(ui->P3_wless_nav_bg, LV_SCROLLBAR_MODE_OFF);

    //Write style for P3_wless_nav_bg, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_nav_bg, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P3_wless_nav_bg, lv_color_hex(0x12171E), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P3_wless_nav_bg, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_nav_sep
    ui->P3_wless_nav_sep = lv_obj_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_nav_sep, 0, 632);
    lv_obj_set_size(ui->P3_wless_nav_sep, 1280, 1);
    lv_obj_set_scrollbar_mode(ui->P3_wless_nav_sep, LV_SCROLLBAR_MODE_OFF);

    //Write style for P3_wless_nav_sep, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_nav_sep, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P3_wless_nav_sep, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P3_wless_nav_sep, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_ic_nav_overview
    ui->P3_wless_ic_nav_overview = lv_image_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_ic_nav_overview, 75, 650);
    lv_obj_set_size(ui->P3_wless_ic_nav_overview, 32, 32);
    lv_obj_add_flag(ui->P3_wless_ic_nav_overview, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P3_wless_ic_nav_overview, &_ic_home_teal_RGB565A8_32x32);
    lv_image_set_pivot(ui->P3_wless_ic_nav_overview, 50,50);
    lv_image_set_rotation(ui->P3_wless_ic_nav_overview, 0);

    //Write style for P3_wless_ic_nav_overview, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P3_wless_ic_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P3_wless_ic_nav_overview, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_lbl_nav_overview
    ui->P3_wless_lbl_nav_overview = lv_label_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_lbl_nav_overview, 31, 689);
    lv_obj_set_size(ui->P3_wless_lbl_nav_overview, 120, 22);
    lv_label_set_text(ui->P3_wless_lbl_nav_overview, "总览");
    lv_label_set_long_mode(ui->P3_wless_lbl_nav_overview, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_lbl_nav_overview, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_lbl_nav_overview, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_lbl_nav_overview, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_lbl_nav_overview, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_lbl_nav_overview, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_ic_nav_wired
    ui->P3_wless_ic_nav_wired = lv_image_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_ic_nav_wired, 258, 650);
    lv_obj_set_size(ui->P3_wless_ic_nav_wired, 32, 32);
    lv_obj_add_flag(ui->P3_wless_ic_nav_wired, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P3_wless_ic_nav_wired, &_ic_usb_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P3_wless_ic_nav_wired, 50,50);
    lv_image_set_rotation(ui->P3_wless_ic_nav_wired, 0);

    //Write style for P3_wless_ic_nav_wired, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P3_wless_ic_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P3_wless_ic_nav_wired, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_lbl_nav_wired
    ui->P3_wless_lbl_nav_wired = lv_label_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_lbl_nav_wired, 214, 689);
    lv_obj_set_size(ui->P3_wless_lbl_nav_wired, 120, 22);
    lv_label_set_text(ui->P3_wless_lbl_nav_wired, "有线体征");
    lv_label_set_long_mode(ui->P3_wless_lbl_nav_wired, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_lbl_nav_wired, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_lbl_nav_wired, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_lbl_nav_wired, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_lbl_nav_wired, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_lbl_nav_wired, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_nav_pill
    ui->P3_wless_nav_pill = lv_obj_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_nav_pill, 391, 642);
    lv_obj_set_size(ui->P3_wless_nav_pill, 132, 68);
    lv_obj_set_scrollbar_mode(ui->P3_wless_nav_pill, LV_SCROLLBAR_MODE_OFF);

    //Write style for P3_wless_nav_pill, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_nav_pill, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_nav_pill, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P3_wless_nav_pill, lv_color_hex(0x172C2F), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P3_wless_nav_pill, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_nav_ind
    ui->P3_wless_nav_ind = lv_obj_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_nav_ind, 427, 632);
    lv_obj_set_size(ui->P3_wless_nav_ind, 60, 3);
    lv_obj_set_scrollbar_mode(ui->P3_wless_nav_ind, LV_SCROLLBAR_MODE_OFF);

    //Write style for P3_wless_nav_ind, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_nav_ind, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P3_wless_nav_ind, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P3_wless_nav_ind, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_ic_nav_wless
    ui->P3_wless_ic_nav_wless = lv_image_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_ic_nav_wless, 441, 650);
    lv_obj_set_size(ui->P3_wless_ic_nav_wless, 32, 32);
    lv_obj_add_flag(ui->P3_wless_ic_nav_wless, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P3_wless_ic_nav_wless, &_ic_wifi_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P3_wless_ic_nav_wless, 50,50);
    lv_image_set_rotation(ui->P3_wless_ic_nav_wless, 0);

    //Write style for P3_wless_ic_nav_wless, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P3_wless_ic_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P3_wless_ic_nav_wless, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_lbl_nav_wless
    ui->P3_wless_lbl_nav_wless = lv_label_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_lbl_nav_wless, 397, 689);
    lv_obj_set_size(ui->P3_wless_lbl_nav_wless, 120, 22);
    lv_label_set_text(ui->P3_wless_lbl_nav_wless, "无线体征");
    lv_label_set_long_mode(ui->P3_wless_lbl_nav_wless, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_lbl_nav_wless, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_lbl_nav_wless, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_lbl_nav_wless, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_lbl_nav_wless, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_lbl_nav_wless, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_ic_nav_env
    ui->P3_wless_ic_nav_env = lv_image_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_ic_nav_env, 624, 650);
    lv_obj_set_size(ui->P3_wless_ic_nav_env, 32, 32);
    lv_obj_add_flag(ui->P3_wless_ic_nav_env, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P3_wless_ic_nav_env, &_ic_co2_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P3_wless_ic_nav_env, 50,50);
    lv_image_set_rotation(ui->P3_wless_ic_nav_env, 0);

    //Write style for P3_wless_ic_nav_env, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P3_wless_ic_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P3_wless_ic_nav_env, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_lbl_nav_env
    ui->P3_wless_lbl_nav_env = lv_label_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_lbl_nav_env, 580, 689);
    lv_obj_set_size(ui->P3_wless_lbl_nav_env, 120, 22);
    lv_label_set_text(ui->P3_wless_lbl_nav_env, "舱内环境");
    lv_label_set_long_mode(ui->P3_wless_lbl_nav_env, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_lbl_nav_env, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_lbl_nav_env, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_lbl_nav_env, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_lbl_nav_env, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_lbl_nav_env, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_ic_nav_drive
    ui->P3_wless_ic_nav_drive = lv_image_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_ic_nav_drive, 806, 650);
    lv_obj_set_size(ui->P3_wless_ic_nav_drive, 32, 32);
    lv_obj_add_flag(ui->P3_wless_ic_nav_drive, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P3_wless_ic_nav_drive, &_ic_brain_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P3_wless_ic_nav_drive, 50,50);
    lv_image_set_rotation(ui->P3_wless_ic_nav_drive, 0);

    //Write style for P3_wless_ic_nav_drive, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P3_wless_ic_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P3_wless_ic_nav_drive, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_lbl_nav_drive
    ui->P3_wless_lbl_nav_drive = lv_label_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_lbl_nav_drive, 762, 689);
    lv_obj_set_size(ui->P3_wless_lbl_nav_drive, 120, 22);
    lv_label_set_text(ui->P3_wless_lbl_nav_drive, "行车分析");
    lv_label_set_long_mode(ui->P3_wless_lbl_nav_drive, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_lbl_nav_drive, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_lbl_nav_drive, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_lbl_nav_drive, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_lbl_nav_drive, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_lbl_nav_drive, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_ic_nav_alarm
    ui->P3_wless_ic_nav_alarm = lv_image_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_ic_nav_alarm, 989, 650);
    lv_obj_set_size(ui->P3_wless_ic_nav_alarm, 32, 32);
    lv_obj_add_flag(ui->P3_wless_ic_nav_alarm, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P3_wless_ic_nav_alarm, &_ic_bell_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P3_wless_ic_nav_alarm, 50,50);
    lv_image_set_rotation(ui->P3_wless_ic_nav_alarm, 0);

    //Write style for P3_wless_ic_nav_alarm, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P3_wless_ic_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P3_wless_ic_nav_alarm, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_lbl_nav_alarm
    ui->P3_wless_lbl_nav_alarm = lv_label_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_lbl_nav_alarm, 945, 689);
    lv_obj_set_size(ui->P3_wless_lbl_nav_alarm, 120, 22);
    lv_label_set_text(ui->P3_wless_lbl_nav_alarm, "智能预警");
    lv_label_set_long_mode(ui->P3_wless_lbl_nav_alarm, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_lbl_nav_alarm, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_lbl_nav_alarm, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_lbl_nav_alarm, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_lbl_nav_alarm, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_lbl_nav_alarm, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_ic_nav_setting
    ui->P3_wless_ic_nav_setting = lv_image_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_ic_nav_setting, 1172, 650);
    lv_obj_set_size(ui->P3_wless_ic_nav_setting, 32, 32);
    lv_obj_add_flag(ui->P3_wless_ic_nav_setting, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P3_wless_ic_nav_setting, &_ic_sliders_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P3_wless_ic_nav_setting, 50,50);
    lv_image_set_rotation(ui->P3_wless_ic_nav_setting, 0);

    //Write style for P3_wless_ic_nav_setting, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P3_wless_ic_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P3_wless_ic_nav_setting, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P3_wless_lbl_nav_setting
    ui->P3_wless_lbl_nav_setting = lv_label_create(ui->P3_wless);
    lv_obj_set_pos(ui->P3_wless_lbl_nav_setting, 1128, 689);
    lv_obj_set_size(ui->P3_wless_lbl_nav_setting, 120, 22);
    lv_label_set_text(ui->P3_wless_lbl_nav_setting, "设置");
    lv_label_set_long_mode(ui->P3_wless_lbl_nav_setting, LV_LABEL_LONG_WRAP);

    //Write style for P3_wless_lbl_nav_setting, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P3_wless_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P3_wless_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P3_wless_lbl_nav_setting, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P3_wless_lbl_nav_setting, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P3_wless_lbl_nav_setting, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P3_wless_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P3_wless_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P3_wless_lbl_nav_setting, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P3_wless_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P3_wless_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P3_wless_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P3_wless_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P3_wless_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P3_wless_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of P3_wless.


    //Update current screen layout.
    lv_obj_update_layout(ui->P3_wless);

}
