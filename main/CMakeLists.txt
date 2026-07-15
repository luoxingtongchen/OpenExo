idf_component_register(
    SRCS
        "src/app_main.cpp"
        "src/ble_service.cpp"
        "src/control_loop.cpp"
        "src/go_m8010_motor.cpp"
        "src/jy61p_imu.cpp"
    INCLUDE_DIRS "include"
    REQUIRES driver esp_timer nvs_flash
)
