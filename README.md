# 4-Channel Thermocouple, MAX31855K (THRM_31855)

A BREAD Slice that reads four K-type thermocouples. Each channel is a
MAX31855K cold-junction-compensated converter beside its screw terminal,
on a 3.3 V rail from an AP2112K-3.3 LDO fed by the slice's +5V. The Nano
reads them over hardware SPI through level shifters: a 74LVC245A takes SCK
and CS1-CS4 down to 3.3 V and a 74AHCT1G125 brings SO back up to 5 V. 10k
pull-ups hold CS1-CS4 high on the 5 V side, so every converter stays
deselected while the Nano is in reset.

**Board:** S, 70 × 100 mm, 2 layers · **MCU:** Arduino Nano ·
**Generation:** G3 · details in [`slice.yaml`](slice.yaml)

**Site:** [schematic, board renders, fab outputs and case](https://feastorg.github.io/hardware/Slice_THRM_31855/)

## Connections

Screw terminals on the front edge, top to bottom, then the Qwiic port:

| Ref | Label on the board | What it carries |
| --- | --- | --- |
| J3 | T1 | channel 1: pin 1 T− (silk −), pin 2 T+ (silk +) |
| J4 | T2 | channel 2: pin 1 T−, pin 2 T+ |
| J5 | T3 | channel 3: pin 1 T−, pin 2 T+ |
| J6 | T4 | channel 4: pin 1 T−, pin 2 T+ |
| J1 | QWIIC (back silk) | 3.3 V Qwiic: pin 1 GND, pin 2 +3V3, pin 3 SDA, pin 4 SCL |

J2 is the bus socket.

J1 sits behind a PCA9306 level shifter (U9), with 4.7k pull-ups (R10, R11)
on the 3.3 V side; U9's 5 V side takes its pull-up from the bus controller.
R8 and R9, 4.7k pull-ups from the BREAD bus to +5V, are fitted DNP. The bus
I2C level is not defined fleet-wide (bread-infra
`spec/slice/slice-interface-1.md`, "Logic levels and pull-ups"). On the
default stack, Loaf_x004 and a Raspberry Pi with no translation on the Loaf,
the Pi's own pull-ups hold the bus at 3.3 V, and a 4.7k pull-up to +5V would
lift the Pi's pins above 3.3 V. Four THRM slices fitted would also sink
3.9 mA at VOL 0.4 V, past the 3 mA limit (TI SCPS113O §9.1.1). Fit R8 and R9
only on a 5 V stack with no other pull-up.

## Nano pin map

| Pin | Net | Purpose |
| --- | --- | --- |
| D2 | E_STOP | E-stop input, LOW = stop; bus pin 6 through R1 (1k), R12 (100k) pulls D2 low, so an open line reads stop |
| D3 | INT | bus pin 7 |
| D4 | SYNC | bus pin 8 |
| D5 | LED | WS2812B-4020 status LED (D1) |
| D6 | CS1 | channel 1, terminal J3 (T1) |
| D7 | CS2 | channel 2, terminal J4 (T2) |
| D8 | CS3 | channel 3, terminal J5 (T3) |
| D9 | CS4 | channel 4, terminal J6 (T4) |
| D11 | - | not used (the MAX31855K is read-only) |
| D12 | SO (MISO) | SPI data from the selected converter |
| D13 | SCK | SPI clock to all four converters |
| A4 | I2C_DAT | bus pin 4, and J1 through U9 |
| A5 | I2C_CLK | bus pin 3, and J1 through U9 |

## Status

- Built: not yet built. The silkscreen title reads "BREAD Slice / 4-Channel
  Thermocouple (MAX31855K) / SLC_THRM_31855 / G3 r1 11-2026".
- Assembly: snap the JLC panel's rails off and sand the edge before soldering the
  hand parts; a break-off tab sits partly in front of D1.
  Hold J1 while snapping: the other tab sits in front of its mounting pad next
  to pin 4 (SCL).
- Tested: no bench records, and the firmware has not run on a board. Its
  decoding, channel order and fault handling have host tests (see Use).
- Known issues:
  [#5](https://github.com/feastorg/Slice_THRM_31855/issues/5) (leftovers
  after the core v1 round: buck values, input parts, capacitor part numbers
  and packages, J1 placement).

## Use

Firmware: a PlatformIO project in `firmware/`. Build it with `pio run` there;
`make -C test/host` runs its host tests, after `pio pkg install`.

- **Serial**, 115200 baud, every 300 ms: the four temperatures in °C, then the
  four fault codes, for example `25.25, nan, 20.00, 19.75, 0, 1, 0, 0`.
- **I2C**, address 18 (build with `-DI2C_ADR=` for another): a read returns one
  little-endian float per enabled channel, NaN for a channel with a fault. The
  fault codes are on serial only. This is not CRUMBS: the contracts have no
  thermocouple family yet.
- **Enables:** a four-byte I2C write, one byte per channel (0 = off, 1 = on), or
  a serial line such as `1,1,0,1` picks the channels an I2C read returns. All
  are on after a reset. An I2C write of four zeros is ignored, because a
  [CRUMBS](https://github.com/feastorg/CRUMBS) bus scan sends exactly that, and
  so is one with any byte above 1. Only serial (`0,0,0,0`) turns all four off.
- **Status LED:** blue for the first second, then green, or red while the
  e-stop (D2) is LOW. The board drives no outputs, so readings go on through a
  stop.
- **Watchdog:** a 1 s hardware watchdog resets the Nano if the loop hangs. It
  works with the "New Bootloader" (optiboot) and with no bootloader. With the
  old one (ATmegaBOOT) the Nano may keep resetting before it reaches the
  firmware, until its power is cycled: I read that in the bootloader's source and
  have not tested it.

A channel with a fault never shows a temperature. The codes add up:

| Code | Means |
| --- | --- |
| 1 | thermocouple open |
| 2 | thermocouple shorted to GND |
| 4 | thermocouple shorted to VCC |
| 128 | no valid frame: converter missing or unpowered, or SCK, CS or SO broken |

### Coming from the old sketches

This firmware replaces three sketches for the MAX6675 library, which are still
in the [history](https://github.com/feastorg/Slice_THRM_31855/tree/9cd1ee64e0c2a51af27aabee214d31f82a949c2b/firmware).
What changes for a program written for one of them:

- **`THRM.ino`**: the serial line has eight values, not four: the fault codes
  follow the temperatures. There is no `MAX31855 test` line at start. An enable
  line answers `OK` or `ERR: want 1,1,0,1` once, not `Got it!` four times. The
  I2C address (18) and the float reply are the same. Its I2C enables never
  worked: each byte went into one byte of a float, so a write of 0s and 1s
  turned all four channels off.
- **`THRM_I2C.ino`**: it answered at address 13, one float for the channel number
  written before each read, with serial at 9600 baud. Read address 18 instead
  and take all four floats; a channel number written there is ignored.
- **`THRM_Logger.ino`**: there is no SD logging, no `Time [s],Temp 1,...` CSV and
  no 9600 baud output. It used D3, D4, D5 and D10, which this board wires to
  INT, SYNC, the status LED and nothing. Log the serial line on the computer.
