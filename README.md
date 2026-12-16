# HC-SR04

## EN

This library is written for a simple introduction to the operation of the HC‑SR04 ultrasonic distance sensor.

#### Connection pins for the HC-SR04 sensor

|HC-SR04 pin|Arduino UNO pin|
|:-|:-|
|VCC|5V|
|Trig|D3|
|Echo|D2|
|GND|GND|

#### Quick start

``` C++
const uint8_t TRIG_PIN = 12;
const uint8_t ECHO_PIN = 11;

void setup() {
    Serial.begin(115200);
    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);
}

void loop() {
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(4);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    const unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000UL);

    if (duration == 0) {
        Serial.println("No echo (object is farther than ~5 m or there is an interference)");
    } else {
        const float cm = duration * 0.0343f / 2.0f;
        Serial.print(cm, 1);
        Serial.println(" cm");
    }
    
    delay(200);
}
```

## RU

Данная библиотека написана для простого ознакомления с работой ультразвукового датчика расстояния HC-SR04.

#### Пины подключения для датчика HC-SR04

|Пин HC-SR04|Пин Arduino UNO|
|:-|:-|
|VCC|5V|
|Trig|D3|
|Echo|D2|
|GND|GND|

#### Быстрый старт

``` C++
const uint8_t TRIG_PIN = 12;
const uint8_t ECHO_PIN = 11;

void setup() {
    Serial.begin(115200);
    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);
}

void loop() {
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(4);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    const unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000UL);

    if (duration == 0) {
        Serial.println("Нет эха (объект дальше ~5 м или помеха)");
    } else {
        const float cm = duration * 0.0343f / 2.0f;
        Serial.print(cm, 1);
        Serial.println(" см");
    }
    
    delay(200);
}
```