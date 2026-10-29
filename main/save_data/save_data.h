#pragma once

#include "esp_err.h"

#ifdef __cplusplus
extern "C"{
#endif

esp_err_t save_data_task_create(void);
esp_err_t sd_demount(void);

#ifdef __cplusplus
}
#endif