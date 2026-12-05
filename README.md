
<div align="center">
 
# Flowmeter

**Arduino library for hall-effect / pulse-output liquid flow sensors.**

[![Version](https://img.shields.io/badge/version-1.0.0-blue.svg)](https://github.com/your-username/DWIN_LCD)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Author](https://img.shields.io/badge/author-Babatunde%20Tsh-purple.svg)](https://github.com/your-username)
[![Arduino](https://img.shields.io/badge/Arduino-MEGA%20%7C%20ESP32%20%7C%20STM32%20%7C%20RP2040-teal.svg)](https://www.arduino.cc)
[![Examples](https://img.shields.io/badge/examples-1-brightgreen.svg)](#-examples)

</div>

## Author

**Babatunde Tsh**

- 📧 Email: Babatunadg@gmail.com
- 🔗 GitHub: [BabatundeTsh](https://github.com/BabatundeTsh)
- 📦 Repository: [HydrostaticLevel](https://github.com/BabatundeTsh/Flowmeter)

---

## Features

- Non-blocking measurement (uses millis(), no delay())
- Reports flow rate (L/min) and accumulated volume (L)
- Only masks the sensor pin's own external interrupt when reading the
  shared counter — millis(), Serial, ADC, etc. keep running
- Configurable calibration and measurement window at runtime

## Installation

Arduino IDE → **Sketch → Include Library → Manage Libraries…** →
search **Flowmeter** → Install.
Or download the repo and use **Sketch → Include Library → Add .ZIP Library…**

## Quick start
```
#include <Flowmeter.h>
Flowmeter flow(2, 7.5f);   // pin 2, 7.5 pulses/sec per L/min

void setup() { 
Serial.begin(9600);
flow.begin();
}

void loop() {
 if (flow.update()) {
    Serial.print(flow.flow(),   2);
    Serial.print(" L/min  ");
    Serial.print(flow.volume(), 3);
    Serial.println(" L");
 }

}

```
## API

| Method | Description |
|---|---|
| Flowmeter(pin, pulsesPerLpm) | Construct. pulsesPerLpm is your sensor's K-factor. |
| bool begin() | Attach the ISR. Returns false if another instance already owns it. |
| bool update() | Call in loop(). Returns true when a new reading is ready. |
| float flow() | Last measured flow, L/min. |
| float volume() | Accumulated volume, L. |
| void resetVolume() | Zero the volume accumulator. |
| void setWindow(ms) | Measurement window (default 1000 ms). Longer = smoother. |
| void setCalibration(k) | Change K-factor at runtime. |

## Calibration

Common K-factors (pulses per litre, at 1 L/min ≈ K/60 pulses/sec):

| Sensor | K (pulses/L) | `pulsesPerLpm` (= K/60) |
|---|---|---|
| YF-S201 | 450 | 7.5 |
| YF-S401 | 5880 | 98.0 |
| YF-B1   | 660 | 11.0 |
| FS400A  | 450 | 7.5 |

If your sensor datasheet gives **pulses per litre** (K), pass `K / 60.0f`.

MIT License

Copyright (c) 2026 Babatunde

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
