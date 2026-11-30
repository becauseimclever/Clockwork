# Hardware bill of materials

## Scope and status

This is a **provisional inventory, not a fabrication-ready purchase order**, for
the saved Fusion **Clockwork - experiment v13**: four rings, one motor, all 16
Hall sensors, the Pico center, and the three extra motor bracket positions
installed without extra motors. Quantities are per clock and exclude spares,
3D-printed parts and laser-cut plywood. The earlier
[hardware audit](project-spec.md#provisional-m3-hardware-audit) describes the
seconds milestone; the [experiment notes](millisecond-experiment.md) supersede
it where the designs differ.

The counts below combine the documented joints with the v13 Fusion references.
Some screws are drawn as separate head and shaft bodies, and some references
are hidden; neither body count nor visibility alone is a parts count. Screw
lengths are nominal under-head lengths, in millimeters, for fully threaded
M3 socket-head screws unless otherwise specified. Check actual stack thickness,
head and nut fit, tool access, thread engagement, and rear wall clearance
before ordering. In particular, M3 x 21 is a modeled cut-length candidate,
not an assumed off-the-shelf size.

## Screws and nuts by joint

Each screw in this table has one M3 hex nut, including captive nuts.
Front-facing heads and rear nuts are used where practical; the six optional
motor-bracket anchor heads face rearward with nuts forward.

| Joint | Screws | M3 nuts | Notes |
| --- | --- | ---: | --- |
| Base splice plates | 64 x M3 x 14 | 64 | 11 printed X plates and 10 printed bars reuse the original 64 fastener locations. |
| Clock-side cleat | 3 x M3 x 21; 1 x M3 x 25 | 4 | The 25 mm screw replaces one 21 mm screw and also secures the seconds Hall foot. Reuse its cleat nut; do not add another. |
| Lower wall spacers | 8 x M3 x 20 | 8 | Rear washers and nuts in recesses. |
| Rear-retainer standoffs | 16 x M3 x 40 | 16 | Connect rear ring to base. |
| Outer bearing-tab reinforcement | 8 x M3 x 10 | 8 | Two per tab. |
| Additional motor brackets | 6 x M3 x 8 | 6 | Two anchors per position, for all three positions, even without the optional motors. |
| Outer bearing axles | 4 x M3 x 25 | 4 | One per 608 bearing. |
| Hour-to-minute trains | 2 x M3 x 50; 2 x M3 x 40; 2 x M3 x 55 | 6 | A, B and C axles respectively, two trains. C nuts are captive. |
| Minute bearings | 3 x M3 x 60 | 3 | One per 623 bearing. |
| Minute-to-seconds trains | 4 x M3 x 50; 2 x M3 x 40; 2 x M3 x 35; 2 x M3 x 30 | 10 | Across two trains: A and E use 50, B 40, C 35, D 30. |
| Seconds bearings | 3 x M3 x 55 | 3 | One per 623 bearing. |
| Seconds-to-millisecond trains | 6 x M3 x 35; 2 x M3 x 40; 2 x M3 x 45 | 10 | Across two trains: A, C and D use 35, B 40, E 45. A nuts are captive. |
| Millisecond input bracket anchors | 2 x M3 x 20 | 2 | Separate from the two A axle screws. |
| Millisecond bearings | 3 x M3 x 50 | 3 | One per 623 bearing. |
| Driven idler axles | 6 x M3 x 25 | 6 | Three per side. |
| Pico pedestal to base | 4 x M3 x 15 | 4 | Install pedestal before deck. |
| Scale, wire bars and deck keepers | 4 x M3 x 30 | 4 | These replace the old M3 x 16 keepers; do not add the old screws. |
| Hall mounts, independent fasteners | 8 x M3 x 35; 4 x M3 x 40; 3 x M3 x 45 | 15 | Four hour and four millisecond at 35; four minute at 40; three seconds at 45. The fourth seconds mount is in the cleat row. |
| **Socket-head candidate subtotal** | **176 screws** | **176** | Includes all three empty additional motor brackets. |
| Original motor ears | **2 x M3 x 8 countersunk references** | 2 | Existing model conflicts with the standard socket-head requirement. Resolve the mount and recheck length; do not treat these countersunk screws as approved. |

### Consolidated socket-head candidates

| M3 length | Quantity | Breakdown |
| ---: | ---: | --- |
| 8 | 6 | Additional motor-bracket anchors |
| 10 | 8 | Bearing-tab reinforcement |
| 14 | 64 | Base splices |
| 15 | 4 | Pico pedestal |
| 20 | 10 | 8 lower spacers + 2 millisecond input-bracket anchors |
| 21 | 3 | Cleat; nonstandard candidate length |
| 25 | 11 | 4 outer bearings + 6 idlers + 1 shared cleat/Hall foot |
| 30 | 6 | 2 seconds train D + 4 scale/deck keepers |
| 35 | 16 | 2 seconds train C + 6 millisecond train + 8 Hall |
| 40 | 26 | 16 standoffs + 2 minute train + 2 seconds train + 2 millisecond train + 4 Hall |
| 45 | 5 | 2 millisecond train + 3 Hall |
| 50 | 9 | 2 minute train + 4 seconds train + 3 millisecond bearings |
| 55 | 5 | 2 minute train + 3 seconds bearings |
| 60 | 3 | Minute bearings |
| **Total** | **176** | Excludes the unresolved original motor-ear screws and M2 Pico screws. |

Allow **176 M3 hex nuts** for those screws, plus **2 M3 nuts** for the
original motor ears once that mount is resolved: **178 modeled joint locations**
in total. The references generally use a 5.5 mm across-flats, 2.4 mm thick
M3 nut; check the captive pockets and recesses against actual nuts. The pinion
set screw, if retained, is separate and does not have a modeled nut.

## Washers and axle spacers

Dimensions are modeled outside diameter x thickness, with an M3-clearance
bore; verify the actual inside diameter and bearing contact before ordering.
Thin washers and small inner-race washers are **not interchangeable** with
ordinary thicker or wider M3 washers. Counts are individual pieces.

| Modeled washer | Quantity | Placement |
| --- | ---: | --- |
| 7 x 0.5 | 121 | 64 splice, 8 lower spacer, 16 standoff, 8 reinforcement, 7 minute axle/bearing rear, 3 seconds-bearing rear, 15 independent Hall rear. |
| 7 x 0.5, motor ears | 2 | Original motor-ear rear washers; retain only if the redesigned socket-head mount needs them. |
| 7 x 1 | 20 | 4 outer-bearing rear, 10 seconds-train rear, 6 additional motor-bracket anchor heads. |
| 6 x 1 | 27 | 3 millisecond-bearing rear, 10 millisecond train/bracket rear, 6 idler rear, 4 Pico pedestal rear, 4 scale/deck keeper rear. |
| 5 x 0.5, inner race | 12 | 6 minute-bearing front (two per bearing), 3 seconds-bearing front, 3 millisecond-bearing front. |
| 5 x 1, idler thrust | 6 | One on top of each idler; represented with a steel appearance. Confirm purchased versus printed before ordering. |

The four cleat screws and the two minute-train C screws use captive nuts
without separate rear washers in these references. The 608 front and rear
inner-race spacers are modeled as printed pieces with integral axial stops,
not eight additional purchased washers. The original motor-ear washer row is
separate from the 121-piece subtotal.

Train axle sleeves and the minute and seconds train thrust washers are
modeled as printed parts, not included in the washer totals. The 10
millisecond-train upper thrust washers are also shown as black parts, 5 mm OD
x 1 mm thick; confirm their intended material. Six idler sleeves, nominally
5 mm OD x 3.2 mm long, are shown with a metal appearance but are not clearly
specified as purchased or printed; confirm their material, bore and bearing
surface before sourcing. The 6 idler thrust washers above are listed
separately for the same reason. Do not rely on screw threads as bearing
journals without verifying the sleeve and running fit.

## Bearings

| Bearing | Quantity | Nominal bore x OD x width | Location |
| --- | ---: | --- | --- |
| 608 | 4 | 8 x 22 x 7 | Outer/hour ring, one per outboard support. The M3 axle uses a printed sleeve for the 8 mm bore. |
| 623 | 9 | 3 x 10 x 4 | Three each for the minute, seconds and millisecond rings. |

These are simplified bearing envelopes; confirm actual dimensions, inner-race
clamping, axial clearance and running fit.

## Other purchased parts and consumables

| Item | Quantity | Status and selection |
| --- | ---: | --- |
| 5 V 28BYJ-48 geared stepper | 1 | Selected; check actual motor shaft, ear slots, torque and speed. |
| ULN2003 motor driver board | 1 | Selected; location and final wiring are not designed. |
| Raspberry Pi Pico 2 W | 1 | Selected controller; the center is a simplified board reference. |
| M2 heat-set inserts | 4 | M2 thread, 6 mm long, 3.5 mm OD; check the actual insert's recommended bore against the provisional 3.2 mm printed bore. |
| M2 Pico mounting screws | 4 | Length and head fit TBD for the board and inserts; do not confuse insert length with screw length. |
| Disc magnets | 4 | 6 mm diameter x 2 mm thick, one embedded in each ring under its indicator. Grade and polarity to be determined. |
| A3144 Hall-effect switches | 16 | Four per ring; verify actual package, pinout, switching distance and polarity. |
| M3 pinion set screw | TBD | Historical concept only; size, length, retention and compatibility with the actual pinion/shaft remain unresolved. Do not assume it is a standard socket-head mounting screw. |
| Insulated 22 AWG wire | Length TBD | Measured insulation OD 1.25 mm; 40 straight segments are layout references, not 40 complete wire lengths. Routing and storage are unfinished. |
| Sensor interface, pull-ups, connectors and insulation | TBD | Design the supply and open-collector interfaces; Pico inputs must not be pulled up to 5 V. Determine resistor values/counts and any other interface parts from the final circuit. |
| 5 V supply and power wiring/connectors | TBD | Select for the actual motor, controller, any lighting and startup/load requirements; not sized or located. |
| Wall rail screws and suitable anchors | 2 screw locations; anchors/type TBD | The modeled rail has two 5 mm nominal holes. Select screws and anchors or structural support for the actual wall and assessed clock load; do not rely on bare drywall. |
| Adhesive | Amount/type TBD | Glue is approved for the specified hand tabs, printed numbered face and printed gear sectors to plywood; CA glue is approved for magnet retention. Other bonded joints require separate approval. |
| WS2812B/NeoPixel LEDs and interface | Optional; quantity TBD | Lighting is planned but not designed. A suitable 3.3 V-to-5 V data level shifter and correctly sized power are needed for 5 V LEDs. |

## Optional additional motors

For **each** motor actually installed at the three already-counted bracket
positions, add:

- 1 x 5 V 28BYJ-48 and an appropriate driver; power and synchronization are
  not designed.
- 2 x M3 x 6 socket-head motor-ear screws, 2 x M3 nuts, and 2 x 7 mm OD
  x 0.5 mm rear washers, as modeled. Check actual motor ear fit.
- Additional electrical wiring, connectors and power capacity, quantities TBD.

For all three additional motors, multiply those counts by three. Do **not**
add another six M3 x 8 anchors, six nuts or six 7 x 1 mm washers: the bracket
anchors are already in the base assembly above.

## Before purchasing or assembly

- Replace the conflicting countersunk motor-ear design with a verified standard
  socket-head solution; verify the three M3 x 21 candidates and the shared
  M3 x 25 cleat/Hall screw against real material and wall clearance.
- Confirm every washer's dimensions and whether the idler and millisecond
  thrust pieces are printed or purchased. A change in washer thickness changes
  the required screw lengths and bearing clearances.
- The hour sensor's nominal magnet-to-package gap is about 5.5 mm; the minute
  and seconds gaps are 2.1 mm and the millisecond gap is 1.8 mm. Actual
  detection, polarity and mounting must be tested. The sensor leads and full
  wiring routes are not modeled.
- The wall mounting, gear meshes, printed joints, torque, fastening, assembly
  access and all moving clearances are provisional. Establish the final load
  and test the complete mounting before hanging the clock.
