#pragma once

#include <Arduino.h>

namespace hcsr04 {

    class HC_SR04 {
    public:
        // Пины обязательны, максимальная дистанция — по желанию (по умолчанию 400 см)
        HC_SR04(uint8_t trigPin, uint8_t echoPin, float maxCm = 400.0f);
    
        void begin(); // настройка пинов, один раз в setup()
        float measureDistanceCm(); // измерение; при ошибке вернёт -1.0
    
    private:
        uint8_t _trigPin;
        uint8_t _echoPin;
        float   _maxCm;
        bool    _begun;
    };

}
