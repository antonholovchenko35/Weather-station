#include <stdint.h>

#include "general.h"
#include "esp_log.h"
#include "driver/gpio.h"
#include "save_data.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "protocols.h"
#include "sensors.h"
#include "time_manager.h"

#define BUTTON_GPIO     GPIO_NUM_0

static QueueHandle_t sensor_queue;
SemaphoreHandle_t time_mutex = NULL;
RingbufHandle_t error_buf = NULL;

void app_main(void)
{
    sensor_queue = xQueueCreate(5, sizeof(sensors_data_t *));
    error_buf = xRingbufferCreate(4096, RINGBUF_TYPE_NOSPLIT);

    time_mutex = xSemaphoreCreateMutex();
    xTaskCreate(cd_write_err_task, "write sensor errors", 4096, NULL, 2, NULL);
    ESP_LOGW("CrTaskTime", "Creating task for time");
    xTaskCreate(get_time_task, "update time", 4096, NULL, 2, NULL);
    ESP_LOGW("CrTaskTime", "Done");
    ESP_LOGW("CrTaskSensor", "Creating task for sensor");
    xTaskCreate(read_sensors_task, "sensors", 4096, &sensor_queue, 2, NULL);
    ESP_LOGW("CrTaskSensor", "Done");
    ESP_LOGW("CrTaskCD", "Creating task for cd");
    xTaskCreate(cd_write_task, "cd write", 4096, &sensor_queue, 1, NULL);
    ESP_LOGW("CrTaskCD", "Done");
}
