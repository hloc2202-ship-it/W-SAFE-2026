// This file was generated for SquareLine Studio Style
// LVGL version: 8.3.11
// Project: Kho Thong Minh & Tien Bao Chay (Solar LiFePO4 3S Integration)

#ifndef _UI_EVENTS_H
#define _UI_EVENTS_H

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"

// Cac ham chuyen doi man hinh (Navigation)
void ui_event_btn_nav_to_main(lv_event_t * e);
void ui_event_btn_nav_to_history(lv_event_t * e);
void ui_event_btn_nav_to_settings(lv_event_t * e);

// Cac ham tinh chinh nguong & cai dat (Threshold adjustments)
void ui_event_btn_tmax_inc(lv_event_t * e);
void ui_event_btn_tmax_dec(lv_event_t * e);
void ui_event_btn_dtdt_inc(lv_event_t * e);
void ui_event_btn_dtdt_dec(lv_event_t * e);
void ui_event_btn_smoke_inc(lv_event_t * e);
void ui_event_btn_smoke_dec(lv_event_t * e);
void ui_event_btn_save_settings(lv_event_t * e);
void ui_event_btn_test_alarm(lv_event_t * e);
void ui_event_btn_test_fan(lv_event_t * e);
void ui_event_dropdown_hist_date_changed(lv_event_t * e);

// Cau truc luu thong so he thong toan cuc
typedef struct {
    float temp_indoor;
    float hum_indoor;
    float temp_outdoor;
    float hum_outdoor;
    
    // Nguon Solar 18V & Pin LiFePO4 3S (10.95V)
    float solar_voltage;
    float solar_watts;
    float battery_voltage;
    int battery_percent;
    int charging_state; // 0: DUNG PIN, 1: DANG SAC, 2: PIN DAY
    
    bool vent_needed;
    bool fan_test_active; // Chế độ Test quạt cưỡng bức
    
    // Khoi 2
    bool smoke_detected;
    float dtdt_val;
    float tmax_limit;
    float dtdt_limit;
    int smoke_sensitivity;
    bool siren_active;
    bool guard_link_ok;
    
    // RTC
    int hour;
    int minute;
    int second;
    int day;
    int month;
    int year;
} warehouse_system_data_t;

extern warehouse_system_data_t sys_data;

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
