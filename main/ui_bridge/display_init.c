#include "display_init.h"
#include "esp_lvgl_port.h"
#include "esp_lcd_types.h"
#include "esp_lvgl_port_touch.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_rgb.h"
#include "esp_lvgl_port_touch.h"
#include "esp_lcd_touch_gt911.h"
#include "esp_log.h"
#include "esp_check.h"
#include "driver/i2c_master.h"

#include "periph_buses/periph_buses.h"
#include "config.h"

static const char *TAG = "RGB-Panel";

static esp_lcd_panel_handle_t panel_handle = NULL;
static esp_lcd_touch_handle_t touch_handle = NULL;

lv_disp_t *display_init(void){
    esp_err_t ret = ESP_OK;

    esp_lcd_rgb_panel_config_t panel_cfg = {
        .clk_src = LCD_CLK_SRC_DEFAULT,
        .de_gpio_num = LCD_PIN_DE,
        .disp_gpio_num = -1,
        .vsync_gpio_num = LCD_PIN_VSYNC,
        .hsync_gpio_num = LCD_PIN_HSYNC,
        .pclk_gpio_num = LCD_PIN_PCLK,
        .data_width = 16,
        .data_gpio_nums = {
            LCD_PIN_B3, LCD_PIN_B4, LCD_PIN_B5, LCD_PIN_B6, LCD_PIN_B7,
            LCD_PIN_G2, LCD_PIN_G3, LCD_PIN_G4, LCD_PIN_G5, LCD_PIN_G6, LCD_PIN_G7,
            LCD_PIN_R3, LCD_PIN_R4, LCD_PIN_R5, LCD_PIN_R6, LCD_PIN_R7
        },
        .timings = {
            .h_res = LCD_HRES,
            .v_res = LCD_VRES, 
            .hsync_back_porch = 8,
            .hsync_front_porch = 8, 
            .hsync_pulse_width = 4,

            .vsync_back_porch = 8,
            .vsync_front_porch = 8,
            .vsync_pulse_width = 4,
            .pclk_hz = LCD_PCLK,
            .flags.pclk_active_neg = true
        },
        
        .flags.fb_in_psram = true,
        .num_fbs = 1,
        .bounce_buffer_size_px = LCD_HRES*10,
    };
    
    ESP_GOTO_ON_ERROR(esp_lcd_new_rgb_panel(&panel_cfg, &panel_handle), err, TAG, "Failed to create RGB panel");
    ESP_GOTO_ON_ERROR(esp_lcd_panel_reset(panel_handle), err, TAG, "Failed to reset RGB panel");
    ESP_GOTO_ON_ERROR(esp_lcd_panel_init(panel_handle), err, TAG, "Failed to initialize RGB panel");

    ESP_LOGW(TAG, "RGB panel was initiet");

    lvgl_port_cfg_t lvgl_cfg = ESP_LVGL_PORT_INIT_CONFIG();
    lvgl_cfg.task_stack = 9216;

    lvgl_port_init(&lvgl_cfg);
    lvgl_port_display_cfg_t display_cfg = {
        .panel_handle = panel_handle,
        .buffer_size = LCD_HRES*20,
        .double_buffer = true,
        .hres = LCD_HRES,
        .vres = LCD_VRES,
        .monochrome = false,
        .color_format = LV_COLOR_FORMAT_RGB565,
        .rotation = {
            .swap_xy = false,
            .mirror_x = true,
            .mirror_y = true
        },
        .flags = {
            .buff_dma = true,
            .buff_spiram = false,
            .swap_bytes = false
        }
    };

    lvgl_port_display_rgb_cfg_t rgb_display_cfg = {
        .flags = {
            .bb_mode = true,
            .avoid_tearing = false
        }
    };

    lv_disp_t *out_disp = lvgl_port_add_disp_rgb(&display_cfg, &rgb_display_cfg);
    return out_disp;

    err:
        if (panel_handle != NULL){
            esp_lcd_panel_del(panel_handle);
            panel_handle = NULL;
        }

        return NULL;
}

void touch_init(lv_disp_t *display){
    i2c_master_bus_handle_t i2c_bus = get_i2c_handle();

    esp_lcd_panel_io_i2c_config_t io_config = ESP_LCD_TOUCH_IO_I2C_GT911_CONFIG();
    esp_lcd_panel_io_handle_t io_handle = NULL;
    esp_lcd_new_panel_io_i2c(i2c_bus, &io_config, &io_handle);

    esp_lcd_touch_io_gt911_config_t touch_gt911_config = {
        .dev_addr = io_config.dev_addr
    };

    esp_lcd_touch_config_t touch_cfg = {
        .x_max = LCD_HRES,
        .y_max = LCD_VRES,
        .rst_gpio_num = TOUCH_PIN_RST,
        .int_gpio_num = TOUCH_PIN_INT,
        .driver_data = &touch_gt911_config,
        .levels = {
            .interrupt = 0,
            .reset = 0
        },
        .flags = {
            .swap_xy = 0,
            .mirror_x = true,
            .mirror_y = true
        }
    };

    esp_lcd_touch_new_i2c_gt911(io_handle, &touch_cfg, &touch_handle);

    lvgl_port_touch_cfg_t tp_cfg = {
        .disp = display,
        .handle = touch_handle
    };

    lvgl_port_add_touch(&tp_cfg);
}