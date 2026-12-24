#include "HC_SR04.h"

namespace hcsr04 {

  namespace {

    float soundSpeedCmPerUs(float celsius) {
        return (33130.0f + 60.6f * celsius) / 1000000.0f;
    }

  }
  
  HC_SR04::HC_SR04(uint8_t trigPin, uint8_t echoPin, float minCm, float maxCm)
      : _trigPin(trigPin),
        _echoPin(echoPin),
        _minCm(minCm),
        _maxCm(maxCm),
        _celsius(20.0f),
        _samples(1),
        _timeoutUs(30000UL),
        _cycleUs(30000UL),
        _begun(false),
        _state(State::IDLE),
        _status(Status::NOT_STARTED),
        _lastTrigUs(0),
        _stateUs(0),
        _echoRiseUs(0),
        _got(0),
        _attempts(0),
        _buf{0},
        _lastCm(0.0f),
        _medianUs(0) {
  }
  
  void HC_SR04::begin() {
      pinMode(_trigPin, OUTPUT);
      digitalWrite(_trigPin, LOW);
      pinMode(_echoPin, INPUT);
      _begun = true;
      _state = State::IDLE;
      _status = Status::NOT_READY;
  }
  
  void HC_SR04::setTemperature(float celsius) { _celsius = celsius; }
  
  void HC_SR04::setSamples(uint8_t n) {
      if (n == 0) {
          n = 1;
      }
      if (n > kMaxSamples) {
          n = kMaxSamples;
      }
      _samples = n;
  }
  
  void HC_SR04::setTimeoutMs(uint16_t ms) {
      _timeoutUs = static_cast<uint32_t>(ms) * 1000UL;
  }
  
  void HC_SR04::setCycleMs(uint16_t ms) {
      _cycleUs = static_cast<uint32_t>(ms) * 1000UL;
  }
  
  void HC_SR04::start() {
      if (!_begun || _state != State::IDLE) {
          return;
      }
  
      const uint32_t now = micros();
      if ((now - _lastTrigUs) < _cycleUs) {
          return;
      }
  
      _lastTrigUs = now;
      _got = 0;
      _attempts = 0;
      _status = Status::NOT_READY;
      _state = State::TRIG_SETUP;
      _stateUs = now;
  }
  
  bool HC_SR04::elapsed(uint32_t startedUs, uint32_t intervalUs) const {
      return (micros() - startedUs) >= intervalUs;
  }
  
  Status HC_SR04::update() {
      if (!_begun) {
          _status = Status::NOT_STARTED;
          return _status;
      }
  
      const uint32_t now = micros();
  
      switch (_state) {
          case State::IDLE:
              break;
  
          case State::TRIG_SETUP:
              if (elapsed(_stateUs, 4UL)) {
                  digitalWrite(_trigPin, HIGH);
                  _stateUs = now;
                  _state = State::TRIG_HIGH;
              }
              break;
  
          case State::TRIG_HIGH:
              if (elapsed(_stateUs, 10UL)) {
                  digitalWrite(_trigPin, LOW);
                  _stateUs = now;
                  _state = State::WAIT_RISE;
              }
              break;
  
          case State::WAIT_RISE:
              if (digitalRead(_echoPin) == HIGH) {
                  _echoRiseUs = now;
                  _state = State::WAIT_FALL;
              } else if (elapsed(_stateUs, _timeoutUs)) {
                  _status = Status::ECHO_TIMEOUT;
                  _state = State::PAUSE;
                  _stateUs = now;
              }
              break;
  
          case State::WAIT_FALL:
              if (digitalRead(_echoPin) == LOW) {
                  const float cm = static_cast<float>(now - _echoRiseUs) *
                                   soundSpeedCmPerUs(_celsius) * 0.5f;
                  if (cm >= _minCm && cm <= _maxCm) {
                      _buf[_got] = now - _echoRiseUs;
                      ++_got;
                  }
                  _state = State::PAUSE;
                  _stateUs = now;
              } else if (elapsed(_echoRiseUs, _timeoutUs)) {
                  _status = Status::ECHO_TIMEOUT;
                  _state = State::PAUSE;
                  _stateUs = now;
              }
              break;
  
          case State::PAUSE:
              if (elapsed(_stateUs, _cycleUs)) {
                  if (_got >= _samples) {
                      _lastCm = medianCm();
                      _status = Status::OK;
                      _state = State::IDLE;
                  } else if (++_attempts >= static_cast<uint8_t>(_samples + 3)) {
                      if (_status == Status::NOT_READY) {
                          _status = Status::OUT_OF_RANGE;
                      }
                      _state = State::IDLE;
                  } else {
                      _state = State::TRIG_SETUP;
                      _stateUs = micros();
                  }
              }
              break;
      }
  
      return _status;
  }
  
  float HC_SR04::medianCm() {
      uint32_t tmp[kMaxSamples];
      for (uint8_t i = 0; i < _got; ++i) {
          tmp[i] = _buf[i];
      }
  
      for (uint8_t i = 1; i < _got; ++i) {
          const uint32_t key = tmp[i];
          int8_t j = static_cast<int8_t>(i) - 1;
          while (j >= 0 && tmp[j] > key) {
              tmp[j + 1] = tmp[j];
              --j;
          }
          tmp[j + 1] = key;
      }
  
      if ((_got & 1u) != 0) {
          _medianUs = tmp[_got / 2];
      } else {
          _medianUs = (tmp[_got / 2 - 1] + tmp[_got / 2]) / 2UL;
      }
      return static_cast<float>(_medianUs) * soundSpeedCmPerUs(_celsius) * 0.5f;
  }
}
