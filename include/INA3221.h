#pragma once

#include <Arduino.h>
#include <Wire.h>

class INA3221 {
 public:
  static constexpr uint8_t DEFAULT_ADDRESS = 0x40;
  static constexpr uint16_t CONTINUOUS_ALL_CHANNELS_CONFIG = 0x7127;

  INA3221(TwoWire& wire, uint8_t address) : wire_(wire), address_(address) {}

  bool probe(uint8_t& errorCode) {
    wire_.beginTransmission(address_);
    errorCode = wire_.endTransmission();
    return errorCode == 0;
  }

  bool configure(uint8_t& errorCode) {
    if (!writeRegister(0x00, CONTINUOUS_ALL_CHANNELS_CONFIG, errorCode)) {
      return false;
    }
    uint16_t readback = 0;
    if (!readRegister(0x00, readback, errorCode)) return false;
    if (readback != CONTINUOUS_ALL_CHANNELS_CONFIG) {
      errorCode = 0xFF;  // Register responded, but configuration did not stick.
      return false;
    }
    return true;
  }

  bool readBusVoltage(uint8_t channel, float& voltageV,
                      uint8_t& errorCode) {
    if (channel < 1 || channel > 3) {
      errorCode = 0xFD;
      return false;
    }
    const uint8_t reg = static_cast<uint8_t>(0x02 + (channel - 1) * 2);
    uint16_t raw = 0;
    errorCode = 0;
    if (!readRegister(reg, raw, errorCode)) return false;

    const uint16_t counts = raw >> 3;
    const float voltage = counts * 0.008f;
    if (!isfinite(voltage) || voltage < 0.0f || voltage > 65.528f) return false;
    voltageV = voltage;
    return true;
  }

 private:
  bool writeRegister(uint8_t reg, uint16_t value, uint8_t& errorCode) {
    wire_.beginTransmission(address_);
    wire_.write(reg);
    wire_.write(static_cast<uint8_t>(value >> 8));
    wire_.write(static_cast<uint8_t>(value & 0xFF));
    errorCode = wire_.endTransmission();
    return errorCode == 0;
  }

  bool readRegister(uint8_t reg, uint16_t& value, uint8_t& errorCode) {
    wire_.beginTransmission(address_);
    wire_.write(reg);
    // INA3221 keeps the register pointer across STOP, avoiding ESP32-C3
    // Wire's failing i2cWriteReadNonStop path on this board/core combination.
    errorCode = wire_.endTransmission(true);
    if (errorCode != 0) return false;
    if (wire_.requestFrom(address_, static_cast<uint8_t>(2)) != 2) {
      while (wire_.available()) wire_.read();
      errorCode = 0xFE;  // Address phase succeeded, but two bytes were not returned.
      return false;
    }
    const int high = wire_.read();
    const int low = wire_.read();
    if (high < 0 || low < 0) {
      errorCode = 0xFE;
      return false;
    }
    value = (static_cast<uint16_t>(high) << 8) | static_cast<uint16_t>(low);
    return true;
  }

  TwoWire& wire_;
  uint8_t address_;
};
