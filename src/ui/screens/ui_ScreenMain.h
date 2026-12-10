// This file was generated for SquareLine Studio Style
// LVGL version: 8.3.11
// Screen: ui_ScreenMain (Optimized for 3.5-inch 480x320 ST7796)

#ifndef _UI_SCREEN_MAIN_H
#define _UI_SCREEN_MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"

// Screen Object
extern lv_obj_t * ui_ScreenMain;

// Header Objects
extern lv_obj_t * ui_pnl_main_header;
extern lv_obj_t * ui_lbl_solar_batt;
extern lv_obj_t * ui_lbl_clock_date;
extern lv_obj_t * ui_lbl_main_status;
extern lv_obj_t * ui_dot_main_status;

// Khoi 1: THONG GIO
extern lv_obj_t * ui_card_ventilation;
extern lv_obj_t * ui_lbl_vent_title;
extern lv_obj_t * ui_lbl_indoor_title;
extern lv_obj_t * ui_lbl_indoor_val;
extern lv_obj_t * ui_lbl_outdoor_title;
extern lv_obj_t * ui_lbl_outdoor_val;
extern lv_obj_t * ui_badge_vent_decision;
extern lv_obj_t * ui_lbl_vent_decision;
extern lv_obj_t * ui_pnl_forecast;
extern lv_obj_t * ui_lbl_forecast_title;
extern lv_obj_t * ui_lbl_forecast_val;

// Khoi 2: BAO DONG & AN TOAN
extern lv_obj_t * ui_card_fire_safety;
extern lv_obj_t * ui_lbl_fire_title;
extern lv_obj_t * ui_lbl_smoke_name;
extern lv_obj_t * ui_lbl_smoke_status;
extern lv_obj_t * ui_dot_smoke;
extern lv_obj_t * ui_lbl_tmax_name;
extern lv_obj_t * ui_lbl_tmax_val;
extern lv_obj_t * ui_lbl_guard_name;
extern lv_obj_t * ui_lbl_guard_status;
extern lv_obj_t * ui_lbl_lora_name;
extern lv_obj_t * ui_lbl_lora_status;
extern lv_obj_t * ui_lbl_fire_alert;

// Bottom Navigation Dock
extern lv_obj_t * ui_dock_nav_main;
extern lv_obj_t * ui_btn_nav_main_1;
extern lv_obj_t * ui_lbl_nav_main_1;
extern lv_obj_t * ui_btn_nav_main_2;
extern lv_obj_t * ui_lbl_nav_main_2;
extern lv_obj_t * ui_btn_nav_main_3;
extern lv_obj_t * ui_lbl_nav_main_3;

// Init function
void ui_ScreenMain_screen_init(void);

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
