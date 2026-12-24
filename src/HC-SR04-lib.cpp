#include "HC-SR04-lib.h"

namespace hcsr04 {

  HC_SR04::HC_SR04(uint8_t _trigPin, uint8_t _echoPin, float _maxCm) : trigPin(_trigPin), echoPin(_echoPin), maxCm(_maxCm), begun(false) {}
  
  void HC_SR04::begin() {
      pinMode(trigPin, OUTPUT);
      digitalWrite(trigPin, LOW);
      pinMode(echoPin, INPUT);
      begun = true;
  }
  
  float HC_SR04::measureDistanceCm() {
      if (!begun) {
          return -1.0f;  // забыли begin() - ошибка через возвращаемое значение
      }
  
      // 1. Посылка: импульс 10 мкс на TRIG (пауза 2 мкс перед ним — по даташиту)
      digitalWrite(trigPin, LOW);
      const uint32_t t0 = micros();
      while ((micros() - t0) < 4) {}
      digitalWrite(trigPin, HIGH);
      while ((micros() - t0) < 16) {}
      digitalWrite(trigPin, LOW);
  
      // 2. Скорость звука: 343 м/с = 0.0343 см/мкс
      const float speedCmPerUs = 0.0343f;
  
      // 3. Таймаут: столько мкс летит звук до maxCm и обратно, +25% запаса
      const uint32_t timeoutUs = static_cast<uint32_t>(2.5f * maxCm / speedCmPerUs);
  
      // 4. Ждём эхо: pulseIn вернёт длительность импульса ECHO в мкс (или 0 при таймауте)
      const uint32_t durationUs = pulseIn(echoPin, HIGH, timeoutUs);
  
      // 5. Пересчёт в см: звук ходил туда и обратно, поэтому половина
      const float cm = static_cast<float>(durationUs) * 0.5f * speedCmPerUs;
  
      // 6. Ошибки — через возвращаемое значение
      if (durationUs == 0 || cm > maxCm) {
          return -1.0f;
      }
      return cm;
  }

}
