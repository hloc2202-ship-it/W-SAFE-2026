// This file was generated for SquareLine Studio Style
// LVGL version: 8.3.11
// Project: Kho Thong Minh & Tien Bao Chay (Solar LiFePO4 3S Integration)

#include "ui_events.h"
#include "ui.h"
#include "display_config.h"
#include <stdio.h>

warehouse_system_data_t sys_data = {
    .temp_indoor = 0.0f,
    .hum_indoor = 0.0f,
    .temp_outdoor = 0.0f,
    .hum_outdoor = 0.0f,
    
    // Nguon Solar 18V & Pin LiFePO4 3S
    .solar_voltage = 0.0f,
    .solar_watts = 0.0f,
    .battery_voltage = 0.0f,
    .battery_percent = -1,
    .charging_state = 0,
    
    .vent_needed = false,
    .fan_test_active = false,
    
    // Khoi 2
    .smoke_detected = false,
    .dtdt_val = 0.0f,
    .tmax_limit = 38.0f,
    .dtdt_limit = 5.0f,
    .smoke_sensitivity = 250,
    .siren_active = false,
    .guard_link_ok = false,
    
    // RTC
    .hour = 15,
    .minute = 30,
    .second = 0,
    .day = 19,
    .month = 8,
    .year = 2026
};

#define ALARM_TEST_DURATION_MS 3000UL
static lv_timer_t *s_alarm_test_timer = NULL;

static void set_alarm_test_ui(bool active) {
    sys_data.siren_active = active;
    if (ui_lbl_test_alarm != NULL) {
        lv_label_set_text(ui_lbl_test_alarm,
                          active ? "[ DANG TEST COI ]" : "[ TEST COI ]");
    }
    if (ui_btn_test_alarm != NULL) {
        lv_obj_set_style_bg_color(ui_btn_test_alarm,
                                  lv_color_hex(active ? 0xDC2626 : 0x0284C7),
                                  LV_PART_MAIN);
    }
}

static void alarm_test_timeout_cb(lv_timer_t *timer) {
    set_alarm_test_ui(false);
    s_alarm_test_timer = NULL;
    lv_timer_del(timer);
    printf("[EVENT] TEST COI tu tat sau 3 giay\n");
}

// Chuyen sang Man Hinh Giam Sat Chinh
void ui_event_btn_nav_to_main(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED) {
        if (ui_ScreenMain == NULL) {
            ui_ScreenMain_screen_init();
        }
        _ui_screen_change(&ui_ScreenMain, LV_SCR_LOAD_ANIM_FADE_ON, 150, 0, &ui_ScreenMain_screen_init);
    }
}

// Chuyen sang Man Hinh Lich Su & Nguon
void ui_event_btn_nav_to_history(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED) {
        if (ui_ScreenHistory == NULL) {
            ui_ScreenHistory_screen_init();
        }
        
        // Cập nhật danh sách ngày thực tế từ thẻ nhớ SD và nạp lại bảng dữ liệu
        extern void refreshHistoryDropdownList(void);
        extern const char* getHistoryDropdownOptions(void);
        extern void populateHistoryTable(lv_obj_t *table, uint16_t dayIndex);
        extern lv_obj_t * ui_dropdown_hist_date;
        extern lv_obj_t * ui_table_hist_log;

        refreshHistoryDropdownList();
        if (ui_dropdown_hist_date != NULL) {
            lv_dropdown_set_options(ui_dropdown_hist_date, getHistoryDropdownOptions());
            uint16_t selected = lv_dropdown_get_selected(ui_dropdown_hist_date);
            if (ui_table_hist_log != NULL) {
                populateHistoryTable(ui_table_hist_log, selected);
            }
        }

        _ui_screen_change(&ui_ScreenHistory, LV_SCR_LOAD_ANIM_FADE_ON, 150, 0, &ui_ScreenHistory_screen_init);
    }
}


// Chuyen sang Man Hinh Cai Dat Nguong
void ui_event_btn_nav_to_settings(lv_event_t * e) {
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_CLICKED) {
        if (ui_ScreenSettings == NULL) {
            ui_ScreenSettings_screen_init();
        }
        _ui_screen_change(&ui_ScreenSettings, LV_SCR_LOAD_ANIM_FADE_ON, 150, 0, &ui_ScreenSettings_screen_init);
    }
}

// Tang Tmax (Nhiet do tran)
void ui_event_btn_tmax_inc(lv_event_t * e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
        if (sys_data.tmax_limit < 60.0f) {
            sys_data.tmax_limit += 0.5f;
            char buf[32];
            snprintf(buf, sizeof(buf), "Tmax: %.1f °C", sys_data.tmax_limit);
            if (ui_lbl_tmax_row != NULL) {
                lv_label_set_text(ui_lbl_tmax_row, buf);
            }
            if (ui_lbl_tmax_val != NULL) {
                char infobuf[32];
                snprintf(infobuf, sizeof(infobuf), "%.1f °C",
                         sys_data.tmax_limit + FIRE_TK_OFFSET_C);
                lv_label_set_text(ui_lbl_tmax_val, infobuf);
            }
        }
    }
}

// Giam Tmax (Nhiet do tran)
void ui_event_btn_tmax_dec(lv_event_t * e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
        if (sys_data.tmax_limit > 25.0f) {
            sys_data.tmax_limit -= 0.5f;
            char buf[32];
            snprintf(buf, sizeof(buf), "Tmax: %.1f °C", sys_data.tmax_limit);
            if (ui_lbl_tmax_row != NULL) {
                lv_label_set_text(ui_lbl_tmax_row, buf);
            }
            if (ui_lbl_tmax_val != NULL) {
                char infobuf[32];
                snprintf(infobuf, sizeof(infobuf), "%.1f °C",
                         sys_data.tmax_limit + FIRE_TK_OFFSET_C);
                lv_label_set_text(ui_lbl_tmax_val, infobuf);
            }
        }
    }
}

// Tang Vi phan dT/dt
void ui_event_btn_dtdt_inc(lv_event_t * e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
        if (sys_data.dtdt_limit < 20.0f) {
            sys_data.dtdt_limit += 0.5f;
            char buf[32];
            snprintf(buf, sizeof(buf), "dT/dt: %.1f °C/p", sys_data.dtdt_limit);
            if (ui_lbl_dtdt_row != NULL) {
                lv_label_set_text(ui_lbl_dtdt_row, buf);
            }
        }
    }
}

// Giam Vi phan dT/dt
void ui_event_btn_dtdt_dec(lv_event_t * e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
        if (sys_data.dtdt_limit > 1.0f) {
            sys_data.dtdt_limit -= 0.5f;
            char buf[32];
            snprintf(buf, sizeof(buf), "dT/dt: %.1f °C/p", sys_data.dtdt_limit);
            if (ui_lbl_dtdt_row != NULL) {
                lv_label_set_text(ui_lbl_dtdt_row, buf);
            }
        }
    }
}

// Tang Do nhay cam bien khoi
void ui_event_btn_smoke_inc(lv_event_t * e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
        if (sys_data.smoke_sensitivity < 400) {
            sys_data.smoke_sensitivity += 10;
            char buf[32];
            snprintf(buf, sizeof(buf), "Khoi: %d PPM", sys_data.smoke_sensitivity);
            if (ui_lbl_smoke_row != NULL) {
                lv_label_set_text(ui_lbl_smoke_row, buf);
            }
        }
    }
}

// Giam Do nhay cam bien khoi
void ui_event_btn_smoke_dec(lv_event_t * e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
        if (sys_data.smoke_sensitivity > 50) {
            sys_data.smoke_sensitivity -= 10;
            char buf[32];
            snprintf(buf, sizeof(buf), "Khoi: %d PPM", sys_data.smoke_sensitivity);
            if (ui_lbl_smoke_row != NULL) {
                lv_label_set_text(ui_lbl_smoke_row, buf);
            }
        }
    }
}

// Luu cai dat Flash NVS
void ui_event_btn_save_settings(lv_event_t * e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
        extern void saveSettingsToNVS(void);
        saveSettingsToNVS();

        if (ui_lbl_save_settings != NULL) {
            lv_label_set_text(ui_lbl_save_settings, "[ DA LUU FLASH OK ]");
        }
        if (ui_btn_save_settings != NULL) {
            lv_obj_set_style_bg_color(ui_btn_save_settings, lv_color_hex(0x16A34A), LV_PART_MAIN); // Xanh lá
        }
    }
}

// Test coi hu & phong bao ve
void ui_event_btn_test_alarm(lv_event_t * e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
        set_alarm_test_ui(true);
        if (s_alarm_test_timer == NULL) {
            s_alarm_test_timer = lv_timer_create(alarm_test_timeout_cb,
                                                  ALARM_TEST_DURATION_MS, NULL);
        } else {
            lv_timer_reset(s_alarm_test_timer);
        }
        printf("[EVENT] TEST COI bat trong 3 giay\n");
    }
}

// Test Quat Thong Gio 12V (Cuong buc bat quat)
void ui_event_btn_test_fan(lv_event_t * e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
        sys_data.fan_test_active = !sys_data.fan_test_active;
        extern lv_obj_t * ui_btn_test_fan;
        extern lv_obj_t * ui_lbl_test_fan;
        if (sys_data.fan_test_active) {
            if (ui_lbl_test_fan != NULL) {
                lv_label_set_text(ui_lbl_test_fan, "[ DANG CHAY ]");
            }
            if (ui_btn_test_fan != NULL) {
                lv_obj_set_style_bg_color(ui_btn_test_fan, lv_color_hex(0x16A34A), LV_PART_MAIN); // Xanh lá
            }
        } else {
            if (ui_lbl_test_fan != NULL) {
                lv_label_set_text(ui_lbl_test_fan, "[ TEST QUAT ]");
            }
            if (ui_btn_test_fan != NULL) {
                lv_obj_set_style_bg_color(ui_btn_test_fan, lv_color_hex(0xD97706), LV_PART_MAIN); // Cam
            }
        }
        printf("[EVENT] Nút TEST QUẠT 12V được nhấn -> fan_test_active = %d\n", sys_data.fan_test_active);
    }
}

// Su kien thay doi ngay tren Dropdown Lich su
void ui_event_dropdown_hist_date_changed(lv_event_t * e) {
    if (lv_event_get_code(e) == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t * dropdown = lv_event_get_target(e);
        uint16_t selected = lv_dropdown_get_selected(dropdown);
        extern void populateHistoryTable(lv_obj_t *table, uint16_t dayIndex);
        extern lv_obj_t * ui_table_hist_log;
        populateHistoryTable(ui_table_hist_log, selected);
    }
}
