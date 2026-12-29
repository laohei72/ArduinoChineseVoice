#include <Arduino.h>

// ESP8266 PWM 音频硬件通路测试。
// GPIO5 = D1：只连接功放的模拟输入端，不连接扬声器或 BTL 输出端。
// 本测试不读取/控制任何传感器，也不占用 GPIO16、GPIO4、GPIO12、GPIO2。

namespace {
constexpr uint8_t AUDIO_PIN = 5;       // ESP8266 GPIO5 / D1
constexpr uint16_t PWM_RANGE = 1023;
constexpr uint16_t PWM_HALF = 512;

void playTestTone(uint16_t frequencyHz, uint16_t durationMs) {
    analogWriteFreq(frequencyHz);
    analogWrite(AUDIO_PIN, PWM_HALF);
    delay(durationMs);
    analogWrite(AUDIO_PIN, 0);
    delay(250);
}
}  // namespace

void setup() {
    Serial.begin(115200);
    delay(500);

    Serial.println();
    Serial.println(F("================================"));
    Serial.println(F("ArduinoChineseVoice"));
    Serial.println(F("ESP8266 PWM audio-path test"));
    Serial.println(F("Target: ESP8266"));
    Serial.println(F("Audio output: GPIO5 / D1"));
    Serial.println(F("PWM test: 440Hz, 660Hz, 880Hz"));
    Serial.println(F("Sensors: untouched"));
    Serial.println(F("================================"));

    pinMode(AUDIO_PIN, OUTPUT);
    analogWriteRange(PWM_RANGE);
    analogWrite(AUDIO_PIN, 0);

    // 留出时间让串口监视器显示测试说明。
    delay(1500);

    Serial.println(F("[AUDIO] Start tone test"));
    playTestTone(440, 500);
    Serial.println(F("[AUDIO] 440Hz complete"));
    playTestTone(660, 500);
    Serial.println(F("[AUDIO] 660Hz complete"));
    playTestTone(880, 500);
    Serial.println(F("[AUDIO] 880Hz complete"));
    Serial.println(F("[AUDIO] Test sequence complete"));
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
