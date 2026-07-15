#include "ble_service.h"

#include "esp_log.h"

namespace
{
    constexpr const char* kTag = "ble";
}

esp_err_t BleService::init()
{
    // 待办： 实现 ESP32-C5 BLE GATT 服务。
    // BLE 与控制循环保持解耦，这样可以先安全调通本地电机和传感器链路。
    ESP_LOGI(kTag, "BLE service placeholder initialized");
    return ESP_OK;
}

void BleService::update(const ExoState& state)
{
    (void)state;
    // 待办： 本地电机链路验证完成后，再发布实时数据并接收 App 命令。
}

