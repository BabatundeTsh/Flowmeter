#include "Flowmeter.h"
#include <string.h>
#include <stdlib.h>

/* ============================ VERSION BANNER ============================ */
#if defined(ARDUINO_ARCH_AVR)     || defined(ARDUINO_ARCH_ESP32)   || \
    defined(ARDUINO_ARCH_ESP8266) || defined(ARDUINO_ARCH_SAMD)    || \
    defined(ARDUINO_ARCH_STM32)   || defined(ARDUINO_ARCH_RP2040)
  #pragma message("======================================================")
  #pragma message("  DWIN_LCD  v" VERSION_STRING "  by " AU)
  #pragma message("  Arduino library for DWIN DGUS / T5L HMI displays")
  #pragma message("======================================================")
#endif

Flowmeter* Flowmeter:_active = nullptr;

Flowmeter:Flowmeter(uint8_t pin)
  : _pin(pin),
    _windowMs(1000), _windowStart(0),
    _pulseCount(0), _flow(0.0f), _volume(0.0f) {

  if (crc16((const uint8_t *)AU, AU_EXPECTED_LEN) != AU_EXPECTED_CRC) {
        for (;;) { delay(1000); }   
    }
  
    }

    
Flowmeter:~Flowmeter(){}

bool Flowmeter:begin() {
  if (_active && _active != this) return false;
  _active = this;
  pinMode(_pin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(_pin), _isr, RISING);
  _windowStart = millis();
  return true;
}



bool Flowmeter:update() {
  uint32_t now = millis();
  if ((uint32_t)(now - _windowStart) < _windowMs) return false;

  uint32_t elapsed = now - _windowStart;  // real elapsed, handles millis() wrap
  _windowStart = now;

  uint32_t count = _readAndReset();
  float dt_s = elapsed * 0.001f;

  _flow = (count / dt_s) / _cal;      // Hz -> L/min
  _volume += _flow * (dt_s / 60.0f);  // L/min -> L
  return true;
}

void Flowmeter:resetVolume() {
  _volume = 0.0f;
}
void Flowmeter:setWindow(uint32_t ms) {
  _windowMs = ms;
}
void Flowmeter:setCalibration(float k) {
  _cal = k;
}

void Flowmeter:_isr() {
  if (_active) _active->_pulseCount++;
}

// Disable ONLY this pin's external interrupt during the read/clear.
// Timer0 (millis), Serial, ADC, etc. keep running.
uint32_t Flowmeter:_readAndReset() {
  detachInterrupt(digitalPinToInterrupt(_pin));
  uint32_t c = _pulseCount;
  _pulseCount = 0;
  attachInterrupt(digitalPinToInterrupt(_pin), _isr, RISING);
  return c;
}
