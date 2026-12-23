
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Update.h>
#include <Preferences.h>
#include <Wire.h>
#include <math.h>
#include <stdlib.h>
#include "INA3221.h"
#include "WebPages.h"
#include "box3_secrets.h"

// Налаштування підключення до Wi-Fi та Авторизація вебпанелі в файлі "box3_secrets.h"

// Налаштування
#define MOSFET_PIN 10

// Для I2C INA3221 використовуються GPIO, які раніше були задіяні входами АЦП.
constexpr uint8_t INA3221_SDA_PIN = 0;
constexpr uint8_t INA3221_SCL_PIN = 1;
constexpr uint8_t INA3221_I2C_ADDRESS = 0x40;
constexpr uint32_t INA3221_POLL_INTERVAL_MS = 750;
constexpr uint32_t INA3221_RETRY_INTERVAL_MS = 2000;
constexpr float BATTERY_CHARGE_START_V = 13.2f;
constexpr float BATTERY_CHARGE_STOP_V = 14.2f;
constexpr float CHARGER_MAINS_PRESENT_THRESHOLD_V = 12.0f;
constexpr float DEFAULT_CHARGER_DISPLAY_THRESHOLD_V = CHARGER_MAINS_PRESENT_THRESHOLD_V;
constexpr uint32_t CHARGER_PRESENCE_CONFIRM_MS = 3000;
constexpr uint32_t BATTERY_START_CONFIRM_MS = 30000;
constexpr uint32_t BATTERY_STOP_CONFIRM_MS = 5000;
constexpr uint32_t LONG_OUTAGE_THRESHOLD_MS = 20UL * 60UL * 1000UL;
constexpr uint32_t OUTAGE_CHECKPOINT_INTERVAL_MS = 10000;
constexpr uint32_t CHARGING_READING_MAX_AGE_MS = 2000;
constexpr uint32_t RGB_BREATH_CYCLE_MS = 3000;
constexpr uint32_t RGB_BREATH_UPDATE_MS = 20;
constexpr float BATTERY_MIN_VALID_V = 8.0f;
constexpr float BATTERY_MAX_VALID_V = 16.5f;
constexpr float INA_CHANNEL_MAX_VALID_V = 30.0f;
uint8_t rgbRedPin = 4;
uint8_t rgbGreenPin = 6;
uint8_t rgbBluePin = 7;
constexpr uint8_t RGB_PIN_CANDIDATES[] = {4, 5, 6, 7};

float chargerPresentThresholdV = DEFAULT_CHARGER_DISPLAY_THRESHOLD_V;
String dashboardDesign = "technical";

enum GridPresence : uint8_t { GRID_UNKNOWN, GRID_ABSENT, GRID_PRESENT };
enum ChargingState : uint8_t {
  CHARGE_WAITING,
  CHARGE_NORMAL,
  CHARGE_FORCE,
  CHARGE_COMPLETE,
  CHARGE_ERROR,
  CHARGE_MANUAL
};

GridPresence chargerGridPresence = GRID_UNKNOWN;
ChargingState chargingState = CHARGE_WAITING;
bool gridCandidateActive = false;
bool gridCandidatePresent = false;
uint32_t gridCandidateSinceMs = 0;
bool outageTimerActive = false;
uint32_t outageAccumulatedMs = 0;
uint32_t outageSegmentStartMs = 0;
uint32_t lastOutageCheckpointMs = 0;
bool persistedOutageActive = false;
uint32_t persistedOutageElapsedMs = 0;
bool forceRechargePending = false;
bool normalChargeRequested = false;
bool manualOverrideActive = false;
bool manualMosfetRequested = false;
bool lowBatteryTimerActive = false;
uint32_t lowBatterySinceMs = 0;
bool highBatteryTimerActive = false;
uint32_t highBatterySinceMs = 0;
String lastChargeReason = "Startup safety state: GPIO10 LOW";

struct VoltageReading {
  float voltageV = NAN;
  bool valid = false;
  bool sampled = false;
  uint32_t measuredAtMs = 0;
};

VoltageReading batteryReading;
VoltageReading busReading;
VoltageReading chargerReading;

uint32_t lastInaPollMs = 0;
uint32_t lastInaRetryMs = 0;
bool inaAvailable = false;
bool inaI2cError = false;
INA3221 ina3221(Wire, INA3221_I2C_ADDRESS);
Preferences preferences;
bool otaInProgress = false;
constexpr char FIRMWARE_VERSION[] = "dev";

enum DeviceStatus : uint8_t {
  STATUS_INITIALIZING,
  STATUS_MONITORING_ONLY,
  STATUS_WARNING,
  STATUS_ERROR,
  STATUS_WIFI_DISCONNECTED,
  STATUS_OTA_UPDATE
};

uint32_t rgbInitializing = 0x4A8CFF;
uint32_t rgbMonitoring = 0x38D9C2;
uint32_t rgbWarning = 0xF1BB65;
uint32_t rgbError = 0xFF5E6C;
uint32_t rgbWifiDisconnected = 0xA783FF;
uint32_t rgbOtaUpdate = 0x68B5FF;
bool rgbCommonAnode = true;
DeviceStatus activeDeviceStatus = STATUS_INITIALIZING;
bool rgbBreathingActive = false;
uint32_t lastRgbBreathUpdateMs = 0;

WebServer server(80);

bool checkAuth() {
  if (server.authenticate(WEB_USER, WEB_PASSWORD)) {
    return true;
  }

  server.requestAuthentication();
  return false;
}

bool parsePositiveNumber(const String& text, float& value) {
  if (text.length() == 0) {
    value = NAN;
    return true;
  }

  char* end = nullptr;
  const float parsed = strtof(text.c_str(), &end);
  if (end == text.c_str() || *end != '\0' || !isfinite(parsed) ||
      parsed <= 0.0f || parsed > 1000000.0f) {
    return false;
  }

  value = parsed;
  return true;
}

void loadPersistentSettings() {
  preferences.begin("ups", true);
  chargerPresentThresholdV = preferences.isKey("chargerThreshold")
      ? preferences.getFloat("chargerThreshold", DEFAULT_CHARGER_DISPLAY_THRESHOLD_V)
      : DEFAULT_CHARGER_DISPLAY_THRESHOLD_V;
  forceRechargePending = preferences.isKey("forcePending")
      ? preferences.getBool("forcePending", false) : false;
  normalChargeRequested = preferences.isKey("normalCharge")
      ? preferences.getBool("normalCharge", false) : false;
  persistedOutageActive = preferences.isKey("outageActive")
      ? preferences.getBool("outageActive", false) : false;
  persistedOutageElapsedMs = preferences.isKey("outageElapsedMs")
      ? preferences.getULong("outageElapsedMs", 0) : 0;
  preferences.end();

  if (persistedOutageActive) {
    outageTimerActive = true;
    outageAccumulatedMs = persistedOutageElapsedMs;
    outageSegmentStartMs = millis();
    lastOutageCheckpointMs = outageSegmentStartMs;
  }

  if (!isfinite(chargerPresentThresholdV) || chargerPresentThresholdV <= 0.0f) {
    chargerPresentThresholdV = DEFAULT_CHARGER_DISPLAY_THRESHOLD_V;
  }
}

void saveBooleanSetting(const char* key, bool value) {
  preferences.begin("ups", false);
  preferences.putBool(key, value);
  preferences.end();
}

void setForceRechargePending(bool pending) {
  if (forceRechargePending == pending) return;
  forceRechargePending = pending;
  saveBooleanSetting("forcePending", pending);
}

void setNormalChargeRequested(bool requested) {
  if (normalChargeRequested == requested) return;
  normalChargeRequested = requested;
  saveBooleanSetting("normalCharge", requested);
}

void loadRgbColors() {
  preferences.begin("ups", true);
  rgbInitializing = preferences.getUInt("rgbInit", rgbInitializing);
  rgbMonitoring = preferences.getUInt("rgbMonitor", rgbMonitoring);
  rgbWarning = preferences.getUInt("rgbWarning", rgbWarning);
  rgbError = preferences.getUInt("rgbError", rgbError);
  rgbWifiDisconnected = preferences.getUInt("rgbWifiLost", rgbWifiDisconnected);
  rgbOtaUpdate = preferences.getUInt("rgbOta", rgbOtaUpdate);
  rgbCommonAnode = preferences.getBool("rgbAnode", true);
  rgbRedPin = preferences.getUChar("rgbPinR", 4);
  rgbGreenPin = preferences.getUChar("rgbPinG", 6);
  rgbBluePin = preferences.getUChar("rgbPinB", 7);
  preferences.end();

  const bool pinsAllowed =
      (rgbRedPin == 4 || rgbRedPin == 5 || rgbRedPin == 6 || rgbRedPin == 7) &&
      (rgbGreenPin == 4 || rgbGreenPin == 5 || rgbGreenPin == 6 || rgbGreenPin == 7) &&
      (rgbBluePin == 4 || rgbBluePin == 5 || rgbBluePin == 6 || rgbBluePin == 7) &&
      rgbRedPin != rgbGreenPin && rgbRedPin != rgbBluePin &&
      rgbGreenPin != rgbBluePin;
  if (!pinsAllowed) {
    rgbRedPin = 4;
    rgbGreenPin = 6;
    rgbBluePin = 7;
  }
}

String jsonQuoted(const String& value);

bool parseRgbColor(const String& text, uint32_t& color) {
  if (text.length() != 7 || text[0] != '#') return false;
  uint32_t parsed = 0;
  for (uint8_t i = 1; i < 7; ++i) {
    const char ch = text[i];
    uint8_t digit;
    if (ch >= '0' && ch <= '9') digit = ch - '0';
    else if (ch >= 'a' && ch <= 'f') digit = ch - 'a' + 10;
    else if (ch >= 'A' && ch <= 'F') digit = ch - 'A' + 10;
    else return false;
    parsed = (parsed << 4) | digit;
  }
  color = parsed;
  return true;
}

bool isAllowedRgbPin(uint8_t pin) {
  for (uint8_t candidate : RGB_PIN_CANDIDATES) {
    if (candidate == pin) return true;
  }
  return false;
}

bool parseRgbPin(const String& text, uint8_t& pin) {
  if (text.length() == 0) return false;
  char* end = nullptr;
  const long parsed = strtol(text.c_str(), &end, 10);
  if (end == text.c_str() || *end != '\0' || parsed < 0 || parsed > 255 ||
      !isAllowedRgbPin(static_cast<uint8_t>(parsed))) {
    return false;
  }
  pin = static_cast<uint8_t>(parsed);
  return true;
}

String rgbColorJson(uint32_t color) {
  char value[8];
  snprintf(value, sizeof(value), "#%06lX",
           static_cast<unsigned long>(color & 0xFFFFFF));
  return jsonQuoted(String(value));
}

uint32_t rgbColorForStatus(DeviceStatus status) {
  switch (status) {
    case STATUS_INITIALIZING: return rgbInitializing;
    case STATUS_MONITORING_ONLY: return rgbMonitoring;
    case STATUS_WARNING: return rgbWarning;
    case STATUS_ERROR: return rgbError;
    case STATUS_WIFI_DISCONNECTED: return rgbWifiDisconnected;
    case STATUS_OTA_UPDATE: return rgbOtaUpdate;
  }
  return rgbError;
}

const char* deviceStatusName(DeviceStatus status) {
  switch (status) {
    case STATUS_INITIALIZING: return "INITIALIZING";
    case STATUS_MONITORING_ONLY: return "MONITORING_ONLY";
    case STATUS_WARNING: return "WARNING";
    case STATUS_ERROR: return "ERROR";
    case STATUS_WIFI_DISCONNECTED: return "WIFI_DISCONNECTED";
    case STATUS_OTA_UPDATE: return "OTA_UPDATE";
  }
  return "ERROR";
}

void applyRgbColor(uint32_t color, float brightness = 1.0f) {
  const uint8_t red = static_cast<uint8_t>(((color >> 16) & 0xFF) * brightness);
  const uint8_t green = static_cast<uint8_t>(((color >> 8) & 0xFF) * brightness);
  const uint8_t blue = static_cast<uint8_t>((color & 0xFF) * brightness);
  // Для спільного анода канали активні на LOW, для спільного катода — на HIGH.
  analogWrite(rgbRedPin, rgbCommonAnode ? 255 - red : red);
  analogWrite(rgbGreenPin, rgbCommonAnode ? 255 - green : green);
  analogWrite(rgbBluePin, rgbCommonAnode ? 255 - blue : blue);
}

void configureRgbLed() {
  pinMode(rgbRedPin, OUTPUT);
  pinMode(rgbGreenPin, OUTPUT);
  pinMode(rgbBluePin, OUTPUT);
  const uint8_t offLevel = rgbCommonAnode ? HIGH : LOW;
  digitalWrite(rgbRedPin, offLevel);
  digitalWrite(rgbGreenPin, offLevel);
  digitalWrite(rgbBluePin, offLevel);
  applyRgbColor(rgbColorForStatus(activeDeviceStatus));
}

DeviceStatus calculateDeviceStatus(uint32_t nowMs) {
  if (otaInProgress) return STATUS_OTA_UPDATE;
  if (WiFi.status() != WL_CONNECTED) return STATUS_WIFI_DISCONNECTED;

  if (!inaAvailable || inaI2cError) return STATUS_ERROR;
  const VoltageReading* readings[] = {
    &batteryReading, &busReading, &chargerReading
  };
  for (const VoltageReading* reading : readings) {
    if (reading->sampled && (!reading->valid ||
        nowMs - reading->measuredAtMs > 5000)) {
      return STATUS_ERROR;
    }
  }

  if (!batteryReading.sampled || !busReading.sampled ||
      !chargerReading.sampled) {
    return STATUS_INITIALIZING;
  }

  if (chargingState == CHARGE_ERROR) return STATUS_ERROR;

  return STATUS_MONITORING_ONLY;
}

void updateRgbStatus(uint32_t nowMs) {
  const DeviceStatus newStatus = calculateDeviceStatus(nowMs);
  if (newStatus != activeDeviceStatus) {
    activeDeviceStatus = newStatus;
    rgbBreathingActive = false;
    applyRgbColor(rgbColorForStatus(activeDeviceStatus));
  }

  const bool chargingActive = digitalRead(MOSFET_PIN) == HIGH &&
      chargerGridPresence == GRID_PRESENT &&
      (chargingState == CHARGE_NORMAL || chargingState == CHARGE_FORCE ||
       (chargingState == CHARGE_MANUAL && manualMosfetRequested));
  const bool shouldBreathe =
      activeDeviceStatus == STATUS_MONITORING_ONLY && chargingActive;

  if (!shouldBreathe) {
    if (rgbBreathingActive) {
      applyRgbColor(rgbMonitoring);
      rgbBreathingActive = false;
    }
    return;
  }

  rgbBreathingActive = true;
  if (nowMs - lastRgbBreathUpdateMs < RGB_BREATH_UPDATE_MS) return;
  lastRgbBreathUpdateMs = nowMs;

  const float phase = static_cast<float>(nowMs % RGB_BREATH_CYCLE_MS) /
      static_cast<float>(RGB_BREATH_CYCLE_MS);
  const float wave = 0.5f - 0.5f * cosf(phase * 2.0f * PI);
  const float brightness = 0.08f + 0.92f * wave;
  applyRgbColor(rgbMonitoring, brightness);
}

void saveRgbColors(uint32_t initializing, uint32_t monitoring,
                   uint32_t warning, uint32_t error,
                   uint32_t wifiDisconnected, uint32_t otaUpdate,
                   bool commonAnode, uint8_t redPin,
                   uint8_t greenPin, uint8_t bluePin) {
  const uint8_t oldRedPin = rgbRedPin;
  const uint8_t oldGreenPin = rgbGreenPin;
  const uint8_t oldBluePin = rgbBluePin;
  applyRgbColor(0);
  pinMode(oldRedPin, INPUT);
  pinMode(oldGreenPin, INPUT);
  pinMode(oldBluePin, INPUT);

  rgbRedPin = redPin;
  rgbGreenPin = greenPin;
  rgbBluePin = bluePin;
  rgbCommonAnode = commonAnode;
  pinMode(rgbRedPin, OUTPUT);
  pinMode(rgbGreenPin, OUTPUT);
  pinMode(rgbBluePin, OUTPUT);
  const uint8_t offLevel = rgbCommonAnode ? HIGH : LOW;
  digitalWrite(rgbRedPin, offLevel);
  digitalWrite(rgbGreenPin, offLevel);
  digitalWrite(rgbBluePin, offLevel);

  preferences.begin("ups", false);
  preferences.putUInt("rgbInit", initializing);
  preferences.putUInt("rgbMonitor", monitoring);
  preferences.putUInt("rgbWarning", warning);
  preferences.putUInt("rgbError", error);
  preferences.putUInt("rgbWifiLost", wifiDisconnected);
  preferences.putUInt("rgbOta", otaUpdate);
  preferences.putBool("rgbAnode", commonAnode);
  preferences.putUChar("rgbPinR", redPin);
  preferences.putUChar("rgbPinG", greenPin);
  preferences.putUChar("rgbPinB", bluePin);
  preferences.end();

  rgbInitializing = initializing;
  rgbMonitoring = monitoring;
  rgbWarning = warning;
  rgbError = error;
  rgbWifiDisconnected = wifiDisconnected;
  rgbOtaUpdate = otaUpdate;
  applyRgbColor(rgbColorForStatus(activeDeviceStatus));
}

bool startInaI2cBus(bool recoverBus) {
  if (recoverBus) {
    Wire.end();
    delay(10);
  }
  if (!Wire.begin(INA3221_SDA_PIN, INA3221_SCL_PIN)) {
    Serial.println("INA3221 I2C bus initialization failed");
    return false;
  }
  Wire.setClock(50000);
  Wire.setTimeOut(50);
  return true;
}

bool initializeIna3221() {
  uint8_t errorCode = 0;
  if (!ina3221.probe(errorCode)) {
    inaAvailable = false;
    inaI2cError = false;
    Serial.printf("INA3221 no ACK at 0x40 (Wire error %u); check SDA=GPIO%u, SCL=GPIO%u and power\n",
                  errorCode, INA3221_SDA_PIN, INA3221_SCL_PIN);
    return false;
  }

  if (!ina3221.configure(errorCode)) {
    inaAvailable = false;
    inaI2cError = true;
    if (errorCode == 0xFF) {
      Serial.println("INA3221 responded, but config readback was not 0x7127");
    } else {
      Serial.printf("INA3221 config 0x7127 write/read failed (Wire error %u)\n",
                    errorCode);
    }
    return false;
  }

  inaAvailable = true;
  inaI2cError = false;
  Serial.println("INA3221 available at 0x40; config 0x7127 verified");
  return inaAvailable;
}

void updateInaReading(uint8_t channel, VoltageReading& reading,
                      uint32_t nowMs) {
  float voltage = NAN;
  uint8_t errorCode = 0;
  if (!ina3221.readBusVoltage(channel, voltage, errorCode)) {
    reading.valid = false;
    reading.sampled = true;
    reading.measuredAtMs = nowMs;
    inaI2cError = true;
    Serial.printf("INA3221 CH%u read error (Wire error %u)\n",
                  channel, errorCode);
    return;
  }
  reading.voltageV = voltage;
  reading.valid = true;
  reading.sampled = true;
  reading.measuredAtMs = nowMs;
}

void pollVoltageInputs(uint32_t nowMs) {
  if ((!inaAvailable || inaI2cError) &&
      nowMs - lastInaRetryMs >= INA3221_RETRY_INTERVAL_MS) {
    lastInaRetryMs = nowMs;
    if (!startInaI2cBus(true)) {
      inaAvailable = false;
      inaI2cError = true;
      return;
    }
    if (!initializeIna3221()) return;
  }
  if (!inaAvailable || nowMs - lastInaPollMs < INA3221_POLL_INTERVAL_MS) return;

  lastInaPollMs = nowMs;
  inaI2cError = false;
  updateInaReading(1, batteryReading, nowMs);
  updateInaReading(2, busReading, nowMs);
  updateInaReading(3, chargerReading, nowMs);
}

bool isFreshValidReading(const VoltageReading& reading, uint32_t nowMs) {
  return reading.sampled && reading.valid && isfinite(reading.voltageV) &&
         nowMs - reading.measuredAtMs <= CHARGING_READING_MAX_AGE_MS;
}

bool chargingReadingsHealthy(uint32_t nowMs) {
  if (!inaAvailable || inaI2cError ||
      !isFreshValidReading(batteryReading, nowMs) ||
      !isFreshValidReading(busReading, nowMs) ||
      !isFreshValidReading(chargerReading, nowMs)) {
    return false;
  }

  // Відхиляємо від'єднаний вхід вимірювання акумулятора та неможливі напруги каналів.
  return batteryReading.voltageV >= BATTERY_MIN_VALID_V &&
         batteryReading.voltageV <= BATTERY_MAX_VALID_V &&
         busReading.voltageV <= INA_CHANNEL_MAX_VALID_V &&
         chargerReading.voltageV <= INA_CHANNEL_MAX_VALID_V;
}

void setMosfetOutput(bool enabled, const char* reason) {
  const int requestedLevel = enabled ? HIGH : LOW;
  if (digitalRead(MOSFET_PIN) != requestedLevel) {
    digitalWrite(MOSFET_PIN, requestedLevel);
    lastChargeReason = reason;
    Serial.printf("Charging MOSFET GPIO10 %s: %s\n",
                  enabled ? "ON" : "OFF", reason);
  }
}

void recordChargeReason(const char* reason) {
  if (lastChargeReason != reason) lastChargeReason = reason;
}

const char* gridPresenceName(GridPresence presence) {
  switch (presence) {
    case GRID_ABSENT: return "NO_GRID";
    case GRID_PRESENT: return "GRID_PRESENT";
    case GRID_UNKNOWN: return "UNKNOWN";
  }
  return "UNKNOWN";
}

const char* chargingStateName(ChargingState state) {
  switch (state) {
    case CHARGE_WAITING: return "WAITING";
    case CHARGE_NORMAL: return "NORMAL_CHARGING";
    case CHARGE_FORCE: return "FORCE_RECHARGE";
    case CHARGE_COMPLETE: return "COMPLETE";
    case CHARGE_ERROR: return "ERROR";
    case CHARGE_MANUAL: return "MANUAL_OVERRIDE";
  }
  return "ERROR";
}

uint32_t currentOutageDurationMs(uint32_t nowMs) {
  if (!outageTimerActive) return outageAccumulatedMs;
  return outageAccumulatedMs + (nowMs - outageSegmentStartMs);
}

void saveOutageState(uint32_t nowMs, bool active) {
  const uint32_t elapsedMs = active ? currentOutageDurationMs(nowMs) : 0;
  preferences.begin("ups", false);
  if (persistedOutageActive != active) {
    preferences.putBool("outageActive", active);
  }
  preferences.putULong("outageElapsedMs", elapsedMs);
  preferences.end();
  persistedOutageActive = active;
  persistedOutageElapsedMs = elapsedMs;
  outageAccumulatedMs = elapsedMs;
  if (active) {
    outageSegmentStartMs = nowMs;
    lastOutageCheckpointMs = nowMs;
    outageTimerActive = true;
  } else {
    outageTimerActive = false;
    outageAccumulatedMs = 0;
  }
}

void updateGridPresence(uint32_t nowMs) {
  if (!inaAvailable || inaI2cError ||
      !isFreshValidReading(chargerReading, nowMs) ||
      chargerReading.voltageV > INA_CHANNEL_MAX_VALID_V) {
    gridCandidateActive = false;
    return;
  }

  const bool candidatePresent =
      chargerReading.voltageV >= CHARGER_MAINS_PRESENT_THRESHOLD_V;
  const GridPresence candidateState = candidatePresent
      ? GRID_PRESENT : GRID_ABSENT;
  if (chargerGridPresence == candidateState) {
    gridCandidateActive = false;
    return;
  }

  if (!gridCandidateActive || gridCandidatePresent != candidatePresent) {
    gridCandidateActive = true;
    gridCandidatePresent = candidatePresent;
    gridCandidateSinceMs = nowMs;
    return;
  }
  if (nowMs - gridCandidateSinceMs < CHARGER_PRESENCE_CONFIRM_MS) return;

  chargerGridPresence = candidateState;
  gridCandidateActive = false;
  if (candidatePresent) {
    if (outageTimerActive) {
      const uint32_t outageMs = currentOutageDurationMs(nowMs);
      if (outageMs > LONG_OUTAGE_THRESHOLD_MS) {
        setForceRechargePending(true);
      }
      Serial.printf("Charger voltage restored after %lu ms\n",
                    static_cast<unsigned long>(outageMs));
    }
    saveOutageState(nowMs, false);
  } else if (!outageTimerActive) {
    outageAccumulatedMs = 0;
    outageSegmentStartMs = nowMs;
    outageTimerActive = true;
    lastOutageCheckpointMs = nowMs;
    saveOutageState(nowMs, true);
    Serial.println("Charger voltage absent; outage timer started");
  }
}

void resetBatteryConfirmationTimers() {
  lowBatteryTimerActive = false;
  highBatteryTimerActive = false;
}

void updateChargeController(uint32_t nowMs) {
  updateGridPresence(nowMs);

  if (outageTimerActive && chargerGridPresence == GRID_ABSENT) {
    const uint32_t outageMs = currentOutageDurationMs(nowMs);
    if (outageMs > LONG_OUTAGE_THRESHOLD_MS) {
      setForceRechargePending(true);
    }
    if (!forceRechargePending &&
        nowMs - lastOutageCheckpointMs >= OUTAGE_CHECKPOINT_INTERVAL_MS) {
      saveOutageState(nowMs, true);
    }
  }

  if (otaInProgress) {
    setMosfetOutput(false, "OTA update safety interlock");
    chargingState = CHARGE_ERROR;
    resetBatteryConfirmationTimers();
    return;
  }
  if (!chargingReadingsHealthy(nowMs)) {
    const char* reason = "INA3221 reading missing, stale or implausible";
    setMosfetOutput(false, reason);
    recordChargeReason(reason);
    if (manualOverrideActive) manualMosfetRequested = false;
    chargingState = CHARGE_ERROR;
    resetBatteryConfirmationTimers();
    return;
  }
  if (chargerGridPresence != GRID_PRESENT) {
    setMosfetOutput(false, chargerGridPresence == GRID_ABSENT
        ? "Charger voltage below 12.0 V; charging disabled"
        : "Waiting for stable charger voltage at or above 12.0 V");
    chargingState = CHARGE_WAITING;
    resetBatteryConfirmationTimers();
    return;
  }

  const float batteryVoltageV = batteryReading.voltageV;
  if (manualOverrideActive) {
    chargingState = CHARGE_MANUAL;
    if (!manualMosfetRequested) {
      setMosfetOutput(false, "Manual override requested GPIO10 LOW");
      resetBatteryConfirmationTimers();
      return;
    }

    if (batteryVoltageV >= BATTERY_CHARGE_STOP_V) {
      if (!highBatteryTimerActive) {
        highBatteryTimerActive = true;
        highBatterySinceMs = nowMs;
      } else if (nowMs - highBatterySinceMs >= BATTERY_STOP_CONFIRM_MS) {
        manualMosfetRequested = false;
        setMosfetOutput(false, "Battery reached 14.2 V for 5 seconds");
        if (forceRechargePending) setForceRechargePending(false);
        setNormalChargeRequested(false);
        resetBatteryConfirmationTimers();
      }
    } else {
      highBatteryTimerActive = false;
      setMosfetOutput(true, "Manual override enabled GPIO10 HIGH");
    }
    lowBatteryTimerActive = false;
    return;
  }

  if (forceRechargePending) {
    lowBatteryTimerActive = false;
    if (batteryVoltageV >= BATTERY_CHARGE_STOP_V) {
      if (!highBatteryTimerActive) {
        highBatteryTimerActive = true;
        highBatterySinceMs = nowMs;
        if (digitalRead(MOSFET_PIN) == LOW) {
          setMosfetOutput(false, "Battery at 14.2 V; confirming stop threshold");
        }
        chargingState = CHARGE_FORCE;
      } else if (nowMs - highBatterySinceMs >= BATTERY_STOP_CONFIRM_MS) {
        setMosfetOutput(false, "Force recharge complete at 14.2 V");
        setForceRechargePending(false);
        setNormalChargeRequested(false);
        chargingState = CHARGE_COMPLETE;
        resetBatteryConfirmationTimers();
      } else {
        chargingState = CHARGE_FORCE;
      }
    } else {
      highBatteryTimerActive = false;
      chargingState = CHARGE_FORCE;
      setMosfetOutput(true, "Long outage recovery charge");
    }
    return;
  }

  if (normalChargeRequested) {
    lowBatteryTimerActive = false;
    if (batteryVoltageV >= BATTERY_CHARGE_STOP_V) {
      if (!highBatteryTimerActive) {
        highBatteryTimerActive = true;
        highBatterySinceMs = nowMs;
      } else if (nowMs - highBatterySinceMs >= BATTERY_STOP_CONFIRM_MS) {
        setMosfetOutput(false, "Battery reached 14.2 V for 5 seconds");
        setNormalChargeRequested(false);
        chargingState = CHARGE_COMPLETE;
        resetBatteryConfirmationTimers();
      }
    } else {
      highBatteryTimerActive = false;
      chargingState = CHARGE_NORMAL;
      setMosfetOutput(true, "Resuming normal charge request");
    }
    return;
  }

  setMosfetOutput(false, "Normal charging is waiting for 13.2 V");
  highBatteryTimerActive = false;
  if (batteryVoltageV <= BATTERY_CHARGE_START_V) {
    if (!lowBatteryTimerActive) {
      lowBatteryTimerActive = true;
      lowBatterySinceMs = nowMs;
    } else if (nowMs - lowBatterySinceMs >= BATTERY_START_CONFIRM_MS) {
      setNormalChargeRequested(true);
      chargingState = CHARGE_NORMAL;
      setMosfetOutput(true, "Battery at or below 13.2 V for 30 seconds");
      lowBatteryTimerActive = false;
    }
  } else {
    lowBatteryTimerActive = false;
    chargingState = batteryVoltageV >= BATTERY_CHARGE_STOP_V
        ? CHARGE_COMPLETE : CHARGE_WAITING;
  }
}

String jsonQuoted(const String& value) {
  String escaped;
  escaped.reserve(value.length() + 8);
  escaped += '"';
  for (size_t i = 0; i < value.length(); ++i) {
    const uint8_t ch = static_cast<uint8_t>(value[i]);
    if (ch == '"' || ch == '\\') {
      escaped += '\\';
      escaped += static_cast<char>(ch);
    } else if (ch == '\n') {
      escaped += "\\n";
    } else if (ch == '\r') {
      escaped += "\\r";
    } else if (ch == '\t') {
      escaped += "\\t";
    } else if (ch < 0x20) {
      escaped += ' ';
    } else {
      escaped += static_cast<char>(ch);
    }
  }
  escaped += '"';
  return escaped;
}

void appendMeasurementJson(String& json, const VoltageReading& reading,
                           uint32_t nowMs) {
  const bool hasSample = reading.sampled;
  const uint32_t ageMs = hasSample ? nowMs - reading.measuredAtMs : 0;
  const bool fresh = hasSample && ageMs <= 5000;
  const bool available = fresh && reading.valid && isfinite(reading.voltageV);

  const char* status = "UNAVAILABLE";
  if (hasSample && fresh && !reading.valid) status = "SENSOR_ERROR";
  else if (available) status = "OK";

  json += "{\"voltageV\":";
  json += available ? String(reading.voltageV, 4) : "null";
  json += ",\"estimatedVoltageV\":";
  json += available ? String(reading.voltageV, 4) : "null";
  json += ",\"available\":";
  json += available ? "true" : "false";
  json += ",\"calibrated\":true,\"status\":";
  json += jsonQuoted(status);
  json += ",\"ageMs\":";
  json += hasSample ? String(ageMs) : "null";
  json += "}";
}

bool getVoltage(const VoltageReading& reading, uint32_t nowMs, float& voltage) {
  if (!reading.sampled || !reading.valid ||
      nowMs - reading.measuredAtMs > 5000 ||
      !isfinite(reading.voltageV)) {
    return false;
  }
  voltage = reading.voltageV;
  return true;
}

String makeApiStatus() {
  const uint32_t nowMs = millis();
  updateRgbStatus(nowMs);
  const bool wifiConnected = WiFi.status() == WL_CONNECTED;
  const String ip = wifiConnected ? WiFi.localIP().toString() : String();
  const String ssid = wifiConnected ? WiFi.SSID() : String();
  const int rssi = wifiConnected ? WiFi.RSSI() : 0;
  const bool mosfetCommandHigh = digitalRead(MOSFET_PIN) == HIGH;
  float chargerVoltageEstimate = NAN;
  float batteryVoltageEstimate = NAN;
  float busVoltageEstimate = NAN;
  const bool chargerEstimateAvailable = getVoltage(
      chargerReading, nowMs, chargerVoltageEstimate);
  const bool batteryEstimateAvailable = getVoltage(
      batteryReading, nowMs, batteryVoltageEstimate);
  const bool busEstimateAvailable = getVoltage(busReading, nowMs, busVoltageEstimate);
  const bool chargerThresholdSet = isfinite(chargerPresentThresholdV) &&
                                   chargerPresentThresholdV > 0.0f;
  const char* chargerPowerStatus = "UNKNOWN";
  if (chargerThresholdSet && chargerEstimateAvailable) {
    chargerPowerStatus = chargerVoltageEstimate < chargerPresentThresholdV
        ? "NO_POWER" : "AVAILABLE_ESTIMATE";
  }
  const bool batterySupplyEstimate =
      strcmp(chargerPowerStatus, "NO_POWER") == 0 &&
      batteryEstimateAvailable && busEstimateAvailable;
  const bool chargerSupplyEstimate =
      strcmp(chargerPowerStatus, "AVAILABLE_ESTIMATE") == 0 &&
      busEstimateAvailable;
  const bool chargerPathEstimate =
      strcmp(chargerPowerStatus, "AVAILABLE_ESTIMATE") == 0 &&
      mosfetCommandHigh;
  String json;
  json.reserve(1700);
  json += "{\"system\":{";
  json += "\"state\":";
  json += jsonQuoted(deviceStatusName(activeDeviceStatus));
  json += ",\"stateHint\":";
  const char* stateHint = "Charge mode and energy direction are not measured.";
  if (activeDeviceStatus == STATUS_ERROR) stateHint = inaI2cError
      ? "INA3221 I2C communication error." : "INA3221 is disconnected or readings are stale.";
  else if (activeDeviceStatus == STATUS_WIFI_DISCONNECTED) stateHint = "Wi-Fi is disconnected.";
  else if (activeDeviceStatus == STATUS_OTA_UPDATE) stateHint = "Firmware update is in progress.";
  else if (activeDeviceStatus == STATUS_INITIALIZING) stateHint = "Waiting for INA3221 readings.";
  json += jsonQuoted(stateHint);
  json += ",";
  json += "\"uptimeMs\":" + String(nowMs) + ",";
  json += "\"freeHeapBytes\":" + String(ESP.getFreeHeap()) + ",";
  json += "\"firmwareVersion\":" + jsonQuoted(FIRMWARE_VERSION) + ",";
  json += "\"webServer\":\"RUNNING\",\"otaInProgress\":";
  json += otaInProgress ? "true" : "false";
  json += ",\"dashboardDesign\":" + jsonQuoted(dashboardDesign);
  json += "},\"rgbLed\":{";
  json += "\"enabled\":true,\"commonAnode\":";
  json += rgbCommonAnode ? "true," : "false,";
  json += "\"pins\":{\"red\":" + String(rgbRedPin) + ",\"green\":" +
          String(rgbGreenPin) + ",\"blue\":" + String(rgbBluePin) +
          "},\"availablePins\":[4,5,6,7],";
  json += "\"status\":" + jsonQuoted(deviceStatusName(activeDeviceStatus)) + ",";
  json += "\"activeColor\":" + rgbColorJson(rgbColorForStatus(activeDeviceStatus)) + ",";
  json += "\"colors\":{";
  json += "\"initializing\":" + rgbColorJson(rgbInitializing) + ",";
  json += "\"monitoring\":" + rgbColorJson(rgbMonitoring) + ",";
  json += "\"warning\":" + rgbColorJson(rgbWarning) + ",";
  json += "\"error\":" + rgbColorJson(rgbError) + ",";
  json += "\"wifiDisconnected\":" + rgbColorJson(rgbWifiDisconnected) + ",";
  json += "\"otaUpdate\":" + rgbColorJson(rgbOtaUpdate) + "}},\"wifi\":{";
  json += "\"connected\":";
  json += wifiConnected ? "true" : "false";
  json += ",\"ssid\":" + (wifiConnected ? jsonQuoted(ssid) : String("null"));
  json += ",\"ip\":" + (wifiConnected ? jsonQuoted(ip) : String("null"));
  json += ",\"rssi\":";
  json += wifiConnected ? String(rssi) : String("null");
  json += "},\"sensors\":{\"ina3221\":{\"address\":64,\"status\":";
  json += jsonQuoted(inaI2cError ? "I2C_ERROR" :
                     (inaAvailable ? "CONNECTED" : "DISCONNECTED"));
  json += "}},\"measurements\":{";
  json += "\"battery\":";
  appendMeasurementJson(json, batteryReading, nowMs);
  json += ",\"bus\":";
  appendMeasurementJson(json, busReading, nowMs);
  json += ",\"charger\":";
  appendMeasurementJson(json, chargerReading, nowMs);
  json += "},\"charging\":{";
  json += "\"gpio10\":{\"pin\":10,\"commandHigh\":";
  json += mosfetCommandHigh ? "true" : "false";
  json += ",\"state\":";
  json += jsonQuoted(mosfetCommandHigh ? "ON" : "OFF");
  json += ",\"logic\":";
  json += jsonQuoted(mosfetCommandHigh ? "HIGH" : "LOW");
  json += ",\"mode\":\"MANUAL\",\"physicalFeedback\":false},";
  json += "\"chargerPower\":" + jsonQuoted(chargerPowerStatus) + ",";
  json += "\"chargerPresentThresholdV\":";
  json += chargerThresholdSet ? String(chargerPresentThresholdV, 3) : String("null");
  json += ",\"gridState\":" + jsonQuoted(gridPresenceName(chargerGridPresence));
  json += ",\"gridPresent\":";
  if (chargerGridPresence == GRID_UNKNOWN) json += "null";
  else json += (chargerGridPresence == GRID_PRESENT ? "true" : "false");
  json += ",\"chargeState\":" + jsonQuoted(chargingStateName(chargingState));
  json += ",\"controllerMode\":" + jsonQuoted(
      manualOverrideActive ? "MANUAL_OVERRIDE" : "AUTOMATIC");
  json += ",\"forceRechargePending\":";
  json += forceRechargePending ? "true" : "false";
  json += ",\"lastReason\":" + jsonQuoted(lastChargeReason);
  json += ",\"outageDurationMs\":" + String(currentOutageDurationMs(nowMs));
  json += ",\"thresholds\":{\"chargeStartV\":" +
      String(BATTERY_CHARGE_START_V, 2) + ",\"chargeStopV\":" +
      String(BATTERY_CHARGE_STOP_V, 2) + ",\"gridPresentV\":" +
      String(CHARGER_MAINS_PRESENT_THRESHOLD_V, 2) + "}";
  json += ",\"restorationCharge\":";
  json += jsonQuoted(forceRechargePending ? "PENDING" : "IDLE");
  json += "},";
  json += "\"powerFlow\":{";
  json += "\"chargerToBattery\":";
  const char* chargeFlowStatus = chargerPathEstimate ? "ESTIMATED_ENABLED" :
      (strcmp(chargerPowerStatus, "NO_POWER") == 0 ? "NO_POWER" : "UNKNOWN");
  json += jsonQuoted(chargeFlowStatus);
  json += ",\"batteryToBus\":";
  json += jsonQuoted(batterySupplyEstimate ? "ESTIMATED" : "UNKNOWN");
  json += ",\"chargerToBus\":";
  json += jsonQuoted(chargerSupplyEstimate ? "ESTIMATED" : "UNKNOWN");
  json += ",\"busToLoad\":";
  json += jsonQuoted((batterySupplyEstimate || chargerSupplyEstimate)
                         ? "ESTIMATED" : "UNKNOWN");
  json += ",\"directionIllustrative\":true}}";
  return json;
}

void setup() {
  // Безпечний стан MOSFET
  digitalWrite(MOSFET_PIN, LOW);
  pinMode(MOSFET_PIN, OUTPUT);

  Serial.begin(115200);
  // Перед запуском шини I2C витримуємо інтервал, перевірений у діагностичній прошивці.
  delay(1200);

  Serial.println("\nUPS Web starting");

  if (startInaI2cBus(false)) initializeIna3221();
  else inaI2cError = true;
  loadPersistentSettings();
  preferences.begin("ups", false);
  if (preferences.isKey("factor0")) preferences.remove("factor0");
  if (preferences.isKey("factor1")) preferences.remove("factor1");
  if (preferences.isKey("factor3")) preferences.remove("factor3");
  preferences.end();
  loadRgbColors();
  configureRgbLed();

  WiFi.mode(WIFI_STA);
  WiFi.setHostname("ups-esp32");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting to Wi-Fi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    updateRgbStatus(millis());
  }
  updateRgbStatus(millis());

  Serial.println();
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  // Головна сторінка
  server.on("/", HTTP_GET, []() {
    if (!checkAuth()) return;
    server.send_P(200, "text/html", MAIN_HTML);
  });

  server.on("/settings", HTTP_GET, []() {
    if (!checkAuth()) return;
    server.send_P(200, "text/html", SETTINGS_HTML);
  });

  // Стан системи
  server.on("/status", HTTP_GET, []() {
    if (!checkAuth()) return;

    String json = "{";
    json += "\"wifi\":\"";
    json += WiFi.status() == WL_CONNECTED ? "connected\"," : "disconnected\",";
    json += "\"ip\":\"" + WiFi.localIP().toString() + "\",";
    json += "\"mosfet\":" + String(digitalRead(MOSFET_PIN)) + ",";
    json += "\"ina3221\":" + jsonQuoted(inaI2cError ? "I2C_ERROR" :
        (inaAvailable ? "CONNECTED" : "DISCONNECTED"));
    json += "}";

    server.send(200, "application/json", json);
  });

  // Розширений API зберігає сумісність зі старою структурою відповіді /status.
  server.on("/api/status", HTTP_GET, []() {
    if (!checkAuth()) return;
    server.send(200, "application/json", makeApiStatus());
  });

  // Поріг використовується лише для напису про відсутність живлення та схеми.
  server.on("/charger-threshold", HTTP_POST, []() {
    if (!checkAuth()) return;
    if (!server.hasArg("threshold")) {
      server.send(400, "text/plain", "Missing threshold");
      return;
    }

    float threshold;
    if (!parsePositiveNumber(server.arg("threshold"), threshold)) {
      server.send(400, "text/plain", "Threshold must be a positive finite number or empty");
      return;
    }

    preferences.begin("ups", false);
    if (isfinite(threshold)) preferences.putFloat("chargerThreshold", threshold);
    else if (preferences.isKey("chargerThreshold")) preferences.remove("chargerThreshold");
    preferences.end();
    chargerPresentThresholdV = isfinite(threshold)
        ? threshold : DEFAULT_CHARGER_DISPLAY_THRESHOLD_V;
    server.send(200, "text/plain", "OK");
  });

  // Кольори фізичного RGB-світлодіода можна змінювати лише через авторизований API.
  server.on("/rgb", HTTP_POST, []() {
    if (!checkAuth()) return;

    const char* fields[] = {
      "initializing", "monitoring", "warning", "error",
      "wifiDisconnected", "otaUpdate"
    };
    if (!server.hasArg("commonAnode") ||
        (server.arg("commonAnode") != "0" &&
         server.arg("commonAnode") != "1")) {
      server.send(400, "text/plain", "commonAnode must be 0 or 1");
      return;
    }
    uint8_t redPin, greenPin, bluePin;
    if (!server.hasArg("redPin") || !server.hasArg("greenPin") ||
        !server.hasArg("bluePin") ||
        !parseRgbPin(server.arg("redPin"), redPin) ||
        !parseRgbPin(server.arg("greenPin"), greenPin) ||
        !parseRgbPin(server.arg("bluePin"), bluePin) ||
        redPin == greenPin || redPin == bluePin || greenPin == bluePin) {
      server.send(400, "text/plain", "RGB pins must be unique GPIO4, GPIO5, GPIO6 or GPIO7");
      return;
    }
    uint32_t colors[6];
    for (uint8_t i = 0; i < 6; ++i) {
      if (!server.hasArg(fields[i]) ||
          !parseRgbColor(server.arg(fields[i]), colors[i])) {
        server.send(400, "text/plain", "Colors must use #RRGGBB format");
        return;
      }
    }

    saveRgbColors(colors[0], colors[1], colors[2], colors[3], colors[4],
                  colors[5], server.arg("commonAnode") == "1",
                  redPin, greenPin, bluePin);
    server.send(200, "text/plain", "OK");
  });

  // Керування MOSFET
  server.on("/gpio", HTTP_POST, []() {
    if (!checkAuth()) return;

    if (!server.hasArg("value")) {
      server.send(400, "text/plain", "Missing value");
      return;
    }

    const String valueArg = server.arg("value");
    if (valueArg != "0" && valueArg != "1" && valueArg != "auto") {
      server.send(400, "text/plain", "Invalid value");
      return;
    }

    if (valueArg == "auto") {
      manualOverrideActive = false;
      manualMosfetRequested = false;
      chargingState = CHARGE_WAITING;
      resetBatteryConfirmationTimers();
      lastChargeReason = "Automatic charging control restored";
      server.send(200, "text/plain", "OK");
      return;
    }

    if (valueArg == "0") {
      manualOverrideActive = true;
      manualMosfetRequested = false;
      chargingState = CHARGE_MANUAL;
      resetBatteryConfirmationTimers();
      setMosfetOutput(false, "Manual override requested GPIO10 LOW");
      lastChargeReason = "Manual override requested GPIO10 LOW";
      server.send(200, "text/plain", "OK");
      return;
    }

    const uint32_t nowMs = millis();
    const char* rejectionReason = nullptr;
    if (otaInProgress) rejectionReason = "OTA update is in progress";
    else if (!chargingReadingsHealthy(nowMs)) {
      rejectionReason = "INA3221 readings are unavailable or implausible";
    } else if (chargerGridPresence != GRID_PRESENT) {
      rejectionReason = "Charger voltage must be stably at or above 12.0 V";
    } else if (batteryReading.voltageV >= BATTERY_CHARGE_STOP_V) {
      rejectionReason = "Battery is already at or above 14.2 V";
    }
    if (rejectionReason) {
      setMosfetOutput(false, rejectionReason);
      lastChargeReason = String("Manual ON rejected: ") + rejectionReason;
      server.send(409, "text/plain", lastChargeReason);
      return;
    }

    manualOverrideActive = true;
    manualMosfetRequested = true;
    chargingState = CHARGE_MANUAL;
    resetBatteryConfirmationTimers();
    setMosfetOutput(true, "Manual override enabled GPIO10 HIGH");
    server.send(200, "text/plain", "OK");
  });

  // Сторінка оновлення
  server.on("/update", HTTP_GET, []() {
    if (!checkAuth()) return;
    server.send_P(200, "text/html", UPDATE_HTML);
  });

  // Завантаження прошивки
  server.on("/update", HTTP_POST,
    []() {
      if (!checkAuth()) return;

      bool success = !Update.hasError();
      otaInProgress = false;

      server.send(success ? 200 : 500, "text/plain",
        success ? "Update successful. Rebooting..." :
                  "Update failed");

      if (success) {
        delay(500);
        ESP.restart();
      }
    },

    []() {
      // Перевіряємо авторизацію до обробки файла.
      if (!checkAuth()) {
        return;
      }

      HTTPUpload& upload = server.upload();

      if (upload.status == UPLOAD_FILE_START) {
        Serial.printf("Update: %s\n", upload.filename.c_str());

        // Під час оновлення MOSFET вимкнений.
        digitalWrite(MOSFET_PIN, LOW);
        otaInProgress = true;
        updateRgbStatus(millis());

        if (!Update.begin(UPDATE_SIZE_UNKNOWN)) {
          otaInProgress = false;
          Update.printError(Serial);
        }
      }

      else if (upload.status == UPLOAD_FILE_WRITE) {
        if (Update.write(upload.buf, upload.currentSize) !=
            upload.currentSize) {
          Update.printError(Serial);
        }
      }

      else if (upload.status == UPLOAD_FILE_END) {
        if (Update.end(true)) {
          Serial.printf("Update complete: %u bytes\n",
                        upload.totalSize);
        } else {
          Update.printError(Serial);
        }
        otaInProgress = false;
      }

      else if (upload.status == UPLOAD_FILE_ABORTED) {
        Update.abort();
        otaInProgress = false;
      }
    }
  );

  server.begin();
  Serial.println("Web server ready");
}

void loop() {
  server.handleClient();
  const uint32_t nowMs = millis();
  pollVoltageInputs(nowMs);
  updateChargeController(nowMs);
  updateRgbStatus(nowMs);
}
