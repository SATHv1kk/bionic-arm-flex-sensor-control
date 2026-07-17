// Bionic Arm Control Using Flex Sensor
// Sathvik Koti, 2022
//
// Reads five flex sensors on a glove and drives five servos that tendon the
// fingers of a 3D-printed hand. One sensor drives one servo.
//
// This is a rewrite of firmware/hand_control_program (the sketch that ran on
// the 2022 hardware). It keeps that sketch's behaviour and fixes its known
// defects: servos are off the UART pins, calibration is per-finger and lives
// in config.h, readings are smoothed and deadbanded, the loop is non-blocking,
// and a disconnected sensor no longer throws the servo to an endpoint.
//
// NOT YET VALIDATED ON HARDWARE. Calibrate before use -- see docs/calibration.md.

#include <Servo.h>
#include "config.h"

struct FingerState {
  Servo servo;
  float smoothedRaw;
  int lastAngle;
  bool faulted;
};

static FingerState fingers[FINGER_COUNT];

static unsigned long lastUpdateMs = 0;
#if ENABLE_TELEMETRY
static unsigned long lastTelemetryMs = 0;
#endif

// Maps a raw ADC reading to a servo angle using this finger's calibration.
// rawBent may be lower than rawStraight -- map() handles either direction, so
// a sensor wired the other way round still works without special-casing.
static int rawToAngle(const FingerConfig& cfg, int raw) {
  int angle = map(raw, cfg.rawStraight, cfg.rawBent, cfg.angleStraight, cfg.angleBent);
  int lo = min(cfg.angleStraight, cfg.angleBent);
  int hi = max(cfg.angleStraight, cfg.angleBent);
  return constrain(angle, lo, hi);
}

void setup() {
  Serial.begin(SERIAL_BAUD);

  for (uint8_t i = 0; i < FINGER_COUNT; i++) {
    const FingerConfig& cfg = FINGERS[i];

    pinMode(cfg.flexPin, INPUT);
    fingers[i].servo.attach(cfg.servoPin);

    // Seed the filter with a real reading so the first loop does not ramp the
    // servo across its whole travel.
    fingers[i].smoothedRaw = analogRead(cfg.flexPin);
    fingers[i].lastAngle = rawToAngle(cfg, (int)fingers[i].smoothedRaw);
    fingers[i].faulted = false;
    fingers[i].servo.write(fingers[i].lastAngle);
  }

  Serial.println(F("bionic_hand ready"));
}

void loop() {
  const unsigned long now = millis();
  if (now - lastUpdateMs < UPDATE_INTERVAL_MS) {
    return;
  }
  lastUpdateMs = now;

  for (uint8_t i = 0; i < FINGER_COUNT; i++) {
    const FingerConfig& cfg = FINGERS[i];
    const int raw = analogRead(cfg.flexPin);

    // A floating pin means the sensor or its divider is disconnected. Hold the
    // last good angle rather than driving to a limit.
    if (raw < RAW_MIN_VALID || raw > RAW_MAX_VALID) {
      if (!fingers[i].faulted) {
        fingers[i].faulted = true;
        Serial.print(F("fault: "));
        Serial.print(cfg.name);
        Serial.print(F(" raw="));
        Serial.println(raw);
      }
      continue;
    }

    if (fingers[i].faulted) {
      fingers[i].faulted = false;
      fingers[i].smoothedRaw = raw;  // resync the filter after a dropout
      Serial.print(F("recovered: "));
      Serial.println(cfg.name);
    }

    fingers[i].smoothedRaw += SMOOTHING_ALPHA * (raw - fingers[i].smoothedRaw);

    const int angle = rawToAngle(cfg, (int)fingers[i].smoothedRaw);
    if (abs(angle - fingers[i].lastAngle) >= DEADBAND_DEGREES) {
      fingers[i].servo.write(angle);
      fingers[i].lastAngle = angle;
    }
  }

#if ENABLE_TELEMETRY
  if (now - lastTelemetryMs >= TELEMETRY_INTERVAL_MS) {
    lastTelemetryMs = now;
    for (uint8_t i = 0; i < FINGER_COUNT; i++) {
      Serial.print(FINGERS[i].name);
      Serial.print(F(" raw="));
      Serial.print((int)fingers[i].smoothedRaw);
      Serial.print(F(" deg="));
      Serial.print(fingers[i].lastAngle);
      Serial.print(fingers[i].faulted ? F(" FAULT  ") : F("  "));
    }
    Serial.println();
  }
#endif
}
