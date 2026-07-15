#pragma once

#include "app_types.h"
#include "esp_err.h"

class BleService
{
public:
    esp_err_t init();
    void update(const ExoState& state);
};
