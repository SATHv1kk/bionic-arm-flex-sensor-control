# hand_control_program — the original as-built sketch

This is the sketch that ran on the hardware in November 2022, kept **byte-for-byte unmodified** as the record of what was actually built and demonstrated. It is not the recommended sketch to flash today — use [`../bionic_hand/`](../bionic_hand/) for that.

## What it does

Reads five flex sensors on A0–A4, maps each raw reading from the range 800–900 onto 0–180°, constrains it, and writes it to the corresponding servo. Repeats every 100 ms.

```
flex_1 → A0 → servo_1 → D0
flex_2 → A1 → servo_2 → D1
flex_3 → A2 → servo_3 → D2
flex_5 → A4 → servo_5 → D3
flex_4 → A3 → servo_4 → D4
```

The last two rows are not a typo. The sketch attaches `servo_5` to D3 and `servo_4` to D4, and reads them in that order, so the servo numbering and the pin numbering diverge for the ring and little fingers. The mapping is self-consistent — sensor *n* always drives servo *n* — but it is a trap when tracing wires.

## Why it is superseded

| Issue | Consequence |
| --- | --- |
| Servos on D0 and D1 | These are the hardware UART pins used by USB. Servo traffic fights the serial port: uploads can fail, and serial debugging is impossible while the servos are attached. |
| `map(raw, 800, 900, 0, 180)` hardcoded | The 800–900 window is one specific glove's readings, repeated identically for all five fingers. It will not match a different sensor, a different divider resistor, or a re-sewn glove. |
| 100-count input window | Only ~100 ADC counts span the full 180° of travel, so roughly 1.8° of servo motion per count. ADC noise is directly visible as jitter. |
| No smoothing | Raw `analogRead()` noise goes straight to the servo. |
| `delay(100)` | Caps the update rate at 10 Hz — visible lag and steppy motion against the servo's own 50 Hz refresh. |
| No input validation | A disconnected sensor floats; the reading leaves the 800–900 window, `constrain()` pins it to 0° or 180°, and the servo slams to an endpoint. |

Each of these is fixed in [`../bionic_hand/`](../bionic_hand/).
