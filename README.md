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

### How to use the library (methods)

| Method                            | Description                                                                              |
|-----------------------------------|------------------------------------------------------------------------------------------|
| HC_SR04(trig, echo)               | Constructor: sets the TRIG and ECHO pins                                                 |
| HC_SR04(trig, echo, minCm, maxCm) | Constructor with a specified working range, cm (default: 2–400)                          |
| begin()                           | Pin initialization. Call once in `setup()`                                               |
| start()                           | Starts a new measurement (does not wait for it to end)                                   |
| update()                          | Advances the sensor’s automaton. Call from `loop()` on each pass. Returns `Status`       |
| status()                          | Current measurement status                                                               |
| ready()                           | `true` when the measurement is completed successfully and `distanceCm()` is valid        |
| distanceCm()                      | The distance in centimeters (read after `ready()`)                                       |
| echoUs()                          | Median echo pulse duration, msec — for debugging                                         |
| setTemperature(t)                 | Air temperature, °C — specifies the speed of sound (default is 20 °C)                    |
| setSamples(n)                     | The number of measurements per measurement, 1–5; the result is the median (default is 1) |
| setTimeoutMs(ms)                  | Echo timeout (default 30 ms)                                                             |
| setCycleMs(ms)                    | Pause between packets (default: 30 ms)                                                   |

Statuses (`status()`): 
- `OK` — The measurement is complete; 
- `NOT_READY` — The measurement is underway;
- `NOT_STARTED` — not caused `begin()`; 
- `ECHO_TIMEOUT` — There is no echo (the object is beyond the range or outside the beam); 
- `OUT_OF_RANGE` — result outside `minCm..maxCm`.
