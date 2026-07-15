#pragma once

#include <cstdint>

struct ImuSample
{
    bool accel_valid = false;
    bool gyro_valid = false;
    bool angle_valid = false;

    float ax_g = 0.0f;
    float ay_g = 0.0f;
    float az_g = 0.0f;

    float gx_dps = 0.0f;
    float gy_dps = 0.0f;
    float gz_dps = 0.0f;

    float roll_deg = 0.0f;
    float pitch_deg = 0.0f;
    float yaw_deg = 0.0f;

    uint64_t timestamp_us = 0;
};

struct MotorFeedback
{
    bool valid = false;
    uint32_t id = 0;
    float position_rad = 0.0f;
    float velocity_rad_s = 0.0f;
    float torque_nm = 0.0f;
    float temperature_c = 0.0f;
    uint64_t timestamp_us = 0;
};

struct MotorCommand
{
    bool enable = false;
    float torque_nm = 0.0f;
    float position_rad = 0.0f;
    float velocity_rad_s = 0.0f;
    float kp = 0.0f;
    float kd = 0.0f;
};

struct ExoState
{
    ImuSample imu;
    MotorFeedback motor;
    MotorCommand command;
    bool estop = true;
    bool fault = false;
    uint64_t loop_count = 0;
};
