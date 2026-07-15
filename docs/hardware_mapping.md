# 硬件连接说明

`main/include/board_config.h` 中的所有引脚目前都是占位值，必须根据实际 ESP32-C5-N32R8 开发板原理图确认后再使用。

## CAN/TWAI

ESP32-C5 内部包含 TWAI 控制器，但仍然需要外接 CAN 收发器。

基础连接：
- ESP32-C5 TWAI TX -> CAN 收发器 TXD
- ESP32-C5 TWAI RX -> CAN 收发器 RXD
- 收发器 CANH/CANL -> GO-M8010-6 CAN 总线
- ESP32 开发板、CAN 收发器、电机控制器和电源系统必须共地

只有在确认 GO-M8010-6 当前配置为 1 Mbps 时，才使用默认 1 Mbps CAN 速率。

## JY61P IMU

当前骨架按以下 UART 帧解析：
- `0x55 0x51`：加速度
- `0x55 0x52`：角速度
- `0x55 0x53`：欧拉角

基础连接：
- JY61P TX -> ESP32 UART RX
- JY61P RX -> ESP32 UART TX，仅在需要配置 IMU 时使用
- GND 共地
- 供电电压按实际 JY61P 模块规格确认

## 安全注意事项

在满足以下条件前，不要开启扭矩输出：
- 已确认 CAN 反馈解码正确
- 已确认电机方向正确
- 已接入并验证急停输入
- 已实现电流/扭矩限幅
- 已测试看门狗和异常停机行为
