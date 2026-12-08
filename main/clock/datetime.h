/**
 * @file datetime.h
 * @brief Date and time: DS3231 RTC access
 */

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <time.h>
#include "esp_err.h"

/// @brief Date and time in human-readable format (unlike struct tm)
typedef struct {
    uint16_t tm_year; ///< full year of current date (eg. 2026)
    uint8_t tm_mon;   ///< current month 1..12
    uint8_t tm_mday;  ///< current day of month
    uint8_t tm_hour;  ///< current hour
    uint8_t tm_min;   ///< current minute
    uint8_t tm_sec;   ///< current second
} time_struct_t;

esp_err_t set_time(time_struct_t *time_to_set);

esp_err_t rtc_sync_task_create(void);

#ifdef __cplusplus
}
#endif
