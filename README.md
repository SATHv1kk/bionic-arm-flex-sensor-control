# Bionic Arm Control Using Flex Sensor

A glove-controlled bionic hand. Five flex sensors sewn to a wearable glove are read by an Arduino, and each sensor drives one servo in a 3D-printed hand. The servos pull nylon tendons routed through the fingers, so the printed hand copies the wearer's finger movement in real time.

**Sathvik Koti** — CAD, firmware, fabrication, and assembly.
Design Project V (MHB4439), B.Tech Mechatronics, Hindustan Institute of Technology and Science, November 2022.

![The assembled hand on its stand](images/build-hand-on-stand.jpeg)

## Contents

| Path | What's in it |
| --- | --- |
| [`firmware/hand_control_program/`](firmware/hand_control_program/) | The original as-built sketch, exactly as it ran on the hardware in 2022. |
| [`firmware/bionic_hand/`](firmware/bionic_hand/) | A rewritten sketch that fixes the known issues in the original. **Not yet run on hardware.** |
| [`tools/flex_calibration/`](tools/flex_calibration/) | A utility sketch that prints raw flex-sensor ranges, used to generate calibration values. **Not yet run on hardware.** |
| [`docs/`](docs/) | Hardware, wiring, calibration, and firmware documentation. |
| [`hardware/bom.csv`](hardware/bom.csv) | Bill of materials. |
| [`images/`](images/) | CAD screenshots and build photos. |

## How it works

A flex sensor is a resistor whose resistance rises as it bends. On its own an Arduino cannot read resistance, so each sensor sits in a voltage divider with a fixed resistor; the junction feeds an analog pin and the Arduino reads a 0–1023 value that tracks finger bend.

That reading is mapped onto a 0–180° servo angle. The servo horn winds a nylon tendon anchored to the fingertip, and the tendon curls the finger. Straightening the finger relaxes the tendon and the joint's own compliance returns it. One sensor drives exactly one servo, so the five fingers move independently.

```
  Glove (transmitter)                Arduino                 Hand (receiver)
  ┌──────────────────┐         ┌──────────────────┐      ┌──────────────────┐
  │ flex sensor × 5  │ analog  │ analogRead()     │ PWM  │ SG90 servo × 5   │
  │ + divider resistor├────────►│ map() → angle    ├─────►│ → nylon tendon   │
  │                  │  A0–A4  │ constrain()      │      │ → printed finger │
  └──────────────────┘         └──────────────────┘      └──────────────────┘
```

The whole loop is local and wired — the "transmitter" glove and "receiver" hand share one Arduino. Nothing is transmitted over RF in this build.

## Hardware

| Item | Qty | Notes |
| --- | --- | --- |
| Arduino Mega 2560 (an Uno also works) | 1 | Needs 5 analog inputs and 5 PWM-capable digital pins. |
| SG90 micro servo | 5 | ~1.8–2.5 kg·cm depending on supply voltage, 0–180°, 9 g. |
| Flex sensor (2.2") | 5 | One per finger. |
| Fixed resistor for divider | 5 | 10 kΩ–47 kΩ; pick to suit your sensor — see [`docs/wiring.md`](docs/wiring.md). |
| 3D-printed hand, forearm, and stand | 1 set | ABS, printed in parts and bonded. |
| Nylon/fishing line | — | Tendons. |
| 5 V supply, ≥3 A | 1 | **Do not power five servos from the Arduino's 5 V pin.** See [Power](#power). |

Full list with rationale: [`hardware/bom.csv`](hardware/bom.csv) and [`docs/hardware.md`](docs/hardware.md).

## Wiring

| Flex sensor | Arduino pin | Servo | Arduino pin |
| --- | --- | --- | --- |
| Thumb | A0 | Thumb | D3 |
| Index | A1 | Index | D5 |
| Middle | A2 | Middle | D6 |
| Ring | A3 | Ring | D9 |
| Little | A4 | Little | D10 |

Those servo pins are the ones used by [`firmware/bionic_hand/`](firmware/bionic_hand/). The original sketch used D0–D4, which is a problem — see [Known issues](#known-issues). Divider wiring and grounding are covered in [`docs/wiring.md`](docs/wiring.md).

## Power

Each SG90 draws roughly 100–250 mA moving and can pull ~700 mA stalled. Five of them stalling together approaches 3 A, which is far beyond what the Arduino's onboard regulator or a 9 V alkaline battery can deliver — attempting it causes brownouts, random servo twitching, and Arduino resets.

Power the servos from a dedicated 5 V supply rated ≥3 A (a UBEC or a bench supply), and tie the supply ground to Arduino ground so the PWM signals share a reference. The Arduino itself can stay on USB.

## Getting started

1. Install the [Arduino IDE](https://www.arduino.cc/en/software). The `Servo` library ships with it.
2. Wire the dividers and servos as above, on a dedicated 5 V servo supply with a common ground.
3. **Calibrate first.** Flash [`tools/flex_calibration/`](tools/flex_calibration/), open the Serial Monitor at 115200 baud, and flex each finger through its full range. Note the min and max per channel.
4. Put those numbers into `firmware/bionic_hand/config.h`.
5. Flash [`firmware/bionic_hand/`](firmware/bionic_hand/) and check each finger tracks. [`docs/calibration.md`](docs/calibration.md) walks through this in detail.

Calibration is not optional. The constants that suit one glove will not suit another — the raw range depends on your specific sensors, your divider resistors, and how the sensors are mounted.

## Known issues

These are real defects in the original as-built sketch, kept in the repo as a record. [`firmware/bionic_hand/`](firmware/bionic_hand/) addresses each one.

- **Servos on D0 and D1.** These are the hardware UART pins that the USB connection uses. Driving servos on them fights the serial port, can make uploads fail, and rules out serial debugging. The rewrite moves every servo to a PWM pin clear of the UART.
- **Hardcoded 800–900 calibration.** `map(raw, 800, 900, 0, 180)` bakes in one glove's readings. The 100-count window is also very narrow, so a small amount of ADC noise swings the servo a long way. The rewrite reads per-finger values from `config.h`.
- **No smoothing.** Raw `analogRead()` noise goes straight to the servo, which jitters at rest. The rewrite applies an exponential moving average and a deadband.
- **`delay(100)` in the loop.** This caps updates at 10 Hz, which reads as visible lag and steppy motion. The rewrite uses a non-blocking ~50 Hz timer, matching the servo's own refresh rate.
- **No input validation.** A disconnected sensor floats and the servo slams to an endpoint. The rewrite flags out-of-range channels and holds the last good position.

## Design notes

- The CAD was done in **Autodesk Fusion 360** (Education License) — the screenshots in `images/` are from Fusion, dated August 2022. Some of the project's written documentation refers to SolidWorks; the Fusion screenshots are the accurate record.
- The hand is printed in **ABS** for impact strength (230–260 °C nozzle, 80–130 °C bed). Fingers print as separate distal, middle, and proximal segments and are bonded, then tendoned.
- The design targets **affordability** — the commercial bionic arms this was benchmarked against cost orders of magnitude more than the parts here.
- **Wrist and elbow are not actuated.** Five servos drive five fingers; the forearm is structure and servo housing only.
- An **accelerometer for wrist/elbow motion** appears in the project's future-scope discussion but was never implemented. There is no accelerometer in this build or in this code.

## Future scope

- EMG sensors in place of flex sensors, so muscle impulse drives the hand directly rather than finger bend.
- Haptic feedback to the glove from fingertip force sensors.
- Wrist and elbow actuation.
- A wireless link (e.g. nRF24L01) to separate the glove from the hand, which is what the industrial and hazardous-environment use cases actually need.

## Gallery

| | |
| --- | --- |
| ![Fusion 360, top view](images/cad-arm-top-view.jpeg) | ![Fusion 360, side view](images/cad-arm-side-view.jpeg) |
| Fusion 360 — forearm and open hand, top view | Fusion 360 — side view, index extended |
| ![Fusion 360, final hand assembly](images/cad-final-hand-assembly.jpeg) | ![Servos and tendons](images/build-servos-and-tendons.jpeg) |
| Fusion 360 — final hand and arm assembly | The build — servos in the forearm, tendons to the fingers |

## References

The literature this project was built on is listed in [`docs/references.md`](docs/references.md).

---

© 2022 Sathvik Koti. All rights reserved. No license is granted for reuse at this time.
