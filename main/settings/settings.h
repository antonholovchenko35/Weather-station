#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C"{
#endif

extern uint32_t sensors_storage_period_ms;
extern uint32_t sensors_ui_period_ms;

extern bool bme280_not_accessible;
extern bool ds18b20_not_accessible;

void basic_settings(void);

#ifdef __cplusplus
}
#endif