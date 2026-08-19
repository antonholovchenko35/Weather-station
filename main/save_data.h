#ifndef SAVE_DATA_H
#define SAVE_DATA_H

#include "driver/gpio.h"
#include "general.h"

void cd_write_task(void *arg);
void cd_write_err_task(void *arg);
esp_err_t cd_init(gpio_num_t cs);
void cd_write(const char *path, sensors_data_t data);
esp_err_t cd_deinit(void);

#endif
