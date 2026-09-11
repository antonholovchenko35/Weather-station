#include "ui_bridge.h"

#include "../components/screens/ui_Screen1.h"
#include "esp_lvgl_port.h"
#include "lvgl.h"

void confirm_init_success(void){
    lvgl_port_lock(0);

    lv_label_set_text(ui_SD_label, LV_SYMBOL_OK);
    lv_obj_set_style_text_color(ui_SD_label, lv_color_hex(0x00FF42), 0);

    lvgl_port_unlock();
}

void confirm_deinit_success(void){
    lvgl_port_lock(0);

    lv_label_set_text(ui_SD_status_label, LV_SYMBOL_CLOSE);
    lv_obj_set_style_text_color(ui_SD_label, lv_color_hex(0xFF0055), 0);

    lvgl_port_unlock();
}
