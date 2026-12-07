# Slice_VCAC: AC Voltage and Current Sensor

A BREAD slice that measures AC line voltage through an isolating
ZMPT101B voltage transformer (TR1) and AC current through a ZMCT103C
board-mounted current transformer (TR2) or an external SCT-013 clamp on
the 3.5 mm jack J3. Each channel is band-pass amplified by an LM358 with
an MCP4161 digital potentiometer setting the gain, and read by the
Nano's analog inputs.

## Mains hazard and rating

**J2 carries mains voltage. Disconnect it before handling the board.**

- Rated for mains up to 250 VAC line to neutral, overvoltage category
  III, pollution degree 2. The voltage divider R13-R9 (5 x 24.9 kOhm,
  1206) feeds TR1's primary about 2 mA at 250 VAC.
- The mains side is J2, the fuse F1, R9-R13 and TR1 pins 1-2. It is
  kept 5.6 mm (clearance and creepage, reinforced) from everything else on the
  board, 5.6 mm from the board edge and 8.1 mm from the mounting holes'
  edges. The board's design rules (`hardware/BREAD_Slice.kicad_dru`)
  enforce these figures, which follow IEC 60664-1 as tabulated in TI
  SLUP421.
- TR1 is the isolation barrier between mains and the slice's logic.
- F1, a Littelfuse 372 (TR5) time-lag fuse, 50 mA, 250 V, breaking
  35 A at 250 VAC (37200500431), sits in the line right after J2. It
  opens on a line-to-neutral short on the board; one failed divider
  resistor only raises the draw to about 2.5 mA and does not open it.
  Where the supply can deliver more than 35 A into a fault, protect
  J2's feed upstream as well.
- The current channel touches no mains copper: TR2's primary is the
  insulated wire threaded through it, and the SCT-013 clamps around a
  conductor.

J2 is a Phoenix Contact SPT 2,5/ 2-H-5,0 (1990973) push-in terminal,
400 V (III/2), 250 V (III/3). Pin 1 is neutral (N), pin 2 is line (L);
both are marked on the silkscreen.

## E-stop

Bus pin 6 (E-stop) has a 100 kOhm pull-down to GND on the slice (R22)
and no pull-up, so an open line reads as stopped.

## Documentation

Please refer to the [docs](/docs) for more info.

---

<div align="center">
  <p>
    <img src="https://img.shields.io/badge/Developed_by-UWO--FAST--et--al-orange" alt="Developed by UWO-FAST et al.">
    <img src="https://img.shields.io/badge/Powered_by-Open_Source-blue" alt="Powered by Open Source">
  </p>
</div>