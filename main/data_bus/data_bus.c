#include "data_bus.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "esp_log.h"
#include "esp_check.h"

#define STORAGE_SIZE    8

static const char *TAG = "Data bus";

static QueueHandle_t s_storage_queue;
static QueueHandle_t s_latest_queue;

esp_err_t init_queue(void){
    esp_err_t ret = ESP_OK;

    s_storage_queue = xQueueCreate(STORAGE_SIZE, sizeof(data_sensors_t));
    ESP_GOTO_ON_FALSE(s_storage_queue != NULL, ESP_ERR_NO_MEM, err, TAG, "Failed to create storage queue");

    s_latest_queue = xQueueCreate(1, sizeof(data_sensors_t));
    ESP_GOTO_ON_FALSE(s_latest_queue != NULL, ESP_ERR_NO_MEM, err, TAG, "Failed to create UI queue");

    return ret;

    err:
        if (s_storage_queue != NULL){
            vQueueDelete(s_storage_queue);
            s_storage_queue = NULL;
        }

        return ret;
}

void send_queue_storage(data_sensors_t *data){
    ESP_RETURN_VOID_ON_FALSE(data != NULL, TAG, "\"data\" must not be NULL");
    ESP_RETURN_VOID_ON_FALSE(s_storage_queue != NULL, TAG, "Storage queue is not initialized");

    BaseType_t ret = xQueueSend(s_storage_queue, data, 0);
    if (ret == errQUEUE_FULL){
        data_sensors_t data_clean;
        xQueueReceive(s_storage_queue, (void *)&data_clean, 0);
        xQueueSend(s_storage_queue, data, 0);
    }
}

BaseType_t receive_queue_storage(data_sensors_t *data_ptr){
    data_sensors_t data;

    BaseType_t ret = xQueueReceive(s_storage_queue, (void *)&data, pdMS_TO_TICKS(300));

    *data_ptr = data;

    return ret;
}

BaseType_t peek_queue_storage(data_sensors_t *data_ptr){
    data_sensors_t data;

    BaseType_t ret = xQueuePeek(s_storage_queue, (void *)&data, pdMS_TO_TICKS(300));

    *data_ptr = data;

    return ret;
}

void send_queue_ui(data_sensors_t *data){
    ESP_RETURN_VOID_ON_FALSE(data != NULL, TAG, "\"data\" must not be NULL");
    ESP_RETURN_VOID_ON_FALSE(s_latest_queue != NULL, TAG, "UI queue is not initialized");

    xQueueOverwrite(s_latest_queue, data);
}

BaseType_t receive_queue_ui(data_sensors_t *data_ptr){
    data_sensors_t data;

    BaseType_t ret = xQueueReceive(s_latest_queue, (void *)&data, portMAX_DELAY);

    *data_ptr = data;

    return ret;
}
