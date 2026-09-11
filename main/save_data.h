#ifndef SAVE_DATA_H
#define SAVE_DATA_H

#include "driver/gpio.h"
#include "general.h"

void sd_write_task(void *arg);
esp_err_t sd_init(gpio_num_t cs);

typedef enum {
    SENSOR_DATA,
    ERROR_DATA
} data_write_t;

void sd_write(const char *path, const char *data, data_write_t data_type);
esp_err_t sd_deinit(void);

#endif
