#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

void app_main(void){
    vTaskDelay(pdMS_TO_TICKS(1000));
    ESP_LOGW("info","ESP is running");
}