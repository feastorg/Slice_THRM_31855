---
title: "Architecture Overview"
description: "How the MAX31855K thermocouple slice is built: signal path, supplies and bus."
---

Four type K thermocouples, one converter each, read by an Arduino Nano. The
connectors, the pin map and the limits are in the
[README](https://github.com/feastorg/Slice_THRM_31855#readme).

## Signal path

Terminal (J3-J6), 10 nF across the pair (C5, C6, C18, C8), then a MAX31855K
(U2-U5) on the back of the board beside its terminal. The converter's own die
is the cold junction, so it sits next to the terminal and away from the
regulators. There is no series resistor and no input protection beyond the
chip's.

All four converters share SCK and SO, with one CS each. U7 (74LVC245A) takes
SCK and CS1-CS4 from 5 V to 3.3 V, and U8 (74AHCT1G125) takes SO back to 5 V.
R2-R5 hold CS1-CS4 high while the Nano is in reset.

## Supplies

- +12V from the bus to +5V: U1 (AP63205), for the Nano, U8, U9 and D1.
- +5V to +3V3: U6 (AP2112K-3.3), for the converters, U7 and the Qwiic port.

## Bus

I2C (A4, A5) goes to the bus socket J2 directly and to the Qwiic port J1
through U9 (PCA9306). The bus e-stop line reaches D2 through the buffer U10
(74LVC1G17), which the Nano cannot drive back; the board drives no outputs, so
a stop only turns the LED red.
