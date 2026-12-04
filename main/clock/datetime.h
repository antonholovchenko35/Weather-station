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

/**
 * @brief Initialization of DS3231 RTC module
 * 
 * Checks is DS3231 is running. If not - writes initial time to module
 * and runns it
 * 
 * @warning If on one of the stages of the RTC initialization
 *          will be unsuccessfull program will aborted 
 * @return ESP_OK           success
 * @return ESP_ERR_NO_MEM   not enough memory for creating time mutex
 */
esp_err_t init_timer(void);

/**
 * @brief Reaad current date and time from the DS3231 RTC
 * 
 * Thread-safe: access to the RTC with a mutex.
 * so it can be called from several tasks.
 * 
 * @param[out] t Where to store the results. Must not be NULL.
 *               Year is full (eg. 2026), month is 1..12.
 *               Left unchanged on error.
 * 
 * @return ESP_OK               success
 * @return ESP_ERR_TIMEOUT      mutex is held out by another task for too long
 * @return ESP_FAIL             communication with DS3231 failed
 */
esp_err_t get_time(time_struct_t *t);

esp_err_t set_time(time_struct_t *time_to_set);

#ifdef __cplusplus
}
#endif
