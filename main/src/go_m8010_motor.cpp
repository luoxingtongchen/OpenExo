#include "go_m8010_motor.h"

#include "driver/twai.h"
#include "esp_log.h"
#include "esp_check.h"
#include "esp_timer.h"
#include <algorithm>
#include <cstring>

namespace
{
    constexpr const char* kTag = "go_m8010";

    twai_timing_config_t timingFromBitrate(int bitrate)
    {
        switch (bitrate)
        {
        case 1000000:
            return TWAI_TIMING_CONFIG_1MBITS();
        case 500000:
            return TWAI_TIMING_CONFIG_500KBITS();
        case 250000:
            return TWAI_TIMING_CONFIG_250KBITS();
        default:
            ESP_LOGW(kTag, "Unsupported bitrate %d, falling back to 1 Mbps", bitrate);
            return TWAI_TIMING_CONFIG_1MBITS();
        }
    }
}

esp_err_t GoM8010Motor::init(gpio_num_t tx_pin, gpio_num_t rx_pin, int bitrate)
{
    twai_general_config_t general_config = TWAI_GENERAL_CONFIG_DEFAULT(tx_pin, rx_pin, TWAI_MODE_NORMAL);
    twai_timing_config_t timing_config = timingFromBitrate(bitrate);
    twai_filter_config_t filter_config = TWAI_FILTER_CONFIG_ACCEPT_ALL();

    esp_err_t err = twai_driver_install(&general_config, &timing_config, &filter_config);
    if (err != ESP_OK && err != ESP_ERR_INVALID_STATE)
    {
        ESP_LOGE(kTag, "twai_driver_install failed: %s", esp_err_to_name(err));
        return err;
    }

    err = twai_start();
    if (err != ESP_OK && err != ESP_ERR_INVALID_STATE)
    {
        ESP_LOGE(kTag, "twai_start failed: %s", esp_err_to_name(err));
        return err;
    }

    installed_ = true;
    ESP_LOGI(kTag, "TWAI initialized at %d bps", bitrate);
    return ESP_OK;
}

esp_err_t GoM8010Motor::sendCommand(uint32_t motor_id, const MotorCommand& command)
{
    if (!installed_)
    {
        return ESP_ERR_INVALID_STATE;
    }

    uint32_t can_id = 0;
    uint8_t data[8] = {};
    uint8_t len = 0;
    ESP_RETURN_ON_ERROR(encodeCommand(motor_id, command, can_id, data, len), kTag, "encode command failed");

    twai_message_t message = {};
    message.identifier = can_id;
    message.extd = 0;
    message.data_length_code = len;
    std::memcpy(message.data, data, len);

    return twai_transmit(&message, 0);
}

bool GoM8010Motor::pollFeedback(MotorFeedback& feedback)
{
    if (!installed_)
    {
        return false;
    }

    twai_message_t message = {};
    const esp_err_t err = twai_receive(&message, 0);
    if (err != ESP_OK)
    {
        return false;
    }

    return decodeFeedback(message.identifier, message.data, message.data_length_code, feedback);
}

esp_err_t GoM8010Motor::encodeCommand(uint32_t motor_id, const MotorCommand& command, uint32_t& out_id, uint8_t out_data[8], uint8_t& out_len)
{
    out_id = motor_id;
    out_len = 8;
    std::memset(out_data, 0, 8);

    if (!command.enable)
    {
        return ESP_OK;
    }

    // 待办： 用官方 GO-M8010-6 CAN 命令报文替换这个占位编码。
    // 在电机协议和安全限幅确认前，固件故意只发送零帧。
    ESP_LOGW(kTag, "Torque command requested before GO-M8010-6 protocol is implemented; sending zero frame");
    return ESP_OK;
}

bool GoM8010Motor::decodeFeedback(uint32_t id, const uint8_t* data, int len, MotorFeedback& feedback)
{
    if (len <= 0 || data == nullptr)
    {
        return false;
    }

    // 待办： 用官方 GO-M8010-6 反馈报文格式替换这个占位解码。
    feedback.valid = true;
    feedback.id = id;
    feedback.timestamp_us = esp_timer_get_time();
    return true;
}

