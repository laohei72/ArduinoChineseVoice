# ArduinoChineseVoice

轻量级、离线的 Arduino 中文语音播报库。

## 项目目标

- 使用预录制 PCM 音频素材，不进行运行时 TTS。
- 不依赖云端服务或网络。
- 将中文数字/文本规则、音频素材和平台播放驱动分层。
- 以 ESP8266、ESP32 为主要支持平台，并探索 ATmega328P 精简支持。

## 硬件约束

当前测试开发板为 WiFi R3 双芯片板（ATmega328P + ESP8266）。

- ESP8266 侧已有 VL53L0X 测量项目的引脚占用：GPIO16、GPIO4、GPIO12。
- 语音播放不得占用这些引脚，不得改变传感器测量逻辑、采集时序或控制行为。
- 播放任务不得阻塞测量任务。
- ATmega328P 只有 32KB Flash，完整音频素材集不能直接全部放入；必须评估精简素材或外部存储方案。

## 当前素材格式

- PCM unsigned 8-bit
- 8000 Hz
- Mono
- 当前已转换素材：15 段，PCM 数据约 49,368 bytes（不含 WAV 文件头）

## 开发环境

- PlatformIO Core（命令行）
- 终端编译、烧录和串口监视
- FFmpeg（用于音频格式转换）

当前阶段不使用 VS Code 的串口监视按钮，统一通过 PlatformIO 命令行操作，避免本机 IDE 监视器设置覆盖项目波特率。

## 终端操作（Windows PowerShell）

当前默认环境为 ESP8266，串口为 COM5，波特率为 115200。

在项目根目录执行：

```powershell
# 查看当前默认环境配置
platformio project config

# 编译 ESP8266
platformio run

# 烧录 ESP8266
platformio run -t upload

# 打开串口监视器（读取 platformio.ini 中的 COM5 / 115200）
platformio run -t monitor

# 编译、烧录后再打开串口监视器
platformio run -t upload
platformio run -t monitor
```

串口监视器退出快捷键：`Ctrl+C`。

不要使用 `platformio device monitor --baud 9600`。该命令显式指定 9600，会覆盖项目配置。需要监视时使用上面的 `platformio run -t monitor`，让 PlatformIO 读取当前环境的 `monitor_port` 和 `monitor_speed`。

如需操作 ATmega328P 环境，显式指定：

```powershell
platformio run -e wifi_r3_atmega328p
platformio run -t upload -e wifi_r3_atmega328p
platformio run -t monitor -e wifi_r3_atmega328p
```

## 开发状态

- [x] 建立音频素材转换流程
- [x] 生成首批 PCM 头文件
- [ ] 确定双芯片分工及通信协议
- [ ] 完成不干扰测量的音频输出方案
- [ ] ESP8266 / ESP32 播放驱动
- [ ] 中文数字播报规则
- [ ] ATmega328P 精简方案

## 开发原则

先验证硬件输出与真实播放，再抽象通用库接口。任何语音功能都不得牺牲传感器测量的可靠性。
