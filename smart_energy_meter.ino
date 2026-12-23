/*
 * Arduino Smart Energy Meter
 * Author: Sumant Kumar (https://github.com/sumant-kumar-eee)
 * License: MIT
 *
 * Measures load voltage and current, calculates instantaneous
 * power and accumulated energy (kWh), and displays them on a
 * 16x2 LCD. Also estimates the electricity cost.
 *
 * Hardware:
 * - Arduino Uno
 * - ACS712 current sensor module (30A version, 66 mV/A) on A0
 * - Voltage sensor module (ZMPT101B or resistor divider with
 *   isolation transformer) on A1
 * - 16x2 LCD (RS=12, E=11, D4=5, D5=4, D6=3, D7=2)
 *
 * WARNING: Mains voltage is dangerous. Use proper isolation
 * (ZMPT101B / transformer) and never connect mains directly to
 * the Arduino. This project is for learning with safe isolation.
 */

#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const int CURRENT_PIN = A0;
const int VOLTAGE_PIN = A1;
const float ACS712_SENSITIVITY = 0.066;  // V/A for 30A module
const float ADC_REF = 5.0;
const float VOLTAGE_CALIBRATION = 460.0; // calibrate with a multimeter
const float TARIFF_PER_KWH = 7.0;        // Rs per unit, adjust locally

float energyKwh = 0.0;
unsigned long lastMillis = 0;

// RMS current from ACS712: sample over one second, remove DC offset
float readCurrentRMS() {
  long sumSquares = 0;
  int samples = 0;
  unsigned long start = millis();
  while (millis() - start < 200) {
    int raw = analogRead(CURRENT_PIN);
    float voltage = raw * ADC_REF / 1023.0;
    float current = (voltage - ADC_REF / 2.0) / ACS712_SENSITIVITY;
    sumSquares += (long)(current * current * 1000);
    samples++;
  }
  float meanSquare = (float)sumSquares / samples / 1000.0;
  return sqrt(meanSquare);
}

// RMS voltage from isolated voltage sensor module
float readVoltageRMS() {
  int maxVal = 0, minVal = 1023;
  unsigned long start = millis();
  while (millis() - start < 200) {
    int raw = analogRead(VOLTAGE_PIN);
    if (raw > maxVal) maxVal = raw;
    if (raw < minVal) minVal = raw;
  }
  float peakToPeak = (maxVal - minVal) * ADC_REF / 1023.0;
  float rmsSensor = peakToPeak / (2.0 * sqrt(2.0));
  return rmsSensor * VOLTAGE_CALIBRATION;
}

void setup() {
  lcd.begin(16, 2);
  Serial.begin(9600);
  lcd.print("Smart Energy");
  lcd.setCursor(0, 1);
  lcd.print("Meter Ready");
  delay(1500);
  lcd.clear();
  lastMillis = millis();
}

void loop() {
  float voltage = readVoltageRMS();
  float current = readCurrentRMS();
  if (current < 0.05) current = 0;  // ignore sensor noise
  float powerW = voltage * current;  // assume PF approx 1 for estimate

  unsigned long now = millis();
  float hours = (now - lastMillis) / 3600000.0;
  lastMillis = now;
  energyKwh += (powerW / 1000.0) * hours;
  float cost = energyKwh * TARIFF_PER_KWH;

  lcd.setCursor(0, 0);
  lcd.print(voltage, 0);
  lcd.print("V ");
  lcd.print(current, 2);
  lcd.print("A ");
  lcd.print(powerW, 0);
  lcd.print("W  ");
  lcd.setCursor(0, 1);
  lcd.print(energyKwh, 3);
  lcd.print("kWh Rs");
  lcd.print(cost, 1);
  lcd.print("   ");

  Serial.print("V="); Serial.print(voltage, 1);
  Serial.print(" I="); Serial.print(current, 2);
  Serial.print(" P="); Serial.print(powerW, 1);
  Serial.print("W E="); Serial.print(energyKwh, 4);
  Serial.println("kWh");
  delay(500);
}
