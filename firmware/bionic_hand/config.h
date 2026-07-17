#ifndef CONFIG_H
#define CONFIG_H

// Per-finger calibration and pin assignment.
//
// The raw values below are placeholders. They MUST be replaced with readings
// from your own glove before this sketch will track correctly -- the range a
// flex sensor produces depends on the sensor, the divider resistor, and how
// the sensor is mounted. Run tools/flex_calibration to obtain them.

#define FINGER_COUNT 5

// Servos are on PWM-capable pins clear of the D0/D1 hardware UART, so the
// serial port stays usable for uploads and telemetry.
struct FingerConfig {
  const char* name;
  uint8_t flexPin;
  uint8_t servoPin;
  int rawStraight;  // analogRead() with the finger fully extended
  int rawBent;      // analogRead() with the finger fully curled
  int angleStraight;  // servo angle that puts the printed finger straight
  int angleBent;      // servo angle that fully curls the printed finger
};

static const FingerConfig FINGERS[FINGER_COUNT] = {
  // name       flex  servo  rawStraight  rawBent  angleStraight  angleBent
  { "thumb",    A0,   3,     800,         900,     0,             180 },
  { "index",    A1,   5,     800,         900,     0,             180 },
  { "middle",   A2,   6,     800,         900,     0,             180 },
  { "ring",     A3,   9,     800,         900,     0,             180 },
  { "little",   A4,   10,    800,         900,     0,             180 },
};

// Control loop period. 20 ms (50 Hz) matches the servo's own refresh rate;
// updating faster gains nothing and updating slower looks steppy.
#define UPDATE_INTERVAL_MS 20

// Exponential moving average weight for new samples, 0.0-1.0.
// Lower is smoother but laggier. 0.25 is a reasonable starting point.
#define SMOOTHING_ALPHA 0.25f

// Ignore commanded moves smaller than this many degrees. Stops the servo
// buzzing against ADC noise while the hand is held still.
#define DEADBAND_DEGREES 2

// A channel reading outside [RAW_MIN_VALID, RAW_MAX_VALID] is treated as a
// fault (disconnected sensor, broken divider) and the finger holds its last
// good position instead of slamming to an endpoint.
#define RAW_MIN_VALID 5
#define RAW_MAX_VALID 1018

// Set to 1 to stream per-finger raw/angle values over serial for debugging.
#define ENABLE_TELEMETRY 0
#define TELEMETRY_INTERVAL_MS 250
#define SERIAL_BAUD 115200

#endif  // CONFIG_H
