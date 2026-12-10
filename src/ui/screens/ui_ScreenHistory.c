// This file was generated for SquareLine Studio Style
// LVGL version: 8.3.11
// Screen: ui_ScreenHistory (Optimized for 3.5-inch with Solar & LiFePO4 3S)

#include "../ui.h"
#include "ui_ScreenHistory.h"
#include <stdio.h>

extern const char* getHistoryDropdownOptions(void);
extern void populateHistoryTable(lv_obj_t *table, uint16_t dayIndex);

lv_obj_t * ui_ScreenHistory;
lv_obj_t * ui_pnl_hist_header;
lv_obj_t * ui_btn_hist_back;
lv_obj_t * ui_lbl_hist_back;
lv_obj_t * ui_lbl_hist_title;
lv_obj_t * ui_badge_hist_sd;
lv_obj_t * ui_lbl_hist_sd;

lv_obj_t * ui_card_hist_table;
lv_obj_t * ui_dropdown_hist_date;
lv_obj_t * ui_pnl_table_wrap;
lv_obj_t * ui_table_hist_log;

lv_obj_t * ui_card_hist_info;
lv_obj_t * ui_lbl_hist_info_title;
lv_obj_t * ui_lbl_hist_sd_detail;
lv_obj_t * ui_lbl_hist_solar;
lv_obj_t * ui_lbl_hist_battery;
lv_obj_t * ui_lbl_hist_charge_state;

lv_obj_t * ui_dock_nav_hist;
lv_obj_t * ui_btn_nav_hist_1;
lv_obj_t * ui_lbl_nav_hist_1;
lv_obj_t * ui_btn_nav_hist_2;
lv_obj_t * ui_lbl_nav_hist_2;
lv_obj_t * ui_btn_nav_hist_3;
lv_obj_t * ui_lbl_nav_hist_3;

void ui_ScreenHistory_screen_init(void) {
    ui_ScreenHistory = lv_obj_create(NULL);
    lv_obj_clear_flag(ui_ScreenHistory, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_ScreenHistory, lv_color_hex(0x0B1120), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_ScreenHistory, 255, LV_PART_MAIN | LV_STATE_DEFAULT);

    // =========================================================================
    // 1. THANH HEADER
    // =========================================================================
    ui_pnl_hist_header = lv_obj_create(ui_ScreenHistory);
    lv_obj_set_size(ui_pnl_hist_header, 470, 32);
    lv_obj_set_pos(ui_pnl_hist_header, 5, 4);
    lv_obj_clear_flag(ui_pnl_hist_header, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_pnl_hist_header, lv_color_hex(0x1E293B), LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_pnl_hist_header, lv_color_hex(0x334155), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_pnl_hist_header, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_pnl_hist_header, 6, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_pnl_hist_header, 2, LV_PART_MAIN);

    // Nut Back [<]
    ui_btn_hist_back = lv_btn_create(ui_pnl_hist_header);
    lv_obj_set_size(ui_btn_hist_back, 34, 24);
    lv_obj_align(ui_btn_hist_back, LV_ALIGN_LEFT_MID, 2, 0);
    lv_obj_set_style_bg_color(ui_btn_hist_back, lv_color_hex(0x0284C7), LV_PART_MAIN);
    lv_obj_set_style_radius(ui_btn_hist_back, 4, LV_PART_MAIN);
    lv_obj_add_event_cb(ui_btn_hist_back, ui_event_btn_nav_to_main, LV_EVENT_CLICKED, NULL);

    ui_lbl_hist_back = lv_label_create(ui_btn_hist_back);
    lv_label_set_text(ui_lbl_hist_back, "<");
    lv_obj_set_style_text_color(ui_lbl_hist_back, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_hist_back, &lv_font_montserrat_14, LV_PART_MAIN);
    lv_obj_align(ui_lbl_hist_back, LV_ALIGN_CENTER, 0, 0);

    // Tieu de Header
    ui_lbl_hist_title = lv_label_create(ui_pnl_hist_header);
    lv_label_set_text(ui_lbl_hist_title, "LICH SU 3 THANG & NGUON");
    lv_obj_set_style_text_color(ui_lbl_hist_title, lv_color_hex(0xF8FAFC), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_hist_title, &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_align(ui_lbl_hist_title, LV_ALIGN_LEFT_MID, 42, 0);

    // Huy hieu trang thai The nho SD (Goc phai Header)
    ui_badge_hist_sd = lv_obj_create(ui_pnl_hist_header);
    lv_obj_set_size(ui_badge_hist_sd, 120, 22);
    lv_obj_align(ui_badge_hist_sd, LV_ALIGN_RIGHT_MID, -2, 0);
    lv_obj_clear_flag(ui_badge_hist_sd, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_badge_hist_sd, lv_color_hex(0x16A34A), LV_PART_MAIN);
    lv_obj_set_style_radius(ui_badge_hist_sd, 11, LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_badge_hist_sd, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_badge_hist_sd, 0, LV_PART_MAIN);

    ui_lbl_hist_sd = lv_label_create(ui_badge_hist_sd);
    lv_label_set_text(ui_lbl_hist_sd, "SD: SAN SANG");
    lv_obj_set_style_text_color(ui_lbl_hist_sd, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_hist_sd, &lv_font_montserrat_10, LV_PART_MAIN);
    lv_obj_align(ui_lbl_hist_sd, LV_ALIGN_CENTER, 0, 0);

    // =========================================================================
    // 2. KHUNG BANG LICH SU 3 THANG (Ben Trai: 295 x 232 px)
    // =========================================================================
    ui_card_hist_table = lv_obj_create(ui_ScreenHistory);
    lv_obj_set_size(ui_card_hist_table, 295, 232);
    lv_obj_set_pos(ui_card_hist_table, 5, 40);
    lv_obj_clear_flag(ui_card_hist_table, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_card_hist_table, lv_color_hex(0x1E293B), LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_card_hist_table, lv_color_hex(0x334155), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_card_hist_table, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_card_hist_table, 8, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_card_hist_table, 4, LV_PART_MAIN);

    // Dropdown chon 3 thang (90 ngay)
    ui_dropdown_hist_date = lv_dropdown_create(ui_card_hist_table);
    lv_obj_set_size(ui_dropdown_hist_date, 285, 30);
    lv_obj_align(ui_dropdown_hist_date, LV_ALIGN_TOP_MID, 0, 0);
    lv_dropdown_set_options(ui_dropdown_hist_date, getHistoryDropdownOptions());
    lv_obj_set_style_bg_color(ui_dropdown_hist_date, lv_color_hex(0x0F172A), LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_dropdown_hist_date, lv_color_hex(0x0284C7), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_dropdown_hist_date, 1, LV_PART_MAIN);
    lv_obj_set_style_text_color(ui_dropdown_hist_date, lv_color_hex(0x38BDF8), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_dropdown_hist_date, &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_add_event_cb(ui_dropdown_hist_date, ui_event_dropdown_hist_date_changed, LV_EVENT_VALUE_CHANGED, NULL);

    // Khung chua Table cho phep cuon 2 chieu (Ngang + Doc)
    ui_pnl_table_wrap = lv_obj_create(ui_card_hist_table);
    lv_obj_set_size(ui_pnl_table_wrap, 285, 188);
    lv_obj_align(ui_pnl_table_wrap, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_add_flag(ui_pnl_table_wrap, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_scroll_dir(ui_pnl_table_wrap, LV_DIR_ALL);
    lv_obj_set_style_bg_color(ui_pnl_table_wrap, lv_color_hex(0x0B1120), LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_pnl_table_wrap, lv_color_hex(0x334155), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_pnl_table_wrap, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_pnl_table_wrap, 4, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_pnl_table_wrap, 0, LV_PART_MAIN);

    // Bang du lieu LVGL Table
    ui_table_hist_log = lv_table_create(ui_pnl_table_wrap);
    lv_obj_set_style_text_font(ui_table_hist_log, &lv_font_montserrat_10, LV_PART_ITEMS);
    lv_obj_set_style_bg_color(ui_table_hist_log, lv_color_hex(0x0F172A), LV_PART_ITEMS);
    lv_obj_set_style_text_color(ui_table_hist_log, lv_color_hex(0xE2E8F0), LV_PART_ITEMS);
    lv_obj_set_style_border_color(ui_table_hist_log, lv_color_hex(0x334155), LV_PART_ITEMS);
    lv_obj_set_style_border_width(ui_table_hist_log, 1, LV_PART_ITEMS);
    lv_obj_set_style_pad_all(ui_table_hist_log, 2, LV_PART_ITEMS);

    // Nap du lieu ngay dau tien vao bang
    populateHistoryTable(ui_table_hist_log, 0);

    // =========================================================================
    // 3. KHUNG THONG TIN THE NHO & NGUON PIN (Ben Phai: 165 x 232 px)
    // =========================================================================
    ui_card_hist_info = lv_obj_create(ui_ScreenHistory);
    lv_obj_set_size(ui_card_hist_info, 165, 232);
    lv_obj_set_pos(ui_card_hist_info, 305, 40);
    lv_obj_clear_flag(ui_card_hist_info, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_card_hist_info, lv_color_hex(0x1E293B), LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_card_hist_info, lv_color_hex(0x334155), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_card_hist_info, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_card_hist_info, 8, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_card_hist_info, 6, LV_PART_MAIN);

    ui_lbl_hist_info_title = lv_label_create(ui_card_hist_info);
    lv_label_set_text(ui_lbl_hist_info_title, "THE NHO & NGUON");
    lv_obj_set_style_text_color(ui_lbl_hist_info_title, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_hist_info_title, &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_align(ui_lbl_hist_info_title, LV_ALIGN_TOP_MID, 0, 0);

    // Dong 1: The nho SD
    ui_lbl_hist_sd_detail = lv_label_create(ui_card_hist_info);
    lv_label_set_text(ui_lbl_hist_sd_detail, "The SD: 16 GB\n(Ghi log: TOT)");
    lv_obj_set_style_text_color(ui_lbl_hist_sd_detail, lv_color_hex(0x34D399), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_hist_sd_detail, &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_pos(ui_lbl_hist_sd_detail, 0, 24);

    // Dong 2: Solar 18V
    ui_lbl_hist_solar = lv_label_create(ui_card_hist_info);
    lv_label_set_text(ui_lbl_hist_solar, "Solar: 18.2 V\n(15.5W)");
    lv_obj_set_style_text_color(ui_lbl_hist_solar, lv_color_hex(0x38BDF8), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_hist_solar, &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_pos(ui_lbl_hist_solar, 0, 74);

    // Dong 3: Pin 3S
    ui_lbl_hist_battery = lv_label_create(ui_card_hist_info);
    lv_label_set_text(ui_lbl_hist_battery, "Pin 3S: 10.95 V\n(95%)");
    lv_obj_set_style_text_color(ui_lbl_hist_battery, lv_color_hex(0x34D399), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_hist_battery, &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_pos(ui_lbl_hist_battery, 0, 124);

    // Dong 4: Trang thai sac
    ui_lbl_hist_charge_state = lv_label_create(ui_card_hist_info);
    lv_label_set_text(ui_lbl_hist_charge_state, "Sac: DANG SAC #");
    lv_obj_set_style_text_color(ui_lbl_hist_charge_state, lv_color_hex(0xF59E0B), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_hist_charge_state, &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_pos(ui_lbl_hist_charge_state, 0, 174);

    // =========================================================================
    // 4. THANH DIEU HUONG DUOI CUNG
    // =========================================================================
    ui_dock_nav_hist = lv_obj_create(ui_ScreenHistory);
    lv_obj_set_size(ui_dock_nav_hist, 470, 36);
    lv_obj_set_pos(ui_dock_nav_hist, 5, 278);
    lv_obj_clear_flag(ui_dock_nav_hist, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_dock_nav_hist, lv_color_hex(0x1E293B), LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_dock_nav_hist, lv_color_hex(0x334155), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_dock_nav_hist, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_dock_nav_hist, 8, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ui_dock_nav_hist, 3, LV_PART_MAIN);

    ui_btn_nav_hist_1 = lv_btn_create(ui_dock_nav_hist);
    lv_obj_set_size(ui_btn_nav_hist_1, 148, 28);
    lv_obj_align(ui_btn_nav_hist_1, LV_ALIGN_LEFT_MID, 2, 0);
    lv_obj_set_style_bg_color(ui_btn_nav_hist_1, lv_color_hex(0x0F172A), LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_btn_nav_hist_1, lv_color_hex(0x334155), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_btn_nav_hist_1, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_btn_nav_hist_1, 6, LV_PART_MAIN);
    lv_obj_add_event_cb(ui_btn_nav_hist_1, ui_event_btn_nav_to_main, LV_EVENT_CLICKED, NULL);

    ui_lbl_nav_hist_1 = lv_label_create(ui_btn_nav_hist_1);
    lv_label_set_text(ui_lbl_nav_hist_1, "[ GIAM SAT ]");
    lv_obj_set_style_text_color(ui_lbl_nav_hist_1, lv_color_hex(0x94A3B8), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_nav_hist_1, &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_align(ui_lbl_nav_hist_1, LV_ALIGN_CENTER, 0, 0);

    ui_btn_nav_hist_2 = lv_btn_create(ui_dock_nav_hist);
    lv_obj_set_size(ui_btn_nav_hist_2, 148, 28);
    lv_obj_align(ui_btn_nav_hist_2, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_bg_color(ui_btn_nav_hist_2, lv_color_hex(0x2563EB), LV_PART_MAIN);
    lv_obj_set_style_radius(ui_btn_nav_hist_2, 6, LV_PART_MAIN);

    ui_lbl_nav_hist_2 = lv_label_create(ui_btn_nav_hist_2);
    lv_label_set_text(ui_lbl_nav_hist_2, "[ LICH SU - NGUON ]");
    lv_obj_set_style_text_color(ui_lbl_nav_hist_2, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_nav_hist_2, &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_align(ui_lbl_nav_hist_2, LV_ALIGN_CENTER, 0, 0);

    ui_btn_nav_hist_3 = lv_btn_create(ui_dock_nav_hist);
    lv_obj_set_size(ui_btn_nav_hist_3, 148, 28);
    lv_obj_align(ui_btn_nav_hist_3, LV_ALIGN_RIGHT_MID, -2, 0);
    lv_obj_set_style_bg_color(ui_btn_nav_hist_3, lv_color_hex(0x0F172A), LV_PART_MAIN);
    lv_obj_set_style_border_color(ui_btn_nav_hist_3, lv_color_hex(0x334155), LV_PART_MAIN);
    lv_obj_set_style_border_width(ui_btn_nav_hist_3, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ui_btn_nav_hist_3, 6, LV_PART_MAIN);
    lv_obj_add_event_cb(ui_btn_nav_hist_3, ui_event_btn_nav_to_settings, LV_EVENT_CLICKED, NULL);

    ui_lbl_nav_hist_3 = lv_label_create(ui_btn_nav_hist_3);
    lv_label_set_text(ui_lbl_nav_hist_3, "[ CAI DAT ]");
    lv_obj_set_style_text_color(ui_lbl_nav_hist_3, lv_color_hex(0x94A3B8), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_lbl_nav_hist_3, &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_align(ui_lbl_nav_hist_3, LV_ALIGN_CENTER, 0, 0);
}
