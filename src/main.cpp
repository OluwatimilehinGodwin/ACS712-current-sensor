#include "ACS712.h"

// ESP32: ADC resolution = 4095, Reference Voltage = 3.3V
// Using ACS712-30A version (sensitivity = 66 mV/A)
ACS712 ACS(25, 3.3, 4095, 66); // Pin 25 used for example

void setup() {
  Serial.begin(115200);
  while (!Serial);
  Serial.println(__FILE__);
  Serial.print("ACS712_LIB_VERSION: ");
  Serial.println(ACS712_LIB_VERSION);
  delay(3000);

  ACS.autoMidPoint();  // Auto-calibrate
  Serial.print("MidPoint: ");
  Serial.println(ACS.getMidPoint());
  Serial.print("Noise mV: ");
  Serial.println(ACS.getNoisemV());
}

void loop() {
  float average = 0;
  uint32_t start = millis();
  for (int i = 0; i < 100; i++) {
    average += ACS.mA_AC();
  }
  float mA = average / 100.0;
  uint32_t duration = millis() - start;
  Serial.print("Time: ");
  Serial.print(duration);
  Serial.print(" ms  |  Current: ");
  Serial.print(mA / 1000.0, 3); // Convert mA to A for readability
  Serial.println(" A");

  delay(1000);
}
