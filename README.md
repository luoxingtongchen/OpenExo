# ESP32-C5 OpenExo 单板固件

目标硬件：
- MCU：ESP32-C5-N32R8 开发板
- 电机：宇树 GO-M8010-6，通过外接 CAN/TWAI 收发器通信
- IMU：维特智能 JY61P，使用 UART 帧协议

这个工程刻意独立于原 OpenExo 的 Teensy + Nano BLE 固件。新的架构是单板架构：ESP32-C5 同时负责控制循环、CAN 电机总线、IMU 采样，以及后续的 BLE/App 通信。

## 当前状态

第一版骨架包含：
- ESP-IDF 工程结构
- 板级引脚和参数配置文件
- 面向 GO-M8010-6 接入的 TWAI/CAN 驱动封装
- JY61P UART 解析器，支持加速度、角速度和欧拉角帧
- 500 Hz FreeRTOS 控制循环骨架
- BLE 服务占位模块

GO-M8010-6 的 CAN 报文格式目前保留为协议接入点。请先根据宇树电机资料填写命令编码和反馈解码，再开启扭矩输出。

## 构建

在本目录下执行：

```powershell
idf.py set-target esp32c5
idf.py build
```

烧录示例：

```powershell
idf.py -p COMx flash monitor
```

## 调试顺序

1. 确认 `main/include/board_config.h` 中的板级引脚映射。
2. 编译并烧录空控制循环。
3. 连接 JY61P UART，验证角度日志是否正常。
4. 连接 CAN 收发器，先确认总线空闲状态和电机反馈。
5. 在 `main/src/go_m8010_motor.cpp` 中填写 GO-M8010-6 的 CAN 编码和解码。
6. 在反馈解码、限幅、急停都验证前，保持扭矩输出关闭。
7. 本地控制稳定后，再补 BLE GATT 与 App 通信。
