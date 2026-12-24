// Подключение (Arduino Uno):
//   Левый:  TRIG -> D12, ECHO -> D11
//   Правый: TRIG -> D10, ECHO -> D9
//   VCC обоих -> 5V, GND -> GND

#include <HC_SR04.h>

using hcsr04::HC_SR04;

HC_SR04 sonarLeft(12, 11);
HC_SR04 sonarRight(10, 9);

void setup() {
    Serial.begin(115200);
    sonarLeft.begin();
    sonarRight.begin();
}

void loop() {
    const float cmLeft = sonarLeft.measureDistanceCm();
    delay(60);

    const float cmRight = sonarRight.measureDistanceCm();
    delay(60);

    Serial.print(F("Левый: "));
    if (cmLeft < 0) {
        Serial.println(F("нет эха"));
    } else {
        Serial.print(cmLeft, 1);
        Serial.println(F(" см"));
    }

    Serial.print(F("Правый: "));
    if (cmRight < 0) {
        Serial.println(F("нет эха"));
    } else {
        Serial.print(cmRight, 1);
        Serial.println(F(" см"));
    }
}
