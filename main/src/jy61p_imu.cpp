#include "jy61p_imu.h"

#include "esp_log.h"
#include "esp_check.h"
#include "esp_timer.h"
#include <cstring>

namespace
{
    constexpr const char* kTag = "jy61p";
    constexpr int kRxBufferSize = 256;

    bool checksumOk(const uint8_t frame[11])
    {
        uint8_t sum = 0;
        for (int i = 0; i < 10; ++i)
        {
            sum += frame[i];
        }
        return sum == frame[10];
    }
}

esp_err_t Jy61pImu::init(uart_port_t uart_num, int baud_rate, int tx_pin, int rx_pin)
{
    uart_num_ = uart_num;

    uart_config_t uart_config = {};
    uart_config.baud_rate = baud_rate;
    uart_config.data_bits = UART_DATA_8_BITS;
    uart_config.parity = UART_PARITY_DISABLE;
    uart_config.stop_bits = UART_STOP_BITS_1;
    uart_config.flow_ctrl = UART_HW_FLOWCTRL_DISABLE;
    uart_config.source_clk = UART_SCLK_DEFAULT;

    ESP_RETURN_ON_ERROR(uart_driver_install(uart_num_, kRxBufferSize, 0, 0, nullptr, 0), kTag, "uart driver install failed");
    ESP_RETURN_ON_ERROR(uart_param_config(uart_num_, &uart_config), kTag, "uart config failed");
    ESP_RETURN_ON_ERROR(uart_set_pin(uart_num_, tx_pin, rx_pin, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE), kTag, "uart pin config failed");

    ESP_LOGI(kTag, "JY61P UART initialized at %d baud", baud_rate);
    return ESP_OK;
}

bool Jy61pImu::poll(ImuSample& out)
{
    uint8_t bytes[64];
    const int len = uart_read_bytes(uart_num_, bytes, sizeof(bytes), 0);
    bool updated = false;

    for (int i = 0; i < len; ++i)
    {
        updated = consumeByte(bytes[i], out) || updated;
    }

    return updated;
}

bool Jy61pImu::consumeByte(uint8_t byte, ImuSample& out)
{
    if (frame_index_ == 0 && byte != 0x55)
    {
        return false;
    }

    frame_[frame_index_++] = byte;

    if (frame_index_ < 11)
    {
        return false;
    }

    frame_index_ = 0;
    return parseFrame(frame_, out);
}

bool Jy61pImu::parseFrame(const uint8_t frame[11], ImuSample& out)
{
    if (frame[0] != 0x55 || !checksumOk(frame))
    {
        return false;
    }

    const int16_t x = le16(&frame[2]);
    const int16_t y = le16(&frame[4]);
    const int16_t z = le16(&frame[6]);
    out.timestamp_us = esp_timer_get_time();

    switch (frame[1])
    {
    case 0x51:
        out.ax_g = static_cast<float>(x) / 32768.0f * 16.0f;
        out.ay_g = static_cast<float>(y) / 32768.0f * 16.0f;
        out.az_g = static_cast<float>(z) / 32768.0f * 16.0f;
        out.accel_valid = true;
        return true;
    case 0x52:
        out.gx_dps = static_cast<float>(x) / 32768.0f * 2000.0f;
        out.gy_dps = static_cast<float>(y) / 32768.0f * 2000.0f;
        out.gz_dps = static_cast<float>(z) / 32768.0f * 2000.0f;
        out.gyro_valid = true;
        return true;
    case 0x53:
        out.roll_deg = static_cast<float>(x) / 32768.0f * 180.0f;
        out.pitch_deg = static_cast<float>(y) / 32768.0f * 180.0f;
        out.yaw_deg = static_cast<float>(z) / 32768.0f * 180.0f;
        out.angle_valid = true;
        return true;
    default:
        return false;
    }
}

int16_t Jy61pImu::le16(const uint8_t* data)
{
    return static_cast<int16_t>(static_cast<uint16_t>(data[0]) | (static_cast<uint16_t>(data[1]) << 8));
}


