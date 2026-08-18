#include <time.h>
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "time_manager.h"
#include "general.h"

char time_buf[BUF] = "1970-01-01T00:00:00";

void get_time_task(void *arg){
    struct tm *ptr;
    for (; ;){
        xSemaphoreTake(time_mutex, pdMS_TO_TICKS(100));
        time_t t = time(NULL);
        ptr = gmtime(&t);
        snprintf(time_buf, BUF, 
        "%d-%02d-%02dT%02d:%02d:%02d",
        ptr->tm_year + 1900, ptr->tm_mon + 1, ptr->tm_mday, ptr->tm_hour, ptr->tm_min, ptr->tm_sec);
        xSemaphoreGive(time_mutex);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
