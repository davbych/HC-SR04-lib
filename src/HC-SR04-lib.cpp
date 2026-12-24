#include "HC_SR04.h"

namespace hcsr04 {

  HC_SR04::HC_SR04(uint8_t trigPin, uint8_t echoPin, float maxCm)
      : _trigPin(trigPin),
        _echoPin(echoPin),
        _maxCm(maxCm),
        _begun(false) {
  }
  
  void HC_SR04::begin() {
      pinMode(_trigPin, OUTPUT);
      digitalWrite(_trigPin, LOW);
      pinMode(_echoPin, INPUT);
      _begun = true;
  }
  
  float HC_SR04::measureDistanceCm() {
      if (!_begun) {
          return -1.0f;  // забыли begin() - ошибка через возвращаемое значение
      }
  
      // 1. Посылка: импульс 10 мкс на TRIG (пауза 2 мкс перед ним — по даташиту)
      digitalWrite(_trigPin, LOW);
      delayMicroseconds(2);
      digitalWrite(_trigPin, HIGH);
      delayMicroseconds(10);
      digitalWrite(_trigPin, LOW);
  
      // 2. Скорость звука: 343 м/с = 0.0343 см/мкс
      const float speedCmPerUs = 0.0343f;
  
      // 3. Таймаут: столько мкс летит звук до maxCm и обратно, +25% запаса
      const uint32_t timeoutUs = static_cast<uint32_t>(2.5f * _maxCm / speedCmPerUs);
  
      // 4. Ждём эхо: pulseIn вернёт длительность импульса ECHO в мкс (или 0 при таймауте)
      const uint32_t durationUs = pulseIn(_echoPin, HIGH, timeoutUs);
  
      // 5. Пересчёт в см: звук ходил туда и обратно, поэтому половина
      const float cm = static_cast<float>(durationUs) * 0.5f * speedCmPerUs;
  
      // 6. Ошибки — через возвращаемое значение
      if (durationUs == 0 || cm > _maxCm) {
          return -1.0f;
      }
      return cm;
  }

}
