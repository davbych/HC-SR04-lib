// Подключение (Arduino Uno):
//   VCC  -> 5V
//   GND  -> GND
//   TRIG -> D12
//   ECHO -> D11

#include <HC_SR04.h>

using hcsr04::HC_SR04;
using hcsr04::Status;

HC_SR04 sonar(12, 11);   // (TRIG, ECHO)

const uint32_t INTERVAL_MS = 1000;
uint32_t lastRunMs = 0;

void setup() {
    Serial.begin(115200);

    sonar.setTemperature(22.0f);
    sonar.setSamples(5);
    sonar.setCycleMs(30);   // датчику нужна пауза между посылками
    sonar.begin();
}

void loop() {
    const uint32_t now = millis();
  
    if (now - lastRunMs >= INTERVAL_MS) {
        lastRunMs = now;
        sonar.start();
    }

    sonar.update();

    if (sonar.ready()) {
        Serial.print(F("Расстояние: "));
        Serial.print(sonar.distanceCm(), 1);
        Serial.println(F(" см"));
    } else if (sonar.status() == Status::ECHO_TIMEOUT ||
               sonar.status() == Status::OUT_OF_RANGE) {
        Serial.println(F("Объект не найден"));
    }

    // Здесь может быть любой другой код: светодиоды, кнопки, дисплеи —
    // цикл никогда не блокируется.
}
