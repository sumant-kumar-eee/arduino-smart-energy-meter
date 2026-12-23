# Arduino Smart Energy Meter

An Arduino-based smart energy meter by **Sumant Kumar**, Electrical Engineer, that measures load voltage and current, calculates instantaneous power and accumulated energy (kWh), estimates electricity cost, and displays everything on a 16x2 LCD.

## Overview

Understanding where electricity is consumed is the first step to saving it. This project builds a low-cost energy meter using an ACS712 Hall-effect current sensor and an isolated voltage sensor module, similar in principle to the digital meters used in homes and facilities.

## Features

- RMS voltage measurement (isolated ZMPT101B-type sensor)
- RMS current measurement (ACS712, 30A version)
- Instantaneous power calculation (W)
- Accumulated energy in kWh
- Estimated electricity cost using a configurable tariff (Rs/kWh)
- 16x2 LCD display and Serial Monitor output

## Components

| Component | Purpose |
|---|---|
| Arduino Uno | Controller, ADC sampling and calculations |
| ACS712 current sensor (30A) | Load current measurement, 66 mV/A |
| ZMPT101B voltage sensor module | Isolated AC voltage measurement |
| 16x2 LCD | Displays V, A, W, kWh and cost |
| Potentiometer | LCD contrast |
| Connecting wires, load (lamp/fan) | Testing |

## How It Works

1. The ACS712 output is centred at 2.5V with no current; the sketch samples it for 200 ms, removes the DC offset, and computes RMS current.
2. The voltage sensor output is sampled for peak-to-peak value and converted to RMS voltage using a calibration factor (adjust `VOLTAGE_CALIBRATION` against a multimeter reading).
3. Power = Voltage x Current (power factor assumed approx. 1 for this estimate).
4. Energy is integrated over time: kWh += (Power in kW) x (elapsed hours).
5. Cost = Energy x tariff per kWh.

## Safety Warning

Mains voltage is dangerous. Always use an isolated voltage sensor (ZMPT101B or transformer-based) and proper insulation. Never connect mains directly to the Arduino or a breadboard without isolation. If you are not trained in electrical work, test with low-voltage AC from a step-down transformer first.

## Calibration

- Current: verify ACS712 sensitivity for your module version (5A = 185 mV/A, 20A = 100 mV/A, 30A = 66 mV/A).
- Voltage: compare LCD reading with a multimeter and adjust `VOLTAGE_CALIBRATION`.
- Tariff: set `TARIFF_PER_KWH` to your local electricity rate.

## Future Scope

- Power factor measurement using zero-crossing detection
- ESP8266/ESP32 Wi-Fi dashboard and mobile app monitoring
- EEPROM/SD card data logging for daily consumption history
- Overload alert and automatic load cut-off using a relay
- Prepaid metering with balance deduction

## About the Author

**Sumant Kumar** — Electrical Engineer, Bihar, India. See also my [Arduino Underground Cable Fault Locator](https://github.com/sumant-kumar-eee/arduino-underground-cable-fault-locator) and [Electrical Maintenance Toolkit](https://github.com/sumant-kumar-eee/electrical-maintenance-toolkit).

- GitHub: https://github.com/sumant-kumar-eee
- LinkedIn: https://www.linkedin.com/in/sumant-kumar-8698633a0/

## License

Open source under the [MIT License](LICENSE).
