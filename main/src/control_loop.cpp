#include "control_loop.h"

#include "board_config.h"
#include "go_m8010_motor.h"
#include "jy61p_imu.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <algorithm>
#include <cmath>

namespace
{
    constexpr const char* kTag = "control";

    float clamp(float value, float lo, float hi)
    {
        return std::max(lo, std::min(value, hi));
    }
}

ControlLoop::ControlLoop(Jy61pImu& imu, GoM8010Motor& motor)
    : imu_(imu), motor_(motor)
{
}

ExoState& ControlLoop::state()
{
    return state_;
}

void ControlLoop::run()
{
    const TickType_t period_ticks = pdMS_TO_TICKS(1000 / board::kControlLoopHz);
    TickType_t last_wake = xTaskGetTickCount();

    while (true)
    {
        updateEstop();

        imu_.poll(state_.imu);
        motor_.pollFeedback(state_.motor);

        updateCommand();
        const esp_err_t err = motor_.sendCommand(board::kMotorId, state_.command);
        if (err != ESP_OK)
        {
            state_.fault = true;
        }

        state_.loop_count++;

        if ((state_.loop_count % board::kControlLoopHz) == 0)
        {
            ESP_LOGI(kTag, "loop=%llu estop=%d roll=%.2f pitch=%.2f motor_valid=%d",
                static_cast<unsigned long long>(state_.loop_count),
                state_.estop,
                state_.imu.roll_deg,
                state_.imu.pitch_deg,
                state_.motor.valid);
        }

        vTaskDelayUntil(&last_wake, period_ticks > 0 ? period_ticks : 1);
    }
}

void ControlLoop::updateEstop()
{
    const int raw = gpio_get_level(board::kEstopPin);
    state_.estop = board::kEstopActiveLow ? (raw == 0) : (raw != 0);
}

void ControlLoop::updateCommand()
{
    state_.command.enable = false;
    state_.command.torque_nm = 0.0f;
    state_.command.position_rad = 0.0f;
    state_.command.velocity_rad_s = 0.0f;
    state_.command.kp = 0.0f;
    state_.command.kd = 0.0f;

    if (state_.estop || state_.fault)
    {
        return;
    }

    // 安全优先的占位逻辑：在电机协议、限幅、方向、反馈和实体急停全部验证前，不输出主动助力。
    state_.command.torque_nm = clamp(0.0f, -board::kMaxCommandTorqueNm, board::kMaxCommandTorqueNm);
    state_.command.enable = false;
}
