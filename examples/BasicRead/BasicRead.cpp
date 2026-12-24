// Подключение (Arduino Uno):
//   VCC  -> 5V
//   GND  -> GND
//   TRIG -> D12
//   ECHO -> D11

#include <HC_SR04.h>

using hcsr04::HC_SR04;

HC_SR04 sonar(12, 11);

void setup() {
    Serial.begin(115200);
    sonar.begin();
}

void loop() {
    const float cm = sonar.measureDistanceCm();

    if (cm < 0) {
        Serial.println(F("Объект не найден"));
    } else {
        Serial.print(F("Расстояние: "));
        Serial.print(cm, 1);
        Serial.println(F(" см"));
    }

    delay(100);  // пауза между посылками по даташиту (не менее 60 мс)
}
