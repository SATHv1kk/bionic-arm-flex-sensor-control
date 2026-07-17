# Wiring

## Reading a flex sensor

A flex sensor is a variable resistor — flat it might be ~25 kΩ, fully bent ~100 kΩ, though the exact figures vary by part. The Arduino cannot measure resistance directly, only voltage, so each sensor goes into a voltage divider with a fixed resistor:

```
        5V
         │
    ┌────┴────┐
    │  flex   │   resistance rises as the finger bends
    │ sensor  │
    └────┬────┘
         ├─────────────► analog pin (A0–A4)
    ┌────┴────┐
    │  fixed  │   R_fixed, 10 kΩ – 47 kΩ
    │ resistor│
    └────┬────┘
         │
        GND
```

The analog pin sees `5V × R_fixed / (R_flex + R_fixed)`. As the finger bends, `R_flex` rises and the measured voltage **falls**.

Wired the other way — fixed resistor on top, sensor to ground — the reading rises as the finger bends. Either is fine. [`firmware/bionic_hand/`](../firmware/bionic_hand/) handles both directions, because `rawStraight` and `rawBent` in `config.h` are independent values and `map()` interpolates in whichever direction they imply.

### Choosing R_fixed

Pick `R_fixed` near the geometric mean of your sensor's flat and bent resistance — that puts the widest voltage swing inside the ADC's range. For a 25 kΩ–100 kΩ sensor, `sqrt(25k × 100k) = 50 kΩ`, so a 47 kΩ resistor is a good choice.

This matters more than it looks. The original sketch spanned only ~100 ADC counts of the available 1024, which is why it jittered — a poorly matched divider throws away most of the sensor's resolution. Flash [`tools/flex_calibration/`](../tools/flex_calibration/) and check your spread; if flat-to-bent covers less than ~150 counts, change `R_fixed` before touching anything in software.

## Pin map

Used by [`firmware/bionic_hand/`](../firmware/bionic_hand/):

| Finger | Flex sensor | Servo signal |
| --- | --- | --- |
| Thumb | A0 | D3 |
| Index | A1 | D5 |
| Middle | A2 | D6 |
| Ring | A3 | D9 |
| Little | A4 | D10 |

**D0 and D1 are deliberately avoided.** They are the hardware UART pins the USB connection uses; the original sketch put servos there and paid for it with failed uploads and no serial debugging.

On an Uno, note that attaching any servo makes the `Servo` library take over Timer1, which disables `analogWrite()` PWM on D9 and D10. That does not affect this project — the library drives the servos on those pins itself — but it will bite you if you later try to PWM an LED there.

## Servo connections

Each SG90 has three wires:

| Wire | Goes to |
| --- | --- |
| Orange / yellow (signal) | The Arduino pin from the table above |
| Red (V+) | **The external 5 V supply — not the Arduino 5 V pin** |
| Brown / black (GND) | Supply ground, **and** Arduino GND |

The shared ground is not optional. PWM is a voltage measured against ground; if the servo supply and the Arduino do not share a reference, the servo has no stable idea of what the signal means and behaves erratically.

```
  5V 3A supply ──┬── servo V+ (×5)
                 │
                 └── GND ──┬── servo GND (×5)
                           │
  Arduino GND ─────────────┘        ← common reference, required

  Arduino D3/D5/D6/D9/D10 ───────── servo signal (×5)
  Arduino 5V ────────────────────── flex divider top rail only
```

## Power

Five SG90s pull roughly 100–250 mA each while moving and up to ~700 mA stalled — approaching 3 A worst case. Two things follow:

- **The Arduino's 5 V pin cannot do this.** Its regulator is good for a few hundred milliamps. Loading five servos onto it browns out the board: servos twitch, the Arduino resets mid-gesture, and readings go erratic.
- **A 9 V alkaline battery cannot do this either.** Its internal resistance is far too high; it sags immediately under multi-amp draw. The same goes for a single 3.2 V 18650 LiFePO4 cell, which is below the SG90's 4.8–6 V operating range to begin with.

Use a dedicated 5 V supply rated at 3 A or more — a UBEC fed from a battery pack, or a bench supply while developing. The flex-sensor dividers can stay on the Arduino's 5 V rail; they draw negligible current, and keeping them on the Arduino's reference keeps the ADC readings stable.

A 470 µF–1000 µF electrolytic across the servo supply rails, close to the servos, absorbs the current spikes when several fingers move at once.
