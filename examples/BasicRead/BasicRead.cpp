// BasicReading — базовое измерение расстояния HC-SR04.
//
// Подключение (Arduino Uno):
//   VCC  -> 5V
//   GND  -> GND
//   TRIG -> D12
//   ECHO -> D11
//
// Библиотека неблокирующая: update() никогда не ждёт, поэтому
// основной цикл всегда остаётся отзывчивым.

#include <HC_SR04.h>

using hcsr04::HC_SR04;
using hcsr04::Status;

HC_SR04 sonar(12, 11);  // (TRIG, ECHO)

void setup() {
    Serial.begin(115200);

    sonar.setTemperature(22.0f);  // температура воздуха, °C
    sonar.setSamples(5); // медиана по 5 замерам (фильтр выбросов)
    sonar.begin(); // инициализация пинов — после создания объекта
    sonar.start(); // запустить первое измерение
}

void loop() {
    // Автомат датчика должен вызываться из loop() постоянно.
    // Возвращает управление немедленно — здесь можно делать что угодно ещё.
    sonar.update();

    if (sonar.ready()) {
        Serial.print("Расстояние: ");
        Serial.print(sonar.distanceCm(), 1);
        Serial.println(" см");
        sonar.start();  // запускаем следующее измерение
    }
}
