#include <Arduino.h>

void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println();
    Serial.println(F("ArduinoChineseVoice - board identification"));
#if defined(ESP8266)
    Serial.println(F("Target: ESP8266"));
#elif defined(ARDUINO_ARCH_AVR)
    Serial.println(F("Target: ATmega328P / AVR"));
#else
    Serial.println(F("Target: unknown architecture"));
#endif
}

void loop() {
    delay(1000);
}
