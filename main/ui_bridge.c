#include "save_data.h"
#include "esp_lvgl_port.h"
#include "lvgl.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "general.h"

#include "ui/ui.h"
//void display_update_task_start(QueueHandle_t *sensors_queue);
#include "ui_bridge.h"

static void display_update_task(void *arg){
    QueueHandle_t sensors_queue = *((QueueHandle_t *)arg);
    sensors_data_t data;

    /*for (; ;){
        if ()
    }*/
}

void show_history(change_show_history history_type){
    return;
}

void set_log_interval(void){
    return;
}
void set_date_time(void){
    return;
}


void confirm_init_success(void){
    lvgl_port_lock(0);

    lv_label_set_text(ui_SD_label, LV_SYMBOL_OK);
    lv_obj_set_style_text_color(ui_SD_label, lv_color_hex(0x00FF42), 0);

    lvgl_port_unlock();
}

void confirm_deinit_success(void){
    lvgl_port_lock(0);

    sd_deinit();
    lv_label_set_text(ui_SD_status_label, LV_SYMBOL_CLOSE);
    lv_obj_set_style_text_color(ui_SD_label, lv_color_hex(0xFF0055), 0);

    lvgl_port_unlock();
}
