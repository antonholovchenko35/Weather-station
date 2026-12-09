#pragma once

#include "esp_err.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C"{
#endif

esp_err_t sd_demount(void);
esp_err_t save_data_task_create(void);
bool sd_get_status(void);
void sd_req_eject(void);

#ifdef __cplusplus
}
#endif