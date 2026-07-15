#pragma once

#include "app_types.h"
#include "driver/gpio.h"
#include "esp_err.h"

class GoM8010Motor
{
public:
    esp_err_t init(gpio_num_t tx_pin, gpio_num_t rx_pin, int bitrate);
    esp_err_t sendCommand(uint32_t motor_id, const MotorCommand& command);
    bool pollFeedback(MotorFeedback& feedback);

private:
    bool decodeFeedback(uint32_t id, const uint8_t* data, int len, MotorFeedback& feedback);
    esp_err_t encodeCommand(uint32_t motor_id, const MotorCommand& command, uint32_t& out_id, uint8_t out_data[8], uint8_t& out_len);

    bool installed_ = false;
};
