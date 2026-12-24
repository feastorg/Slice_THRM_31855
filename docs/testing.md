---
title: "Testing Instructions"
description: "Firmware host tests and the first bench checks for the MAX31855K slice."
---

No board has been built, so there are no bench records yet.

## Firmware, without a board

In `firmware/`: `pio run` builds it, and `make -C test/host` runs the host
tests after `pio pkg install`. CI runs both.

## First board

1. Before power: no short from +12V, +5V or +3V3 to GND.
2. On 12 V, read +5V and +3V3.
3. With this Slice alone on the Loaf and nothing on its outputs: USB in, then switch the
   12 V on, with an oscilloscope on +5V. The peak stays under 5.5 V. This once: normally
   switch the Loaf on first.
4. Load the firmware and open serial at 115200 baud. With nothing wired, all
   four channels read `nan` with code 1 (open).
5. Join T+ and T- with a short copper wire at each terminal in turn. That
   channel alone reads about the board's temperature with code 0. This also
   checks the channel order.
6. Fit an insulated type K probe. Ice water reads about 1 °C and boiling water
   about 100 °C at sea level, each within the limits in the
   [README](https://github.com/feastorg/Slice_THRM_31855#accuracy). A reading
   that falls as the probe warms means T+ and T- are swapped.
7. Repeat the ice water on every channel after 30 minutes in the closed case, with the
   Qwiic load connected, for the correction in the README.
