# Contributing

Thanks for your interest in this project.

## What this repository is

A hardware/firmware project for a glove-controlled 3D-printed bionic hand, originally built for
a B.Tech Design Project (MHB4439, November 2022). It's published so others building similar
flex-sensor prosthetics can learn from it and avoid the issues documented in the README's "Known
issues" section.

## Where to start

- **`firmware/bionic_hand/` needs hardware validation.** It's a rewrite of the original as-built
  sketch that fixes five documented defects, but it hasn't been run on real hardware yet. If you
  build this and test it, reporting back what did and didn't work is genuinely useful.
- **Calibration tooling** (`tools/flex_calibration/`) is similarly untested on hardware.
- Improvements to the tendon/mechanical design, alternative sensor wiring, or documentation
  clarity are all welcome.

## The one rule that matters

`firmware/hand_control_program/` reproduces the original 2022 sketch exactly as it ran on the
hardware. Please don't "fix" it in place — if you want to improve on it, work in
`firmware/bionic_hand/` (the rewrite) instead, so the original stays a faithful historical record.

## Reporting a bug

Say which sketch you're using, which board, and what you observed versus expected. If it's a
hardware/mechanical issue, photos help a lot.

## Development setup

1. Install the [Arduino IDE](https://www.arduino.cc/en/software) — the `Servo` library ships with it
2. Wire the flex-sensor dividers and servos per [`docs/wiring.md`](docs/wiring.md)
3. Calibrate per [`docs/calibration.md`](docs/calibration.md) before flashing `bionic_hand`

## Style

- Match the surrounding code style
- Keep servos off pins D0/D1 (the hardware UART) — see the README's "Known issues" for why

## Licensing

This project is licensed under the **MIT License**. By contributing, you agree that your
contributions will be licensed under the same terms.

## Code of Conduct

Participation is governed by the [Code of Conduct](CODE_OF_CONDUCT.md).
