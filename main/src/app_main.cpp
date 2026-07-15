#include "ble_service.h"
#include "board_config.h"
#include "control_loop.h"
#include "go_m8010_motor.h"
#include "jy61p_imu.h"

#include "driver/gpio.h"
#include "esp_log.h"
#include "esp_check.h"
#include "nvs_flash.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

namespace
{
    constexpr const char* kTag = "app";

    Jy61pImu g_imu;
    GoM8010Motor g_motor;
    BleService g_ble;
    ControlLoop g_control(g_imu, g_motor);

    void controlTask(void* arg)
    {
        auto* loop = static_cast<ControlLoop*>(arg);
        loop->run();
    }

    void bleTask(void* arg)
    {
        auto* loop = static_cast<ControlLoop*>(arg);
        while (true)
        {
            g_ble.update(loop->state());
            vTaskDelay(pdMS_TO_TICKS(20));
        }
    }

    esp_err_t initGpio()
    {
        gpio_config_t output_config = {};
        output_config.pin_bit_mask = (1ULL << board::kStatusLedPin);
        output_config.mode = GPIO_MODE_OUTPUT;
        output_config.pull_up_en = GPIO_PULLUP_DISABLE;
        output_config.pull_down_en = GPIO_PULLDOWN_DISABLE;
        output_config.intr_type = GPIO_INTR_DISABLE;
        ESP_RETURN_ON_ERROR(gpio_config(&output_config), kTag, "status LED GPIO config failed");

        gpio_config_t input_config = {};
        input_config.pin_bit_mask = (1ULL << board::kEstopPin);
        input_config.mode = GPIO_MODE_INPUT;
        input_config.pull_up_en = board::kEstopActiveLow ? GPIO_PULLUP_ENABLE : GPIO_PULLUP_DISABLE;
        input_config.pull_down_en = board::kEstopActiveLow ? GPIO_PULLDOWN_DISABLE : GPIO_PULLDOWN_ENABLE;
        input_config.intr_type = GPIO_INTR_DISABLE;
        ESP_RETURN_ON_ERROR(gpio_config(&input_config), kTag, "estop GPIO config failed");

        return ESP_OK;
    }
}

extern "C" void app_main(void)
{
    ESP_ERROR_CHECK(nvs_flash_init());
    ESP_ERROR_CHECK(initGpio());

    ESP_ERROR_CHECK(g_imu.init(board::kImuUart, board::kImuBaud, board::kImuTxPin, board::kImuRxPin));
    ESP_ERROR_CHECK(g_motor.init(board::kCanTxPin, board::kCanRxPin, board::kCanBitrate));
    ESP_ERROR_CHECK(g_ble.init());

    ESP_LOGI(kTag, "ESP32-C5 OpenExo firmware starting");

    xTaskCreate(controlTask, "control", 6144, &g_control, 10, nullptr);
    xTaskCreate(bleTask, "ble", 4096, &g_control, 4, nullptr);
}


