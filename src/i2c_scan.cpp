#if defined(I2C_SCAN_FIRMWARE)

#include <Arduino.h>
#include <Wire.h>

constexpr uint8_t SDA_PIN = 0;
constexpr uint8_t SCL_PIN = 1;
constexpr uint8_t INA3221_ADDRESS = 0x40;
constexpr uint16_t INA3221_CONFIG = 0x7127;

bool readRegister(uint8_t address, uint8_t reg, uint16_t& value,
                  uint8_t& errorCode) {
  Wire.beginTransmission(address);
  Wire.write(reg);
  errorCode = Wire.endTransmission(true);
  if (errorCode != 0) return false;

  if (Wire.requestFrom(address, static_cast<uint8_t>(2)) != 2) {
    while (Wire.available()) Wire.read();
    errorCode = 0xFE;
    return false;
  }

  const int high = Wire.read();
  const int low = Wire.read();
  if (high < 0 || low < 0) {
    errorCode = 0xFE;
    return false;
  }

  value = (static_cast<uint16_t>(high) << 8) | static_cast<uint16_t>(low);
  return true;
}

void scanBus() {
  Serial.printf("\nI2C scan: SDA=GPIO%u level=%u, SCL=GPIO%u level=%u\n",
                SDA_PIN, digitalRead(SDA_PIN), SCL_PIN, digitalRead(SCL_PIN));
  uint8_t found = 0;
  bool inaFound = false;
  for (uint8_t address = 0x03; address <= 0x77; ++address) {
    Wire.beginTransmission(address);
    const uint8_t errorCode = Wire.endTransmission();
    if (errorCode == 0) {
      Serial.printf("I2C device ACK at 0x%02X%s\n", address,
                    address == INA3221_ADDRESS ? " (INA3221 expected)" : "");
      ++found;
      if (address == INA3221_ADDRESS) inaFound = true;
    }
  }

  if (found == 0) {
    Serial.println("No I2C devices found on GPIO0/ GPIO1.");
    return;
  }
  if (!inaFound) {
    Serial.println("Address 0x40 did not ACK; skipping INA3221 register checks.");
    return;
  }

  uint16_t registerValue = 0;
  uint8_t errorCode = 0;
  Wire.beginTransmission(INA3221_ADDRESS);
  Wire.write(0x00);
  Wire.write(static_cast<uint8_t>(INA3221_CONFIG >> 8));
  Wire.write(static_cast<uint8_t>(INA3221_CONFIG & 0xFF));
  errorCode = Wire.endTransmission();
  if (errorCode != 0) {
    Serial.printf("INA3221 config write failed (Wire error %u)\n", errorCode);
    return;
  }
  Serial.println("INA3221 config 0x7127 write ACK");

  if (!readRegister(INA3221_ADDRESS, 0x00, registerValue, errorCode)) {
    Serial.printf("INA3221 config read failed (Wire error %u)\n", errorCode);
    return;
  }
  Serial.printf("INA3221 config readback: 0x%04X%s\n", registerValue,
                registerValue == INA3221_CONFIG ? " (OK)" : " (mismatch)");
  delay(100);  // Даємо першим результатам безперервного вимірювання стабілізуватися.

  for (uint8_t channel = 1; channel <= 3; ++channel) {
    const uint8_t reg = static_cast<uint8_t>(0x02 + (channel - 1) * 2);
    if (!readRegister(INA3221_ADDRESS, reg, registerValue, errorCode)) {
      Serial.printf("CH%u register 0x%02X read failed (Wire error %u)\n",
                    channel, reg, errorCode);
      continue;
    }
    const float voltage = (registerValue >> 3) * 0.008f;
    Serial.printf("CH%u raw=0x%04X voltage=%.3f V\n", channel,
                  registerValue, voltage);
  }
}

void setup() {
  Serial.begin(115200);
  delay(1200);
  Serial.println("ESP32-C3 INA3221 I2C diagnostic");
  Serial.printf("Using SDA=GPIO%u, SCL=GPIO%u, expected address=0x%02X\n",
                SDA_PIN, SCL_PIN, INA3221_ADDRESS);
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(50000);
  Wire.setTimeOut(50);
}

void loop() {
  scanBus();
  delay(3000);
}

#endif
