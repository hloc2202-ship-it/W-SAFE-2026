// This file was generated for SquareLine Studio Style
// LVGL version: 8.3.11
// Screen: ui_ScreenSettings (Optimized for 3.5-inch)

#include "../ui.h"
#include "ui_ScreenSettings.h"
#include <stdio.h>

lv_obj_t * ui_ScreenSettings;
lv_obj_t * ui_pnl_set_header;
lv_obj_t * ui_btn_set_back;
lv_obj_t * ui_lbl_set_back;
lv_obj_t * ui_lbl_set_title;

lv_obj_t * ui_card_settings_main;

// Row 1: Tmax
lv_obj_t * ui_lbl_tmax_row;
lv_obj_t * ui_btn_tmax_dec;
lv_obj_t * ui_lbl_tmax_dec;
lv_obj_t * ui_btn_tmax_inc;
lv_obj_t * ui_lbl_tmax_inc;

// Row 2: dT/dt
lv_obj_t * ui_lbl_dtdt_row;
lv_obj_t * ui_btn_dtdt_dec;
lv_obj_t * ui_lbl_dtdt_dec;
lv_obj_t * ui_btn_dtdt_inc;
lv_obj_t * ui_lbl_dtdt_inc;

// Row 3: Khoi
lv_obj_t * ui_lbl_smoke_row;
lv_obj_t * ui_btn_smoke_dec;
lv_obj_t * ui_lbl_smoke_dec;
lv_obj_t * ui_btn_smoke_inc;
lv_obj_t * ui_lbl_smoke_inc;

// Row 4: Actions
lv_obj_t * ui_btn_save_settings;
lv_obj_t * ui_lbl_save_settings;
lv_obj_t * ui_btn_test_alarm;
lv_obj_t * ui_lbl_test_alarm;
lv_obj_t * ui_btn_test_fan;
lv_obj_t * ui_lbl_test_fan;

// Bottom Dock
lv_obj_t * ui_dock_nav_set;
lv_obj_t * ui_btn_nav_set_1;
lv_obj_t * ui_lbl_nav_set_1;
lv_obj_t * ui_btn_nav_set_2;
lv_obj_t * ui_lbl_nav_set_2;
lv_obj_t * ui_btn_nav_set_3;
lv_obj_t * ui_lbl_nav_set_3;

void ui_ScreenSettings_screen_init(void) {
    ui_ScreenSettings = lv_obj_create(NULL);
    lv_obj_clear_flag(ui_ScreenSettings, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_ScreenSettings, lv_color_hex(0x0F172A), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_ScreenSettings, 255, LV_PART_MAIN | LV_STATE_DEFAULT);

    // =========================================================================
    // 1. THANH HEADER
    // =========================================================================
    ui_pnl_set_header = lv_obj_create(ui_ScreenSettings);
    lv_obj_set_size(ui_pnl_set_header, 470, 32);
    lv_obj_set_pos(ui_pnl_set_header, 5, 4);
    lv_obj_clear_flag(ui_pnl_set_header, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_pnl_set_header, lv_color_hex(0x1E293B), LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_pnl_set_header, lv_color_hex(0x334155), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_pnl_set_header, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_pnl_set_header, 6, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_pnl_set_header, 2, LV_PART_MAIN);

    // Nut Back [<]
    ui_btn_set_back = lv_btn_create(ui_pnl_set_header);
    lv_obj_set_size(ui_btn_set_back, 34, 24);
    lv_obj_align(ui_btn_set_back, LV_ALIGN_LEFT_MID, 2, 0);
    lv_obj_set_style_bg_color(ui_btn_set_back, lv_color_hex(0x0284C7), LV_PART_MAIN);
    lv_obj_set_style_radius(ui_btn_set_back, 4, LV_PART_MAIN);
    lv_obj_add_event_cb(ui_btn_set_back, ui_event_btn_nav_to_main, LV_EVENT_CLICKED, NULL);

    ui_lbl_set_back = lv_label_create(ui_btn_set_back);
    lv_label_set_text(ui_lbl_set_back, "<");
    lv_obj_set_style_text_color(ui_lbl_set_back, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_set_back, &lv_font_montserrat_14, LV_PART_MAIN);
    lv_obj_align(ui_lbl_set_back, LV_ALIGN_CENTER, 0, 0);

    ui_lbl_set_title = lv_label_create(ui_pnl_set_header);
    lv_label_set_text(ui_lbl_set_title, "CAI DAT NGUONG");
    lv_obj_set_style_text_color(ui_lbl_set_title, lv_color_hex(0xF8FAFC), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_set_title, &lv_font_montserrat_14, LV_PART_MAIN);
    lv_obj_align(ui_lbl_set_title, LV_ALIGN_CENTER, 0, 0);

    // =========================================================================
    // 2. KHUNG CAI DAT CHINH (470 x 232 px)
    // =========================================================================
    ui_card_settings_main = lv_obj_create(ui_ScreenSettings);
    lv_obj_set_size(ui_card_settings_main, 470, 232);
    lv_obj_set_pos(ui_card_settings_main, 5, 40);
    lv_obj_clear_flag(ui_card_settings_main, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_card_settings_main, lv_color_hex(0x1E293B), LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_card_settings_main, lv_color_hex(0x334155), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_card_settings_main, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_card_settings_main, 8, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_card_settings_main, 10, LV_PART_MAIN);

    // HANG 1: Tmax [-] [+]
    ui_lbl_tmax_row = lv_label_create(ui_card_settings_main);
    char tmaxInitBuf[32];
    snprintf(tmaxInitBuf, sizeof(tmaxInitBuf), "Tmax: %.1f °C", sys_data.tmax_limit);
    lv_label_set_text(ui_lbl_tmax_row, tmaxInitBuf);
    lv_obj_set_style_text_color(ui_lbl_tmax_row, lv_color_hex(0xF8FAFC), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_tmax_row, &lv_font_montserrat_16, LV_PART_MAIN);
    lv_obj_align(ui_lbl_tmax_row, LV_ALIGN_TOP_LEFT, 10, 10);

    ui_btn_tmax_dec = lv_btn_create(ui_card_settings_main);
    lv_obj_set_size(ui_btn_tmax_dec, 60, 36);
    lv_obj_set_pos(ui_btn_tmax_dec, 290, 4);
    lv_obj_set_style_bg_color(ui_btn_tmax_dec, lv_color_hex(0x334155), LV_PART_MAIN);
    lv_obj_set_style_radius(ui_btn_tmax_dec, 6, LV_PART_MAIN);
    lv_obj_add_event_cb(ui_btn_tmax_dec, ui_event_btn_tmax_dec, LV_EVENT_CLICKED, NULL);

    ui_lbl_tmax_dec = lv_label_create(ui_btn_tmax_dec);
    lv_label_set_text(ui_lbl_tmax_dec, "[-]");
    lv_obj_set_style_text_color(ui_lbl_tmax_dec, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_tmax_dec, &lv_font_montserrat_14, LV_PART_MAIN);
    lv_obj_align(ui_lbl_tmax_dec, LV_ALIGN_CENTER, 0, 0);

    ui_btn_tmax_inc = lv_btn_create(ui_card_settings_main);
    lv_obj_set_size(ui_btn_tmax_inc, 60, 36);
    lv_obj_set_pos(ui_btn_tmax_inc, 370, 4);
    lv_obj_set_style_bg_color(ui_btn_tmax_inc, lv_color_hex(0x334155), LV_PART_MAIN);
    lv_obj_set_style_radius(ui_btn_tmax_inc, 6, LV_PART_MAIN);
    lv_obj_add_event_cb(ui_btn_tmax_inc, ui_event_btn_tmax_inc, LV_EVENT_CLICKED, NULL);

    ui_lbl_tmax_inc = lv_label_create(ui_btn_tmax_inc);
    lv_label_set_text(ui_lbl_tmax_inc, "[+]");
    lv_obj_set_style_text_color(ui_lbl_tmax_inc, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_tmax_inc, &lv_font_montserrat_14, LV_PART_MAIN);
    lv_obj_align(ui_lbl_tmax_inc, LV_ALIGN_CENTER, 0, 0);

    // HANG 2: dT/dt [-] [+]
    ui_lbl_dtdt_row = lv_label_create(ui_card_settings_main);
    char dtdtInitBuf[32];
    snprintf(dtdtInitBuf, sizeof(dtdtInitBuf), "dT/dt: %.1f °C/p", sys_data.dtdt_limit);
    lv_label_set_text(ui_lbl_dtdt_row, dtdtInitBuf);
    lv_obj_set_style_text_color(ui_lbl_dtdt_row, lv_color_hex(0xF8FAFC), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_dtdt_row, &lv_font_montserrat_16, LV_PART_MAIN);
    lv_obj_align(ui_lbl_dtdt_row, LV_ALIGN_TOP_LEFT, 10, 58);

    ui_btn_dtdt_dec = lv_btn_create(ui_card_settings_main);
    lv_obj_set_size(ui_btn_dtdt_dec, 60, 36);
    lv_obj_set_pos(ui_btn_dtdt_dec, 290, 52);
    lv_obj_set_style_bg_color(ui_btn_dtdt_dec, lv_color_hex(0x334155), LV_PART_MAIN);
    lv_obj_set_style_radius(ui_btn_dtdt_dec, 6, LV_PART_MAIN);
    lv_obj_add_event_cb(ui_btn_dtdt_dec, ui_event_btn_dtdt_dec, LV_EVENT_CLICKED, NULL);

    ui_lbl_dtdt_dec = lv_label_create(ui_btn_dtdt_dec);
    lv_label_set_text(ui_lbl_dtdt_dec, "[-]");
    lv_obj_set_style_text_color(ui_lbl_dtdt_dec, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_dtdt_dec, &lv_font_montserrat_14, LV_PART_MAIN);
    lv_obj_align(ui_lbl_dtdt_dec, LV_ALIGN_CENTER, 0, 0);

    ui_btn_dtdt_inc = lv_btn_create(ui_card_settings_main);
    lv_obj_set_size(ui_btn_dtdt_inc, 60, 36);
    lv_obj_set_pos(ui_btn_dtdt_inc, 370, 52);
    lv_obj_set_style_bg_color(ui_btn_dtdt_inc, lv_color_hex(0x334155), LV_PART_MAIN);
    lv_obj_set_style_radius(ui_btn_dtdt_inc, 6, LV_PART_MAIN);
    lv_obj_add_event_cb(ui_btn_dtdt_inc, ui_event_btn_dtdt_inc, LV_EVENT_CLICKED, NULL);

    ui_lbl_dtdt_inc = lv_label_create(ui_btn_dtdt_inc);
    lv_label_set_text(ui_lbl_dtdt_inc, "[+]");
    lv_obj_set_style_text_color(ui_lbl_dtdt_inc, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_dtdt_inc, &lv_font_montserrat_14, LV_PART_MAIN);
    lv_obj_align(ui_lbl_dtdt_inc, LV_ALIGN_CENTER, 0, 0);

    // HANG 3: Khoi [-] [+]
    ui_lbl_smoke_row = lv_label_create(ui_card_settings_main);
    char smokeInitBuf[32];
    snprintf(smokeInitBuf, sizeof(smokeInitBuf), "Khoi: %d PPM", sys_data.smoke_sensitivity);
    lv_label_set_text(ui_lbl_smoke_row, smokeInitBuf);
    lv_obj_set_style_text_color(ui_lbl_smoke_row, lv_color_hex(0xF8FAFC), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_smoke_row, &lv_font_montserrat_16, LV_PART_MAIN);
    lv_obj_align(ui_lbl_smoke_row, LV_ALIGN_TOP_LEFT, 10, 106);

    ui_btn_smoke_dec = lv_btn_create(ui_card_settings_main);
    lv_obj_set_size(ui_btn_smoke_dec, 60, 36);
    lv_obj_set_pos(ui_btn_smoke_dec, 290, 100);
    lv_obj_set_style_bg_color(ui_btn_smoke_dec, lv_color_hex(0x334155), LV_PART_MAIN);
    lv_obj_set_style_radius(ui_btn_smoke_dec, 6, LV_PART_MAIN);
    lv_obj_add_event_cb(ui_btn_smoke_dec, ui_event_btn_smoke_dec, LV_EVENT_CLICKED, NULL);

    ui_lbl_smoke_dec = lv_label_create(ui_btn_smoke_dec);
    lv_label_set_text(ui_lbl_smoke_dec, "[-]");
    lv_obj_set_style_text_color(ui_lbl_smoke_dec, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_smoke_dec, &lv_font_montserrat_14, LV_PART_MAIN);
    lv_obj_align(ui_lbl_smoke_dec, LV_ALIGN_CENTER, 0, 0);

    ui_btn_smoke_inc = lv_btn_create(ui_card_settings_main);
    lv_obj_set_size(ui_btn_smoke_inc, 60, 36);
    lv_obj_set_pos(ui_btn_smoke_inc, 370, 100);
    lv_obj_set_style_bg_color(ui_btn_smoke_inc, lv_color_hex(0x334155), LV_PART_MAIN);
    lv_obj_set_style_radius(ui_btn_smoke_inc, 6, LV_PART_MAIN);
    lv_obj_add_event_cb(ui_btn_smoke_inc, ui_event_btn_smoke_inc, LV_EVENT_CLICKED, NULL);

    ui_lbl_smoke_inc = lv_label_create(ui_btn_smoke_inc);
    lv_label_set_text(ui_lbl_smoke_inc, "[+]");
    lv_obj_set_style_text_color(ui_lbl_smoke_inc, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_smoke_inc, &lv_font_montserrat_14, LV_PART_MAIN);
    lv_obj_align(ui_lbl_smoke_inc, LV_ALIGN_CENTER, 0, 0);

    // HANG 4: Actions [ LUU FLASH ] [ TEST COI ] [ TEST QUAT ]
    ui_btn_save_settings = lv_btn_create(ui_card_settings_main);
    lv_obj_set_size(ui_btn_save_settings, 138, 42);
    lv_obj_set_pos(ui_btn_save_settings, 6, 160);
    lv_obj_set_style_bg_color(ui_btn_save_settings, lv_color_hex(0x16A34A), LV_PART_MAIN);
    lv_obj_set_style_radius(ui_btn_save_settings, 6, LV_PART_MAIN);
    lv_obj_add_event_cb(ui_btn_save_settings, ui_event_btn_save_settings, LV_EVENT_CLICKED, NULL);

    ui_lbl_save_settings = lv_label_create(ui_btn_save_settings);
    lv_label_set_text(ui_lbl_save_settings, "[ LUU FLASH ]");
    lv_obj_set_style_text_color(ui_lbl_save_settings, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_save_settings, &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_align(ui_lbl_save_settings, LV_ALIGN_CENTER, 0, 0);

    ui_btn_test_alarm = lv_btn_create(ui_card_settings_main);
    lv_obj_set_size(ui_btn_test_alarm, 142, 42);
    lv_obj_set_pos(ui_btn_test_alarm, 150, 160);
    lv_obj_set_style_bg_color(ui_btn_test_alarm, lv_color_hex(0x0284C7), LV_PART_MAIN);
    lv_obj_set_style_radius(ui_btn_test_alarm, 6, LV_PART_MAIN);
    lv_obj_add_event_cb(ui_btn_test_alarm, ui_event_btn_test_alarm, LV_EVENT_CLICKED, NULL);

    ui_lbl_test_alarm = lv_label_create(ui_btn_test_alarm);
    lv_label_set_text(ui_lbl_test_alarm, "[ TEST COI ]");
    lv_obj_set_style_text_color(ui_lbl_test_alarm, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_test_alarm, &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_align(ui_lbl_test_alarm, LV_ALIGN_CENTER, 0, 0);

    ui_btn_test_fan = lv_btn_create(ui_card_settings_main);
    lv_obj_set_size(ui_btn_test_fan, 142, 42);
    lv_obj_set_pos(ui_btn_test_fan, 298, 160);
    lv_obj_set_style_bg_color(ui_btn_test_fan, lv_color_hex(0xD97706), LV_PART_MAIN); // Cam
    lv_obj_set_style_radius(ui_btn_test_fan, 6, LV_PART_MAIN);
    lv_obj_add_event_cb(ui_btn_test_fan, ui_event_btn_test_fan, LV_EVENT_CLICKED, NULL);

    ui_lbl_test_fan = lv_label_create(ui_btn_test_fan);
    lv_label_set_text(ui_lbl_test_fan, "[ TEST QUAT ]");
    lv_obj_set_style_text_color(ui_lbl_test_fan, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_test_fan, &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_align(ui_lbl_test_fan, LV_ALIGN_CENTER, 0, 0);

    // =========================================================================
    // 3. THANH DIEU HUONG DUOI CUNG
    // =========================================================================
    ui_dock_nav_set = lv_obj_create(ui_ScreenSettings);
    lv_obj_set_size(ui_dock_nav_set, 470, 36);
    lv_obj_set_pos(ui_dock_nav_set, 5, 278);
    lv_obj_clear_flag(ui_dock_nav_set, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_dock_nav_set, lv_color_hex(0x1E293B), LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_dock_nav_set, lv_color_hex(0x334155), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_dock_nav_set, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_dock_nav_set, 8, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_dock_nav_set, 3, LV_PART_MAIN);

    ui_btn_nav_set_1 = lv_btn_create(ui_dock_nav_set);
    lv_obj_set_size(ui_btn_nav_set_1, 148, 28);
    lv_obj_align(ui_btn_nav_set_1, LV_ALIGN_LEFT_MID, 2, 0);
    lv_obj_set_style_bg_color(ui_btn_nav_set_1, lv_color_hex(0x0F172A), LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_btn_nav_set_1, lv_color_hex(0x334155), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_btn_nav_set_1, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_btn_nav_set_1, 6, LV_PART_MAIN);
    lv_obj_add_event_cb(ui_btn_nav_set_1, ui_event_btn_nav_to_main, LV_EVENT_CLICKED, NULL);

    ui_lbl_nav_set_1 = lv_label_create(ui_btn_nav_set_1);
    lv_label_set_text(ui_lbl_nav_set_1, "[ GIAM SAT ]");
    lv_obj_set_style_text_color(ui_lbl_nav_set_1, lv_color_hex(0x94A3B8), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_nav_set_1, &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_align(ui_lbl_nav_set_1, LV_ALIGN_CENTER, 0, 0);

    ui_btn_nav_set_2 = lv_btn_create(ui_dock_nav_set);
    lv_obj_set_size(ui_btn_nav_set_2, 148, 28);
    lv_obj_align(ui_btn_nav_set_2, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_bg_color(ui_btn_nav_set_2, lv_color_hex(0x0F172A), LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_btn_nav_set_2, lv_color_hex(0x334155), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_btn_nav_set_2, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_btn_nav_set_2, 6, LV_PART_MAIN);
    lv_obj_add_event_cb(ui_btn_nav_set_2, ui_event_btn_nav_to_history, LV_EVENT_CLICKED, NULL);

    ui_lbl_nav_set_2 = lv_label_create(ui_btn_nav_set_2);
    lv_label_set_text(ui_lbl_nav_set_2, "[ LICH SU ]");
    lv_obj_set_style_text_color(ui_lbl_nav_set_2, lv_color_hex(0x94A3B8), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_nav_set_2, &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_align(ui_lbl_nav_set_2, LV_ALIGN_CENTER, 0, 0);

    ui_btn_nav_set_3 = lv_btn_create(ui_dock_nav_set);
    lv_obj_set_size(ui_btn_nav_set_3, 148, 28);
    lv_obj_align(ui_btn_nav_set_3, LV_ALIGN_RIGHT_MID, -2, 0);
    lv_obj_set_style_bg_color(ui_btn_nav_set_3, lv_color_hex(0x2563EB), LV_PART_MAIN);
    lv_obj_set_style_radius(ui_btn_nav_set_3, 6, LV_PART_MAIN);

    ui_lbl_nav_set_3 = lv_label_create(ui_btn_nav_set_3);
    lv_label_set_text(ui_lbl_nav_set_3, "[ CAI DAT ]");
    lv_obj_set_style_text_color(ui_lbl_nav_set_3, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_nav_set_3, &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_align(ui_lbl_nav_set_3, LV_ALIGN_CENTER, 0, 0);
}
