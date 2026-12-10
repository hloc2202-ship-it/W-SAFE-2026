// This file was generated for SquareLine Studio Style
// LVGL version: 8.3.11
// Screen: ui_ScreenHistory (Optimized for 3.5-inch with Solar & LiFePO4 3S)

#ifndef _UI_SCREEN_HISTORY_H
#define _UI_SCREEN_HISTORY_H

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"

// Screen Object
extern lv_obj_t * ui_ScreenHistory;

// Header Objects
extern lv_obj_t * ui_pnl_hist_header;
extern lv_obj_t * ui_btn_hist_back;
extern lv_obj_t * ui_lbl_hist_back;
extern lv_obj_t * ui_lbl_hist_title;
extern lv_obj_t * ui_badge_hist_sd;
extern lv_obj_t * ui_lbl_hist_sd;

// Content Objects
// Content Objects (Left: 30-Day History Table & Dropdown)
extern lv_obj_t * ui_card_hist_table;
extern lv_obj_t * ui_dropdown_hist_date;
extern lv_obj_t * ui_pnl_table_wrap;
extern lv_obj_t * ui_table_hist_log;

extern lv_obj_t * ui_card_hist_info;
extern lv_obj_t * ui_lbl_hist_info_title;
extern lv_obj_t * ui_lbl_hist_sd_detail;
extern lv_obj_t * ui_lbl_hist_solar;
extern lv_obj_t * ui_lbl_hist_battery;
extern lv_obj_t * ui_lbl_hist_charge_state;

// Bottom Navigation Dock
extern lv_obj_t * ui_dock_nav_hist;
extern lv_obj_t * ui_btn_nav_hist_1;
extern lv_obj_t * ui_lbl_nav_hist_1;
extern lv_obj_t * ui_btn_nav_hist_2;
extern lv_obj_t * ui_lbl_nav_hist_2;
extern lv_obj_t * ui_btn_nav_hist_3;
extern lv_obj_t * ui_lbl_nav_hist_3;

// Init function
void ui_ScreenHistory_screen_init(void);

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
