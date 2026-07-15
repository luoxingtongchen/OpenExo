#pragma once

#include "app_types.h"
#include "driver/uart.h"
#include "esp_err.h"

class Jy61pImu
{
public:
    esp_err_t init(uart_port_t uart_num, int baud_rate, int tx_pin, int rx_pin);
    bool poll(ImuSample& out);

private:
    bool consumeByte(uint8_t byte, ImuSample& out);
    bool parseFrame(const uint8_t frame[11], ImuSample& out);
    static int16_t le16(const uint8_t* data);

    uart_port_t uart_num_ = UART_NUM_1;
    uint8_t frame_[11] = {};
    int frame_index_ = 0;
};
