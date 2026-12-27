# AC Voltage and Current Sensor (VCAC)

A BREAD Slice that measures AC line voltage through an isolating ZMPT101K
voltage transformer (TR1) and AC current through a ZMCT103C board-mounted
current transformer (TR2) or an external SCT-013-000 clamp on the 3.5 mm jack
J3. Each channel is amplified by an MCP6002, which passes 3.4 Hz to about 2.3 kHz,
with an MCP4161 digital potentiometer setting the gain, and read by the Nano's
analog inputs.

**Board:** S, 70 × 100 mm, 2 layers · **MCU:** Arduino Nano ·
**Generation:** G3 · details in [`slice.yaml`](slice.yaml)

**Site:** [schematic, board renders, fab outputs and case](https://feastorg.github.io/hardware/Slice_VCAC/)

**Safety:** J2 carries mains, rated up to 250 VAC line to neutral, overvoltage
category II, pollution degree 2. **Disconnect the mains before you slide the
front panel off, and before handling the board.** Read
[Mains hazard and rating](#mains-hazard-and-rating) before wiring.

## Connections

| Ref | Label on the board | What it carries |
| --- | --- | --- |
| J2 | MAINS 250 VAC; N, L | mains input: **pin 1 neutral (N), pin 2 line (L)**, both marked on the silkscreen; line runs through F1 |
| J3 | Ext. Jack (back silk) | SCT-013-000 current clamp, 3.5 mm jack; used only when JP1 and JP2 select it |

J1 is the bus socket.

J2 is a Phoenix Contact SPT 2,5/ 2-H-5,0 (1990973) push-in terminal, 400 V
(III/2), 250 V (III/3).

J2's holes are 1.3 mm. Phoenix asks for 1.2 mm, but at JLC's tolerance such a hole can come
out at 1.12 mm. Phoenix's sheet gives no pin size. The 3D model draws the pin 0.8 mm square, which
is 1.13 mm across its corners.

## Mains hazard and rating

**J2 carries mains voltage.**

- **Disconnect the mains at its source before you slide the front panel off.**
  J2 and its wires are behind it. Never re-terminate J2 in place on a live
  supply, although other Slices allow it.
- **The panel must need a tool to come off.** The case's standard front panel
  slides out by hand against a spring detent. Do not connect mains to a cased
  VCAC until its panel is fastened so that it cannot.
- **Always fit an external fuse in J2's line:** 1 A or less, 250 VAC, breaking
  1500 A or more. F1 on the board breaks only 35 A at 250 VAC, less than a wall
  outlet can deliver into a short.
- Rated for mains up to 250 VAC line to neutral, overvoltage category II (equipment
  fed from an outlet, not wired to the building's distribution board), pollution
  degree 2. Category III would ask 3.0 mm between line and neutral, and the board
  has 2.1 mm.
- The voltage divider R13-R9 (5 × 24.9 kOhm, 1206) feeds TR1's primary about 2 mA
  at 250 VAC. The resistors are anti-surge parts (Panasonic ERJ-P08F2492V, 0.66 W,
  1000 V maximum overload).
- The mains side is J2, the fuse F1, R9-R13 and TR1 pins 1-2. Its
  copper is kept 5.6 mm (clearance and creepage, reinforced) from all other
  copper, measured in plan view, so also from copper on the other side of the
  board. It is 5.6 mm from the board edge and 8.1 mm from the mounting holes'
  edges. These figures follow IEC 60664-1 as tabulated in TI SLUP421.
- The board's design rules (`hardware/BREAD_Slice.kicad_dru`) enforce them.
  KiCad's clearance and creepage rules do not compare copper across layers, so
  a rule area, "mains plan view", covers the mains copper plus 5.63 mm on both
  layers. Its outline is fixed: redraw it when mains copper moves.
- TR1 is the isolation barrier between mains and the slice's logic.
- F1, a Littelfuse 372 (TR5) time-lag fuse, 50 mA, 250 V, breaking 35 A at
  250 VAC (37200500431), sits in the line right after J2. It does not open for one
  failed divider resistor, which only raises the draw to about 2.5 mA.
- The current channel touches no mains copper: TR2's primary is the wire threaded
  through it. **Use double-insulated or sleeved wire there,** never bare wire or
  basic insulation alone, and tie it down so that it cannot touch J3's bare pads
  beside the hole: the ZMCT103C's datasheet gives 4500 V isolation but no
  insulation class or approval. The hole runs parallel to the front edge, so the
  wire also comes near R9-R13, which are live and bare: keep it away from them.
  The SCT-013-000 clamps around an insulated conductor. Its own insulation is
  tested at only 1000 VAC, so never put it on a bare one.
- TR1 is a Zeming ZMPT101K, tested at 4000 V, for -40 to +85 °C. **It has no
  safety approval,** and its datasheet states no insulation class, so the board's
  isolation is not certified either.

## Nano pin map

| Pin | Net | Purpose |
| --- | --- | --- |
| D2 | ESTOP_IN | E-stop input, LOW = stop, through the buffer U6 |
| D3 | INT | bus pin 7 |
| D4 | SYNC | bus pin 8 |
| D5 | LED | WS2812B status LED |
| D7 | CS1 | voltage-channel gain pot U3 (MCP4161) chip select |
| D8 | CS2 | current-channel gain pot U5 (MCP4161) chip select |
| D11 | MOSI | MCP4161 SDI/SDO, both pots |
| D13 | SCK | MCP4161 SCK, both pots |
| A0 | VOLT1 | voltage channel output |
| A2 | CURR1 | current channel output |
| A4 | I2C_DAT | bus pin 4 |
| A5 | I2C_CLK | bus pin 3 |

## Status

- Built: not yet built. The silkscreen title reads "BREAD Slice / AC Voltage
  and Current Sensor / SLC_VCAC / G3 r1 11-2026".
- Assembly: snap the JLC panel's rails off and sand the edge before soldering the
  hand parts; a break-off tab sits partly in front of D1.
- Hand parts: A1, D1, F1, J1-J3, R9-R13, TR1, TR2, U3 and U5. The
  others are JLC's, all on the back.
- Tested: no bench records. The first power-up, without mains, is in
  [Testing](docs/testing.md).
- Known limits, simulated with `python3 hardware/sim/check.py` and not measured
  (MCP6002 on 5 V):
  - The voltage channel clips above about 366 VAC, or 517 V peak. With every
    part at its worst tolerance and a 4.9 V rail that falls to 344 VAC, 486 V
    peak, above 250 VAC +10% (275 VAC). These are amplifier limits; the mains
    rating stays 250 VAC.
  - The current channel clips above 10 A RMS of a sine, or 14 A peak, through
    TR2, and at twice that with an SCT-013-000 (20 A, 28 A peak). At worst
    tolerances: 9.5 A, 13.4 A peak, and 19 A, 26.8 A peak. A current with sharp
    peaks clips at a lower RMS: at a crest factor of 3, about 4.7 A through TR2. The
    first stage sets these limits; the gain pots follow it and cannot raise them.
    The SCT-013-000's ±3% is specified from 10 A up only, so below that check it
    against a meter.
  - Harmonics, against 60 Hz: 3rd 1.00, 7th 0.97, 15th 0.87, 25th 0.71.
  - Phase between the two channels, calculated: up to 4.2 degrees at 60 Hz and 4.9
    at 50 Hz with equal codes from 64 to 128, before calibration. I took 5% for the
    C0G capacitors, 1% for the resistors, 80k to 120k for the pots and -40 to +10%
    for the 4.7 uF ones; the -40% is my allowance for tolerance, voltage,
    temperature and age.
- Line to neutral, as drawn, on one layer: 2.113 mm at the least (the neutral
  track to R13's via), and 2.6 mm between J2's pads, ahead of F1. That meets the
  1.5 mm for category II, not the 3.0 mm for category III. Between J2 and TR1 the
  fused line also crosses under the neutral track, with the 1.6 mm board between
  them.
- For the next revision:
  - The gain pots cannot be read back: D11 drives their shared SDI/SDO pin
    directly and D12 is not connected. Drive it from D11 through 4.7 kΩ and
    wire D12 straight to it.
  - 10 µF on BIAS_1 and BIAS_2, so that supply noise does not reach the 2.5 V
    midpoint.

## Use

Select the current sensor with the three-pad solder jumpers JP1 and JP2,
both open as supplied. **Bridge them before any current flows through TR2:** until
then its secondary has no burden, and an open current transformer makes a high
voltage. To select, bridge each one's centre pad to the pad wired to the
on-board ZMCT103C (TR2, pad A in the schematic), or to the pad wired to J3
for an SCT-013-000 clamp (pad B). Use no other SCT-013: the others have a burden
resistor inside and give a voltage, not a current. Set both the same way. The jumpers are on the
back, where the silkscreen marks "THT CT" and "Ext. Jack" beside them.

With J3 selected and nothing plugged in, the jack's tip switch ties the
channel's 2.5 V bias to GND: the first stage sits at 0 V and A2 at 2.5 V, the
same as no current. An SCT-013-000 gives 50 mA at 100 A, which puts 0.125 W in
RB2, the full rating of a usual 0805 part. The reading clips long before that.

RB2 is 49.9 ohm because the ZMCT103C's datasheet gives its 0 to 10 A range with a
50 ohm resistor.

The channel gains are set over SPI through the MCP4161 pots (100k, 257
taps, non-volatile). Gain is not proportional to the code. Simulated at 60 Hz with
100k pots:

| Code | Input | Output swing |
| --- | --- | --- |
| 64 | 250 VAC | A0 1.51 to 3.49 V |
| 96 | 250 VAC | A0 1.22 to 3.78 V |
| 128 | 250 VAC | A0 0.87 to 4.13 V |
| 192 | 120 VAC | A0 1.07 to 3.93 V |
| 96 | 10 A in TR2 | A2 0.63 to 4.37 V |
| 128 | 5 A in TR2 | A2 1.31 to 3.69 V |
| 256 | 1.4 A in TR2 | A2 0.19 to 4.81 V |

**Calibrate each board.** A pot may be 80k to 120k, which moves the gain by
about +17 to -12%:

1. Choose the codes first. Code 96 clips neither output at 275 VAC and 9 A with
   every part at its worst; at code 144 both do.
2. Wait 2 s after power-up and after every change of a code: the 4.7 uF
   capacitors must settle first (after 1 s up to 18 mV is left, after 2 s under
   1 mV, simulated).
3. Measure the voltage and the current with a true-RMS meter on a plain resistive
   load, such as a heater, and store one factor for each channel and code.
4. For power, store the phase shift between the channels on the same load too, for
   the codes you use: with them it moves by up to 2.5 degrees at 60 Hz and 2.9 at
   50 Hz.
   The Nano samples one input after the other: at its usual ADC clock that is
   about 0.1 ms, or 2.2 degrees at 60 Hz.

The 5 V buck starts at about 7.6 V on the bus (8.1 V at most) and stops at about 6.7 V (7.4 V at most), so it
stays off while only USB feeds the Slice. USB still puts about 4 V on the bus of an unpowered Loaf: do not plug
USB into a Slice there. Unplug it before you switch the Loaf off: other Slices may lack this protection.

Firmware: `firmware/` holds a test sketch for the bench, without mains. It prints the mean and the RMS value
at A0 and A2 and the e-stop input, and sets the gain pots; [Testing](docs/testing.md) uses it. It is not a
mains detector, and neither the LED nor a stop says that J2 is off. It does no calibration, and it has not run
on hardware. Never connect a computer while J2 is on the mains: only TR1 is in between, and it has no safety
approval.

**D2 is the stack's e-stop.** Never make it an output and never switch its pull-up on: U6 keeps such a sketch from
holding the other Slices at run, but this Slice would no longer see a stop. Do not run example sketches that use
pins 2 to 5: D3, D4 and D5 are INT, SYNC and the status LED.
([Slice firmware](https://github.com/feastorg/bread-infra/blob/main/spec/slice/firmware.md#e-stop-input))

Sensor datasheets and design notes are in
[`documentation/`](documentation/).
