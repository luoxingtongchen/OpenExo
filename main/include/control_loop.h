#pragma once

#include "app_types.h"

class Jy61pImu;
class GoM8010Motor;

class ControlLoop
{
public:
    ControlLoop(Jy61pImu& imu, GoM8010Motor& motor);

    void run();
    ExoState& state();

private:
    void updateEstop();
    void updateCommand();

    Jy61pImu& imu_;
    GoM8010Motor& motor_;
    ExoState state_;
};
