# HC-SR04

Данная библиотека написана для простого ознакомления с работой ультразвукового датчика расстояния HC-SR04.

### Пины подключения для датчика HC-SR04

|Пин HC-SR04|Пин Arduino UNO|
|-----------|---------------|
|VCC        |5V             |
|Trig       |D12            |
|Echo       |D11            |
|GND        |GND            |

### Работа с библиотекой без скачивания
Есть способ работы с библиотекой, без её скачивания - указать ссылку на репозиторий в platformio.ini:

``` ini
# platform.ini

lib_deps =
    https://github.com/davbych/HC-SR04-lib
```

### Быстрый старт (без библиотеки)

``` C++
// main.cpp

const uint8_t TRIG_PIN = 12; // D12 для пина триггера
const uint8_t ECHO_PIN = 11; // D11 для пина эха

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

### Как пользоваться библиотекой (методы)

| Метод                      | Описание                                                                  |
|----------------------------|---------------------------------------------------------------------------|
| HC_SR04(trig, echo)        | Конструктор: задаёт пины TRIG и ECHO                                      |
| HC_SR04(trig, echo, maxCm) | Конструктор с заданным рабочим диапазоном, см (по умолчанию максимум 400) |
| begin()                    | Инициализация пинов. Вызывать один раз в `setup()`                        |
| measureDistanceCm()        | Запускает новое измерение (не ждёт его окончания)                         |
