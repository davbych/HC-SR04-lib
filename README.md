# HC-SR04

Данная библиотека написана для простого ознакомления с работой ультразвукового датчика расстояния HC-SR04. Для работы с библиотекой через PlatformIO - нужно скачанную библиотеку перенести по пути: `<Назв. проекта>/.pio/libdeps/uno/`

### Пины подключения для датчика HC-SR04

|Пин HC-SR04|Пин Arduino UNO|
|-----------|---------------|
|VCC        |5V             |
|Trig       |D12            |
|Echo       |D11            |
|GND        |GND            |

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

### Работа с библиотекой без скачивания
Есть способ работы с библиотекой, без её скачивания - указать ссылку на репозиторий в platformio.ini:

``` ini
# platform.ini

lib_deps =
    https://github.com/davbych/HC-SR04-lib
```

### Методы библиотеки

| Метод                                    | Описание                                                              |
|------------------------------------------|-----------------------------------------------------------------------|
| HC_SR04(trigPin, echoPin, maxCm = 400.0f)| Создаёт объект; пины настраиваются позже, в `begin()`                 |
| begin()                                  | Инициализация пинов. Вызывать один раз в `setup()`                    |
| measureDistanceCm()                      | Посылает ультразвуковой импульс, ждёт эхо, возвращает расстояние в см |
