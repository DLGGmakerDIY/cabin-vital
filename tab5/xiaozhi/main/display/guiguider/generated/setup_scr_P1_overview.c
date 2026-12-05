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



void setup_scr_P1_overview(lv_ui *ui)
{
    //Write codes P1_overview
    /* 小智融合：根对象必须在创建时挂到宿主容器，不能再当独立 screen。 */
    ui->P1_overview = lv_obj_create(gg_get_host_parent());
    lv_obj_set_size(ui->P1_overview, 1280, 720);
    lv_obj_set_scrollbar_mode(ui->P1_overview, LV_SCROLLBAR_MODE_OFF);

    //Write style for P1_overview, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P1_overview, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P1_overview, lv_color_hex(0x0D1117), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P1_overview, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_hdr_bg
    ui->P1_overview_hdr_bg = lv_obj_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_hdr_bg, 0, 0);
    lv_obj_set_size(ui->P1_overview_hdr_bg, 1280, 64);
    lv_obj_set_scrollbar_mode(ui->P1_overview_hdr_bg, LV_SCROLLBAR_MODE_OFF);

    //Write style for P1_overview_hdr_bg, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_hdr_bg, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P1_overview_hdr_bg, lv_color_hex(0x12171E), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P1_overview_hdr_bg, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_hdr_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_hdr_sep
    ui->P1_overview_hdr_sep = lv_obj_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_hdr_sep, 0, 63);
    lv_obj_set_size(ui->P1_overview_hdr_sep, 1280, 1);
    lv_obj_set_scrollbar_mode(ui->P1_overview_hdr_sep, LV_SCROLLBAR_MODE_OFF);

    //Write style for P1_overview_hdr_sep, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_hdr_sep, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P1_overview_hdr_sep, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P1_overview_hdr_sep, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_hdr_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_lbl_brand
    ui->P1_overview_lbl_brand = lv_label_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_lbl_brand, 28, 18);
    lv_obj_set_size(ui->P1_overview_lbl_brand, 180, 28);
    lv_label_set_text(ui->P1_overview_lbl_brand, "cabin-vital");
    lv_label_set_long_mode(ui->P1_overview_lbl_brand, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_lbl_brand, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_lbl_brand, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_lbl_brand, &lv_font_montserratMedium_24, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_lbl_brand, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_lbl_brand, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_lbl_brand, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_lbl_sub
    ui->P1_overview_lbl_sub = lv_label_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_lbl_sub, 176, 22);
    lv_obj_set_size(ui->P1_overview_lbl_sub, 260, 24);
    lv_label_set_text(ui->P1_overview_lbl_sub, "座舱生命体征监护主机");
    lv_label_set_long_mode(ui->P1_overview_lbl_sub, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_lbl_sub, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_lbl_sub, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_lbl_sub, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_lbl_sub, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_lbl_sub, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_lbl_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_dev_capsule
    ui->P1_overview_dev_capsule = lv_obj_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_dev_capsule, 580, 16);
    lv_obj_set_size(ui->P1_overview_dev_capsule, 220, 36);
    lv_obj_set_scrollbar_mode(ui->P1_overview_dev_capsule, LV_SCROLLBAR_MODE_OFF);

    //Write style for P1_overview_dev_capsule, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_dev_capsule, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P1_overview_dev_capsule, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P1_overview_dev_capsule, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P1_overview_dev_capsule, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_dev_capsule, 18, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_dev_capsule, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P1_overview_dev_capsule, lv_color_hex(0x141C22), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P1_overview_dev_capsule, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_dev_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_dev_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_dev_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_dev_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_dev_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_dev_t
    ui->P1_overview_dev_t = lv_label_create(ui->P1_overview_dev_capsule);
    lv_obj_set_pos(ui->P1_overview_dev_t, 14, -2);
    lv_obj_set_size(ui->P1_overview_dev_t, 72, 26);
    lv_label_set_text(ui->P1_overview_dev_t, "设备状态");
    lv_label_set_long_mode(ui->P1_overview_dev_t, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_dev_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_dev_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_dev_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_dev_t, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_dev_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_dev_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_dev_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_dev_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_dev_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_dev_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_dev_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_dev_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_dev_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_dev_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_dev_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_dev_count
    ui->P1_overview_dev_count = lv_label_create(ui->P1_overview_dev_capsule);
    lv_obj_set_pos(ui->P1_overview_dev_count, 128, -2);
    lv_obj_set_size(ui->P1_overview_dev_count, 78, 26);
    lv_label_set_text(ui->P1_overview_dev_count, "3/3 在线");
    lv_label_set_long_mode(ui->P1_overview_dev_count, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_dev_count, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_dev_count, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_dev_count, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_dev_count, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_dev_count, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_dev_count, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_dev_count, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_dev_count, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_dev_count, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_dev_count, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_dev_count, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_dev_count, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_dev_count, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_dev_count, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_dev_count, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_dev_pico_dot
    ui->P1_overview_dev_pico_dot = lv_obj_create(ui->P1_overview_dev_capsule);
    lv_obj_set_pos(ui->P1_overview_dev_pico_dot, 14, 22);
    lv_obj_set_size(ui->P1_overview_dev_pico_dot, 8, 8);
    lv_obj_set_scrollbar_mode(ui->P1_overview_dev_pico_dot, LV_SCROLLBAR_MODE_OFF);

    //Write style for P1_overview_dev_pico_dot, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_dev_pico_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_dev_pico_dot, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_dev_pico_dot, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P1_overview_dev_pico_dot, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P1_overview_dev_pico_dot, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_dev_pico_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_dev_pico_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_dev_pico_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_dev_pico_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_dev_pico_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_dev_pico
    ui->P1_overview_dev_pico = lv_label_create(ui->P1_overview_dev_capsule);
    lv_obj_set_pos(ui->P1_overview_dev_pico, 26, 20);
    lv_obj_set_size(ui->P1_overview_dev_pico, 48, 22);
    lv_label_set_text(ui->P1_overview_dev_pico, "PICO");
    lv_label_set_long_mode(ui->P1_overview_dev_pico, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_dev_pico, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_dev_pico, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_dev_pico, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_dev_pico, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_dev_pico, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_dev_pico, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_dev_pico, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_dev_pico, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_dev_pico, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_dev_pico, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_dev_pico, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_dev_pico, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_dev_pico, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_dev_pico, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_dev_pico, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_dev_stick_dot
    ui->P1_overview_dev_stick_dot = lv_obj_create(ui->P1_overview_dev_capsule);
    lv_obj_set_pos(ui->P1_overview_dev_stick_dot, 73, 22);
    lv_obj_set_size(ui->P1_overview_dev_stick_dot, 8, 8);
    lv_obj_set_scrollbar_mode(ui->P1_overview_dev_stick_dot, LV_SCROLLBAR_MODE_OFF);

    //Write style for P1_overview_dev_stick_dot, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_dev_stick_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_dev_stick_dot, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_dev_stick_dot, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P1_overview_dev_stick_dot, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P1_overview_dev_stick_dot, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_dev_stick_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_dev_stick_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_dev_stick_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_dev_stick_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_dev_stick_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_dev_stick
    ui->P1_overview_dev_stick = lv_label_create(ui->P1_overview_dev_capsule);
    lv_obj_set_pos(ui->P1_overview_dev_stick, 85, 20);
    lv_obj_set_size(ui->P1_overview_dev_stick, 48, 22);
    lv_label_set_text(ui->P1_overview_dev_stick, "StickC");
    lv_label_set_long_mode(ui->P1_overview_dev_stick, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_dev_stick, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_dev_stick, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_dev_stick, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_dev_stick, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_dev_stick, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_dev_stick, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_dev_stick, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_dev_stick, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_dev_stick, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_dev_stick, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_dev_stick, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_dev_stick, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_dev_stick, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_dev_stick, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_dev_stick, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_dev_core_dot
    ui->P1_overview_dev_core_dot = lv_obj_create(ui->P1_overview_dev_capsule);
    lv_obj_set_pos(ui->P1_overview_dev_core_dot, 140, 22);
    lv_obj_set_size(ui->P1_overview_dev_core_dot, 8, 8);
    lv_obj_set_scrollbar_mode(ui->P1_overview_dev_core_dot, LV_SCROLLBAR_MODE_OFF);

    //Write style for P1_overview_dev_core_dot, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_dev_core_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_dev_core_dot, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_dev_core_dot, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P1_overview_dev_core_dot, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P1_overview_dev_core_dot, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_dev_core_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_dev_core_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_dev_core_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_dev_core_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_dev_core_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_dev_core
    ui->P1_overview_dev_core = lv_label_create(ui->P1_overview_dev_capsule);
    lv_obj_set_pos(ui->P1_overview_dev_core, 152, 20);
    lv_obj_set_size(ui->P1_overview_dev_core, 48, 22);
    lv_label_set_text(ui->P1_overview_dev_core, "Core2");
    lv_label_set_long_mode(ui->P1_overview_dev_core, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_dev_core, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_dev_core, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_dev_core, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_dev_core, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_dev_core, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_dev_core, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_dev_core, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_dev_core, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_dev_core, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_dev_core, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_dev_core, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_dev_core, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_dev_core, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_dev_core, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_dev_core, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_xg_capsule
    ui->P1_overview_xg_capsule = lv_obj_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_xg_capsule, 810, 12);
    lv_obj_set_size(ui->P1_overview_xg_capsule, 320, 40);
    lv_obj_set_scrollbar_mode(ui->P1_overview_xg_capsule, LV_SCROLLBAR_MODE_OFF);

    //Write style for P1_overview_xg_capsule, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_xg_capsule, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P1_overview_xg_capsule, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P1_overview_xg_capsule, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P1_overview_xg_capsule, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_xg_capsule, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_xg_capsule, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P1_overview_xg_capsule, lv_color_hex(0x141C22), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P1_overview_xg_capsule, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_xg_capsule, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_xg_dot
    ui->P1_overview_xg_dot = lv_obj_create(ui->P1_overview_xg_capsule);
    lv_obj_set_pos(ui->P1_overview_xg_dot, 14, 14);
    lv_obj_set_size(ui->P1_overview_xg_dot, 12, 12);
    lv_obj_set_scrollbar_mode(ui->P1_overview_xg_dot, LV_SCROLLBAR_MODE_OFF);

    //Write style for P1_overview_xg_dot, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_xg_dot, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_xg_dot, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P1_overview_xg_dot, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P1_overview_xg_dot, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_xg_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_xg_state
    ui->P1_overview_xg_state = lv_label_create(ui->P1_overview_xg_capsule);
    lv_obj_set_pos(ui->P1_overview_xg_state, 34, 8);
    lv_obj_set_size(ui->P1_overview_xg_state, 140, 24);
    lv_label_set_text(ui->P1_overview_xg_state, "小智 · 待命");
    lv_label_set_long_mode(ui->P1_overview_xg_state, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_xg_state, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_xg_state, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_xg_state, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_xg_state, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_xg_state, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_xg_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_xg_wifi
    ui->P1_overview_xg_wifi = lv_image_create(ui->P1_overview_xg_capsule);
    lv_obj_set_pos(ui->P1_overview_xg_wifi, 154, 8);
    lv_obj_set_size(ui->P1_overview_xg_wifi, 24, 24);
    lv_obj_add_flag(ui->P1_overview_xg_wifi, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P1_overview_xg_wifi, &_ic_wifi_green_RGB565A8_24x24);
    lv_image_set_pivot(ui->P1_overview_xg_wifi, 50,50);
    lv_image_set_rotation(ui->P1_overview_xg_wifi, 0);

    //Write style for P1_overview_xg_wifi, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P1_overview_xg_wifi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P1_overview_xg_wifi, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_xg_mute
    ui->P1_overview_xg_mute = lv_image_create(ui->P1_overview_xg_capsule);
    lv_obj_set_pos(ui->P1_overview_xg_mute, 190, 8);
    lv_obj_set_size(ui->P1_overview_xg_mute, 24, 24);
    lv_obj_add_flag(ui->P1_overview_xg_mute, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P1_overview_xg_mute, &_ic_mute_gray_RGB565A8_24x24);
    lv_image_set_pivot(ui->P1_overview_xg_mute, 50,50);
    lv_image_set_rotation(ui->P1_overview_xg_mute, 0);

    //Write style for P1_overview_xg_mute, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P1_overview_xg_mute, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P1_overview_xg_mute, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_xg_batt
    ui->P1_overview_xg_batt = lv_image_create(ui->P1_overview_xg_capsule);
    lv_obj_set_pos(ui->P1_overview_xg_batt, 234, 8);
    lv_obj_set_size(ui->P1_overview_xg_batt, 24, 24);
    lv_obj_add_flag(ui->P1_overview_xg_batt, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P1_overview_xg_batt, &_ic_batt_green_RGB565A8_24x24);
    lv_image_set_pivot(ui->P1_overview_xg_batt, 50,50);
    lv_image_set_rotation(ui->P1_overview_xg_batt, 0);

    //Write style for P1_overview_xg_batt, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P1_overview_xg_batt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P1_overview_xg_batt, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_xg_pct
    ui->P1_overview_xg_pct = lv_label_create(ui->P1_overview_xg_capsule);
    lv_obj_set_pos(ui->P1_overview_xg_pct, 258, 8);
    lv_obj_set_size(ui->P1_overview_xg_pct, 52, 24);
    lv_label_set_text(ui->P1_overview_xg_pct, "86%");
    lv_label_set_long_mode(ui->P1_overview_xg_pct, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_xg_pct, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_xg_pct, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_xg_pct, &lv_font_montserratMedium_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_xg_pct, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_xg_pct, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_xg_pct, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_lbl_time
    ui->P1_overview_lbl_time = lv_label_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_lbl_time, 1130, 12);
    lv_obj_set_size(ui->P1_overview_lbl_time, 120, 40);
    lv_label_set_text(ui->P1_overview_lbl_time, "10:24");
    lv_label_set_long_mode(ui->P1_overview_lbl_time, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_lbl_time, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_lbl_time, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_lbl_time, &lv_font_montserratMedium_36, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_lbl_time, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_lbl_time, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_lbl_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_banner
    ui->P1_overview_banner = lv_obj_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_banner, 24, 84);
    lv_obj_set_size(ui->P1_overview_banner, 1232, 44);
    lv_obj_set_scrollbar_mode(ui->P1_overview_banner, LV_SCROLLBAR_MODE_OFF);

    //Write style for P1_overview_banner, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_banner, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P1_overview_banner, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P1_overview_banner, lv_color_hex(0xFFB22C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P1_overview_banner, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_banner, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_banner, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P1_overview_banner, lv_color_hex(0x422E0E), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P1_overview_banner, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_banner, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_banner, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_banner, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_banner, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_banner, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_banner_dot
    ui->P1_overview_banner_dot = lv_obj_create(ui->P1_overview_banner);
    lv_obj_set_pos(ui->P1_overview_banner_dot, 18, 16);
    lv_obj_set_size(ui->P1_overview_banner_dot, 12, 12);
    lv_obj_set_scrollbar_mode(ui->P1_overview_banner_dot, LV_SCROLLBAR_MODE_OFF);

    //Write style for P1_overview_banner_dot, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_banner_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_banner_dot, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_banner_dot, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P1_overview_banner_dot, lv_color_hex(0xFFB22C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P1_overview_banner_dot, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_banner_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_banner_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_banner_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_banner_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_banner_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_banner_txt
    ui->P1_overview_banner_txt = lv_label_create(ui->P1_overview_banner);
    lv_obj_set_pos(ui->P1_overview_banner_txt, 44, 8);
    lv_obj_set_size(ui->P1_overview_banner_txt, 900, 28);
    lv_label_set_text(ui->P1_overview_banner_txt, "注意：舱内 CO2 842 ppm 偏闷，建议通风 · 精力不足（连续驾驶 1h42min）");
    lv_label_set_long_mode(ui->P1_overview_banner_txt, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_banner_txt, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_banner_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_banner_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_banner_txt, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_banner_txt, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_banner_txt, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_banner_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_banner_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_banner_txt, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_banner_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_banner_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_banner_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_banner_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_banner_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_banner_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_banner_sub
    ui->P1_overview_banner_sub = lv_label_create(ui->P1_overview_banner);
    lv_obj_set_pos(ui->P1_overview_banner_sub, 960, 8);
    lv_obj_set_size(ui->P1_overview_banner_sub, 248, 28);
    lv_label_set_text(ui->P1_overview_banner_sub, "蜂鸣已触发 · 5s 冷却");
    lv_label_set_long_mode(ui->P1_overview_banner_sub, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_banner_sub, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_banner_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_banner_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_banner_sub, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_banner_sub, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_banner_sub, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_banner_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_banner_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_banner_sub, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_banner_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_banner_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_banner_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_banner_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_banner_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_banner_sub, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_card_wired
    ui->P1_overview_card_wired = lv_obj_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_card_wired, 24, 130);
    lv_obj_set_size(ui->P1_overview_card_wired, 828, 236);
    lv_obj_set_scrollbar_mode(ui->P1_overview_card_wired, LV_SCROLLBAR_MODE_OFF);

    //Write style for P1_overview_card_wired, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_card_wired, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P1_overview_card_wired, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P1_overview_card_wired, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P1_overview_card_wired, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_card_wired, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_card_wired, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P1_overview_card_wired, lv_color_hex(0x181E27), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P1_overview_card_wired, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_card_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_card_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_card_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_card_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_card_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_card_wired_t
    ui->P1_overview_card_wired_t = lv_label_create(ui->P1_overview_card_wired);
    lv_obj_set_pos(ui->P1_overview_card_wired_t, 28, 24);
    lv_obj_set_size(ui->P1_overview_card_wired_t, 380, 26);
    lv_label_set_text(ui->P1_overview_card_wired_t, "有线体征 · PICO (USB)");
    lv_label_set_long_mode(ui->P1_overview_card_wired_t, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_card_wired_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_card_wired_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_card_wired_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_card_wired_t, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_card_wired_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_card_wired_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_card_wired_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_card_wired_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_card_wired_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_card_wired_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_card_wired_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_card_wired_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_card_wired_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_card_wired_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_card_wired_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_card_wired_tag
    ui->P1_overview_card_wired_tag = lv_label_create(ui->P1_overview_card_wired);
    lv_obj_set_pos(ui->P1_overview_card_wired_tag, 700, 16);
    lv_obj_set_size(ui->P1_overview_card_wired_tag, 120, 24);
    lv_label_set_text(ui->P1_overview_card_wired_tag, "在线");
    lv_label_set_long_mode(ui->P1_overview_card_wired_tag, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_card_wired_tag, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_card_wired_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_card_wired_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_card_wired_tag, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_card_wired_tag, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_card_wired_tag, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_card_wired_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_card_wired_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_card_wired_tag, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_card_wired_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_card_wired_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_card_wired_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_card_wired_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_card_wired_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_card_wired_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_card_wired_arc_hr
    ui->P1_overview_card_wired_arc_hr = lv_arc_create(ui->P1_overview_card_wired);
    lv_obj_set_pos(ui->P1_overview_card_wired_arc_hr, 134, 60);
    lv_obj_set_size(ui->P1_overview_card_wired_arc_hr, 156, 156);
    lv_arc_set_mode(ui->P1_overview_card_wired_arc_hr, LV_ARC_MODE_NORMAL);
    lv_arc_set_range(ui->P1_overview_card_wired_arc_hr, 0, 100);
    lv_arc_set_bg_angles(ui->P1_overview_card_wired_arc_hr, 135, 45);
    lv_arc_set_value(ui->P1_overview_card_wired_arc_hr, 72);
    lv_arc_set_rotation(ui->P1_overview_card_wired_arc_hr, 0);

    //Write style for P1_overview_card_wired_arc_hr, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P1_overview_card_wired_arc_hr, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->P1_overview_card_wired_arc_hr, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_width(ui->P1_overview_card_wired_arc_hr, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_opa(ui->P1_overview_card_wired_arc_hr, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_color(ui->P1_overview_card_wired_arc_hr, lv_color_hex(0x2D3744), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_rounded(ui->P1_overview_card_wired_arc_hr, true, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_card_wired_arc_hr, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_card_wired_arc_hr, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_card_wired_arc_hr, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_card_wired_arc_hr, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_card_wired_arc_hr, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_card_wired_arc_hr, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for P1_overview_card_wired_arc_hr, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_arc_width(ui->P1_overview_card_wired_arc_hr, 14, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_opa(ui->P1_overview_card_wired_arc_hr, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_color(ui->P1_overview_card_wired_arc_hr, lv_color_hex(0x00E0C8), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_rounded(ui->P1_overview_card_wired_arc_hr, true, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for P1_overview_card_wired_arc_hr, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P1_overview_card_wired_arc_hr, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui->P1_overview_card_wired_arc_hr, 0, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes P1_overview_card_wired_hr_v
    ui->P1_overview_card_wired_hr_v = lv_label_create(ui->P1_overview_card_wired);
    lv_obj_set_pos(ui->P1_overview_card_wired_hr_v, 132, 114);
    lv_obj_set_size(ui->P1_overview_card_wired_hr_v, 160, 56);
    lv_label_set_text(ui->P1_overview_card_wired_hr_v, "72");
    lv_label_set_long_mode(ui->P1_overview_card_wired_hr_v, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_card_wired_hr_v, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_card_wired_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_card_wired_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_card_wired_hr_v, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_card_wired_hr_v, &lv_font_montserratMedium_48, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_card_wired_hr_v, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_card_wired_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_card_wired_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_card_wired_hr_v, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_card_wired_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_card_wired_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_card_wired_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_card_wired_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_card_wired_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_card_wired_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_card_wired_hr_u
    ui->P1_overview_card_wired_hr_u = lv_label_create(ui->P1_overview_card_wired);
    lv_obj_set_pos(ui->P1_overview_card_wired_hr_u, 250, 132);
    lv_obj_set_size(ui->P1_overview_card_wired_hr_u, 60, 24);
    lv_label_set_text(ui->P1_overview_card_wired_hr_u, "bpm");
    lv_label_set_long_mode(ui->P1_overview_card_wired_hr_u, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_card_wired_hr_u, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_card_wired_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_card_wired_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_card_wired_hr_u, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_card_wired_hr_u, &lv_font_montserratMedium_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_card_wired_hr_u, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_card_wired_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_card_wired_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_card_wired_hr_u, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_card_wired_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_card_wired_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_card_wired_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_card_wired_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_card_wired_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_card_wired_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_card_wired_hr_n
    ui->P1_overview_card_wired_hr_n = lv_label_create(ui->P1_overview_card_wired);
    lv_obj_set_pos(ui->P1_overview_card_wired_hr_n, 132, 180);
    lv_obj_set_size(ui->P1_overview_card_wired_hr_n, 160, 26);
    lv_label_set_text(ui->P1_overview_card_wired_hr_n, "心率 HR");
    lv_label_set_long_mode(ui->P1_overview_card_wired_hr_n, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_card_wired_hr_n, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_card_wired_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_card_wired_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_card_wired_hr_n, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_card_wired_hr_n, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_card_wired_hr_n, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_card_wired_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_card_wired_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_card_wired_hr_n, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_card_wired_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_card_wired_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_card_wired_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_card_wired_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_card_wired_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_card_wired_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_card_wired_arc_sp
    ui->P1_overview_card_wired_arc_sp = lv_arc_create(ui->P1_overview_card_wired);
    lv_obj_set_pos(ui->P1_overview_card_wired_arc_sp, 494, 60);
    lv_obj_set_size(ui->P1_overview_card_wired_arc_sp, 156, 156);
    lv_arc_set_mode(ui->P1_overview_card_wired_arc_sp, LV_ARC_MODE_NORMAL);
    lv_arc_set_range(ui->P1_overview_card_wired_arc_sp, 0, 100);
    lv_arc_set_bg_angles(ui->P1_overview_card_wired_arc_sp, 135, 45);
    lv_arc_set_value(ui->P1_overview_card_wired_arc_sp, 98);
    lv_arc_set_rotation(ui->P1_overview_card_wired_arc_sp, 0);

    //Write style for P1_overview_card_wired_arc_sp, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P1_overview_card_wired_arc_sp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->P1_overview_card_wired_arc_sp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_width(ui->P1_overview_card_wired_arc_sp, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_opa(ui->P1_overview_card_wired_arc_sp, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_color(ui->P1_overview_card_wired_arc_sp, lv_color_hex(0x2D3744), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_rounded(ui->P1_overview_card_wired_arc_sp, true, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_card_wired_arc_sp, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_card_wired_arc_sp, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_card_wired_arc_sp, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_card_wired_arc_sp, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_card_wired_arc_sp, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_card_wired_arc_sp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for P1_overview_card_wired_arc_sp, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_arc_width(ui->P1_overview_card_wired_arc_sp, 14, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_opa(ui->P1_overview_card_wired_arc_sp, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_color(ui->P1_overview_card_wired_arc_sp, lv_color_hex(0xFF8C42), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_rounded(ui->P1_overview_card_wired_arc_sp, true, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for P1_overview_card_wired_arc_sp, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P1_overview_card_wired_arc_sp, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui->P1_overview_card_wired_arc_sp, 0, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes P1_overview_card_wired_sp_v
    ui->P1_overview_card_wired_sp_v = lv_label_create(ui->P1_overview_card_wired);
    lv_obj_set_pos(ui->P1_overview_card_wired_sp_v, 492, 114);
    lv_obj_set_size(ui->P1_overview_card_wired_sp_v, 160, 56);
    lv_label_set_text(ui->P1_overview_card_wired_sp_v, "98");
    lv_label_set_long_mode(ui->P1_overview_card_wired_sp_v, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_card_wired_sp_v, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_card_wired_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_card_wired_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_card_wired_sp_v, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_card_wired_sp_v, &lv_font_montserratMedium_48, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_card_wired_sp_v, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_card_wired_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_card_wired_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_card_wired_sp_v, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_card_wired_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_card_wired_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_card_wired_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_card_wired_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_card_wired_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_card_wired_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_card_wired_sp_u
    ui->P1_overview_card_wired_sp_u = lv_label_create(ui->P1_overview_card_wired);
    lv_obj_set_pos(ui->P1_overview_card_wired_sp_u, 610, 132);
    lv_obj_set_size(ui->P1_overview_card_wired_sp_u, 60, 24);
    lv_label_set_text(ui->P1_overview_card_wired_sp_u, "%");
    lv_label_set_long_mode(ui->P1_overview_card_wired_sp_u, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_card_wired_sp_u, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_card_wired_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_card_wired_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_card_wired_sp_u, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_card_wired_sp_u, &lv_font_montserratMedium_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_card_wired_sp_u, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_card_wired_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_card_wired_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_card_wired_sp_u, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_card_wired_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_card_wired_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_card_wired_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_card_wired_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_card_wired_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_card_wired_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_card_wired_sp_n
    ui->P1_overview_card_wired_sp_n = lv_label_create(ui->P1_overview_card_wired);
    lv_obj_set_pos(ui->P1_overview_card_wired_sp_n, 492, 180);
    lv_obj_set_size(ui->P1_overview_card_wired_sp_n, 160, 26);
    lv_label_set_text(ui->P1_overview_card_wired_sp_n, "血氧 SpO2");
    lv_label_set_long_mode(ui->P1_overview_card_wired_sp_n, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_card_wired_sp_n, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_card_wired_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_card_wired_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_card_wired_sp_n, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_card_wired_sp_n, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_card_wired_sp_n, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_card_wired_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_card_wired_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_card_wired_sp_n, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_card_wired_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_card_wired_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_card_wired_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_card_wired_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_card_wired_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_card_wired_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_card_wless
    ui->P1_overview_card_wless = lv_obj_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_card_wless, 24, 384);
    lv_obj_set_size(ui->P1_overview_card_wless, 828, 236);
    lv_obj_set_scrollbar_mode(ui->P1_overview_card_wless, LV_SCROLLBAR_MODE_OFF);

    //Write style for P1_overview_card_wless, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_card_wless, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P1_overview_card_wless, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P1_overview_card_wless, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P1_overview_card_wless, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_card_wless, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_card_wless, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P1_overview_card_wless, lv_color_hex(0x181E27), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P1_overview_card_wless, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_card_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_card_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_card_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_card_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_card_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_card_wless_t
    ui->P1_overview_card_wless_t = lv_label_create(ui->P1_overview_card_wless);
    lv_obj_set_pos(ui->P1_overview_card_wless_t, 28, 24);
    lv_obj_set_size(ui->P1_overview_card_wless_t, 380, 26);
    lv_label_set_text(ui->P1_overview_card_wless_t, "无线体征 · StickC (ESP-NOW)");
    lv_label_set_long_mode(ui->P1_overview_card_wless_t, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_card_wless_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_card_wless_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_card_wless_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_card_wless_t, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_card_wless_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_card_wless_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_card_wless_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_card_wless_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_card_wless_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_card_wless_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_card_wless_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_card_wless_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_card_wless_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_card_wless_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_card_wless_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_card_wless_tag
    ui->P1_overview_card_wless_tag = lv_label_create(ui->P1_overview_card_wless);
    lv_obj_set_pos(ui->P1_overview_card_wless_tag, 700, 16);
    lv_obj_set_size(ui->P1_overview_card_wless_tag, 120, 24);
    lv_label_set_text(ui->P1_overview_card_wless_tag, "在线");
    lv_label_set_long_mode(ui->P1_overview_card_wless_tag, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_card_wless_tag, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_card_wless_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_card_wless_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_card_wless_tag, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_card_wless_tag, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_card_wless_tag, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_card_wless_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_card_wless_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_card_wless_tag, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_card_wless_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_card_wless_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_card_wless_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_card_wless_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_card_wless_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_card_wless_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_card_wless_arc_hr
    ui->P1_overview_card_wless_arc_hr = lv_arc_create(ui->P1_overview_card_wless);
    lv_obj_set_pos(ui->P1_overview_card_wless_arc_hr, 134, 60);
    lv_obj_set_size(ui->P1_overview_card_wless_arc_hr, 156, 156);
    lv_arc_set_mode(ui->P1_overview_card_wless_arc_hr, LV_ARC_MODE_NORMAL);
    lv_arc_set_range(ui->P1_overview_card_wless_arc_hr, 0, 100);
    lv_arc_set_bg_angles(ui->P1_overview_card_wless_arc_hr, 135, 45);
    lv_arc_set_value(ui->P1_overview_card_wless_arc_hr, 68);
    lv_arc_set_rotation(ui->P1_overview_card_wless_arc_hr, 0);

    //Write style for P1_overview_card_wless_arc_hr, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P1_overview_card_wless_arc_hr, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->P1_overview_card_wless_arc_hr, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_width(ui->P1_overview_card_wless_arc_hr, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_opa(ui->P1_overview_card_wless_arc_hr, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_color(ui->P1_overview_card_wless_arc_hr, lv_color_hex(0x2D3744), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_rounded(ui->P1_overview_card_wless_arc_hr, true, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_card_wless_arc_hr, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_card_wless_arc_hr, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_card_wless_arc_hr, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_card_wless_arc_hr, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_card_wless_arc_hr, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_card_wless_arc_hr, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for P1_overview_card_wless_arc_hr, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_arc_width(ui->P1_overview_card_wless_arc_hr, 14, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_opa(ui->P1_overview_card_wless_arc_hr, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_color(ui->P1_overview_card_wless_arc_hr, lv_color_hex(0x00E0C8), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_rounded(ui->P1_overview_card_wless_arc_hr, true, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for P1_overview_card_wless_arc_hr, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P1_overview_card_wless_arc_hr, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui->P1_overview_card_wless_arc_hr, 0, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes P1_overview_card_wless_hr_v
    ui->P1_overview_card_wless_hr_v = lv_label_create(ui->P1_overview_card_wless);
    lv_obj_set_pos(ui->P1_overview_card_wless_hr_v, 132, 114);
    lv_obj_set_size(ui->P1_overview_card_wless_hr_v, 160, 56);
    lv_label_set_text(ui->P1_overview_card_wless_hr_v, "68");
    lv_label_set_long_mode(ui->P1_overview_card_wless_hr_v, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_card_wless_hr_v, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_card_wless_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_card_wless_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_card_wless_hr_v, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_card_wless_hr_v, &lv_font_montserratMedium_48, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_card_wless_hr_v, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_card_wless_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_card_wless_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_card_wless_hr_v, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_card_wless_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_card_wless_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_card_wless_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_card_wless_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_card_wless_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_card_wless_hr_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_card_wless_hr_u
    ui->P1_overview_card_wless_hr_u = lv_label_create(ui->P1_overview_card_wless);
    lv_obj_set_pos(ui->P1_overview_card_wless_hr_u, 250, 132);
    lv_obj_set_size(ui->P1_overview_card_wless_hr_u, 60, 24);
    lv_label_set_text(ui->P1_overview_card_wless_hr_u, "bpm");
    lv_label_set_long_mode(ui->P1_overview_card_wless_hr_u, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_card_wless_hr_u, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_card_wless_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_card_wless_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_card_wless_hr_u, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_card_wless_hr_u, &lv_font_montserratMedium_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_card_wless_hr_u, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_card_wless_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_card_wless_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_card_wless_hr_u, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_card_wless_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_card_wless_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_card_wless_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_card_wless_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_card_wless_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_card_wless_hr_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_card_wless_hr_n
    ui->P1_overview_card_wless_hr_n = lv_label_create(ui->P1_overview_card_wless);
    lv_obj_set_pos(ui->P1_overview_card_wless_hr_n, 132, 180);
    lv_obj_set_size(ui->P1_overview_card_wless_hr_n, 160, 26);
    lv_label_set_text(ui->P1_overview_card_wless_hr_n, "心率 HR");
    lv_label_set_long_mode(ui->P1_overview_card_wless_hr_n, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_card_wless_hr_n, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_card_wless_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_card_wless_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_card_wless_hr_n, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_card_wless_hr_n, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_card_wless_hr_n, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_card_wless_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_card_wless_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_card_wless_hr_n, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_card_wless_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_card_wless_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_card_wless_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_card_wless_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_card_wless_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_card_wless_hr_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_card_wless_arc_sp
    ui->P1_overview_card_wless_arc_sp = lv_arc_create(ui->P1_overview_card_wless);
    lv_obj_set_pos(ui->P1_overview_card_wless_arc_sp, 494, 60);
    lv_obj_set_size(ui->P1_overview_card_wless_arc_sp, 156, 156);
    lv_arc_set_mode(ui->P1_overview_card_wless_arc_sp, LV_ARC_MODE_NORMAL);
    lv_arc_set_range(ui->P1_overview_card_wless_arc_sp, 0, 100);
    lv_arc_set_bg_angles(ui->P1_overview_card_wless_arc_sp, 135, 45);
    lv_arc_set_value(ui->P1_overview_card_wless_arc_sp, 97);
    lv_arc_set_rotation(ui->P1_overview_card_wless_arc_sp, 0);

    //Write style for P1_overview_card_wless_arc_sp, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P1_overview_card_wless_arc_sp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->P1_overview_card_wless_arc_sp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_width(ui->P1_overview_card_wless_arc_sp, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_opa(ui->P1_overview_card_wless_arc_sp, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_color(ui->P1_overview_card_wless_arc_sp, lv_color_hex(0x2D3744), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_rounded(ui->P1_overview_card_wless_arc_sp, true, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_card_wless_arc_sp, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_card_wless_arc_sp, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_card_wless_arc_sp, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_card_wless_arc_sp, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_card_wless_arc_sp, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_card_wless_arc_sp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for P1_overview_card_wless_arc_sp, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_arc_width(ui->P1_overview_card_wless_arc_sp, 14, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_opa(ui->P1_overview_card_wless_arc_sp, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_color(ui->P1_overview_card_wless_arc_sp, lv_color_hex(0xFF8C42), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_rounded(ui->P1_overview_card_wless_arc_sp, true, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for P1_overview_card_wless_arc_sp, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->P1_overview_card_wless_arc_sp, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui->P1_overview_card_wless_arc_sp, 0, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes P1_overview_card_wless_sp_v
    ui->P1_overview_card_wless_sp_v = lv_label_create(ui->P1_overview_card_wless);
    lv_obj_set_pos(ui->P1_overview_card_wless_sp_v, 492, 114);
    lv_obj_set_size(ui->P1_overview_card_wless_sp_v, 160, 56);
    lv_label_set_text(ui->P1_overview_card_wless_sp_v, "97");
    lv_label_set_long_mode(ui->P1_overview_card_wless_sp_v, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_card_wless_sp_v, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_card_wless_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_card_wless_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_card_wless_sp_v, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_card_wless_sp_v, &lv_font_montserratMedium_48, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_card_wless_sp_v, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_card_wless_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_card_wless_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_card_wless_sp_v, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_card_wless_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_card_wless_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_card_wless_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_card_wless_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_card_wless_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_card_wless_sp_v, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_card_wless_sp_u
    ui->P1_overview_card_wless_sp_u = lv_label_create(ui->P1_overview_card_wless);
    lv_obj_set_pos(ui->P1_overview_card_wless_sp_u, 610, 132);
    lv_obj_set_size(ui->P1_overview_card_wless_sp_u, 60, 24);
    lv_label_set_text(ui->P1_overview_card_wless_sp_u, "%");
    lv_label_set_long_mode(ui->P1_overview_card_wless_sp_u, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_card_wless_sp_u, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_card_wless_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_card_wless_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_card_wless_sp_u, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_card_wless_sp_u, &lv_font_montserratMedium_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_card_wless_sp_u, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_card_wless_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_card_wless_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_card_wless_sp_u, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_card_wless_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_card_wless_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_card_wless_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_card_wless_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_card_wless_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_card_wless_sp_u, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_card_wless_sp_n
    ui->P1_overview_card_wless_sp_n = lv_label_create(ui->P1_overview_card_wless);
    lv_obj_set_pos(ui->P1_overview_card_wless_sp_n, 492, 180);
    lv_obj_set_size(ui->P1_overview_card_wless_sp_n, 160, 26);
    lv_label_set_text(ui->P1_overview_card_wless_sp_n, "血氧 SpO2");
    lv_label_set_long_mode(ui->P1_overview_card_wless_sp_n, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_card_wless_sp_n, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_card_wless_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_card_wless_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_card_wless_sp_n, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_card_wless_sp_n, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_card_wless_sp_n, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_card_wless_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_card_wless_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_card_wless_sp_n, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_card_wless_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_card_wless_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_card_wless_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_card_wless_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_card_wless_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_card_wless_sp_n, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_card_env
    ui->P1_overview_card_env = lv_obj_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_card_env, 872, 130);
    lv_obj_set_size(ui->P1_overview_card_env, 384, 236);
    lv_obj_set_scrollbar_mode(ui->P1_overview_card_env, LV_SCROLLBAR_MODE_OFF);

    //Write style for P1_overview_card_env, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_card_env, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P1_overview_card_env, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P1_overview_card_env, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P1_overview_card_env, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_card_env, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_card_env, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P1_overview_card_env, lv_color_hex(0x181E27), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P1_overview_card_env, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_card_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_card_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_card_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_card_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_card_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_env_t
    ui->P1_overview_env_t = lv_label_create(ui->P1_overview_card_env);
    lv_obj_set_pos(ui->P1_overview_env_t, 28, 24);
    lv_obj_set_size(ui->P1_overview_env_t, 240, 26);
    lv_label_set_text(ui->P1_overview_env_t, "舱内环境 · Core2");
    lv_label_set_long_mode(ui->P1_overview_env_t, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_env_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_env_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_env_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_env_t, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_env_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_env_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_env_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_env_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_env_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_env_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_env_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_env_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_env_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_env_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_env_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_env_st
    ui->P1_overview_env_st = lv_label_create(ui->P1_overview_card_env);
    lv_obj_set_pos(ui->P1_overview_env_st, 288, 26);
    lv_obj_set_size(ui->P1_overview_env_st, 64, 24);
    lv_label_set_text(ui->P1_overview_env_st, "在线");
    lv_label_set_long_mode(ui->P1_overview_env_st, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_env_st, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_env_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_env_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_env_st, lv_color_hex(0x00C864), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_env_st, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_env_st, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_env_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_env_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_env_st, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_env_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_env_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_env_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_env_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_env_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_env_st, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_env_k0
    ui->P1_overview_env_k0 = lv_label_create(ui->P1_overview_card_env);
    lv_obj_set_pos(ui->P1_overview_env_k0, 28, 68);
    lv_obj_set_size(ui->P1_overview_env_k0, 160, 40);
    lv_label_set_text(ui->P1_overview_env_k0, "CO2 浓度");
    lv_label_set_long_mode(ui->P1_overview_env_k0, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_env_k0, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_env_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_env_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_env_k0, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_env_k0, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_env_k0, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_env_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_env_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_env_k0, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_env_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_env_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_env_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_env_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_env_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_env_k0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_env_v0
    ui->P1_overview_env_v0 = lv_label_create(ui->P1_overview_card_env);
    lv_obj_set_pos(ui->P1_overview_env_v0, 164, 68);
    lv_obj_set_size(ui->P1_overview_env_v0, 188, 40);
    lv_label_set_text(ui->P1_overview_env_v0, "842 ppm");
    lv_label_set_long_mode(ui->P1_overview_env_v0, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_env_v0, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_env_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_env_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_env_v0, lv_color_hex(0xFFB22C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_env_v0, &lv_font_montserratMedium_34, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_env_v0, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_env_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_env_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_env_v0, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_env_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_env_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_env_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_env_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_env_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_env_v0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_env_sep0
    ui->P1_overview_env_sep0 = lv_obj_create(ui->P1_overview_card_env);
    lv_obj_set_pos(ui->P1_overview_env_sep0, 28, 112);
    lv_obj_set_size(ui->P1_overview_env_sep0, 328, 1);
    lv_obj_set_scrollbar_mode(ui->P1_overview_env_sep0, LV_SCROLLBAR_MODE_OFF);

    //Write style for P1_overview_env_sep0, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_env_sep0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_env_sep0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_env_sep0, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P1_overview_env_sep0, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P1_overview_env_sep0, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_env_sep0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_env_sep0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_env_sep0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_env_sep0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_env_sep0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_env_k1
    ui->P1_overview_env_k1 = lv_label_create(ui->P1_overview_card_env);
    lv_obj_set_pos(ui->P1_overview_env_k1, 28, 122);
    lv_obj_set_size(ui->P1_overview_env_k1, 160, 40);
    lv_label_set_text(ui->P1_overview_env_k1, "温度");
    lv_label_set_long_mode(ui->P1_overview_env_k1, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_env_k1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_env_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_env_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_env_k1, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_env_k1, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_env_k1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_env_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_env_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_env_k1, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_env_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_env_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_env_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_env_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_env_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_env_k1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_env_v1
    ui->P1_overview_env_v1 = lv_label_create(ui->P1_overview_card_env);
    lv_obj_set_pos(ui->P1_overview_env_v1, 164, 122);
    lv_obj_set_size(ui->P1_overview_env_v1, 188, 40);
    lv_label_set_text(ui->P1_overview_env_v1, "26.5 ℃");
    lv_label_set_long_mode(ui->P1_overview_env_v1, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_env_v1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_env_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_env_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_env_v1, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_env_v1, &lv_font_SourceHanSerifSC_Regular_34, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_env_v1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_env_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_env_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_env_v1, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_env_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_env_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_env_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_env_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_env_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_env_v1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_env_sep1
    ui->P1_overview_env_sep1 = lv_obj_create(ui->P1_overview_card_env);
    lv_obj_set_pos(ui->P1_overview_env_sep1, 28, 166);
    lv_obj_set_size(ui->P1_overview_env_sep1, 328, 1);
    lv_obj_set_scrollbar_mode(ui->P1_overview_env_sep1, LV_SCROLLBAR_MODE_OFF);

    //Write style for P1_overview_env_sep1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_env_sep1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_env_sep1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_env_sep1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P1_overview_env_sep1, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P1_overview_env_sep1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_env_sep1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_env_sep1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_env_sep1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_env_sep1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_env_sep1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_env_k2
    ui->P1_overview_env_k2 = lv_label_create(ui->P1_overview_card_env);
    lv_obj_set_pos(ui->P1_overview_env_k2, 28, 176);
    lv_obj_set_size(ui->P1_overview_env_k2, 160, 40);
    lv_label_set_text(ui->P1_overview_env_k2, "湿度");
    lv_label_set_long_mode(ui->P1_overview_env_k2, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_env_k2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_env_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_env_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_env_k2, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_env_k2, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_env_k2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_env_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_env_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_env_k2, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_env_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_env_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_env_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_env_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_env_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_env_k2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_env_v2
    ui->P1_overview_env_v2 = lv_label_create(ui->P1_overview_card_env);
    lv_obj_set_pos(ui->P1_overview_env_v2, 164, 176);
    lv_obj_set_size(ui->P1_overview_env_v2, 188, 40);
    lv_label_set_text(ui->P1_overview_env_v2, "45 %");
    lv_label_set_long_mode(ui->P1_overview_env_v2, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_env_v2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_env_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_env_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_env_v2, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_env_v2, &lv_font_montserratMedium_34, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_env_v2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_env_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_env_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_env_v2, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_env_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_env_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_env_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_env_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_env_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_env_v2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_card_alarm
    ui->P1_overview_card_alarm = lv_obj_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_card_alarm, 872, 384);
    lv_obj_set_size(ui->P1_overview_card_alarm, 384, 236);
    lv_obj_set_scrollbar_mode(ui->P1_overview_card_alarm, LV_SCROLLBAR_MODE_OFF);

    //Write style for P1_overview_card_alarm, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_card_alarm, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P1_overview_card_alarm, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P1_overview_card_alarm, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P1_overview_card_alarm, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_card_alarm, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_card_alarm, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P1_overview_card_alarm, lv_color_hex(0x181E27), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P1_overview_card_alarm, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_card_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_card_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_card_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_card_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_card_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_alm_t
    ui->P1_overview_alm_t = lv_label_create(ui->P1_overview_card_alarm);
    lv_obj_set_pos(ui->P1_overview_alm_t, 28, 24);
    lv_obj_set_size(ui->P1_overview_alm_t, 160, 26);
    lv_label_set_text(ui->P1_overview_alm_t, "告警状态");
    lv_label_set_long_mode(ui->P1_overview_alm_t, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_alm_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_alm_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_alm_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_alm_t, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_alm_t, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_alm_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_alm_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_alm_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_alm_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_alm_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_alm_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_alm_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_alm_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_alm_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_alm_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_alm_box
    ui->P1_overview_alm_box = lv_obj_create(ui->P1_overview_card_alarm);
    lv_obj_set_pos(ui->P1_overview_alm_box, 28, 50);
    lv_obj_set_size(ui->P1_overview_alm_box, 328, 100);
    lv_obj_set_scrollbar_mode(ui->P1_overview_alm_box, LV_SCROLLBAR_MODE_OFF);

    //Write style for P1_overview_alm_box, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_alm_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_alm_box, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_alm_box, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P1_overview_alm_box, lv_color_hex(0x2E2810), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P1_overview_alm_box, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_alm_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_alm_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_alm_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_alm_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_alm_box, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_alm_dot
    ui->P1_overview_alm_dot = lv_obj_create(ui->P1_overview_alm_box);
    lv_obj_set_pos(ui->P1_overview_alm_dot, 18, 22);
    lv_obj_set_size(ui->P1_overview_alm_dot, 14, 14);
    lv_obj_set_scrollbar_mode(ui->P1_overview_alm_dot, LV_SCROLLBAR_MODE_OFF);

    //Write style for P1_overview_alm_dot, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_alm_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_alm_dot, 7, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_alm_dot, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P1_overview_alm_dot, lv_color_hex(0xFFB22C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P1_overview_alm_dot, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_alm_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_alm_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_alm_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_alm_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_alm_dot, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_alm_box_t
    ui->P1_overview_alm_box_t = lv_label_create(ui->P1_overview_alm_box);
    lv_obj_set_pos(ui->P1_overview_alm_box_t, 48, 12);
    lv_obj_set_size(ui->P1_overview_alm_box_t, 160, 26);
    lv_label_set_text(ui->P1_overview_alm_box_t, "注意 1 项");
    lv_label_set_long_mode(ui->P1_overview_alm_box_t, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_alm_box_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_alm_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_alm_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_alm_box_t, lv_color_hex(0xFFB22C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_alm_box_t, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_alm_box_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_alm_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_alm_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_alm_box_t, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_alm_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_alm_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_alm_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_alm_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_alm_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_alm_box_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_alm_box_d
    ui->P1_overview_alm_box_d = lv_label_create(ui->P1_overview_alm_box);
    lv_obj_set_pos(ui->P1_overview_alm_box_d, 48, 50);
    lv_obj_set_size(ui->P1_overview_alm_box_d, 260, 24);
    lv_label_set_text(ui->P1_overview_alm_box_d, "CO2 偏闷 · 已触发通风提示");
    lv_label_set_long_mode(ui->P1_overview_alm_box_d, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_alm_box_d, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_alm_box_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_alm_box_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_alm_box_d, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_alm_box_d, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_alm_box_d, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_alm_box_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_alm_box_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_alm_box_d, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_alm_box_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_alm_box_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_alm_box_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_alm_box_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_alm_box_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_alm_box_d, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_alm_recent
    ui->P1_overview_alm_recent = lv_label_create(ui->P1_overview_card_alarm);
    lv_obj_set_pos(ui->P1_overview_alm_recent, 28, 158);
    lv_obj_set_size(ui->P1_overview_alm_recent, 328, 24);
    lv_label_set_text(ui->P1_overview_alm_recent, "最近：09:12 HR > 120 · 已恢复");
    lv_label_set_long_mode(ui->P1_overview_alm_recent, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_alm_recent, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_alm_recent, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_alm_recent, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_alm_recent, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_alm_recent, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_alm_recent, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_alm_recent, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_alm_recent, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_alm_recent, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_alm_recent, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_alm_recent, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_alm_recent, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_alm_recent, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_alm_recent, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_alm_recent, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_sub_bar
    ui->P1_overview_sub_bar = lv_obj_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_sub_bar, 696, 572);
    lv_obj_set_size(ui->P1_overview_sub_bar, 560, 44);
    lv_obj_set_scrollbar_mode(ui->P1_overview_sub_bar, LV_SCROLLBAR_MODE_OFF);

    //Write style for P1_overview_sub_bar, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_sub_bar, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->P1_overview_sub_bar, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->P1_overview_sub_bar, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->P1_overview_sub_bar, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_sub_bar, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_sub_bar, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P1_overview_sub_bar, lv_color_hex(0x12171E), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P1_overview_sub_bar, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_sub_bar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_sub_bar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_sub_bar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_sub_bar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_sub_bar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_sub_tag
    ui->P1_overview_sub_tag = lv_obj_create(ui->P1_overview_sub_bar);
    lv_obj_set_pos(ui->P1_overview_sub_tag, 8, 8);
    lv_obj_set_size(ui->P1_overview_sub_tag, 70, 28);
    lv_obj_set_scrollbar_mode(ui->P1_overview_sub_tag, LV_SCROLLBAR_MODE_OFF);

    //Write style for P1_overview_sub_tag, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_sub_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_sub_tag, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_sub_tag, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P1_overview_sub_tag, lv_color_hex(0x142A26), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P1_overview_sub_tag, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_sub_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_sub_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_sub_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_sub_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_sub_tag, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_sub_tag_t
    ui->P1_overview_sub_tag_t = lv_label_create(ui->P1_overview_sub_bar);
    lv_obj_set_pos(ui->P1_overview_sub_tag_t, 8, 10);
    lv_obj_set_size(ui->P1_overview_sub_tag_t, 70, 24);
    lv_label_set_text(ui->P1_overview_sub_tag_t, "播报");
    lv_label_set_long_mode(ui->P1_overview_sub_tag_t, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_sub_tag_t, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_sub_tag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_sub_tag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_sub_tag_t, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_sub_tag_t, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_sub_tag_t, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_sub_tag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_sub_tag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_sub_tag_t, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_sub_tag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_sub_tag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_sub_tag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_sub_tag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_sub_tag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_sub_tag_t, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_sub_txt
    ui->P1_overview_sub_txt = lv_label_create(ui->P1_overview_sub_bar);
    lv_obj_set_pos(ui->P1_overview_sub_txt, 90, 8);
    lv_obj_set_size(ui->P1_overview_sub_txt, 460, 28);
    lv_label_set_text(ui->P1_overview_sub_txt, "当前血氧 98%，心率 72，都在正常范围");
    lv_label_set_long_mode(ui->P1_overview_sub_txt, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_sub_txt, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_sub_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_sub_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_sub_txt, lv_color_hex(0xF0F4F8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_sub_txt, &lv_font_SourceHanSerifSC_Regular_17, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_sub_txt, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_sub_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_sub_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_sub_txt, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_sub_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_sub_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_sub_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_sub_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_sub_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_sub_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_nav_bg
    ui->P1_overview_nav_bg = lv_obj_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_nav_bg, 0, 632);
    lv_obj_set_size(ui->P1_overview_nav_bg, 1280, 88);
    lv_obj_set_scrollbar_mode(ui->P1_overview_nav_bg, LV_SCROLLBAR_MODE_OFF);

    //Write style for P1_overview_nav_bg, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_nav_bg, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P1_overview_nav_bg, lv_color_hex(0x12171E), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P1_overview_nav_bg, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_nav_bg, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_nav_sep
    ui->P1_overview_nav_sep = lv_obj_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_nav_sep, 0, 632);
    lv_obj_set_size(ui->P1_overview_nav_sep, 1280, 1);
    lv_obj_set_scrollbar_mode(ui->P1_overview_nav_sep, LV_SCROLLBAR_MODE_OFF);

    //Write style for P1_overview_nav_sep, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_nav_sep, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P1_overview_nav_sep, lv_color_hex(0x26303C), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P1_overview_nav_sep, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_nav_sep, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_nav_pill
    ui->P1_overview_nav_pill = lv_obj_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_nav_pill, 25, 642);
    lv_obj_set_size(ui->P1_overview_nav_pill, 132, 68);
    lv_obj_set_scrollbar_mode(ui->P1_overview_nav_pill, LV_SCROLLBAR_MODE_OFF);

    //Write style for P1_overview_nav_pill, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_nav_pill, 14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_nav_pill, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P1_overview_nav_pill, lv_color_hex(0x172C2F), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P1_overview_nav_pill, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_nav_pill, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_nav_ind
    ui->P1_overview_nav_ind = lv_obj_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_nav_ind, 61, 632);
    lv_obj_set_size(ui->P1_overview_nav_ind, 60, 3);
    lv_obj_set_scrollbar_mode(ui->P1_overview_nav_ind, LV_SCROLLBAR_MODE_OFF);

    //Write style for P1_overview_nav_ind, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_nav_ind, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->P1_overview_nav_ind, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->P1_overview_nav_ind, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_nav_ind, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_ic_nav_overview
    ui->P1_overview_ic_nav_overview = lv_image_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_ic_nav_overview, 75, 650);
    lv_obj_set_size(ui->P1_overview_ic_nav_overview, 32, 32);
    lv_obj_add_flag(ui->P1_overview_ic_nav_overview, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P1_overview_ic_nav_overview, &_ic_home_teal_RGB565A8_32x32);
    lv_image_set_pivot(ui->P1_overview_ic_nav_overview, 50,50);
    lv_image_set_rotation(ui->P1_overview_ic_nav_overview, 0);

    //Write style for P1_overview_ic_nav_overview, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P1_overview_ic_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P1_overview_ic_nav_overview, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_lbl_nav_overview
    ui->P1_overview_lbl_nav_overview = lv_label_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_lbl_nav_overview, 31, 689);
    lv_obj_set_size(ui->P1_overview_lbl_nav_overview, 120, 22);
    lv_label_set_text(ui->P1_overview_lbl_nav_overview, "总览");
    lv_label_set_long_mode(ui->P1_overview_lbl_nav_overview, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_lbl_nav_overview, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_lbl_nav_overview, lv_color_hex(0x00E0C8), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_lbl_nav_overview, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_lbl_nav_overview, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_lbl_nav_overview, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_lbl_nav_overview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_ic_nav_wired
    ui->P1_overview_ic_nav_wired = lv_image_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_ic_nav_wired, 258, 650);
    lv_obj_set_size(ui->P1_overview_ic_nav_wired, 32, 32);
    lv_obj_add_flag(ui->P1_overview_ic_nav_wired, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P1_overview_ic_nav_wired, &_ic_usb_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P1_overview_ic_nav_wired, 50,50);
    lv_image_set_rotation(ui->P1_overview_ic_nav_wired, 0);

    //Write style for P1_overview_ic_nav_wired, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P1_overview_ic_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P1_overview_ic_nav_wired, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_lbl_nav_wired
    ui->P1_overview_lbl_nav_wired = lv_label_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_lbl_nav_wired, 214, 689);
    lv_obj_set_size(ui->P1_overview_lbl_nav_wired, 120, 22);
    lv_label_set_text(ui->P1_overview_lbl_nav_wired, "有线体征");
    lv_label_set_long_mode(ui->P1_overview_lbl_nav_wired, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_lbl_nav_wired, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_lbl_nav_wired, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_lbl_nav_wired, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_lbl_nav_wired, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_lbl_nav_wired, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_lbl_nav_wired, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_ic_nav_wless
    ui->P1_overview_ic_nav_wless = lv_image_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_ic_nav_wless, 441, 650);
    lv_obj_set_size(ui->P1_overview_ic_nav_wless, 32, 32);
    lv_obj_add_flag(ui->P1_overview_ic_nav_wless, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P1_overview_ic_nav_wless, &_ic_wifi_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P1_overview_ic_nav_wless, 50,50);
    lv_image_set_rotation(ui->P1_overview_ic_nav_wless, 0);

    //Write style for P1_overview_ic_nav_wless, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P1_overview_ic_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P1_overview_ic_nav_wless, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_lbl_nav_wless
    ui->P1_overview_lbl_nav_wless = lv_label_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_lbl_nav_wless, 397, 689);
    lv_obj_set_size(ui->P1_overview_lbl_nav_wless, 120, 22);
    lv_label_set_text(ui->P1_overview_lbl_nav_wless, "无线体征");
    lv_label_set_long_mode(ui->P1_overview_lbl_nav_wless, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_lbl_nav_wless, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_lbl_nav_wless, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_lbl_nav_wless, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_lbl_nav_wless, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_lbl_nav_wless, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_lbl_nav_wless, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_ic_nav_env
    ui->P1_overview_ic_nav_env = lv_image_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_ic_nav_env, 624, 650);
    lv_obj_set_size(ui->P1_overview_ic_nav_env, 32, 32);
    lv_obj_add_flag(ui->P1_overview_ic_nav_env, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P1_overview_ic_nav_env, &_ic_co2_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P1_overview_ic_nav_env, 50,50);
    lv_image_set_rotation(ui->P1_overview_ic_nav_env, 0);

    //Write style for P1_overview_ic_nav_env, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P1_overview_ic_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P1_overview_ic_nav_env, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_lbl_nav_env
    ui->P1_overview_lbl_nav_env = lv_label_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_lbl_nav_env, 580, 689);
    lv_obj_set_size(ui->P1_overview_lbl_nav_env, 120, 22);
    lv_label_set_text(ui->P1_overview_lbl_nav_env, "舱内环境");
    lv_label_set_long_mode(ui->P1_overview_lbl_nav_env, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_lbl_nav_env, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_lbl_nav_env, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_lbl_nav_env, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_lbl_nav_env, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_lbl_nav_env, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_lbl_nav_env, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_ic_nav_drive
    ui->P1_overview_ic_nav_drive = lv_image_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_ic_nav_drive, 806, 650);
    lv_obj_set_size(ui->P1_overview_ic_nav_drive, 32, 32);
    lv_obj_add_flag(ui->P1_overview_ic_nav_drive, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P1_overview_ic_nav_drive, &_ic_brain_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P1_overview_ic_nav_drive, 50,50);
    lv_image_set_rotation(ui->P1_overview_ic_nav_drive, 0);

    //Write style for P1_overview_ic_nav_drive, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P1_overview_ic_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P1_overview_ic_nav_drive, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_lbl_nav_drive
    ui->P1_overview_lbl_nav_drive = lv_label_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_lbl_nav_drive, 762, 689);
    lv_obj_set_size(ui->P1_overview_lbl_nav_drive, 120, 22);
    lv_label_set_text(ui->P1_overview_lbl_nav_drive, "行车分析");
    lv_label_set_long_mode(ui->P1_overview_lbl_nav_drive, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_lbl_nav_drive, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_lbl_nav_drive, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_lbl_nav_drive, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_lbl_nav_drive, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_lbl_nav_drive, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_lbl_nav_drive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_ic_nav_alarm
    ui->P1_overview_ic_nav_alarm = lv_image_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_ic_nav_alarm, 989, 650);
    lv_obj_set_size(ui->P1_overview_ic_nav_alarm, 32, 32);
    lv_obj_add_flag(ui->P1_overview_ic_nav_alarm, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P1_overview_ic_nav_alarm, &_ic_bell_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P1_overview_ic_nav_alarm, 50,50);
    lv_image_set_rotation(ui->P1_overview_ic_nav_alarm, 0);

    //Write style for P1_overview_ic_nav_alarm, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P1_overview_ic_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P1_overview_ic_nav_alarm, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_lbl_nav_alarm
    ui->P1_overview_lbl_nav_alarm = lv_label_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_lbl_nav_alarm, 945, 689);
    lv_obj_set_size(ui->P1_overview_lbl_nav_alarm, 120, 22);
    lv_label_set_text(ui->P1_overview_lbl_nav_alarm, "智能预警");
    lv_label_set_long_mode(ui->P1_overview_lbl_nav_alarm, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_lbl_nav_alarm, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_lbl_nav_alarm, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_lbl_nav_alarm, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_lbl_nav_alarm, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_lbl_nav_alarm, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_lbl_nav_alarm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_ic_nav_setting
    ui->P1_overview_ic_nav_setting = lv_image_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_ic_nav_setting, 1172, 650);
    lv_obj_set_size(ui->P1_overview_ic_nav_setting, 32, 32);
    lv_obj_add_flag(ui->P1_overview_ic_nav_setting, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->P1_overview_ic_nav_setting, &_ic_sliders_gray_RGB565A8_32x32);
    lv_image_set_pivot(ui->P1_overview_ic_nav_setting, 50,50);
    lv_image_set_rotation(ui->P1_overview_ic_nav_setting, 0);

    //Write style for P1_overview_ic_nav_setting, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->P1_overview_ic_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->P1_overview_ic_nav_setting, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes P1_overview_lbl_nav_setting
    ui->P1_overview_lbl_nav_setting = lv_label_create(ui->P1_overview);
    lv_obj_set_pos(ui->P1_overview_lbl_nav_setting, 1128, 689);
    lv_obj_set_size(ui->P1_overview_lbl_nav_setting, 120, 22);
    lv_label_set_text(ui->P1_overview_lbl_nav_setting, "设置");
    lv_label_set_long_mode(ui->P1_overview_lbl_nav_setting, LV_LABEL_LONG_WRAP);

    //Write style for P1_overview_lbl_nav_setting, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->P1_overview_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->P1_overview_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->P1_overview_lbl_nav_setting, lv_color_hex(0x94A0AC), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->P1_overview_lbl_nav_setting, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->P1_overview_lbl_nav_setting, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->P1_overview_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->P1_overview_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->P1_overview_lbl_nav_setting, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->P1_overview_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->P1_overview_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->P1_overview_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->P1_overview_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->P1_overview_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->P1_overview_lbl_nav_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of P1_overview.


    //Update current screen layout.
    lv_obj_update_layout(ui->P1_overview);

}
