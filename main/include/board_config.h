#pragma once

#include "driver/gpio.h"
#include "driver/uart.h"

namespace board
{
    // 待办： 根据 ESP32-C5-N32R8 开发板原理图确认每一个引脚。
    static constexpr gpio_num_t kCanTxPin = GPIO_NUM_4;
    static constexpr gpio_num_t kCanRxPin = GPIO_NUM_5;

    static constexpr uart_port_t kImuUart = UART_NUM_1;
    static constexpr gpio_num_t kImuTxPin = GPIO_NUM_6;
    static constexpr gpio_num_t kImuRxPin = GPIO_NUM_7;
    static constexpr int kImuBaud = 115200;

    static constexpr gpio_num_t kStatusLedPin = GPIO_NUM_8;
    static constexpr gpio_num_t kEstopPin = GPIO_NUM_9;
    static constexpr bool kEstopActiveLow = true;

    static constexpr int kControlLoopHz = 500;
    static constexpr int kCanBitrate = 1000000;

    static constexpr uint32_t kMotorId = 0x01;
    static constexpr float kMaxCommandTorqueNm = 0.0f; // 在确认 GO-M8010-6 协议和安全检查前，保持扭矩输出关闭。
}

