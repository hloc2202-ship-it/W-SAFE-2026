// This file was generated for SquareLine Studio Style
// LVGL version: 8.3.11
// Project: Kho Thong Minh & Tien Bao Chay

#include "ui.h"

void ui_init(void) {
    lv_disp_t * dispp = lv_disp_get_default();
    lv_theme_t * theme = lv_theme_default_init(dispp, 
                                               lv_palette_main(LV_PALETTE_BLUE), 
                                               lv_palette_main(LV_PALETTE_CYAN), 
                                               true, 
                                               LV_FONT_DEFAULT);
    lv_disp_set_theme(dispp, theme);
    
    // Khoi tao cac man hinh
    ui_ScreenMain_screen_init();
    ui_ScreenHistory_screen_init();
    ui_ScreenSettings_screen_init();
    
    // Tai man hinh giam sat chinh lam mac dinh
    lv_disp_load_scr(ui_ScreenMain);
}

void ui_destroy(void) {
    // Clean up
}
