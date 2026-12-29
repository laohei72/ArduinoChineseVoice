#include <Arduino.h>

// 串口诊断阶段：只验证 ESP8266 是否正常启动、串口是否稳定输出。
// 本程序不使用传感器引脚，也不执行音频 PWM 输出。

void setup() {
    Serial.begin(115200);
    delay(500);

    Serial.println();
    Serial.println(F("================================"));
    Serial.println(F("ArduinoChineseVoice"));
    Serial.println(F("Serial diagnostic"));
#if defined(ESP8266)
    Serial.println(F("Target: ESP8266"));
#elif defined(ARDUINO_ARCH_AVR)
    Serial.println(F("Target: ATmega328P / AVR"));
#else
    Serial.println(F("Target: unknown architecture"));
#endif
    Serial.println(F("Serial baud: 115200"));
    Serial.println(F("Status: setup complete"));
    Serial.println(F("================================"));
}

void loop() {
    static unsigned long lastReport = 0;
    const unsigned long now = millis();

    if (now - lastReport >= 2000) {
        lastReport = now;
        Serial.print(F("[HEARTBEAT] uptime_ms="));
        Serial.println(now);
    }

    yield();
}
