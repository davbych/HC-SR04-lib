# HC-SR04

| Documentation [English](README.md) | Документация [Russian](README.RU.md) |
|------------------------------------|--------------------------------------|

This library is written for a simple introduction to the operation of the HC‑SR04 ultrasonic distance sensor.

### Connection pins for the HC-SR04 sensor

|HC-SR04 pin|Arduino UNO pin|
|:-|:-|
|VCC|5V|
|Trig|D12|
|Echo|D11|
|GND|GND|

### Working with the library without downloading it
There is a way to work with the library without downloading it — specify the repository link in platformio.ini:

``` ini
# platform.ini

lib_deps =
    https://github.com/davbych/HC-SR04-lib
```

### Quick start (without library)

``` C++
// main.cpp

const uint8_t TRIG_PIN = 12; // D12 for the trigger pin
const uint8_t ECHO_PIN = 11; // D11 for the echo pin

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
