# Changelog

All notable changes to this project are documented here.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

Nothing yet.

---

## [1.0.0] — 2022-11

The project as built for Design Project V (MHB4439).

### Added

- **`firmware/hand_control_program/`** — the original as-built sketch: five flex sensors mapped
  1:1 to five SG90 servos via a hardcoded `map(raw, 800, 900, 0, 180)` calibration
- CAD design (Autodesk Fusion 360): hand, forearm, and stand, printed in ABS
- Tendon-driven mechanism — servos housed in the forearm, nylon tendons routed to each fingertip
- Bill of materials with power-architecture notes

### Known issues (documented, not yet fixed on hardware)

Five defects in the original sketch, catalogued in the README's "Known issues":

- Servos wired to the hardware UART pins (D0/D1), interfering with USB/serial
- Hardcoded, single-glove calibration constants with a narrow 100-count window
- No signal smoothing — raw ADC noise reaches the servo directly
- A blocking `delay(100)` caps the control loop at 10 Hz
- No input validation — a disconnected sensor can slam a servo to its endpoint

---

## Repository history

### Rewrite added — later commit, not yet hardware-validated

- **`firmware/bionic_hand/`** — a rewrite addressing all five known issues above: PWM pins clear
  of the UART, per-finger calibration via `config.h`, an exponential moving average + deadband
  filter, a non-blocking ~50 Hz loop, and fault detection for out-of-range sensor readings
- **`tools/flex_calibration/`** — a calibration utility sketch streaming live min/max ranges
- `docs/` — hardware, wiring, calibration, and references documentation
