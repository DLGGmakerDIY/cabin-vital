/*
* Copyright 2026 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#ifndef GUI_GUIDER_H
#define GUI_GUIDER_H
#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"


typedef struct
{
  
	lv_obj_t *P1_overview;
	bool P1_overview_del;
	lv_obj_t *P1_overview_hdr_bg;
	lv_obj_t *P1_overview_hdr_sep;
	lv_obj_t *P1_overview_lbl_brand;
	lv_obj_t *P1_overview_lbl_sub;
	lv_obj_t *P1_overview_dev_capsule;
	lv_obj_t *P1_overview_dev_t;
	lv_obj_t *P1_overview_dev_count;
	lv_obj_t *P1_overview_dev_pico_dot;
	lv_obj_t *P1_overview_dev_pico;
	lv_obj_t *P1_overview_dev_stick_dot;
	lv_obj_t *P1_overview_dev_stick;
	lv_obj_t *P1_overview_dev_core_dot;
	lv_obj_t *P1_overview_dev_core;
	lv_obj_t *P1_overview_xg_capsule;
	lv_obj_t *P1_overview_xg_dot;
	lv_obj_t *P1_overview_xg_state;
	lv_obj_t *P1_overview_xg_wifi;
	lv_obj_t *P1_overview_xg_mute;
	lv_obj_t *P1_overview_xg_batt;
	lv_obj_t *P1_overview_xg_pct;
	lv_obj_t *P1_overview_lbl_time;
	lv_obj_t *P1_overview_banner;
	lv_obj_t *P1_overview_banner_dot;
	lv_obj_t *P1_overview_banner_txt;
	lv_obj_t *P1_overview_banner_sub;
	lv_obj_t *P1_overview_card_wired;
	lv_obj_t *P1_overview_card_wired_t;
	lv_obj_t *P1_overview_card_wired_tag;
	lv_obj_t *P1_overview_card_wired_arc_hr;
	lv_obj_t *P1_overview_card_wired_hr_v;
	lv_obj_t *P1_overview_card_wired_hr_u;
	lv_obj_t *P1_overview_card_wired_hr_n;
	lv_obj_t *P1_overview_card_wired_arc_sp;
	lv_obj_t *P1_overview_card_wired_sp_v;
	lv_obj_t *P1_overview_card_wired_sp_u;
	lv_obj_t *P1_overview_card_wired_sp_n;
	lv_obj_t *P1_overview_card_wless;
	lv_obj_t *P1_overview_card_wless_t;
	lv_obj_t *P1_overview_card_wless_tag;
	lv_obj_t *P1_overview_card_wless_arc_hr;
	lv_obj_t *P1_overview_card_wless_hr_v;
	lv_obj_t *P1_overview_card_wless_hr_u;
	lv_obj_t *P1_overview_card_wless_hr_n;
	lv_obj_t *P1_overview_card_wless_arc_sp;
	lv_obj_t *P1_overview_card_wless_sp_v;
	lv_obj_t *P1_overview_card_wless_sp_u;
	lv_obj_t *P1_overview_card_wless_sp_n;
	lv_obj_t *P1_overview_card_env;
	lv_obj_t *P1_overview_env_t;
	lv_obj_t *P1_overview_env_st;
	lv_obj_t *P1_overview_env_k0;
	lv_obj_t *P1_overview_env_v0;
	lv_obj_t *P1_overview_env_sep0;
	lv_obj_t *P1_overview_env_k1;
	lv_obj_t *P1_overview_env_v1;
	lv_obj_t *P1_overview_env_sep1;
	lv_obj_t *P1_overview_env_k2;
	lv_obj_t *P1_overview_env_v2;
	lv_obj_t *P1_overview_card_alarm;
	lv_obj_t *P1_overview_alm_t;
	lv_obj_t *P1_overview_alm_box;
	lv_obj_t *P1_overview_alm_dot;
	lv_obj_t *P1_overview_alm_box_t;
	lv_obj_t *P1_overview_alm_box_d;
	lv_obj_t *P1_overview_alm_recent;
	lv_obj_t *P1_overview_sub_bar;
	lv_obj_t *P1_overview_sub_tag;
	lv_obj_t *P1_overview_sub_tag_t;
	lv_obj_t *P1_overview_sub_txt;
	lv_obj_t *P1_overview_nav_bg;
	lv_obj_t *P1_overview_nav_sep;
	lv_obj_t *P1_overview_nav_pill;
	lv_obj_t *P1_overview_nav_ind;
	lv_obj_t *P1_overview_ic_nav_overview;
	lv_obj_t *P1_overview_lbl_nav_overview;
	lv_obj_t *P1_overview_ic_nav_wired;
	lv_obj_t *P1_overview_lbl_nav_wired;
	lv_obj_t *P1_overview_ic_nav_wless;
	lv_obj_t *P1_overview_lbl_nav_wless;
	lv_obj_t *P1_overview_ic_nav_env;
	lv_obj_t *P1_overview_lbl_nav_env;
	lv_obj_t *P1_overview_ic_nav_drive;
	lv_obj_t *P1_overview_lbl_nav_drive;
	lv_obj_t *P1_overview_ic_nav_alarm;
	lv_obj_t *P1_overview_lbl_nav_alarm;
	lv_obj_t *P1_overview_ic_nav_setting;
	lv_obj_t *P1_overview_lbl_nav_setting;
	lv_obj_t *P2_wired;
	bool P2_wired_del;
	lv_obj_t *P2_wired_hdr_bg;
	lv_obj_t *P2_wired_hdr_sep;
	lv_obj_t *P2_wired_lbl_brand;
	lv_obj_t *P2_wired_lbl_sub;
	lv_obj_t *P2_wired_xg_capsule;
	lv_obj_t *P2_wired_xg_dot;
	lv_obj_t *P2_wired_xg_state;
	lv_obj_t *P2_wired_xg_wifi;
	lv_obj_t *P2_wired_xg_mute;
	lv_obj_t *P2_wired_xg_batt;
	lv_obj_t *P2_wired_xg_pct;
	lv_obj_t *P2_wired_lbl_time;
	lv_obj_t *P2_wired_lbl_title;
	lv_obj_t *P2_wired_card_read;
	lv_obj_t *P2_wired_read_t;
	lv_obj_t *P2_wired_read_st;
	lv_obj_t *P2_wired_read_hr_v;
	lv_obj_t *P2_wired_read_hr_u;
	lv_obj_t *P2_wired_read_hr_n;
	lv_obj_t *P2_wired_read_sep;
	lv_obj_t *P2_wired_read_sp_v;
	lv_obj_t *P2_wired_read_sp_u;
	lv_obj_t *P2_wired_read_sp_n;
	lv_obj_t *P2_wired_read_box;
	lv_obj_t *P2_wired_read_box_dot;
	lv_obj_t *P2_wired_read_box_t;
	lv_obj_t *P2_wired_read_rate;
	lv_obj_t *P2_wired_read_finger;
	lv_obj_t *P2_wired_card_trend;
	lv_obj_t *P2_wired_trend_t;
	lv_obj_t *P2_wired_trend_avg;
	lv_obj_t *P2_wired_trend_img;
	lv_obj_t *P2_wired_trend_hi;
	lv_obj_t *P2_wired_trend_lo;
	lv_obj_t *P2_wired_card_diag;
	lv_obj_t *P2_wired_diag_t;
	lv_obj_t *P2_wired_diag_st;
	lv_obj_t *P2_wired_diag_k0;
	lv_obj_t *P2_wired_diag_v0;
	lv_obj_t *P2_wired_diag_k1;
	lv_obj_t *P2_wired_diag_v1;
	lv_obj_t *P2_wired_diag_k2;
	lv_obj_t *P2_wired_diag_v2;
	lv_obj_t *P2_wired_diag_k3;
	lv_obj_t *P2_wired_diag_v3;
	lv_obj_t *P2_wired_nav_bg;
	lv_obj_t *P2_wired_nav_sep;
	lv_obj_t *P2_wired_ic_nav_overview;
	lv_obj_t *P2_wired_lbl_nav_overview;
	lv_obj_t *P2_wired_nav_pill;
	lv_obj_t *P2_wired_nav_ind;
	lv_obj_t *P2_wired_ic_nav_wired;
	lv_obj_t *P2_wired_lbl_nav_wired;
	lv_obj_t *P2_wired_ic_nav_wless;
	lv_obj_t *P2_wired_lbl_nav_wless;
	lv_obj_t *P2_wired_ic_nav_env;
	lv_obj_t *P2_wired_lbl_nav_env;
	lv_obj_t *P2_wired_ic_nav_drive;
	lv_obj_t *P2_wired_lbl_nav_drive;
	lv_obj_t *P2_wired_ic_nav_alarm;
	lv_obj_t *P2_wired_lbl_nav_alarm;
	lv_obj_t *P2_wired_ic_nav_setting;
	lv_obj_t *P2_wired_lbl_nav_setting;
	lv_obj_t *P3_wless;
	bool P3_wless_del;
	lv_obj_t *P3_wless_hdr_bg;
	lv_obj_t *P3_wless_hdr_sep;
	lv_obj_t *P3_wless_lbl_brand;
	lv_obj_t *P3_wless_lbl_sub;
	lv_obj_t *P3_wless_xg_capsule;
	lv_obj_t *P3_wless_xg_dot;
	lv_obj_t *P3_wless_xg_state;
	lv_obj_t *P3_wless_xg_wifi;
	lv_obj_t *P3_wless_xg_mute;
	lv_obj_t *P3_wless_xg_batt;
	lv_obj_t *P3_wless_xg_pct;
	lv_obj_t *P3_wless_lbl_time;
	lv_obj_t *P3_wless_lbl_title;
	lv_obj_t *P3_wless_card_read;
	lv_obj_t *P3_wless_read_t;
	lv_obj_t *P3_wless_read_st;
	lv_obj_t *P3_wless_read_hr_v;
	lv_obj_t *P3_wless_read_hr_u;
	lv_obj_t *P3_wless_read_hr_n;
	lv_obj_t *P3_wless_read_sep;
	lv_obj_t *P3_wless_read_sp_v;
	lv_obj_t *P3_wless_read_sp_u;
	lv_obj_t *P3_wless_read_sp_n;
	lv_obj_t *P3_wless_read_box;
	lv_obj_t *P3_wless_read_box_dot;
	lv_obj_t *P3_wless_read_box_t;
	lv_obj_t *P3_wless_read_rate;
	lv_obj_t *P3_wless_read_wear;
	lv_obj_t *P3_wless_card_link;
	lv_obj_t *P3_wless_link_t;
	lv_obj_t *P3_wless_link_st;
	lv_obj_t *P3_wless_link_k0;
	lv_obj_t *P3_wless_link_v0;
	lv_obj_t *P3_wless_link_k1;
	lv_obj_t *P3_wless_link_v1;
	lv_obj_t *P3_wless_link_k2;
	lv_obj_t *P3_wless_link_v2;
	lv_obj_t *P3_wless_link_k3;
	lv_obj_t *P3_wless_link_v3;
	lv_obj_t *P3_wless_card_off;
	lv_obj_t *P3_wless_off_t;
	lv_obj_t *P3_wless_off_box;
	lv_obj_t *P3_wless_off_dot;
	lv_obj_t *P3_wless_off_1;
	lv_obj_t *P3_wless_off_2;
	lv_obj_t *P3_wless_off_3;
	lv_obj_t *P3_wless_nav_bg;
	lv_obj_t *P3_wless_nav_sep;
	lv_obj_t *P3_wless_ic_nav_overview;
	lv_obj_t *P3_wless_lbl_nav_overview;
	lv_obj_t *P3_wless_ic_nav_wired;
	lv_obj_t *P3_wless_lbl_nav_wired;
	lv_obj_t *P3_wless_nav_pill;
	lv_obj_t *P3_wless_nav_ind;
	lv_obj_t *P3_wless_ic_nav_wless;
	lv_obj_t *P3_wless_lbl_nav_wless;
	lv_obj_t *P3_wless_ic_nav_env;
	lv_obj_t *P3_wless_lbl_nav_env;
	lv_obj_t *P3_wless_ic_nav_drive;
	lv_obj_t *P3_wless_lbl_nav_drive;
	lv_obj_t *P3_wless_ic_nav_alarm;
	lv_obj_t *P3_wless_lbl_nav_alarm;
	lv_obj_t *P3_wless_ic_nav_setting;
	lv_obj_t *P3_wless_lbl_nav_setting;
	lv_obj_t *P4_env;
	bool P4_env_del;
	lv_obj_t *P4_env_hdr_bg;
	lv_obj_t *P4_env_hdr_sep;
	lv_obj_t *P4_env_lbl_brand;
	lv_obj_t *P4_env_lbl_sub;
	lv_obj_t *P4_env_xg_capsule;
	lv_obj_t *P4_env_xg_dot;
	lv_obj_t *P4_env_xg_state;
	lv_obj_t *P4_env_xg_wifi;
	lv_obj_t *P4_env_xg_mute;
	lv_obj_t *P4_env_xg_batt;
	lv_obj_t *P4_env_xg_pct;
	lv_obj_t *P4_env_lbl_time;
	lv_obj_t *P4_env_lbl_title;
	lv_obj_t *P4_env_card_co2;
	lv_obj_t *P4_env_co2_t;
	lv_obj_t *P4_env_co2_arc;
	lv_obj_t *P4_env_co2_v;
	lv_obj_t *P4_env_co2_u;
	lv_obj_t *P4_env_co2_n;
	lv_obj_t *P4_env_co2_lv;
	lv_obj_t *P4_env_card_temp;
	lv_obj_t *P4_env_temp_t;
	lv_obj_t *P4_env_temp_v;
	lv_obj_t *P4_env_temp_u;
	lv_obj_t *P4_env_temp_sep;
	lv_obj_t *P4_env_temp_d;
	lv_obj_t *P4_env_card_hum;
	lv_obj_t *P4_env_hum_t;
	lv_obj_t *P4_env_hum_v;
	lv_obj_t *P4_env_hum_u;
	lv_obj_t *P4_env_hum_sep;
	lv_obj_t *P4_env_hum_d;
	lv_obj_t *P4_env_card_trend;
	lv_obj_t *P4_env_trend_t;
	lv_obj_t *P4_env_trend_pk;
	lv_obj_t *P4_env_trend_img;
	lv_obj_t *P4_env_trend_th;
	lv_obj_t *P4_env_trend_x0;
	lv_obj_t *P4_env_trend_x1;
	lv_obj_t *P4_env_advice;
	lv_obj_t *P4_env_sub_bar;
	lv_obj_t *P4_env_sub_tag;
	lv_obj_t *P4_env_sub_tag_t;
	lv_obj_t *P4_env_sub_txt;
	lv_obj_t *P4_env_nav_bg;
	lv_obj_t *P4_env_nav_sep;
	lv_obj_t *P4_env_ic_nav_overview;
	lv_obj_t *P4_env_lbl_nav_overview;
	lv_obj_t *P4_env_ic_nav_wired;
	lv_obj_t *P4_env_lbl_nav_wired;
	lv_obj_t *P4_env_ic_nav_wless;
	lv_obj_t *P4_env_lbl_nav_wless;
	lv_obj_t *P4_env_nav_pill;
	lv_obj_t *P4_env_nav_ind;
	lv_obj_t *P4_env_ic_nav_env;
	lv_obj_t *P4_env_lbl_nav_env;
	lv_obj_t *P4_env_ic_nav_drive;
	lv_obj_t *P4_env_lbl_nav_drive;
	lv_obj_t *P4_env_ic_nav_alarm;
	lv_obj_t *P4_env_lbl_nav_alarm;
	lv_obj_t *P4_env_ic_nav_setting;
	lv_obj_t *P4_env_lbl_nav_setting;
	lv_obj_t *P5_drive;
	bool P5_drive_del;
	lv_obj_t *P5_drive_hdr_bg;
	lv_obj_t *P5_drive_hdr_sep;
	lv_obj_t *P5_drive_lbl_brand;
	lv_obj_t *P5_drive_lbl_sub;
	lv_obj_t *P5_drive_xg_capsule;
	lv_obj_t *P5_drive_xg_dot;
	lv_obj_t *P5_drive_xg_state;
	lv_obj_t *P5_drive_xg_wifi;
	lv_obj_t *P5_drive_xg_mute;
	lv_obj_t *P5_drive_xg_batt;
	lv_obj_t *P5_drive_xg_pct;
	lv_obj_t *P5_drive_lbl_time;
	lv_obj_t *P5_drive_lbl_title;
	lv_obj_t *P5_drive_card_state;
	lv_obj_t *P5_drive_an_t;
	lv_obj_t *P5_drive_an_state;
	lv_obj_t *P5_drive_an_sub;
	lv_obj_t *P5_drive_an_c0;
	lv_obj_t *P5_drive_an_k0;
	lv_obj_t *P5_drive_an_v0;
	lv_obj_t *P5_drive_an_c1;
	lv_obj_t *P5_drive_an_k1;
	lv_obj_t *P5_drive_an_v1;
	lv_obj_t *P5_drive_an_c2;
	lv_obj_t *P5_drive_an_k2;
	lv_obj_t *P5_drive_an_v2;
	lv_obj_t *P5_drive_an_c3;
	lv_obj_t *P5_drive_an_k3;
	lv_obj_t *P5_drive_an_v3;
	lv_obj_t *P5_drive_card_trend;
	lv_obj_t *P5_drive_tr_t;
	lv_obj_t *P5_drive_tr_avg;
	lv_obj_t *P5_drive_tr_img;
	lv_obj_t *P5_drive_tr_hi;
	lv_obj_t *P5_drive_tr_lo;
	lv_obj_t *P5_drive_card_scene;
	lv_obj_t *P5_drive_sc_t;
	lv_obj_t *P5_drive_sc_0;
	lv_obj_t *P5_drive_sc_t0;
	lv_obj_t *P5_drive_sc_1;
	lv_obj_t *P5_drive_sc_t1;
	lv_obj_t *P5_drive_sc_2;
	lv_obj_t *P5_drive_sc_t2;
	lv_obj_t *P5_drive_sc_3;
	lv_obj_t *P5_drive_sc_t3;
	lv_obj_t *P5_drive_sc_cur;
	lv_obj_t *P5_drive_sc_adv;
	lv_obj_t *P5_drive_nav_bg;
	lv_obj_t *P5_drive_nav_sep;
	lv_obj_t *P5_drive_ic_nav_overview;
	lv_obj_t *P5_drive_lbl_nav_overview;
	lv_obj_t *P5_drive_ic_nav_wired;
	lv_obj_t *P5_drive_lbl_nav_wired;
	lv_obj_t *P5_drive_ic_nav_wless;
	lv_obj_t *P5_drive_lbl_nav_wless;
	lv_obj_t *P5_drive_ic_nav_env;
	lv_obj_t *P5_drive_lbl_nav_env;
	lv_obj_t *P5_drive_nav_pill;
	lv_obj_t *P5_drive_nav_ind;
	lv_obj_t *P5_drive_ic_nav_drive;
	lv_obj_t *P5_drive_lbl_nav_drive;
	lv_obj_t *P5_drive_ic_nav_alarm;
	lv_obj_t *P5_drive_lbl_nav_alarm;
	lv_obj_t *P5_drive_ic_nav_setting;
	lv_obj_t *P5_drive_lbl_nav_setting;
	lv_obj_t *P6_alarm;
	bool P6_alarm_del;
	lv_obj_t *P6_alarm_hdr_bg;
	lv_obj_t *P6_alarm_hdr_sep;
	lv_obj_t *P6_alarm_lbl_brand;
	lv_obj_t *P6_alarm_lbl_sub;
	lv_obj_t *P6_alarm_xg_capsule;
	lv_obj_t *P6_alarm_xg_dot;
	lv_obj_t *P6_alarm_xg_state;
	lv_obj_t *P6_alarm_xg_wifi;
	lv_obj_t *P6_alarm_xg_mute;
	lv_obj_t *P6_alarm_xg_batt;
	lv_obj_t *P6_alarm_xg_pct;
	lv_obj_t *P6_alarm_lbl_time;
	lv_obj_t *P6_alarm_lbl_title;
	lv_obj_t *P6_alarm_card_th;
	lv_obj_t *P6_alarm_th_t;
	lv_obj_t *P6_alarm_sl0_t;
	lv_obj_t *P6_alarm_sl0_v;
	lv_obj_t *P6_alarm_sl0;
	lv_obj_t *P6_alarm_sl0_lo;
	lv_obj_t *P6_alarm_sl0_hi;
	lv_obj_t *P6_alarm_sl1_t;
	lv_obj_t *P6_alarm_sl1_v;
	lv_obj_t *P6_alarm_sl1;
	lv_obj_t *P6_alarm_sl1_lo;
	lv_obj_t *P6_alarm_sl1_hi;
	lv_obj_t *P6_alarm_sl2_t;
	lv_obj_t *P6_alarm_sl2_v;
	lv_obj_t *P6_alarm_sl2;
	lv_obj_t *P6_alarm_sl2_lo;
	lv_obj_t *P6_alarm_sl2_hi;
	lv_obj_t *P6_alarm_sl3_t;
	lv_obj_t *P6_alarm_sl3_v;
	lv_obj_t *P6_alarm_sl3;
	lv_obj_t *P6_alarm_sl3_lo;
	lv_obj_t *P6_alarm_sl3_hi;
	lv_obj_t *P6_alarm_sw0_t;
	lv_obj_t *P6_alarm_sw0;
	lv_obj_t *P6_alarm_sw0_knob;
	lv_obj_t *P6_alarm_sw1_t;
	lv_obj_t *P6_alarm_sw1;
	lv_obj_t *P6_alarm_sw1_knob;
	lv_obj_t *P6_alarm_sw2_t;
	lv_obj_t *P6_alarm_sw2;
	lv_obj_t *P6_alarm_sw2_knob;
	lv_obj_t *P6_alarm_cur_box_card;
	lv_obj_t *P6_alarm_cur_box;
	lv_obj_t *P6_alarm_cur_bell;
	lv_obj_t *P6_alarm_cur_t;
	lv_obj_t *P6_alarm_cur_d;
	lv_obj_t *P6_alarm_card_log;
	lv_obj_t *P6_alarm_log_t;
	lv_obj_t *P6_alarm_log0_dot;
	lv_obj_t *P6_alarm_log0_v;
	lv_obj_t *P6_alarm_log0_time;
	lv_obj_t *P6_alarm_log0_msg;
	lv_obj_t *P6_alarm_log0_sep;
	lv_obj_t *P6_alarm_log1_dot;
	lv_obj_t *P6_alarm_log1_v;
	lv_obj_t *P6_alarm_log1_time;
	lv_obj_t *P6_alarm_log1_msg;
	lv_obj_t *P6_alarm_log1_sep;
	lv_obj_t *P6_alarm_log2_dot;
	lv_obj_t *P6_alarm_log2_v;
	lv_obj_t *P6_alarm_log2_time;
	lv_obj_t *P6_alarm_log2_msg;
	lv_obj_t *P6_alarm_log_note;
	lv_obj_t *P6_alarm_nav_bg;
	lv_obj_t *P6_alarm_nav_sep;
	lv_obj_t *P6_alarm_ic_nav_overview;
	lv_obj_t *P6_alarm_lbl_nav_overview;
	lv_obj_t *P6_alarm_ic_nav_wired;
	lv_obj_t *P6_alarm_lbl_nav_wired;
	lv_obj_t *P6_alarm_ic_nav_wless;
	lv_obj_t *P6_alarm_lbl_nav_wless;
	lv_obj_t *P6_alarm_ic_nav_env;
	lv_obj_t *P6_alarm_lbl_nav_env;
	lv_obj_t *P6_alarm_ic_nav_drive;
	lv_obj_t *P6_alarm_lbl_nav_drive;
	lv_obj_t *P6_alarm_nav_pill;
	lv_obj_t *P6_alarm_nav_ind;
	lv_obj_t *P6_alarm_ic_nav_alarm;
	lv_obj_t *P6_alarm_lbl_nav_alarm;
	lv_obj_t *P6_alarm_ic_nav_setting;
	lv_obj_t *P6_alarm_lbl_nav_setting;
	lv_obj_t *P7_setting;
	bool P7_setting_del;
	lv_obj_t *P7_setting_hdr_bg;
	lv_obj_t *P7_setting_hdr_sep;
	lv_obj_t *P7_setting_lbl_brand;
	lv_obj_t *P7_setting_lbl_sub;
	lv_obj_t *P7_setting_xg_capsule;
	lv_obj_t *P7_setting_xg_dot;
	lv_obj_t *P7_setting_xg_state;
	lv_obj_t *P7_setting_xg_wifi;
	lv_obj_t *P7_setting_xg_mute;
	lv_obj_t *P7_setting_xg_batt;
	lv_obj_t *P7_setting_xg_pct;
	lv_obj_t *P7_setting_lbl_time;
	lv_obj_t *P7_setting_lbl_title;
	lv_obj_t *P7_setting_card_av;
	lv_obj_t *P7_setting_av_t;
	lv_obj_t *P7_setting_sl0_t;
	lv_obj_t *P7_setting_sl0_v;
	lv_obj_t *P7_setting_sl0;
	lv_obj_t *P7_setting_sl1_t;
	lv_obj_t *P7_setting_sl1_v;
	lv_obj_t *P7_setting_sl1;
	lv_obj_t *P7_setting_av_note;
	lv_obj_t *P7_setting_card_sys;
	lv_obj_t *P7_setting_sys_t;
	lv_obj_t *P7_setting_sys_k0;
	lv_obj_t *P7_setting_sys_v0;
	lv_obj_t *P7_setting_sys_k1;
	lv_obj_t *P7_setting_sys_v1;
	lv_obj_t *P7_setting_sys_k2;
	lv_obj_t *P7_setting_sys_v2;
	lv_obj_t *P7_setting_sys_k3;
	lv_obj_t *P7_setting_sys_v3;
	lv_obj_t *P7_setting_card_dev;
	lv_obj_t *P7_setting_dev_t;
	lv_obj_t *P7_setting_dev_0;
	lv_obj_t *P7_setting_dev0_n;
	lv_obj_t *P7_setting_dev0_d;
	lv_obj_t *P7_setting_dev0_s;
	lv_obj_t *P7_setting_dev_1;
	lv_obj_t *P7_setting_dev1_n;
	lv_obj_t *P7_setting_dev1_d;
	lv_obj_t *P7_setting_dev1_s;
	lv_obj_t *P7_setting_dev_2;
	lv_obj_t *P7_setting_dev2_n;
	lv_obj_t *P7_setting_dev2_d;
	lv_obj_t *P7_setting_dev2_s;
	lv_obj_t *P7_setting_nav_bg;
	lv_obj_t *P7_setting_nav_sep;
	lv_obj_t *P7_setting_ic_nav_overview;
	lv_obj_t *P7_setting_lbl_nav_overview;
	lv_obj_t *P7_setting_ic_nav_wired;
	lv_obj_t *P7_setting_lbl_nav_wired;
	lv_obj_t *P7_setting_ic_nav_wless;
	lv_obj_t *P7_setting_lbl_nav_wless;
	lv_obj_t *P7_setting_ic_nav_env;
	lv_obj_t *P7_setting_lbl_nav_env;
	lv_obj_t *P7_setting_ic_nav_drive;
	lv_obj_t *P7_setting_lbl_nav_drive;
	lv_obj_t *P7_setting_ic_nav_alarm;
	lv_obj_t *P7_setting_lbl_nav_alarm;
	lv_obj_t *P7_setting_nav_pill;
	lv_obj_t *P7_setting_nav_ind;
	lv_obj_t *P7_setting_ic_nav_setting;
	lv_obj_t *P7_setting_lbl_nav_setting;
}lv_ui;

typedef void (*ui_setup_scr_t)(lv_ui * ui);

void ui_init_style(lv_style_t * style);

void ui_load_scr_animation(lv_ui *ui, lv_obj_t ** new_scr, bool new_scr_del, bool * old_scr_del, ui_setup_scr_t setup_scr,
                           lv_screen_load_anim_t anim_type, uint32_t time, uint32_t delay, bool is_clean, bool auto_del);

void ui_animation(void * var, uint32_t duration, int32_t delay, int32_t start_value, int32_t end_value, lv_anim_path_cb_t path_cb,
                  uint32_t repeat_cnt, uint32_t repeat_delay, uint32_t playback_time, uint32_t playback_delay,
                  lv_anim_exec_xcb_t exec_cb, lv_anim_start_cb_t start_cb, lv_anim_completed_cb_t ready_cb, lv_anim_deleted_cb_t deleted_cb);


void init_scr_del_flag(lv_ui *ui);

void setup_bottom_layer(void);

void setup_ui(lv_ui *ui);

void video_play(lv_ui *ui);

void init_keyboard(lv_ui *ui);

extern lv_ui guider_ui;


void setup_scr_P1_overview(lv_ui *ui);
void setup_scr_P2_wired(lv_ui *ui);
void setup_scr_P3_wless(lv_ui *ui);
void setup_scr_P4_env(lv_ui *ui);
void setup_scr_P5_drive(lv_ui *ui);
void setup_scr_P6_alarm(lv_ui *ui);
void setup_scr_P7_setting(lv_ui *ui);

/* 小智融合：让界面挂到宿主容器。定义在 gui_guider.c。 */
void gg_set_host_parent(lv_obj_t *parent);
lv_obj_t *gg_get_host_parent(void);
LV_IMAGE_DECLARE(_ic_wifi_green_RGB565A8_24x24);
LV_IMAGE_DECLARE(_ic_mute_gray_RGB565A8_24x24);
LV_IMAGE_DECLARE(_ic_batt_green_RGB565A8_24x24);
LV_IMAGE_DECLARE(_ic_home_teal_RGB565A8_32x32);
LV_IMAGE_DECLARE(_ic_usb_gray_RGB565A8_32x32);
LV_IMAGE_DECLARE(_ic_wifi_gray_RGB565A8_32x32);
LV_IMAGE_DECLARE(_ic_co2_gray_RGB565A8_32x32);
LV_IMAGE_DECLARE(_ic_brain_gray_RGB565A8_32x32);
LV_IMAGE_DECLARE(_ic_bell_gray_RGB565A8_32x32);
LV_IMAGE_DECLARE(_ic_sliders_gray_RGB565A8_32x32);
LV_IMAGE_DECLARE(_trend_hr_540x150_RGB565A8_540x150);
LV_IMAGE_DECLARE(_trend_co2_286x290_RGB565A8_286x290);
LV_IMAGE_DECLARE(_trend_hr_540x130_RGB565A8_540x130);
LV_IMAGE_DECLARE(_ic_bell_green_RGB565A8_32x32);

LV_FONT_DECLARE(lv_font_montserratMedium_24)
LV_FONT_DECLARE(lv_font_SourceHanSerifSC_Regular_17)
LV_FONT_DECLARE(lv_font_SourceHanSerifSC_Regular_15)
LV_FONT_DECLARE(lv_font_montserratMedium_14)
LV_FONT_DECLARE(lv_font_montserratMedium_36)
LV_FONT_DECLARE(lv_font_SourceHanSerifSC_Regular_14)
LV_FONT_DECLARE(lv_font_montserratMedium_15)
LV_FONT_DECLARE(lv_font_montserratMedium_48)
LV_FONT_DECLARE(lv_font_montserratMedium_34)
LV_FONT_DECLARE(lv_font_SourceHanSerifSC_Regular_34)
LV_FONT_DECLARE(lv_font_SourceHanSerifSC_Regular_22)
LV_FONT_DECLARE(lv_font_montserratMedium_92)
LV_FONT_DECLARE(lv_font_montserratMedium_17)
LV_FONT_DECLARE(lv_font_montserratMedium_58)
LV_FONT_DECLARE(lv_font_montserratMedium_56)
LV_FONT_DECLARE(lv_font_SourceHanSerifSC_Regular_64)
LV_FONT_DECLARE(lv_font_SourceHanSerifSC_Regular_28)


#ifdef __cplusplus
}
#endif
#endif
