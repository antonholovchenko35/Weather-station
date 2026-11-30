#include "driver/ledc.h"
#include "esp_check.h"

#include "brightness_cntrl.h"
#include "config.h"

#define BL_LEDC_MODE        LEDC_LOW_SPEED_MODE
#define BL_LEDC_TIMER       LEDC_TIMER_0
#define BL_LEDC_CHANNEL     LEDC_CHANNEL_0
#define BL_LEDC_RES         LEDC_TIMER_10_BIT
#define BL_LEDC_FREQ_HZ     20000

static const char *TAG = "Backlight";

esp_err_t backlight_init(void){
    ledc_timer_config_t timer_cfg = {
        .speed_mode = BL_LEDC_MODE,
        .duty_resolution = BL_LEDC_RES,
        .timer_num = BL_LEDC_TIMER,
        .freq_hz = BL_LEDC_FREQ_HZ,
        .clk_cfg = LEDC_AUTO_CLK
    };

    ESP_RETURN_ON_ERROR(ledc_timer_config(&timer_cfg), TAG, "Failed to configure timer");

    ledc_channel_config_t channel_cfg = {
        .gpio_num = LCD_PIN_BL_PWM,
        .speed_mode = BL_LEDC_MODE,
        .channel = BL_LEDC_CHANNEL,
        .timer_sel = BL_LEDC_TIMER,
        .duty = 0,
        .hpoint = 0
    };

    ESP_RETURN_ON_ERROR(ledc_channel_config(&channel_cfg), TAG, "Failed to configure channel");

    return ESP_OK;
}

esp_err_t backlight_set_percent(uint32_t val){
    if (val > 100)
        val = 100;

    uint32_t duty = (100 - val) * 1023 / 100;

    ESP_RETURN_ON_ERROR(ledc_set_duty(BL_LEDC_MODE, BL_LEDC_CHANNEL, duty), TAG, "Failed to set duty");
    ESP_RETURN_ON_ERROR(ledc_update_duty(BL_LEDC_MODE, BL_LEDC_CHANNEL), TAG, "Failed to update duty");

    return ESP_OK;
}
