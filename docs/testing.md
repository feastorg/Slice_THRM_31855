---
title: "Testing Instructions"
description: "First power-up and first checks for the MAX31855K slice."
---

# Testing

The board is not built, so nothing has been measured. Values marked "calculated" are mine. The firmware in
`firmware/` exists and has not run on a board. Its host tests run with `make -C test/host` there, after
`pio pkg install`, and in CI.

- **You need:** a bench supply with a current limit, a multimeter, an oscilloscope, a short copper wire, ice
  water, and a Loaf with an
  [e-stop chain](https://github.com/feastorg/Loaf_x004/blob/main/docs/controller-wiring/index.md#e-stop).
  The chain's 5 V comes from a Pi, a USB charger or the second bench supply, minus to the Loaf's GND. For
  steps 10 and 11: a type K probe with an insulated junction. A cheap one will do.
- **Nothing on the board gets hot or moves:** the board has no outputs. What you can destroy is the board,
  with a reversed supply, or with 12 V on J3 to J6: they take 3.6 V at most.
- **"Switch on"** means: the Loaf's 12 V, then USB. **"Switch off"** means: USB out, the 12 V off, then wait
  until the Nano's 5V pin reads below 1 V.
- **If something smokes or gets hot: the 12 V first, at the supply's output switch, then USB.**

## Before power

1. The Nano is not on the board: fit it in a socket, or solder it in after step 4. Look at the board:
   - U1's pin 1, at the `*` on the back, is wetted to its pad: with that joint open, +5V can rise far above
     5 V.
   - U2 to U7 on the back: no solder bridges. The wire openings of J3 to J6 face the board edge.
2. Measure resistance, the red lead on the first point. +5V is the Nano's 5V hole (right row, fourth from
   the top), and GND the second hole of that row. +3.3V is on the back, at the end of C14 nearer U6.
   - J2 pin 2 (12V) to pin 1 (GND), +5V to GND, +3.3V to GND: all climb while the capacitors charge, and end
     well above 100 Ω. Near 0 is a short: find it before any power.
   - U1 pin 1 to +5V: below 1 Ω. If not: solder it again. A probe can hide an open joint.
3. Plug the Nano, still off the board, into USB, and run `pio run -t upload` and `pio device monitor --echo`
   in `firmware/`. Three times a second it prints a line of eight values. If not: do not fit this Nano.
   Either way close the monitor and unplug USB.

## First power

4. Lay the board on something that does not conduct. Nothing on J1 and J3 to J6, and not in the Loaf. Bench
   supply at 12 V, limit 0.1 A, output off: plus to J2 pin 2 or 9 (12V), minus to pin 1, 5 or 10 (GND). Pin
   1 is the top one, by the gear logo. Pin 3, beside pin 2, is the bus clock: 12 V must not touch it.
   **Check the polarity twice: nothing protects this board from a reversed supply.**
   - Output on. It shows less than 20 mA (calculated), +5V reads 4.9 to 5.1 V, and +3.3V reads 3.2 to 3.4 V.
   - +5V from 5.1 to 5.3 V: write it down and go on. U1's sheet gives no limit for so small a load. Anything
     else: output off, back to step 1.
   - Either way output off, and take the leads off J2.

## USB and 12 V together

5. Fit the Nano, USB at the edge with D1: turned round, it puts +5V on a wrong pin. Loaf off, no other Slice
   in it, the slot guide on: seat the board. Connect the e-stop chain, and switch its 5 V on.
   - Oscilloscope tip on the Nano's 5V pin, its ground on the GND pin two above. That ground is earthed:
     never put it on +5V or 12 V.
   - Loaf supply 12 V, 0.5 A limit, plug centre positive (measure). **This once** USB in first, then 12 V.
   - The peak on +5V stays under 5.5 V. If not: 12 V off, USB out, and do not go on. Either way switch off
     and take the oscilloscope off.

## Functions

6. The stop released, nothing on J3 to J6. Switch on. D1 is blue for a second, then green. The lines read
   `nan, nan, nan, nan, 1, 1, 1, 1`: four open thermocouples.
   - `128`: no answer. On all four: check U7, U8 and +3.3V. On one: check that converter, U2 to U5 for
     channels 1 to 4. `2` or `4`: look for a bridge at that terminal and converter.
   - D1 red: the e-stop line is not at 5 V. No lines: check the baud rate, 115200.
7. Join T1+ and T1− on J3 with the copper wire. Channel 1 alone shows a temperature, within 15 °C of the
   room, with code 0: it reads its own chip. The others stay at `nan` and 1. Repeat on J4, J5 and J6 for
   channels 2, 3 and 4. If another channel answers: do not use the board, and open an issue. Then take the
   wire off.
8. Only with a Pi wired to the Loaf as its page says: `i2cdetect -y 1` on the Pi shows `12`, which is
   address 18. If not: check A4 and A5 and the level of the bus.

## E-stop

9. Press the stop: D1 turns red, and the lines go on. Release it: D1 turns green. The board has no outputs,
   so a stop only shows. If D1 stays green: check U10 and R1.

## At its limits

10. Switch off. The probe on J3, its plus on T1+ (the lower screw), its minus on T1−. Switch on, and warm
    the tip in your hand: the reading rises. If it falls, swap the two wires. Then the tip in stirred ice
    water: −5 to 10 °C, and in boiling water at sea level: 94 to 109 °C (calculated, for a probe of
    ±2.5 °C). If not: try another probe, then look at that converter. Boiling water scalds. Keep it below
    and away from the board, and let the probe's cable hang lower than the terminal.
11. The correction in the [README](../README.md#accuracy). Switch off, plug the Qwiic device into J1 (3.3 V
    only) if you will use one, and put the Slice in the closed case. After 30 minutes switched on, read the
    probe in ice water on each channel in turn. Write the four values down: the value minus 1 °C is what you
    subtract on that channel, also when it is negative. If a value is outside −5 to 10 °C: around 50 °C
    means swapped wires, the temperature of the room a short in the cable. Else check that terminal and
    converter.

**A board that passes this page is still not ready for a grounded probe, a bare bead on metal, or any
voltage on J3 to J6.** Also not tested: the values over the bus, INT, SYNC, the Qwiic data lines and the
watchdog.

## Results

Write the values here, then make a
[bench record](https://github.com/feastorg/bread-infra/blob/main/spec/slice/bench-records.md) with the
board's stamp, the instruments and the sketch's commit.

| What (step first) | Expected | Read | Date |
| --- | --- | --- | --- |
| 2: 12V, +5V and +3.3V to GND | well above 100 Ω | | |
| 4: supply current | below 20 mA | | |
| 4: +5V / +3.3V | 4.9 to 5.1 V (5.3 V at most) / 3.2 to 3.4 V | | |
| 5: peak on +5V | under 5.5 V | | |
| 7: channels 1 / 2 / 3 / 4, and the room | within 15 °C of the room | | |
| 10: ice water / boiling water | −5 to 10 °C / 94 to 109 °C | | |
| 11: ice water, channels 1 / 2 / 3 / 4 | −5 to 10 °C | | |
| 3, 6, 8 and 9: as written | yes | | |
