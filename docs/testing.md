---
title: "Testing Instructions"
description: "First power-up and first checks for the AC voltage and current slice, without mains."
---

# Testing

The board is not built, so nothing has been measured. If a step fails, switch off, do what it says, and
repeat it before you go on. Values marked "calculated" are mine.

- **No mains on this page.** There is no case yet whose panel needs a tool, and the bare board has live
  parts on it at 250 VAC. J2 gets 12 V AC here and nothing more.
- **Sketch:** there is no firmware yet. Steps 1 to 7 need none. Steps 8 to 11 need a short test sketch:
  - The Nano's D7 and D8 are outputs, HIGH first; D2 is a plain input, **no pull-up**. SPI mode 0 at 1 MHz.
    D5 drives the LED: red while D2 is LOW, else green.
  - `v` or `c` picks the voltage pot (D7) or the current pot (D8); `6`, `1` and `2` write code 64, 128 or
    256 to its volatile wiper (MCP4161, address 0). Every second it prints D2, and from 0.2 s of samples of
    A0 and A2 each one's mean and AC RMS value in mV.
- **You need** a 5 V Nano, and two 1 × 15 sockets for it, soldered in its place; a 12 V bench supply with a
  current limit and an output switch; a meter that reads AC millivolts and AC amperes; an oscilloscope; a
  **12 V AC plug-in adapter, 1 A** (its label says "output 12 V AC" or "12 V ~", from a shop, with an
  approval mark and a square inside a square, so its output is not earthed): the board measures AC, and a
  bench supply gives none; three resistors of 8.2 Ω, 50 W, on a metal plate, as for the Loaf; 2 m of
  insulated wire, at most 1.2 mm over its insulation; the **stop lead**, a wire with 1 kΩ and a switch in
  it; and at the end a Loaf with its e-stop wired.
- **What can hurt:** nothing protects against reversed polarity on J1. The three resistors get hot. **12 V
  AC destroys the board at any point except J2, however small the current.** The adapter's wires go to J2,
  or into the row with the three resistors and the ten turns, and nowhere else. Never leave the three
  resistors out of that row: the turns alone short the adapter. This board drives nothing, so nothing starts
  when the stop is released.
- **"Switch off"** means: the AC adapter out of the wall, then USB out, then the 12 V. Wait until +5V reads
  under 1 V.
- **If something smokes or gets hot: the 12 V first, at the supply's output switch, the AC adapter, then
  USB.**
- **Where to clip.** GND is J1 pins 1, 5 and 10. The oscilloscope's ground is earthed and goes to GND only,
  never to J2, F1, R9 to R13 or TR1's side toward J2. +5V is C3, on the back, the end away from J1.

## Before power

1. **Look.** Lay the board on something that does not conduct, with the Nano out of its socket and nothing
   on J2 and J3. U3 and U5, on the back: pin 1 at its mark. D1 shines out over the nearest board edge, and
   its pin 1 is at the end nearer the bus socket. No flux or solder between J2, F1, R9 to R13 and anything
   else.
2. **Measure,** meter on ohms. A climbing reading can take a minute.

   | Red lead | Black lead | Good | If not |
   | --- | --- | --- | --- |
   | J1 pin 2 (12V) | GND | climbs above 10 kΩ | near 0: a short near U1 or C1 |
   | +5V | GND | climbs above 1 kΩ | near 0: a short near U1, L1, U2 to U5 or D1 |
   | U1 pin 1 (back, at `*`), on the pin itself | +5V | under 1 Ω | solder it: without it +5V can rise far above 5 V |
   | J2 `L` | J2 `N` | 123 to 127 kΩ | open: F1, R9 to R13 or TR1. Less: a bridge there |
   | J2 `L`, then `N` | GND | open | **the mains side is not isolated. Do not use the board** |
   | RB2, one end | the other end | 49 to 51 Ω | RB2 |

3. **Choose the current sensor.** JP1 and JP2, on the back: bridge each centre pad to the pad on the "THT
   CT" side, for TR2. RB2 now reads clearly less than before, as TR2's winding lies beside it. The same
   reading as before: TR2 is not connected. **Never send current through TR2 with these two open:** it then
   makes a high voltage.

## First power

Off the Loaf, J2 and J3 empty, Nano out. 12 V supply: minus to J1 pin 1 ("GND"), plus to J1 pin 2 ("12V"),
**limit 0.1 A**. Put the wires on with the output off, and check the polarity with the meter first. Pin 3,
beside the plus, is the bus clock: 12 V must not touch it.

4. Set 6 V and switch on: +5V stays near 0 V. Raise it slowly to 12 V: +5V comes at 7.1 to 8.1 V and reads
   4.9 to 5.1 V. The supply shows under 10 mA (calculated). Lower it: +5V goes at 6.1 to 7.4 V. At 12 V
   again, in the Nano's socket on J2's side, counted from the end away from "USB", the 12th hole (A0,
   voltage) and the 10th (A2, current) read half of +5V, within 0.1 V.
   - +5V above 5.3 V: the 12 V off at once, then check U1's pin 1. Supply at its limit: back to step 2.
   - +5V missing or late: R24, R25, U1 and L1. A0 wrong: U2 and U3. A2 wrong: U4 and U5.

## Both channels, on 12 V AC and without the Nano

The pots are delivered at code 128, so no sketch is needed. The meter stays on AC volts.

5. **Voltage.** Switch off. **First the adapter alone:** its two bare ends apart and held by nothing you
   touch, the meter's leads clipped to them, then the adapter in the wall. 11 to 20 V AC: right, take it out
   of the wall again. Anything else: out of the wall at once, and do not use it.
   - The adapter's two wires to J2 `L` and `N`: it has no plus and minus. The 12 V on, then the adapter in
     the wall. Measure the AC volts across J2, often 12 to 15 V, then the AC millivolts at A0 (12th hole) to
     GND: 3.9 to 5.6 mV for each volt at J2, so about 55 mV at 12 V (calculated). Unplug the adapter: under
     3 mV.
   - Nothing: RB1, TR1 or U2. Far too much, or the same without the adapter: U2 swings by itself. Look with
     the oscilloscope.
6. **Current.** Switch off, and take the adapter's wires off J2. Wind 10 turns of the insulated wire through
   TR2's hole, and tie them so that they do not touch J3's bare pads. In a row: adapter, 8.2 Ω, 8.2 Ω, 8.2
   Ω, the 10 turns, meter on AC amperes, adapter. The 12 V on, then the adapter: about 0.5 A. Ten turns make
   that 5 A for TR2.
   - Adapter out, a wire in the meter's place, the meter back on AC volts. Adapter in: A2 (10th hole) reads
     1.45 to 2.0 V for each ampere you measured, so about 0.85 V at 0.5 A (calculated). The resistors take 2
     W each.
   - Nothing: step 3, then TR2 and U4. Then switch off, and leave the ten turns for step 9.

## USB and 12 V together

7. Put the Nano in, its USB socket over the word "USB". Load the test sketch, the 12 V off: +5V reads 4.3 to
   5.0 V. 12 V limit 0.3 A. Oscilloscope on +5V, single shot, trigger at 5.3 V. Switch the 12 V on with USB
   in: the peak stays under 5.5 V, and +5V then reads 4.9 to 5.1 V. This once: normally the 12 V comes
   first. Switch the 12 V off, wait 10 s, and repeat with the trigger halfway between the two readings of
   +5V: it must fire, or the first result proves nothing. Take the oscilloscope off.
   - Above 5.5 V: check R24 and R25, and until then never have USB and 12 V on together.

## The gain pots and the e-stop, with the sketch

From here on: 12 V on first, then USB, then the adapter. Wait 2 s after each change of a code.

8. **Voltage.** The adapter on J2 as in step 5. Send `v`, `1`: A0's RMS value agrees with step 5 within 10
   mV. `2`: 29 to 35 mV for each volt at J2 (calculated), about seven times as much. `6`: about 0.6 times
   the first value. A2 does not follow.
   - Nothing changes, or A2 does: check U3's soldering and the pins D7, D11 and D13. Then switch off, and
     take the wires off J2.
9. **Current.** The ten turns as in step 6, without the meter. `c`, `1`: A2 as in step 6, within 10 %. `6`:
   about 0.6 times that. **Not `2`:** at code 256 this current clips. A0 does not follow. Then switch off,
   and take the wire out of TR2.
10. **E-stop.** The LED is red so far. Switch off. The stop lead, closed, goes from +5V to J1 pin 6
    ("ESTOP"), touching no other pin. Take +5V from the Nano's 6-pin ICSP header with a socket wire, not a
    clip: VCC, the pin that reads under 1 Ω to C3 with everything off. Switch on: green, D2 HIGH. Open it:
    red, and the readings go on.
    - LED dark: check D1. Always red: J1 pin 6 should read about 5 V. Check R23, U6 and R26. Always green:
      U6, R22.
    - In both cases switch off, and take the stop lead and the 12 V supply's wires off.
11. **In the Loaf.** J2 empty. Seat the Slice with the Loaf off, no other Slice in it, and its stop pressed.
    Loaf on, then USB: red. Release the stop: green, and A0 and A2 have a mean of half of +5V. Then USB out
    first, and the Loaf off.

**This page never releases the board for mains, and neither does this list.** Some of what is missing:

- the panel must need a tool to come off, and an external fuse must sit in the line (README, [Mains hazard
  and rating](../README.md#mains-hazard-and-rating));
- the insulation is not tested here: a meter works at a few volts, and TR1 has no safety approval, so I
  cannot show that it holds;
- the channels need their calibration on a plain resistive load (README, [Use](../README.md#use)).

Also not tested: an SCT-013-000 on J3, INT, SYNC and I2C.

## Results

| What (step first) | Expected | Read | Date |
| --- | --- | --- | --- |
| Board number, sketch, instruments | | | |
| 2: `L` to `N` / each to GND | 123 to 127 kΩ / open | | |
| 3: RB2, before / after | 49 to 51 Ω / clearly less | | |
| 4: +5V comes, reads, goes | 7.1 to 8.1 V, 4.9 to 5.1 V, 6.1 to 7.4 V | | |
| 5: the adapter alone | 11 to 20 V AC | | |
| 5: A0 for each volt at J2 | 3.9 to 5.6 mV | | |
| 6: A2 for each ampere, ten turns | 1.45 to 2.0 V | | |
| 7: peak on +5V | under 5.5 V | | |
| 8: A0 for each volt, code 256 | 29 to 35 mV | | |
| 9, 10 and 11: as written | yes | | |
