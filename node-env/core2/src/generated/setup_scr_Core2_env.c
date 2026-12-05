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



void setup_scr_Core2_env(lv_ui *ui)
{
    //Write codes Core2_env
    ui->Core2_env = lv_obj_create(NULL);
    lv_obj_set_size(ui->Core2_env, 320, 240);
    lv_obj_set_scrollbar_mode(ui->Core2_env, LV_SCROLLBAR_MODE_OFF);

    //Write style for Core2_env, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Core2_env, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Core2_env, lv_color_hex(0x0D1117), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Core2_env, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_hdr_sep
    ui->Core2_env_hdr_sep = lv_obj_create(ui->Core2_env);
    lv_obj_set_pos(ui->Core2_env_hdr_sep, 0, 30);
    lv_obj_set_size(ui->Core2_env_hdr_sep, 320, 1);
    lv_obj_set_scrollbar_mode(ui->Core2_env_hdr_sep, LV_SCROLLBAR_MODE_OFF);

    //Write style for Core2_env_hdr_sep, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_hdr_sep, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Core2_env_hdr_sep, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Core2_env_hdr_sep, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_lbl_brand
    ui->Core2_env_lbl_brand = lv_label_create(ui->Core2_env);
    lv_obj_set_pos(ui->Core2_env_lbl_brand, 8, 6);
    lv_obj_set_size(ui->Core2_env_lbl_brand, 74, 19);
    lv_label_set_text(ui->Core2_env_lbl_brand, "cabin-vital");
    lv_label_set_long_mode(ui->Core2_env_lbl_brand, LV_LABEL_LONG_WRAP);

    //Write style for Core2_env_lbl_brand, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Core2_env_lbl_brand, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Core2_env_lbl_brand, &lv_font_montserratMedium_13, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Core2_env_lbl_brand, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Core2_env_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Core2_env_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Core2_env_lbl_brand, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_lbl_sub
    ui->Core2_env_lbl_sub = lv_label_create(ui->Core2_env);
    lv_obj_set_pos(ui->Core2_env_lbl_sub, 84, 6);
    lv_obj_set_size(ui->Core2_env_lbl_sub, 90, 19);
    lv_label_set_text(ui->Core2_env_lbl_sub, "· Core2 舱内环境");
    lv_label_set_long_mode(ui->Core2_env_lbl_sub, LV_LABEL_LONG_WRAP);

    //Write style for Core2_env_lbl_sub, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Core2_env_lbl_sub, lv_color_hex(0x606A76), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Core2_env_lbl_sub, &lv_font_SourceHanSerifSC_Regular_11, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Core2_env_lbl_sub, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Core2_env_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Core2_env_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Core2_env_lbl_sub, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_batt_body
    ui->Core2_env_batt_body = lv_obj_create(ui->Core2_env);
    lv_obj_set_pos(ui->Core2_env_batt_body, 214, 7);
    lv_obj_set_size(ui->Core2_env_batt_body, 17, 10);
    lv_obj_set_scrollbar_mode(ui->Core2_env_batt_body, LV_SCROLLBAR_MODE_OFF);

    //Write style for Core2_env_batt_body, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_batt_body, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->Core2_env_batt_body, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->Core2_env_batt_body, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->Core2_env_batt_body, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_batt_body, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_batt_body, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_batt_body, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_batt_body, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_batt_body, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_batt_body, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_batt_body, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_batt_cap
    ui->Core2_env_batt_cap = lv_obj_create(ui->Core2_env);
    lv_obj_set_pos(ui->Core2_env_batt_cap, 232, 10);
    lv_obj_set_size(ui->Core2_env_batt_cap, 3, 4);
    lv_obj_set_scrollbar_mode(ui->Core2_env_batt_cap, LV_SCROLLBAR_MODE_OFF);

    //Write style for Core2_env_batt_cap, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_batt_cap, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_batt_cap, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_batt_cap, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Core2_env_batt_cap, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Core2_env_batt_cap, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_batt_cap, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_batt_cap, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_batt_cap, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_batt_cap, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_batt_cap, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_batt_fill
    ui->Core2_env_batt_fill = lv_obj_create(ui->Core2_env);
    lv_obj_set_pos(ui->Core2_env_batt_fill, 216, 9);
    lv_obj_set_size(ui->Core2_env_batt_fill, 11, 6);
    lv_obj_set_scrollbar_mode(ui->Core2_env_batt_fill, LV_SCROLLBAR_MODE_OFF);

    //Write style for Core2_env_batt_fill, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_batt_fill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_batt_fill, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_batt_fill, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Core2_env_batt_fill, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Core2_env_batt_fill, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_batt_fill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_batt_fill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_batt_fill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_batt_fill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_batt_fill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_lbl_batt
    ui->Core2_env_lbl_batt = lv_label_create(ui->Core2_env);
    lv_obj_set_pos(ui->Core2_env_lbl_batt, 237, 7);
    lv_obj_set_size(ui->Core2_env_lbl_batt, 31, 16);
    lv_label_set_text(ui->Core2_env_lbl_batt, "86%");
    lv_label_set_long_mode(ui->Core2_env_lbl_batt, LV_LABEL_LONG_WRAP);

    //Write style for Core2_env_lbl_batt, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_lbl_batt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_lbl_batt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Core2_env_lbl_batt, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Core2_env_lbl_batt, &lv_font_montserratMedium_11, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Core2_env_lbl_batt, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Core2_env_lbl_batt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Core2_env_lbl_batt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Core2_env_lbl_batt, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_lbl_batt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_lbl_batt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_lbl_batt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_lbl_batt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_lbl_batt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_lbl_batt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_lbl_time
    ui->Core2_env_lbl_time = lv_label_create(ui->Core2_env);
    lv_obj_set_pos(ui->Core2_env_lbl_time, 267, 4);
    lv_obj_set_size(ui->Core2_env_lbl_time, 45, 23);
    lv_label_set_text(ui->Core2_env_lbl_time, "10:24");
    lv_label_set_long_mode(ui->Core2_env_lbl_time, LV_LABEL_LONG_WRAP);

    //Write style for Core2_env_lbl_time, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Core2_env_lbl_time, lv_color_hex(0xE6EDF3), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Core2_env_lbl_time, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Core2_env_lbl_time, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Core2_env_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Core2_env_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Core2_env_lbl_time, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_card_co2
    ui->Core2_env_card_co2 = lv_obj_create(ui->Core2_env);
    lv_obj_set_pos(ui->Core2_env_card_co2, 8, 36);
    lv_obj_set_size(ui->Core2_env_card_co2, 150, 176);
    lv_obj_set_scrollbar_mode(ui->Core2_env_card_co2, LV_SCROLLBAR_MODE_OFF);

    //Write style for Core2_env_card_co2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_card_co2, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->Core2_env_card_co2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->Core2_env_card_co2, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->Core2_env_card_co2, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_card_co2, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_card_co2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Core2_env_card_co2, lv_color_hex(0x181E27), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Core2_env_card_co2, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_card_co2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_card_co2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_card_co2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_card_co2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_card_co2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_co2_t
    ui->Core2_env_co2_t = lv_label_create(ui->Core2_env_card_co2);
    lv_obj_set_pos(ui->Core2_env_co2_t, 8, 5);
    lv_obj_set_size(ui->Core2_env_co2_t, 55, 20);
    lv_label_set_text(ui->Core2_env_co2_t, "CO2 浓度");
    lv_label_set_long_mode(ui->Core2_env_co2_t, LV_LABEL_LONG_WRAP);

    //Write style for Core2_env_co2_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_co2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_co2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Core2_env_co2_t, lv_color_hex(0xC9D1D9), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Core2_env_co2_t, &lv_font_SourceHanSerifSC_Regular_12, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Core2_env_co2_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Core2_env_co2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Core2_env_co2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Core2_env_co2_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_co2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_co2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_co2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_co2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_co2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_co2_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_co2_lv
    ui->Core2_env_co2_lv = lv_label_create(ui->Core2_env_card_co2);
    lv_obj_set_pos(ui->Core2_env_co2_lv, 113, 5);
    lv_obj_set_size(ui->Core2_env_co2_lv, 29, 20);
    lv_label_set_text(ui->Core2_env_co2_lv, "--");
    lv_label_set_long_mode(ui->Core2_env_co2_lv, LV_LABEL_LONG_WRAP);

    //Write style for Core2_env_co2_lv, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_co2_lv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_co2_lv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Core2_env_co2_lv, lv_color_hex(0x606A76), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Core2_env_co2_lv, &lv_font_SourceHanSerifSC_Regular_12, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Core2_env_co2_lv, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Core2_env_co2_lv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Core2_env_co2_lv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Core2_env_co2_lv, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_co2_lv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_co2_lv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_co2_lv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_co2_lv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_co2_lv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_co2_lv, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_co2_v
    ui->Core2_env_co2_v = lv_label_create(ui->Core2_env_card_co2);
    lv_obj_set_pos(ui->Core2_env_co2_v, 16, 39);
    lv_obj_set_size(ui->Core2_env_co2_v, 81, 40);
    lv_label_set_text(ui->Core2_env_co2_v, "--");
    lv_label_set_long_mode(ui->Core2_env_co2_v, LV_LABEL_LONG_WRAP);

    //Write style for Core2_env_co2_v, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_co2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_co2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Core2_env_co2_v, lv_color_hex(0xE6EDF3), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Core2_env_co2_v, &lv_font_montserratMedium_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Core2_env_co2_v, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Core2_env_co2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Core2_env_co2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Core2_env_co2_v, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_co2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_co2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_co2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_co2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_co2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_co2_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_co2_u
    ui->Core2_env_co2_u = lv_label_create(ui->Core2_env_card_co2);
    lv_obj_set_pos(ui->Core2_env_co2_u, 98, 59);
    lv_obj_set_size(ui->Core2_env_co2_u, 33, 18);
    lv_label_set_text(ui->Core2_env_co2_u, "ppm");
    lv_label_set_long_mode(ui->Core2_env_co2_u, LV_LABEL_LONG_WRAP);

    //Write style for Core2_env_co2_u, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_co2_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_co2_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Core2_env_co2_u, lv_color_hex(0x606A76), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Core2_env_co2_u, &lv_font_montserratMedium_12, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Core2_env_co2_u, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Core2_env_co2_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Core2_env_co2_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Core2_env_co2_u, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_co2_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_co2_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_co2_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_co2_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_co2_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_co2_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_co2_hint
    ui->Core2_env_co2_hint = lv_label_create(ui->Core2_env_card_co2);
    lv_obj_set_pos(ui->Core2_env_co2_hint, 16, 81);
    lv_obj_set_size(ui->Core2_env_co2_hint, 82, 17);
    lv_label_set_text(ui->Core2_env_co2_hint, "--");
    lv_label_set_long_mode(ui->Core2_env_co2_hint, LV_LABEL_LONG_WRAP);

    //Write style for Core2_env_co2_hint, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_co2_hint, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_co2_hint, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Core2_env_co2_hint, lv_color_hex(0x606A76), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Core2_env_co2_hint, &lv_font_SourceHanSerifSC_Regular_10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Core2_env_co2_hint, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Core2_env_co2_hint, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Core2_env_co2_hint, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Core2_env_co2_hint, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_co2_hint, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_co2_hint, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_co2_hint, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_co2_hint, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_co2_hint, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_co2_hint, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_upd_cd
    ui->Core2_env_upd_cd = lv_label_create(ui->Core2_env_card_co2);
    lv_obj_set_pos(ui->Core2_env_upd_cd, 105, 109);
    lv_obj_set_size(ui->Core2_env_upd_cd, 29, 17);
    lv_label_set_text(ui->Core2_env_upd_cd, "2 s");
    lv_label_set_long_mode(ui->Core2_env_upd_cd, LV_LABEL_LONG_WRAP);

    //Write style for Core2_env_upd_cd, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_upd_cd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_upd_cd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Core2_env_upd_cd, lv_color_hex(0x409CFF), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Core2_env_upd_cd, &lv_font_montserratMedium_10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Core2_env_upd_cd, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Core2_env_upd_cd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Core2_env_upd_cd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Core2_env_upd_cd, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_upd_cd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_upd_cd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_upd_cd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_upd_cd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_upd_cd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_upd_cd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_upd_bar_bg
    ui->Core2_env_upd_bar_bg = lv_obj_create(ui->Core2_env_card_co2);
    lv_obj_set_pos(ui->Core2_env_upd_bar_bg, 16, 128);
    lv_obj_set_size(ui->Core2_env_upd_bar_bg, 118, 4);
    lv_obj_set_scrollbar_mode(ui->Core2_env_upd_bar_bg, LV_SCROLLBAR_MODE_OFF);

    //Write style for Core2_env_upd_bar_bg, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_upd_bar_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_upd_bar_bg, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_upd_bar_bg, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Core2_env_upd_bar_bg, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Core2_env_upd_bar_bg, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_upd_bar_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_upd_bar_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_upd_bar_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_upd_bar_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_upd_bar_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_upd_bar_fill
    ui->Core2_env_upd_bar_fill = lv_obj_create(ui->Core2_env_card_co2);
    lv_obj_set_pos(ui->Core2_env_upd_bar_fill, 16, 128);
    lv_obj_set_size(ui->Core2_env_upd_bar_fill, 65, 4);
    lv_obj_set_scrollbar_mode(ui->Core2_env_upd_bar_fill, LV_SCROLLBAR_MODE_OFF);

    //Write style for Core2_env_upd_bar_fill, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_upd_bar_fill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_upd_bar_fill, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_upd_bar_fill, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Core2_env_upd_bar_fill, lv_color_hex(0x409CFF), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Core2_env_upd_bar_fill, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_upd_bar_fill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_upd_bar_fill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_upd_bar_fill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_upd_bar_fill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_upd_bar_fill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_bar_bg
    ui->Core2_env_bar_bg = lv_obj_create(ui->Core2_env_card_co2);
    lv_obj_set_pos(ui->Core2_env_bar_bg, 16, 150);
    lv_obj_set_size(ui->Core2_env_bar_bg, 110, 6);
    lv_obj_set_scrollbar_mode(ui->Core2_env_bar_bg, LV_SCROLLBAR_MODE_OFF);

    //Write style for Core2_env_bar_bg, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_bar_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_bar_bg, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_bar_bg, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Core2_env_bar_bg, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Core2_env_bar_bg, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_bar_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_bar_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_bar_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_bar_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_bar_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_bar_fill
    ui->Core2_env_bar_fill = lv_obj_create(ui->Core2_env_card_co2);
    lv_obj_set_pos(ui->Core2_env_bar_fill, 16, 150);
    lv_obj_set_size(ui->Core2_env_bar_fill, 0, 6);
    lv_obj_set_scrollbar_mode(ui->Core2_env_bar_fill, LV_SCROLLBAR_MODE_OFF);

    //Write style for Core2_env_bar_fill, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_bar_fill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_bar_fill, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_bar_fill, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Core2_env_bar_fill, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Core2_env_bar_fill, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_bar_fill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_bar_fill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_bar_fill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_bar_fill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_bar_fill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_tick_800
    ui->Core2_env_tick_800 = lv_obj_create(ui->Core2_env_card_co2);
    lv_obj_set_pos(ui->Core2_env_tick_800, 44, 148);
    lv_obj_set_size(ui->Core2_env_tick_800, 1, 10);
    lv_obj_set_scrollbar_mode(ui->Core2_env_tick_800, LV_SCROLLBAR_MODE_OFF);

    //Write style for Core2_env_tick_800, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_tick_800, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_tick_800, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_tick_800, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Core2_env_tick_800, lv_color_hex(0xC9D1D9), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Core2_env_tick_800, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_tick_800, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_tick_800, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_tick_800, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_tick_800, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_tick_800, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_lbl_800
    ui->Core2_env_lbl_800 = lv_label_create(ui->Core2_env_card_co2);
    lv_obj_set_pos(ui->Core2_env_lbl_800, 32, 159);
    lv_obj_set_size(ui->Core2_env_lbl_800, 24, 15);
    lv_label_set_text(ui->Core2_env_lbl_800, "800");
    lv_label_set_long_mode(ui->Core2_env_lbl_800, LV_LABEL_LONG_WRAP);

    //Write style for Core2_env_lbl_800, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_lbl_800, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_lbl_800, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Core2_env_lbl_800, lv_color_hex(0x606A76), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Core2_env_lbl_800, &lv_font_montserratMedium_10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Core2_env_lbl_800, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Core2_env_lbl_800, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Core2_env_lbl_800, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Core2_env_lbl_800, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_lbl_800, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_lbl_800, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_lbl_800, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_lbl_800, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_lbl_800, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_lbl_800, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_tick_1500
    ui->Core2_env_tick_1500 = lv_obj_create(ui->Core2_env_card_co2);
    lv_obj_set_pos(ui->Core2_env_tick_1500, 92, 148);
    lv_obj_set_size(ui->Core2_env_tick_1500, 1, 10);
    lv_obj_set_scrollbar_mode(ui->Core2_env_tick_1500, LV_SCROLLBAR_MODE_OFF);

    //Write style for Core2_env_tick_1500, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_tick_1500, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_tick_1500, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_tick_1500, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Core2_env_tick_1500, lv_color_hex(0xC9D1D9), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Core2_env_tick_1500, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_tick_1500, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_tick_1500, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_tick_1500, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_tick_1500, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_tick_1500, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_lbl_1500
    ui->Core2_env_lbl_1500 = lv_label_create(ui->Core2_env_card_co2);
    lv_obj_set_pos(ui->Core2_env_lbl_1500, 78, 159);
    lv_obj_set_size(ui->Core2_env_lbl_1500, 28, 15);
    lv_label_set_text(ui->Core2_env_lbl_1500, "1500");
    lv_label_set_long_mode(ui->Core2_env_lbl_1500, LV_LABEL_LONG_WRAP);

    //Write style for Core2_env_lbl_1500, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_lbl_1500, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_lbl_1500, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Core2_env_lbl_1500, lv_color_hex(0x606A76), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Core2_env_lbl_1500, &lv_font_montserratMedium_10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Core2_env_lbl_1500, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Core2_env_lbl_1500, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Core2_env_lbl_1500, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Core2_env_lbl_1500, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_lbl_1500, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_lbl_1500, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_lbl_1500, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_lbl_1500, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_lbl_1500, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_lbl_1500, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_card_temp
    ui->Core2_env_card_temp = lv_obj_create(ui->Core2_env);
    lv_obj_set_pos(ui->Core2_env_card_temp, 166, 36);
    lv_obj_set_size(ui->Core2_env_card_temp, 146, 84);
    lv_obj_set_scrollbar_mode(ui->Core2_env_card_temp, LV_SCROLLBAR_MODE_OFF);

    //Write style for Core2_env_card_temp, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_card_temp, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->Core2_env_card_temp, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->Core2_env_card_temp, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->Core2_env_card_temp, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_card_temp, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_card_temp, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Core2_env_card_temp, lv_color_hex(0x181E27), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Core2_env_card_temp, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_card_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_card_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_card_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_card_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_card_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_temp_t
    ui->Core2_env_temp_t = lv_label_create(ui->Core2_env_card_temp);
    lv_obj_set_pos(ui->Core2_env_temp_t, 8, 5);
    lv_obj_set_size(ui->Core2_env_temp_t, 28, 20);
    lv_label_set_text(ui->Core2_env_temp_t, "温度");
    lv_label_set_long_mode(ui->Core2_env_temp_t, LV_LABEL_LONG_WRAP);

    //Write style for Core2_env_temp_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_temp_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_temp_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Core2_env_temp_t, lv_color_hex(0xC9D1D9), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Core2_env_temp_t, &lv_font_SourceHanSerifSC_Regular_12, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Core2_env_temp_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Core2_env_temp_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Core2_env_temp_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Core2_env_temp_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_temp_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_temp_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_temp_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_temp_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_temp_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_temp_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_temp_v
    ui->Core2_env_temp_v = lv_label_create(ui->Core2_env_card_temp);
    lv_obj_set_pos(ui->Core2_env_temp_v, 8, 30);
    lv_obj_set_size(ui->Core2_env_temp_v, 64, 35);
    lv_label_set_text(ui->Core2_env_temp_v, "--");
    lv_label_set_long_mode(ui->Core2_env_temp_v, LV_LABEL_LONG_WRAP);

    //Write style for Core2_env_temp_v, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_temp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_temp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Core2_env_temp_v, lv_color_hex(0x409CFF), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Core2_env_temp_v, &lv_font_montserratMedium_26, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Core2_env_temp_v, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Core2_env_temp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Core2_env_temp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Core2_env_temp_v, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_temp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_temp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_temp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_temp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_temp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_temp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_temp_u
    ui->Core2_env_temp_u = lv_label_create(ui->Core2_env_card_temp);
    lv_obj_set_pos(ui->Core2_env_temp_u, 73, 44);
    lv_obj_set_size(ui->Core2_env_temp_u, 18, 23);
    lv_label_set_text(ui->Core2_env_temp_u, "℃");
    lv_label_set_long_mode(ui->Core2_env_temp_u, LV_LABEL_LONG_WRAP);

    //Write style for Core2_env_temp_u, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_temp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_temp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Core2_env_temp_u, lv_color_hex(0x409CFF), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Core2_env_temp_u, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Core2_env_temp_u, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Core2_env_temp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Core2_env_temp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Core2_env_temp_u, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_temp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_temp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_temp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_temp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_temp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_temp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_temp_h
    ui->Core2_env_temp_h = lv_label_create(ui->Core2_env_card_temp);
    lv_obj_set_pos(ui->Core2_env_temp_h, 8, 63);
    lv_obj_set_size(ui->Core2_env_temp_h, 98, 17);
    lv_label_set_text(ui->Core2_env_temp_h, "--");
    lv_label_set_long_mode(ui->Core2_env_temp_h, LV_LABEL_LONG_WRAP);

    //Write style for Core2_env_temp_h, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_temp_h, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_temp_h, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Core2_env_temp_h, lv_color_hex(0x606A76), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Core2_env_temp_h, &lv_font_SourceHanSerifSC_Regular_10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Core2_env_temp_h, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Core2_env_temp_h, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Core2_env_temp_h, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Core2_env_temp_h, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_temp_h, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_temp_h, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_temp_h, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_temp_h, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_temp_h, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_temp_h, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_card_hum
    ui->Core2_env_card_hum = lv_obj_create(ui->Core2_env);
    lv_obj_set_pos(ui->Core2_env_card_hum, 166, 128);
    lv_obj_set_size(ui->Core2_env_card_hum, 146, 84);
    lv_obj_set_scrollbar_mode(ui->Core2_env_card_hum, LV_SCROLLBAR_MODE_OFF);

    //Write style for Core2_env_card_hum, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_card_hum, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->Core2_env_card_hum, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->Core2_env_card_hum, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->Core2_env_card_hum, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_card_hum, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_card_hum, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Core2_env_card_hum, lv_color_hex(0x181E27), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Core2_env_card_hum, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_card_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_card_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_card_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_card_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_card_hum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_hum_t
    ui->Core2_env_hum_t = lv_label_create(ui->Core2_env_card_hum);
    lv_obj_set_pos(ui->Core2_env_hum_t, 8, 5);
    lv_obj_set_size(ui->Core2_env_hum_t, 28, 20);
    lv_label_set_text(ui->Core2_env_hum_t, "湿度");
    lv_label_set_long_mode(ui->Core2_env_hum_t, LV_LABEL_LONG_WRAP);

    //Write style for Core2_env_hum_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_hum_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_hum_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Core2_env_hum_t, lv_color_hex(0xC9D1D9), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Core2_env_hum_t, &lv_font_SourceHanSerifSC_Regular_12, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Core2_env_hum_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Core2_env_hum_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Core2_env_hum_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Core2_env_hum_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_hum_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_hum_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_hum_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_hum_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_hum_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_hum_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_hum_v
    ui->Core2_env_hum_v = lv_label_create(ui->Core2_env_card_hum);
    lv_obj_set_pos(ui->Core2_env_hum_v, 8, 30);
    lv_obj_set_size(ui->Core2_env_hum_v, 48, 35);
    lv_label_set_text(ui->Core2_env_hum_v, "--");
    lv_label_set_long_mode(ui->Core2_env_hum_v, LV_LABEL_LONG_WRAP);

    //Write style for Core2_env_hum_v, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_hum_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_hum_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Core2_env_hum_v, lv_color_hex(0x409CFF), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Core2_env_hum_v, &lv_font_montserratMedium_26, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Core2_env_hum_v, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Core2_env_hum_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Core2_env_hum_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Core2_env_hum_v, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_hum_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_hum_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_hum_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_hum_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_hum_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_hum_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_hum_u
    ui->Core2_env_hum_u = lv_label_create(ui->Core2_env_card_hum);
    lv_obj_set_pos(ui->Core2_env_hum_u, 57, 45);
    lv_obj_set_size(ui->Core2_env_hum_u, 16, 20);
    lv_label_set_text(ui->Core2_env_hum_u, "%");
    lv_label_set_long_mode(ui->Core2_env_hum_u, LV_LABEL_LONG_WRAP);

    //Write style for Core2_env_hum_u, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_hum_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_hum_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Core2_env_hum_u, lv_color_hex(0x409CFF), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Core2_env_hum_u, &lv_font_montserratMedium_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Core2_env_hum_u, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Core2_env_hum_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Core2_env_hum_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Core2_env_hum_u, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_hum_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_hum_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_hum_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_hum_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_hum_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_hum_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_hum_h
    ui->Core2_env_hum_h = lv_label_create(ui->Core2_env_card_hum);
    lv_obj_set_pos(ui->Core2_env_hum_h, 8, 63);
    lv_obj_set_size(ui->Core2_env_hum_h, 98, 17);
    lv_label_set_text(ui->Core2_env_hum_h, "舒适区间 40~60 %");
    lv_label_set_long_mode(ui->Core2_env_hum_h, LV_LABEL_LONG_WRAP);

    //Write style for Core2_env_hum_h, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_hum_h, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_hum_h, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Core2_env_hum_h, lv_color_hex(0x606A76), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Core2_env_hum_h, &lv_font_SourceHanSerifSC_Regular_10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Core2_env_hum_h, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Core2_env_hum_h, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Core2_env_hum_h, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Core2_env_hum_h, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_hum_h, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_hum_h, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_hum_h, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_hum_h, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_hum_h, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_hum_h, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_bot_sep
    ui->Core2_env_bot_sep = lv_obj_create(ui->Core2_env);
    lv_obj_set_pos(ui->Core2_env_bot_sep, 0, 220);
    lv_obj_set_size(ui->Core2_env_bot_sep, 320, 1);
    lv_obj_set_scrollbar_mode(ui->Core2_env_bot_sep, LV_SCROLLBAR_MODE_OFF);

    //Write style for Core2_env_bot_sep, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_bot_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_bot_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_bot_sep, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Core2_env_bot_sep, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Core2_env_bot_sep, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_bot_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_bot_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_bot_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_bot_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_bot_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_bot_dot
    ui->Core2_env_bot_dot = lv_obj_create(ui->Core2_env);
    lv_obj_set_pos(ui->Core2_env_bot_dot, 12, 227);
    lv_obj_set_size(ui->Core2_env_bot_dot, 6, 6);
    lv_obj_set_scrollbar_mode(ui->Core2_env_bot_dot, LV_SCROLLBAR_MODE_OFF);

    //Write style for Core2_env_bot_dot, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_bot_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_bot_dot, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_bot_dot, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Core2_env_bot_dot, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Core2_env_bot_dot, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_bot_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_bot_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_bot_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_bot_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_bot_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_bot_sensor
    ui->Core2_env_bot_sensor = lv_label_create(ui->Core2_env);
    lv_obj_set_pos(ui->Core2_env_bot_sensor, 24, 224);
    lv_obj_set_size(ui->Core2_env_bot_sensor, 94, 19);
    lv_label_set_text(ui->Core2_env_bot_sensor, "CO2 传感器 · 在线");
    lv_label_set_long_mode(ui->Core2_env_bot_sensor, LV_LABEL_LONG_WRAP);

    //Write style for Core2_env_bot_sensor, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_bot_sensor, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_bot_sensor, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Core2_env_bot_sensor, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Core2_env_bot_sensor, &lv_font_SourceHanSerifSC_Regular_11, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Core2_env_bot_sensor, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Core2_env_bot_sensor, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Core2_env_bot_sensor, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Core2_env_bot_sensor, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_bot_sensor, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_bot_sensor, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_bot_sensor, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_bot_sensor, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_bot_sensor, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_bot_sensor, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Core2_env_bot_tx
    ui->Core2_env_bot_tx = lv_label_create(ui->Core2_env);
    lv_obj_set_pos(ui->Core2_env_bot_tx, 208, 221);
    lv_obj_set_size(ui->Core2_env_bot_tx, 104, 19);
    lv_label_set_text(ui->Core2_env_bot_tx, "TX 37 · 失败 0");
    lv_label_set_long_mode(ui->Core2_env_bot_tx, LV_LABEL_LONG_WRAP);

    //Write style for Core2_env_bot_tx, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Core2_env_bot_tx, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Core2_env_bot_tx, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Core2_env_bot_tx, lv_color_hex(0x606A76), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Core2_env_bot_tx, &lv_font_SourceHanSerifSC_Regular_11, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Core2_env_bot_tx, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Core2_env_bot_tx, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Core2_env_bot_tx, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Core2_env_bot_tx, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Core2_env_bot_tx, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Core2_env_bot_tx, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Core2_env_bot_tx, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Core2_env_bot_tx, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Core2_env_bot_tx, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Core2_env_bot_tx, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of Core2_env.


    //Update current screen layout.
    lv_obj_update_layout(ui->Core2_env);

}
