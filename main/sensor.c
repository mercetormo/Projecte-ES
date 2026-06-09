#include <stdio.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "driver/gpio.h"
#include "esp_err.h"
#include "esp_log.h"

#include "ds18x20.h"

#define DS18B20_GPIO GPIO_NUM_4
#define MAX_SENSORS  1

static const char *TAG = "DS18B20";

void app_main(void)
{
    onewire_addr_t sensors[MAX_SENSORS];
    size_t found = 0;

    ESP_LOGI(TAG, "Buscant sensors DS18x20 al GPIO %d...",
             DS18B20_GPIO);

    esp_err_t err = ds18x20_scan_devices(
        DS18B20_GPIO,
        sensors,
        MAX_SENSORS,
        &found
    );

    if (err != ESP_OK) {
        ESP_LOGE(TAG,
                 "Error escanejant el bus 1-Wire: %s",
                 esp_err_to_name(err));
        return;
    }

    if (found == 0) {
        ESP_LOGE(TAG, "No s'ha detectat cap sensor DS18x20");
        return;
    }

    uint8_t family = (uint8_t)sensors[0];

    ESP_LOGI(TAG,
             "Sensor detectat: 0x%016llX",
             (unsigned long long)sensors[0]);

    ESP_LOGI(TAG,
             "Codi de família: 0x%02X",
             family);

    if (family != DS18X20_FAMILY_DS18B20) {
        ESP_LOGE(TAG,
                 "El sensor detectat no és un DS18B20");
        return;
    }

    ESP_LOGI(TAG, "Sensor identificat com a DS18B20");

    while (1) {
        float temperatura = 0.0f;

        err = ds18b20_measure_and_read(
            DS18B20_GPIO,
            sensors[0],
            &temperatura
        );

        if (err == ESP_OK) {
            ESP_LOGI(TAG,
                     "Temperatura: %.2f °C",
                     temperatura);
        } else {
            ESP_LOGE(TAG,
                     "Error llegint el DS18B20: %s",
                     esp_err_to_name(err));
        }

        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}