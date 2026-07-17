# Calibration

Calibration is what makes the hand track your hand. It is not a tuning nicety — an uncalibrated glove either barely moves the fingers or slams them to the endpoints, because the raw range a flex sensor produces depends on the specific sensor, the divider resistor, and how tightly the sensor is stitched to the glove. Two gloves built from the same parts list will not share numbers.

## Procedure

### 1. Check the divider first

Flash [`tools/flex_calibration/`](../tools/flex_calibration/) — no servos need to be connected — and open the Serial Monitor at **115200 baud**. You will see a live line per update:

```
thumb=812 [798..905]  index=804 [801..898]  middle=819 [800..902]  ring=808 [799..900]  little=815 [802..899]
```

The first number is live; the bracketed pair is the running min and max.

Hold all five fingers flat, then curl each one fully. Repeat several times so the extremes settle. Then look at the **spread** — max minus min — for each channel.

If any channel spans **less than ~150 counts**, stop and fix the hardware before going further. A narrow spread means the divider resistor is poorly matched to the sensor, and you are throwing away ADC resolution that no amount of software can recover. See [Choosing R_fixed](wiring.md#choosing-r_fixed). A spread of 300+ counts is comfortable.

Send `r` at any time to reset the recorded range and start over.

### 2. Record the extremes

Once the spread is healthy, note each channel's min and max with the finger held at each extreme:

| Finger | Flat (straight) | Curled (bent) |
| --- | --- | --- |
| Thumb | | |
| Index | | |
| Middle | | |
| Ring | | |
| Little | | |

Pull the extremes in by ~5 counts from the absolute min/max you observed. The absolute extremes usually include a noise spike you cannot reliably hit again, and calibrating to a value you cannot reach means never quite reaching full travel.

### 3. Enter them in `config.h`

Open [`firmware/bionic_hand/config.h`](../firmware/bionic_hand/config.h) and replace the placeholder `rawStraight` / `rawBent` values:

```c
static const FingerConfig FINGERS[FINGER_COUNT] = {
  // name       flex  servo  rawStraight  rawBent  angleStraight  angleBent
  { "thumb",    A0,   3,     798,         900,     0,             180 },
  { "index",    A1,   5,     801,         893,     0,             180 },
  // ...
};
```

`rawStraight` is the flat reading and `rawBent` is the curled reading, **even if `rawBent` is the smaller number**. If your divider is wired so readings fall as the finger bends, just enter them that way round — `map()` interpolates in either direction and the sketch handles it.

### 4. Set the servo endpoints

`angleStraight` and `angleBent` are where that finger's servo actually needs to sit, which is a mechanical question, not an electrical one. Tendon anchor position, horn orientation, and how much line you wound on all shift it.

With the servos connected and powered, start conservative: set both to something mid-travel, flash, and widen the endpoints a few degrees at a time until the finger just reaches full curl and full extension.

**Do not leave a servo straining at an endpoint.** A stalled SG90 draws ~700 mA, heats up, strips its plastic gears, and can snap a tendon. If a finger reaches its mechanical limit before the servo reaches the commanded angle, pull the angle back — do not force it. If `angleBent` needs to exceed 180° to curl the finger, the problem is the tendon length, not the number.

Reversed servo direction is fine: swap `angleStraight` and `angleBent`.

### 5. Verify

Flash [`firmware/bionic_hand/`](../firmware/bionic_hand/) and check each finger tracks independently and reaches both extremes without straining. For a live view, set `ENABLE_TELEMETRY` to `1` in `config.h`:

```c
#define ENABLE_TELEMETRY 1
```

which streams raw and commanded angle per finger:

```
thumb raw=812 deg=27  index raw=804 deg=11  middle raw=819 deg=44  ...
```

## Tuning

Once it tracks, three constants in `config.h` shape the feel:

| Constant | Default | Raise it to | Lower it to |
| --- | --- | --- | --- |
| `SMOOTHING_ALPHA` | `0.25f` | Respond faster, at the cost of more jitter | Smooth harder, at the cost of lag |
| `DEADBAND_DEGREES` | `2` | Silence buzzing at rest, at the cost of resolution | Track finer movement, at the cost of noise |
| `UPDATE_INTERVAL_MS` | `20` | — | Nothing gained; 20 ms already matches the servo's 50 Hz refresh |

Chase jitter with `SMOOTHING_ALPHA` and `DEADBAND_DEGREES`, in that order. If the hand buzzes while your hand is perfectly still, raise the deadband first — it is the cheaper fix and costs no responsiveness while moving.

## Troubleshooting

| Symptom | Likely cause |
| --- | --- |
| `fault: <finger> raw=0` or `raw=1023` on serial | Sensor or divider disconnected — that channel is floating. Check the sensor's solder joints; flex sensors fatigue and crack at the lead. |
| One finger pinned at an endpoint, no fault reported | Calibration inverted, or the finger's real range sits outside `rawStraight`–`rawBent`. Re-run the calibration tool for that channel. |
| All fingers twitch when several move at once | Servo supply sagging. See [Power](wiring.md#power) — this is a current problem, not a code problem. |
| Arduino resets mid-gesture | Servos drawing from the Arduino's 5 V regulator. Move them to the external supply. |
| Upload fails while servos are connected | Servos on D0/D1, i.e. the original sketch's pinout. Use `bionic_hand`'s pin map. |
| Finger stutters near full curl | Tendon binding, or the servo stalling against a mechanical limit. Back off `angleBent`. |
