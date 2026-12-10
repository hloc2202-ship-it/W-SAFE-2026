// This file was generated for SquareLine Studio Style
// LVGL version: 8.3.11
// Screen: ui_ScreenMain (Optimized for 3.5-inch 480x320 ST7796)

#include "ui_ScreenMain.h"
#include "../ui.h"
#include <stdio.h>

lv_obj_t *ui_ScreenMain;
lv_obj_t *ui_pnl_main_header;
lv_obj_t *ui_lbl_solar_batt;
lv_obj_t *ui_lbl_clock_date;
lv_obj_t *ui_lbl_main_status;
lv_obj_t *ui_dot_main_status;

// Khoi 1
lv_obj_t *ui_card_ventilation;
lv_obj_t *ui_lbl_vent_title;
lv_obj_t *ui_lbl_indoor_title;
lv_obj_t *ui_lbl_indoor_val;
lv_obj_t *ui_lbl_outdoor_title;
lv_obj_t *ui_lbl_outdoor_val;
lv_obj_t *ui_badge_vent_decision;
lv_obj_t *ui_lbl_vent_decision;
lv_obj_t *ui_pnl_forecast;
lv_obj_t *ui_lbl_forecast_title;
lv_obj_t *ui_lbl_forecast_val;

// Khoi 2
lv_obj_t *ui_card_fire_safety;
lv_obj_t *ui_lbl_fire_title;
lv_obj_t *ui_lbl_smoke_name;
lv_obj_t *ui_lbl_smoke_status;
lv_obj_t *ui_dot_smoke;
lv_obj_t *ui_lbl_tmax_name;
lv_obj_t *ui_lbl_tmax_val;
lv_obj_t *ui_lbl_guard_name;
lv_obj_t *ui_lbl_guard_status;
lv_obj_t *ui_lbl_lora_name;
lv_obj_t *ui_lbl_lora_status;
lv_obj_t *ui_lbl_fire_alert;

// Dock
lv_obj_t *ui_dock_nav_main;
lv_obj_t *ui_btn_nav_main_1;
lv_obj_t *ui_lbl_nav_main_1;
lv_obj_t *ui_btn_nav_main_2;
lv_obj_t *ui_lbl_nav_main_2;
lv_obj_t *ui_btn_nav_main_3;
lv_obj_t *ui_lbl_nav_main_3;

void ui_ScreenMain_screen_init(void) {
  // 1. Man hinh nen toi chuyen nghiep (Dark Slate: #0B1120)
  ui_ScreenMain = lv_obj_create(NULL);
  lv_obj_clear_flag(ui_ScreenMain, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_style_bg_color(ui_ScreenMain, lv_color_hex(0x0B1120),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_opa(ui_ScreenMain, 255, LV_PART_MAIN | LV_STATE_DEFAULT);

  // =========================================================================
  // 2. THANH HEADER TREN CUNG (Header Bar: 470 x 32 px)
  // =========================================================================
  ui_pnl_main_header = lv_obj_create(ui_ScreenMain);
  lv_obj_set_size(ui_pnl_main_header, 470, 32);
  lv_obj_set_pos(ui_pnl_main_header, 5, 4);
  lv_obj_clear_flag(ui_pnl_main_header, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_style_bg_color(ui_pnl_main_header, lv_color_hex(0x1E293B),
                            LV_PART_MAIN);
  lv_obj_set_style_border_color(ui_pnl_main_header, lv_color_hex(0x334155),
                                LV_PART_MAIN);
  lv_obj_set_style_border_width(ui_pnl_main_header, 1, LV_PART_MAIN);
  lv_obj_set_style_radius(ui_pnl_main_header, 6, LV_PART_MAIN);
  lv_obj_set_style_pad_all(ui_pnl_main_header, 2, LV_PART_MAIN);

  // Nguon Pin kem icon tia set
  ui_lbl_solar_batt = lv_label_create(ui_pnl_main_header);
  lv_label_set_text(ui_lbl_solar_batt, "PIN: 95% #");
  lv_obj_set_style_text_color(ui_lbl_solar_batt, lv_color_hex(0x38BDF8),
                              LV_PART_MAIN);
  lv_obj_set_style_text_font(ui_lbl_solar_batt, &lv_font_montserrat_12,
                             LV_PART_MAIN);
  lv_obj_align(ui_lbl_solar_batt, LV_ALIGN_LEFT_MID, 6, 0);

  // Dong ho RTC kem Ngay Thang
  ui_lbl_clock_date = lv_label_create(ui_pnl_main_header);
  lv_label_set_text(ui_lbl_clock_date, "15:30:00  19/08/2026");
  lv_obj_set_style_text_color(ui_lbl_clock_date, lv_color_hex(0xFFFFFF),
                              LV_PART_MAIN);
  lv_obj_set_style_text_font(ui_lbl_clock_date, &lv_font_montserrat_12,
                             LV_PART_MAIN);
  lv_obj_align(ui_lbl_clock_date, LV_ALIGN_CENTER, 10, 0);

  // Trang thai he thong
  ui_lbl_main_status = lv_label_create(ui_pnl_main_header);
  lv_label_set_text(ui_lbl_main_status, "ON DINH");
  lv_obj_set_style_text_color(ui_lbl_main_status, lv_color_hex(0x34D399),
                              LV_PART_MAIN);
  lv_obj_set_style_text_font(ui_lbl_main_status, &lv_font_montserrat_12,
                             LV_PART_MAIN);
  lv_obj_align(ui_lbl_main_status, LV_ALIGN_RIGHT_MID, -20, 0);

  ui_dot_main_status = lv_obj_create(ui_pnl_main_header);
  lv_obj_set_size(ui_dot_main_status, 10, 10);
  lv_obj_align(ui_dot_main_status, LV_ALIGN_RIGHT_MID, -4, 0);
  lv_obj_set_style_bg_color(ui_dot_main_status, lv_color_hex(0x10B981),
                            LV_PART_MAIN);
  lv_obj_set_style_radius(ui_dot_main_status, 5, LV_PART_MAIN);

  // =========================================================================
  // 3. KHOI 1: THONG GIO (Ben Trai: 228 x 232 px)
  // =========================================================================
  ui_card_ventilation = lv_obj_create(ui_ScreenMain);
  lv_obj_set_size(ui_card_ventilation, 228, 232);
  lv_obj_set_pos(ui_card_ventilation, 5, 40);
  lv_obj_clear_flag(ui_card_ventilation, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_style_bg_color(ui_card_ventilation, lv_color_hex(0x1E293B),
                            LV_PART_MAIN);
  lv_obj_set_style_border_color(ui_card_ventilation, lv_color_hex(0x334155),
                                LV_PART_MAIN);
  lv_obj_set_style_border_width(ui_card_ventilation, 1, LV_PART_MAIN);
  lv_obj_set_style_radius(ui_card_ventilation, 8, LV_PART_MAIN);
  lv_obj_set_style_pad_all(ui_card_ventilation, 4, LV_PART_MAIN);

  ui_lbl_vent_title = lv_label_create(ui_card_ventilation);
  lv_label_set_text(ui_lbl_vent_title, "THONG GIO");
  lv_obj_set_style_text_color(ui_lbl_vent_title, lv_color_hex(0xFFFFFF),
                              LV_PART_MAIN);
  lv_obj_set_style_text_font(ui_lbl_vent_title, &lv_font_montserrat_14,
                             LV_PART_MAIN);
  lv_obj_align(ui_lbl_vent_title, LV_ALIGN_TOP_MID, 0, 0);

  // Hang 1: TRONG KHO
  ui_lbl_indoor_title = lv_label_create(ui_card_ventilation);
  lv_label_set_text(ui_lbl_indoor_title, "TRONG KHO");
  lv_obj_set_style_text_color(ui_lbl_indoor_title, lv_color_hex(0x94A3B8),
                              LV_PART_MAIN);
  lv_obj_set_style_text_font(ui_lbl_indoor_title, &lv_font_montserrat_10,
                             LV_PART_MAIN);
  lv_obj_align(ui_lbl_indoor_title, LV_ALIGN_TOP_MID, 0, 18);

  ui_lbl_indoor_val = lv_label_create(ui_card_ventilation);
  lv_label_set_text(ui_lbl_indoor_val, "28.5°C | 60% | Td:20.1°C");
  lv_obj_set_style_text_color(ui_lbl_indoor_val, lv_color_hex(0x38BDF8),
                              LV_PART_MAIN);
  lv_obj_set_style_text_font(ui_lbl_indoor_val, &lv_font_montserrat_12,
                              LV_PART_MAIN);
  lv_obj_align(ui_lbl_indoor_val, LV_ALIGN_TOP_MID, 0, 32);

  // Hang 2: NGOAI KHO
  ui_lbl_outdoor_title = lv_label_create(ui_card_ventilation);
  lv_label_set_text(ui_lbl_outdoor_title, "NGOAI KHO");
  lv_obj_set_style_text_color(ui_lbl_outdoor_title, lv_color_hex(0x94A3B8),
                              LV_PART_MAIN);
  lv_obj_set_style_text_font(ui_lbl_outdoor_title, &lv_font_montserrat_10,
                              LV_PART_MAIN);
  lv_obj_align(ui_lbl_outdoor_title, LV_ALIGN_TOP_MID, 0, 56);

  ui_lbl_outdoor_val = lv_label_create(ui_card_ventilation);
  lv_label_set_text(ui_lbl_outdoor_val, "33.0°C | 74% | Td:27.8°C");
  lv_obj_set_style_text_color(ui_lbl_outdoor_val, lv_color_hex(0xF59E0B),
                              LV_PART_MAIN);
  lv_obj_set_style_text_font(ui_lbl_outdoor_val, &lv_font_montserrat_12,
                              LV_PART_MAIN);
  lv_obj_align(ui_lbl_outdoor_val, LV_ALIGN_TOP_MID, 0, 70);

  // Huy hieu thong gio
  ui_badge_vent_decision = lv_obj_create(ui_card_ventilation);
  lv_obj_set_size(ui_badge_vent_decision, 212, 32);
  lv_obj_set_pos(ui_badge_vent_decision, 0, 94);
  lv_obj_clear_flag(ui_badge_vent_decision, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_style_bg_color(ui_badge_vent_decision, lv_color_hex(0x16A34A),
                            LV_PART_MAIN);
  lv_obj_set_style_border_width(ui_badge_vent_decision, 0, LV_PART_MAIN);
  lv_obj_set_style_radius(ui_badge_vent_decision, 16, LV_PART_MAIN);

  ui_lbl_vent_decision = lv_label_create(ui_badge_vent_decision);
  lv_label_set_text(ui_lbl_vent_decision, "[ CAN THONG GIO ]");
  lv_obj_set_style_text_color(ui_lbl_vent_decision, lv_color_hex(0xFFFFFF),
                              LV_PART_MAIN);
  lv_obj_set_style_text_font(ui_lbl_vent_decision, &lv_font_montserrat_12,
                             LV_PART_MAIN);
  lv_obj_align(ui_lbl_vent_decision, LV_ALIGN_CENTER, 0, 0);

  // Khối Dự báo thời cơ thông gió (7 Ngày)
  ui_pnl_forecast = lv_obj_create(ui_card_ventilation);
  lv_obj_set_size(ui_pnl_forecast, 214, 52);
  lv_obj_set_pos(ui_pnl_forecast, 0, 134);
  lv_obj_clear_flag(ui_pnl_forecast, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_style_bg_color(ui_pnl_forecast, lv_color_hex(0x0F172A), LV_PART_MAIN);
  lv_obj_set_style_border_color(ui_pnl_forecast, lv_color_hex(0x0284C7), LV_PART_MAIN);
  lv_obj_set_style_border_width(ui_pnl_forecast, 1, LV_PART_MAIN);
  lv_obj_set_style_radius(ui_pnl_forecast, 6, LV_PART_MAIN);
  lv_obj_set_style_pad_all(ui_pnl_forecast, 2, LV_PART_MAIN);

  ui_lbl_forecast_title = lv_label_create(ui_pnl_forecast);
  lv_label_set_text(ui_lbl_forecast_title, "DU BAO THOI DIEM THONG GIO THICH HOP");
  lv_obj_set_style_text_color(ui_lbl_forecast_title, lv_color_hex(0x38BDF8), LV_PART_MAIN);
  lv_obj_set_style_text_font(ui_lbl_forecast_title, &lv_font_montserrat_10, LV_PART_MAIN);
  lv_obj_set_width(ui_lbl_forecast_title, 206);
  lv_label_set_long_mode(ui_lbl_forecast_title, LV_LABEL_LONG_WRAP);
  lv_obj_set_style_text_align(ui_lbl_forecast_title, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
  lv_obj_align(ui_lbl_forecast_title, LV_ALIGN_TOP_MID, 0, 1);

  ui_lbl_forecast_val = lv_label_create(ui_pnl_forecast);
  lv_label_set_text(ui_lbl_forecast_val, "Sang: 05:00 - 07:30\nToi: 20:00 - 22:30");
  lv_obj_set_style_text_color(ui_lbl_forecast_val, lv_color_hex(0xE2E8F0), LV_PART_MAIN);
  lv_obj_set_style_text_font(ui_lbl_forecast_val, &lv_font_montserrat_10, LV_PART_MAIN);
  lv_obj_set_style_text_align(ui_lbl_forecast_val, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
  lv_obj_align(ui_lbl_forecast_val, LV_ALIGN_BOTTOM_MID, 0, -2);

  // =========================================================================
  // 4. KHOI 2: BAO DONG & AN TOAN (Ben Phai: 232 x 232 px)
  // =========================================================================
  ui_card_fire_safety = lv_obj_create(ui_ScreenMain);
  lv_obj_set_size(ui_card_fire_safety, 232, 232);
  lv_obj_set_pos(ui_card_fire_safety, 240, 40);
  lv_obj_clear_flag(ui_card_fire_safety, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_style_bg_color(ui_card_fire_safety, lv_color_hex(0x1E293B),
                            LV_PART_MAIN);
  lv_obj_set_style_border_color(ui_card_fire_safety, lv_color_hex(0x334155),
                                LV_PART_MAIN);
  lv_obj_set_style_border_width(ui_card_fire_safety, 1, LV_PART_MAIN);
  lv_obj_set_style_radius(ui_card_fire_safety, 8, LV_PART_MAIN);
  lv_obj_set_style_pad_all(ui_card_fire_safety, 8, LV_PART_MAIN);

  ui_lbl_fire_title = lv_label_create(ui_card_fire_safety);
  lv_label_set_text(ui_lbl_fire_title, "BAO DONG");
  lv_obj_set_style_text_color(ui_lbl_fire_title, lv_color_hex(0xFFFFFF),
                              LV_PART_MAIN);
  lv_obj_set_style_text_font(ui_lbl_fire_title, &lv_font_montserrat_14,
                             LV_PART_MAIN);
  lv_obj_align(ui_lbl_fire_title, LV_ALIGN_TOP_MID, 0, 2);

  // Hang 1: KHOI: AN TOAN + Led
  ui_lbl_smoke_name = lv_label_create(ui_card_fire_safety);
  lv_label_set_text(ui_lbl_smoke_name, "KHOI:");
  lv_obj_set_style_text_color(ui_lbl_smoke_name, lv_color_hex(0x94A3B8),
                              LV_PART_MAIN);
  lv_obj_set_style_text_font(ui_lbl_smoke_name, &lv_font_montserrat_12,
                             LV_PART_MAIN);
  lv_obj_align(ui_lbl_smoke_name, LV_ALIGN_TOP_LEFT, 6, 28);

  ui_lbl_smoke_status = lv_label_create(ui_card_fire_safety);
  lv_label_set_text(ui_lbl_smoke_status, "AN TOAN");
  lv_obj_set_style_text_color(ui_lbl_smoke_status, lv_color_hex(0x10B981),
                              LV_PART_MAIN);
  lv_obj_set_style_text_font(ui_lbl_smoke_status, &lv_font_montserrat_12,
                             LV_PART_MAIN);
  lv_obj_align(ui_lbl_smoke_status, LV_ALIGN_TOP_RIGHT, -20, 28);

  ui_dot_smoke = lv_obj_create(ui_card_fire_safety);
  lv_obj_set_size(ui_dot_smoke, 10, 10);
  lv_obj_align(ui_dot_smoke, LV_ALIGN_TOP_RIGHT, -4, 31);
  lv_obj_set_style_bg_color(ui_dot_smoke, lv_color_hex(0x10B981), LV_PART_MAIN);
  lv_obj_set_style_radius(ui_dot_smoke, 5, LV_PART_MAIN);

  // Hang 2: NGUONG Tmax: 38.0 °C
  ui_lbl_tmax_name = lv_label_create(ui_card_fire_safety);
  lv_label_set_text(ui_lbl_tmax_name, "NGUONG Tk:");
  lv_obj_set_style_text_color(ui_lbl_tmax_name, lv_color_hex(0x94A3B8),
                              LV_PART_MAIN);
  lv_obj_set_style_text_font(ui_lbl_tmax_name, &lv_font_montserrat_12,
                             LV_PART_MAIN);
  lv_obj_align(ui_lbl_tmax_name, LV_ALIGN_TOP_LEFT, 6, 66);

  ui_lbl_tmax_val = lv_label_create(ui_card_fire_safety);
  lv_label_set_text(ui_lbl_tmax_val, "58.0 °C");
  lv_obj_set_style_text_color(ui_lbl_tmax_val, lv_color_hex(0xF1F5F9),
                              LV_PART_MAIN);
  lv_obj_set_style_text_font(ui_lbl_tmax_val, &lv_font_montserrat_14,
                             LV_PART_MAIN);
  lv_obj_align(ui_lbl_tmax_val, LV_ALIGN_TOP_RIGHT, -6, 66);

  // Hang 3: COI HU: SAN SANG
  ui_lbl_guard_name = lv_label_create(ui_card_fire_safety);
  lv_label_set_text(ui_lbl_guard_name, "COI HU:");
  lv_obj_set_style_text_color(ui_lbl_guard_name, lv_color_hex(0x94A3B8),
                              LV_PART_MAIN);
  lv_obj_set_style_text_font(ui_lbl_guard_name, &lv_font_montserrat_12,
                             LV_PART_MAIN);
  lv_obj_align(ui_lbl_guard_name, LV_ALIGN_TOP_LEFT, 6, 104);

  ui_lbl_guard_status = lv_label_create(ui_card_fire_safety);
  lv_label_set_text(ui_lbl_guard_status, "SAN SANG");
  lv_obj_set_style_text_color(ui_lbl_guard_status, lv_color_hex(0x10B981),
                              LV_PART_MAIN);
  lv_obj_set_style_text_font(ui_lbl_guard_status, &lv_font_montserrat_14,
                             LV_PART_MAIN);
  lv_obj_align(ui_lbl_guard_status, LV_ALIGN_TOP_RIGHT, -6, 104);

  // Hang 4: LORA: SAN SANG
  ui_lbl_lora_name = lv_label_create(ui_card_fire_safety);
  lv_label_set_text(ui_lbl_lora_name, "LORA:");
  lv_obj_set_style_text_color(ui_lbl_lora_name, lv_color_hex(0x94A3B8),
                              LV_PART_MAIN);
  lv_obj_set_style_text_font(ui_lbl_lora_name, &lv_font_montserrat_12,
                             LV_PART_MAIN);
  lv_obj_align(ui_lbl_lora_name, LV_ALIGN_TOP_LEFT, 6, 142);

  ui_lbl_lora_status = lv_label_create(ui_card_fire_safety);
  lv_label_set_text(ui_lbl_lora_status, "SAN SANG");
  lv_obj_set_style_text_color(ui_lbl_lora_status, lv_color_hex(0x10B981),
                              LV_PART_MAIN);
  lv_obj_set_style_text_font(ui_lbl_lora_status, &lv_font_montserrat_14,
                             LV_PART_MAIN);
  lv_obj_align(ui_lbl_lora_status, LV_ALIGN_TOP_RIGHT, -6, 142);

  // Canh bao chay noi bat, nam ngay duoi dong trang thai LoRa.
  ui_lbl_fire_alert = lv_label_create(ui_card_fire_safety);
  lv_label_set_text(ui_lbl_fire_alert, "PHAT HIEN CHAY!");
  lv_obj_set_width(ui_lbl_fire_alert, 210);
  lv_obj_set_style_text_align(ui_lbl_fire_alert, LV_TEXT_ALIGN_CENTER,
                              LV_PART_MAIN);
  lv_obj_set_style_text_color(ui_lbl_fire_alert, lv_color_hex(0xEF4444),
                              LV_PART_MAIN);
  lv_obj_set_style_text_font(ui_lbl_fire_alert, &lv_font_montserrat_16,
                             LV_PART_MAIN);
  lv_obj_align(ui_lbl_fire_alert, LV_ALIGN_TOP_MID, 0, 177);
  lv_obj_add_flag(ui_lbl_fire_alert, LV_OBJ_FLAG_HIDDEN);

  // =========================================================================
  // 5. THANH DIEU HUONG DUOI CUNG (Bottom Dock: 470 x 36 px)
  // =========================================================================
  ui_dock_nav_main = lv_obj_create(ui_ScreenMain);
  lv_obj_set_size(ui_dock_nav_main, 470, 36);
  lv_obj_set_pos(ui_dock_nav_main, 5, 278);
  lv_obj_clear_flag(ui_dock_nav_main, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_style_bg_color(ui_dock_nav_main, lv_color_hex(0x1E293B),
                            LV_PART_MAIN);
  lv_obj_set_style_border_color(ui_dock_nav_main, lv_color_hex(0x334155),
                                LV_PART_MAIN);
  lv_obj_set_style_border_width(ui_dock_nav_main, 1, LV_PART_MAIN);
  lv_obj_set_style_radius(ui_dock_nav_main, 8, LV_PART_MAIN);
  lv_obj_set_style_pad_all(ui_dock_nav_main, 3, LV_PART_MAIN);

  // Nut 1: GIAM SAT (Active)
  ui_btn_nav_main_1 = lv_btn_create(ui_dock_nav_main);
  lv_obj_set_size(ui_btn_nav_main_1, 148, 28);
  lv_obj_align(ui_btn_nav_main_1, LV_ALIGN_LEFT_MID, 2, 0);
  lv_obj_set_style_bg_color(ui_btn_nav_main_1, lv_color_hex(0x2563EB),
                            LV_PART_MAIN);
  lv_obj_set_style_radius(ui_btn_nav_main_1, 6, LV_PART_MAIN);

  ui_lbl_nav_main_1 = lv_label_create(ui_btn_nav_main_1);
  lv_label_set_text(ui_lbl_nav_main_1, "[ GIAM SAT ]");
  lv_obj_set_style_text_color(ui_lbl_nav_main_1, lv_color_hex(0xFFFFFF),
                              LV_PART_MAIN);
  lv_obj_set_style_text_font(ui_lbl_nav_main_1, &lv_font_montserrat_12,
                             LV_PART_MAIN);
  lv_obj_align(ui_lbl_nav_main_1, LV_ALIGN_CENTER, 0, 0);

  // Nut 2: LICH SU & NGUON
  ui_btn_nav_main_2 = lv_btn_create(ui_dock_nav_main);
  lv_obj_set_size(ui_btn_nav_main_2, 148, 28);
  lv_obj_align(ui_btn_nav_main_2, LV_ALIGN_CENTER, 0, 0);
  lv_obj_set_style_bg_color(ui_btn_nav_main_2, lv_color_hex(0x0F172A),
                            LV_PART_MAIN);
  lv_obj_set_style_border_color(ui_btn_nav_main_2, lv_color_hex(0x334155),
                                LV_PART_MAIN);
  lv_obj_set_style_border_width(ui_btn_nav_main_2, 1, LV_PART_MAIN);
  lv_obj_set_style_radius(ui_btn_nav_main_2, 6, LV_PART_MAIN);
  lv_obj_add_event_cb(ui_btn_nav_main_2, ui_event_btn_nav_to_history,
                      LV_EVENT_CLICKED, NULL);

  ui_lbl_nav_main_2 = lv_label_create(ui_btn_nav_main_2);
  lv_label_set_text(ui_lbl_nav_main_2, "[ LICH SU - NGUON ]");
  lv_obj_set_style_text_color(ui_lbl_nav_main_2, lv_color_hex(0x94A3B8),
                              LV_PART_MAIN);
  lv_obj_set_style_text_font(ui_lbl_nav_main_2, &lv_font_montserrat_12,
                             LV_PART_MAIN);
  lv_obj_align(ui_lbl_nav_main_2, LV_ALIGN_CENTER, 0, 0);

  // Nut 3: CAI DAT
  ui_btn_nav_main_3 = lv_btn_create(ui_dock_nav_main);
  lv_obj_set_size(ui_btn_nav_main_3, 148, 28);
  lv_obj_align(ui_btn_nav_main_3, LV_ALIGN_RIGHT_MID, -2, 0);
  lv_obj_set_style_bg_color(ui_btn_nav_main_3, lv_color_hex(0x0F172A),
                            LV_PART_MAIN);
  lv_obj_set_style_border_color(ui_btn_nav_main_3, lv_color_hex(0x334155),
                                LV_PART_MAIN);
  lv_obj_set_style_border_width(ui_btn_nav_main_3, 1, LV_PART_MAIN);
  lv_obj_set_style_radius(ui_btn_nav_main_3, 6, LV_PART_MAIN);
  lv_obj_add_event_cb(ui_btn_nav_main_3, ui_event_btn_nav_to_settings,
                      LV_EVENT_CLICKED, NULL);

  ui_lbl_nav_main_3 = lv_label_create(ui_btn_nav_main_3);
  lv_label_set_text(ui_lbl_nav_main_3, "[ CAI DAT ]");
  lv_obj_set_style_text_color(ui_lbl_nav_main_3, lv_color_hex(0x94A3B8),
                              LV_PART_MAIN);
  lv_obj_set_style_text_font(ui_lbl_nav_main_3, &lv_font_montserrat_12,
                             LV_PART_MAIN);
  lv_obj_align(ui_lbl_nav_main_3, LV_ALIGN_CENTER, 0, 0);
}
