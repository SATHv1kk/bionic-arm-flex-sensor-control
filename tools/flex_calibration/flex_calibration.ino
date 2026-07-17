// Flex sensor calibration utility
// Sathvik Koti, 2022
//
// Prints the live and running min/max raw ADC value for each of the five flex
// sensors. Use it to obtain the rawStraight / rawBent numbers that go into
// firmware/bionic_hand/config.h.
//
// Usage:
//   1. Flash this sketch. No servos need to be connected.
//   2. Open the Serial Monitor at 115200 baud.
//   3. Hold all five fingers flat, then curl each finger fully, several times.
//   4. Read off the settled min/max per channel.
//   5. Send 'r' to reset the recorded range and start over.
//
// The min for a channel is that finger's rawStraight and the max is its
// rawBent, assuming the divider is wired so that bending raises the reading.
// If your readings fall as the finger bends, swap them -- the main sketch
// handles either direction.
//
// NOT YET VALIDATED ON HARDWARE.

#define FINGER_COUNT 5
#define SERIAL_BAUD 115200
#define PRINT_INTERVAL_MS 200

static const char* const NAMES[FINGER_COUNT] = { "thumb", "index", "middle", "ring", "little" };
static const uint8_t FLEX_PINS[FINGER_COUNT] = { A0, A1, A2, A3, A4 };

static int rawMin[FINGER_COUNT];
static int rawMax[FINGER_COUNT];
static unsigned long lastPrintMs = 0;

static void resetRange() {
  for (uint8_t i = 0; i < FINGER_COUNT; i++) {
    rawMin[i] = 1023;
    rawMax[i] = 0;
  }
  Serial.println(F("range reset"));
}

void setup() {
  Serial.begin(SERIAL_BAUD);
  resetRange();
  Serial.println(F("Flex calibration. Flex each finger through its full range."));
  Serial.println(F("Send 'r' to reset. Columns: name raw [min..max]"));
}

void loop() {
  for (uint8_t i = 0; i < FINGER_COUNT; i++) {
    const int raw = analogRead(FLEX_PINS[i]);
    if (raw < rawMin[i]) rawMin[i] = raw;
    if (raw > rawMax[i]) rawMax[i] = raw;
  }

  if (Serial.available() && Serial.read() == 'r') {
    resetRange();
  }

  const unsigned long now = millis();
  if (now - lastPrintMs >= PRINT_INTERVAL_MS) {
    lastPrintMs = now;
    for (uint8_t i = 0; i < FINGER_COUNT; i++) {
      Serial.print(NAMES[i]);
      Serial.print('=');
      Serial.print(analogRead(FLEX_PINS[i]));
      Serial.print(F(" ["));
      Serial.print(rawMin[i]);
      Serial.print(F(".."));
      Serial.print(rawMax[i]);
      Serial.print(F("]  "));
    }
    Serial.println();
  }
}
