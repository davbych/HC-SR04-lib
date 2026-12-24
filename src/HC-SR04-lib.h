#pragma once

#include <Arduino.h>

namespace hcsr04 {

    enum class Status : uint8_t {
        OK = 0, // измерение завершено, distanceCm() валиден
        NOT_READY, // измерение не запущено или ещё идёт
        NOT_STARTED, // begin() не вызван
        ECHO_TIMEOUT, // эхо не вернулось за отведённое время
        OUT_OF_RANGE // эхо есть, но расстояние вне заданного диапазона
    };
    
    class HC_SR04 {
    public:
        static constexpr uint8_t kMaxSamples = 5; // предел медианного фильтра
    
        // Настройки передаются снаружи; оборудование не трогаем до begin()
        HC_SR04(uint8_t trigPin, uint8_t echoPin,
                float minCm = 2.0f, float maxCm = 400.0f);
    
        void begin(); // инициализация оборудования
    
        void setTemperature(float celsius); // °C, компенсация скорости звука
        void setSamples(uint8_t n); // 1..kMaxSamples, медиана
        void setTimeoutMs(uint16_t ms); // макс. ожидание эха (по умолчанию 30)
        void setCycleMs(uint16_t ms); // пауза между посылками (по умолчанию 30)
    
        void start(); // запустить новое измерение (не ждёт окончания)
        Status update(); // продвинуть автомат, вернуть управление немедленно
        Status status() const;
        bool ready() const; // true, когда distanceCm() валиден
        float distanceCm() const; // валидно после ready() == true
        uint32_t echoUs() const; // медианная длительность эха (отладка)
    
    private:
        enum class State : uint8_t {
            IDLE, TRIG_SETUP, TRIG_HIGH, WAIT_RISE, WAIT_FALL, PAUSE
        };
    
        bool elapsed(uint32_t startedUs, uint32_t intervalUs) const;
        float medianCm();
    
        uint8_t  _trigPin;
        uint8_t  _echoPin;
        float    _minCm;
        float    _maxCm;
        float    _celsius;
        uint8_t  _samples;
        uint32_t _timeoutUs;
        uint32_t _cycleUs;
    
        bool     _begun;
        State    _state;
        Status   _status;
        uint32_t _lastTrigUs;
        uint32_t _stateUs;
        uint32_t _echoRiseUs;
        uint8_t  _got;
        uint8_t  _attempts;
        uint32_t _buf[kMaxSamples];
        float    _lastCm;
        uint32_t _medianUs;
    };
}
