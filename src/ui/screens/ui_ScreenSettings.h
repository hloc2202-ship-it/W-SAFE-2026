// This file was generated for SquareLine Studio Style
// LVGL version: 8.3.11
// Screen: ui_ScreenSettings (Optimized for 3.5-inch)

#ifndef _UI_SCREEN_SETTINGS_H
#define _UI_SCREEN_SETTINGS_H

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"

// Screen Object
extern lv_obj_t * ui_ScreenSettings;

// Header Objects
extern lv_obj_t * ui_pnl_set_header;
extern lv_obj_t * ui_btn_set_back;
extern lv_obj_t * ui_lbl_set_back;
extern lv_obj_t * ui_lbl_set_title;

// Main Settings Card
extern lv_obj_t * ui_card_settings_main;

// Row 1: Tmax
extern lv_obj_t * ui_lbl_tmax_row;
extern lv_obj_t * ui_btn_tmax_dec;
extern lv_obj_t * ui_lbl_tmax_dec;
extern lv_obj_t * ui_btn_tmax_inc;
extern lv_obj_t * ui_lbl_tmax_inc;

// Row 2: dT/dt
extern lv_obj_t * ui_lbl_dtdt_row;
extern lv_obj_t * ui_btn_dtdt_dec;
extern lv_obj_t * ui_lbl_dtdt_dec;
extern lv_obj_t * ui_btn_dtdt_inc;
extern lv_obj_t * ui_lbl_dtdt_inc;

// Row 3: Khoi
extern lv_obj_t * ui_lbl_smoke_row;
extern lv_obj_t * ui_btn_smoke_dec;
extern lv_obj_t * ui_lbl_smoke_dec;
extern lv_obj_t * ui_btn_smoke_inc;
extern lv_obj_t * ui_lbl_smoke_inc;

// Row 4: Actions
extern lv_obj_t * ui_btn_save_settings;
extern lv_obj_t * ui_lbl_save_settings;
extern lv_obj_t * ui_btn_test_alarm;
extern lv_obj_t * ui_lbl_test_alarm;
extern lv_obj_t * ui_btn_test_fan;
extern lv_obj_t * ui_lbl_test_fan;

// Bottom Navigation Dock
extern lv_obj_t * ui_dock_nav_set;
extern lv_obj_t * ui_btn_nav_set_1;
extern lv_obj_t * ui_lbl_nav_set_1;
extern lv_obj_t * ui_btn_nav_set_2;
extern lv_obj_t * ui_lbl_nav_set_2;
extern lv_obj_t * ui_btn_nav_set_3;
extern lv_obj_t * ui_lbl_nav_set_3;

// Init function
void ui_ScreenSettings_screen_init(void);

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
