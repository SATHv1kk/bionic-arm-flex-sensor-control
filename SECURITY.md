# Security Policy

## Scope

This repository contains firmware for an academic hardware prototype (a glove-controlled bionic
hand). It is **not production/medical-grade software** and carries no safety guarantees for use
as an actual prosthetic or assistive device.

## Known characteristics

| | Characteristic |
|---|---|
| ⚡ | **No safe-start behavior.** On power-up, servos snap to whatever position the current calibration/reading maps to — there's no slow ramp-in. Keep fingers clear when powering on. |
| 🔥 | **Stalled servos can overheat.** A tendon that's too tight, or a bad calibration that commands an unreachable angle, will stall an SG90 continuously and can strip its gears or overheat it (see `docs/calibration.md`). There's no stall-current sensing or automatic cutoff in this firmware. |
| 🔌 | **Power architecture matters for safety, not just function.** Running five servos off the wrong supply doesn't just fail to work — it browns out the board unpredictably (see `docs/wiring.md` § Power). Follow the documented power setup. |
| 🧪 | **`firmware/bionic_hand/` has not been validated on real hardware yet.** Treat it as a design, not a proven-safe firmware, until it's been through the calibration and verification steps in `docs/calibration.md`. |

## Before you build and power this on

1. Calibrate before first power-on (`docs/calibration.md`) — an uncalibrated glove can command
   out-of-range servo angles
2. Use the specified external 5 V ≥3 A servo supply, never the Arduino's own 5 V pin
3. Keep fingers clear of the mechanism the first time you power it on
4. Watch for a servo straining at an endpoint and cut power if you see or hear one stalling

## Reporting a vulnerability

This is a hardware/firmware project with no network surface and no data-security concerns in the
usual sense. If you find a genuine safety issue (a firmware behavior that could hurt someone
using the device), please open an issue describing it.

## Supported versions

There are no tagged releases; only the current state of the default branch is maintained.

This code is provided for **educational purposes**, without warranty, under the [MIT License](LICENSE).
