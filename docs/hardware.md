# Hardware

## Controller — Arduino Mega 2560

The build used a Mega 2560. An Uno works equally well: the project needs 5 analog inputs and 5 PWM-capable digital pins, and the Uno has 6 and 6. The Mega's headroom matters only if you extend the project — wrist and elbow servos, EMG channels, a wireless module.

| Spec | Value |
| --- | --- |
| Operating voltage | 5 V |
| Input voltage (recommended) | 7–12 V |
| Digital I/O pins | 54 (15 PWM) |
| Analog input pins | 16 |
| DC current per I/O pin | 20 mA |
| DC current, 3.3 V pin | 50 mA |
| Flash | 256 KB (8 KB bootloader) |
| SRAM | 8 KB |
| EEPROM | 4 KB |
| Clock | 16 MHz |
| Dimensions | 101.52 × 53.3 mm |

The **20 mA per pin** figure is why the servos are not powered from the board. A signal pin drives the servo's control input only; the servo's motor current comes from the external supply.

## Actuators — SG90 micro servo × 5

| Spec | Value |
| --- | --- |
| Operating voltage | 4.8–6 V (5 V typical) |
| Torque | ~1.8 kg·cm at 4.8 V, ~2.5 kg·cm at 6 V |
| Speed | ~0.1 s / 60° |
| Rotation | 0–180° |
| Gears | Plastic |
| Weight | 9 g |
| Current | ~100–250 mA moving, ~700 mA stalled |

Plastic gears are the weak point. A stalled SG90 strips them, and a finger tendoned too tight stalls its servo continuously. This is the main reason [`docs/calibration.md`](calibration.md) insists on backing the endpoints off rather than forcing full travel.

## Sensors — flex sensor × 5

Resistance rises as the sensor bends — roughly 25 kΩ flat to 100 kΩ at 90°, though this varies by part and should be measured rather than assumed. Each needs a divider resistor to be readable; see [`docs/wiring.md`](wiring.md).

They are consumable. The conductive layer fatigues where the lead meets the substrate, so that is where they crack — usually presenting as a channel that intermittently reads 0 or 1023. `bionic_hand` reports these as faults on serial rather than letting the servo slam.

## Power

This is the part of the build most likely to disappoint, so it is worth being blunt.

Five SG90s approach **3 A** worst-case. The project's parts list carried a 3.2 V 18650 LiFePO4 cell (1200 mAh, 18 A max discharge) and a 9 V alkaline battery, and neither is a working answer on its own:

| Source | Why it does not work alone |
| --- | --- |
| 3.2 V LiFePO4 18650 | Below the SG90's 4.8–6 V range. The cell's 18 A discharge rating is ample, but the voltage is wrong — it needs boosting to 5 V, or two cells in series (6.4 V) regulated down. |
| 9 V alkaline | Internal resistance far too high. It sags under multi-amp draw regardless of the nominal voltage, and its capacity is measured in a few hundred mAh. Fine for the Arduino, useless for five servos. |

**What to use:** a 5 V supply rated ≥3 A. A UBEC fed from a LiPo or a 2S LiFePO4 pack is the portable answer; a bench supply is the right answer while developing. Common the ground with the Arduino and put 470–1000 µF across the rails near the servos.

## Structure — 3D printed, ABS

| Parameter | Value |
| --- | --- |
| Material | ABS (acrylonitrile butadiene styrene) |
| Nozzle | 230–260 °C |
| Bed | 80–130 °C |
| Strength | Very high |
| Flexibility | Very low |
| Durability | High |
| Soluble | No |

ABS was chosen for impact strength — the hand is a mechanism with thin finger segments under tendon load, and PLA is more brittle there. The tradeoff is printability: ABS needs more heat than PLA, prints slower, and wants an enclosure, since it warps and delaminates in a draught.

Each finger prints as three segments — distal, middle, proximal — bonded with superglue after printing, then tendoned with nylon line anchored at the fingertip and wound to the servo horn. The forearm houses the servos; the stand is a separate printed part.

## Design decisions

- **Fusion 360, not SolidWorks.** The CAD screenshots in [`images/`](../images/) are Autodesk Fusion 360 (Education License), dated August 2022. Some of the project's written documentation says SolidWorks; the screenshots are the accurate record.
- **Tendon drive, not jointed servos.** Putting a servo at each joint would be heavier, bulkier, and far more expensive. Tendons let all five servos sit in the forearm and keep the fingers thin — the same approach most open-source prosthetic hands take.
- **One sensor per finger, no coupling.** Fingers move independently, which is what makes the hand mimic a gesture rather than just open and close.
- **Wired, single Arduino.** Glove and hand share one board. The "transmitter/receiver" framing describes the signal path, not a radio link — nothing is transmitted over RF in this build.
