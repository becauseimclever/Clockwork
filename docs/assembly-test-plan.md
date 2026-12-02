# First mechanical test and assembly plan

This plan covers the first physical build from the exports of Fusion
`Clockwork - experiment v13`. The design is provisional and nothing has been
test-printed, so each stage is a go/no-go check. If a check fails, stop and
revise before committing more material.

Assembly-order constraints come from the
[millisecond experiment notes](millisecond-experiment.md), the
[project specification](project-spec.md) and the
[hardware list](hardware-bom.md). Files are in [exports/stl](../exports/stl)
and [exports/dxf](../exports/dxf); see the notes beside them for quantities.

## Stage 0: Parts to have on hand

- Pico 2 W, ULN2003 board, 28BYJ-48 motor and a 5 V supply.
- A3144 Hall sensors (4 are enough for the desk test; 16 for the full build)
  and 6 x 2 mm disc magnets.
- M2 heat-set inserts (6 mm long, 3.5 mm OD), M2 screws, soldering iron and
  22 AWG wire with 1.25 mm insulation.
- Standard M3 socket-head screws, nuts and washers in the lengths listed in the
  hardware list, all stock lengths (no cut-length screws).
- 623 and 608 bearings, and CA glue (approved for magnets and for gluing
  printed sectors to plywood).

## Stage 1: First fabrication queue (small, quick)

Print:

1. Pico centre: the deck (print underside down), both pedestal halves (print
   upside down, arm tops on the bed), both 20-wire guides, both opposing
   clamps and the two deck retaining bars. Check orientation and supports in
   the slicer.
2. One Hall sensor arm for each ring. Each ring's arm differs, so print one of
   each of the four.
3. The magnet covers and one gear sector with a magnet pocket.
4. One motor pinion and one optional motor bracket.
5. The 608 bearing sleeves, inner-race spacers and rear washers.

Laser-cut: the two plywood cavity covers, the two scale halves, and the small
3 mm retainer plates (to check hole fit against your measured plywood).

## Stage 2: Desk electronics test fit

1. Press the four M2 heat-set inserts into the deck standoffs. The 3.2 mm bore
   is a guess; note whether inserts spin or are loose.
2. Test-fit the Pico on the deck, USB end toward 00, and check standoff and pin
   clearance.
3. Lay wire in the grooves (1.5 x 1.2 mm for 1.25 mm wire) and clamp with the
   retaining bars.
4. Test each guide and clamp with actual 1.25 mm insulated wire. Each guide
   has one row of 20 grooves. Fit two M3 x 12 screws and nuts per clamp and
   tighten carefully; verify that insulation is held without damage.
   Individually insulate unused ends and leave slack for deck removal.
   Dry-fit the plywood cover halves; their coincident edges make kerf matter.
5. Wire the Pico, ULN2003 and motor per the
   [GPIO table](../firmware/README.md): IN1-IN4 on GP16-19, Hall sensors on
   GP0-15.
6. Power the A3144 sensors from 5 V. Never pull an input up to 5 V; the
   firmware's pull-ups are 3.3 V.
7. Build and flash the firmware as in the firmware README. Do not leave the
   first powered tests unattended.
8. Put a magnet in the printed pocket and sweep it past an A3144 in its arm.
   Check polarity, slot fit, and that it triggers at the modeled gaps: about
   5.5 mm (hour), 2.1 mm (minute and seconds) and 1.8 mm (millisecond).

**Go/no-go:** inserts hold, wires fit, and the sensors trigger at the modeled
gaps.

## Stage 3: Coupons before the large parts

Run these while the large parts print and cut.

- **Gear mesh:** print one hour-gear tooth sector and the motor pinion. Set the
  200 mm centre distance with a jig, as described in the
  [tooth-sector test note](../exports/stl/hour-gear-tooth-sector-test-v21.md).
  Check binding and backlash.
- **Kerf:** cut one small plywood part and measure it. The DXFs are not kerf
  compensated (laser kerf 0.1 mm).
- **Bearings:** press a 608 into its sleeve and spacer in a reinforcement plate,
  and a 623 into its post.
- **Splice:** bolt two base sectors with one X plate and one bar. Check the
  holes and relief notch.
- **Glue joint:** glue one printed gear sector to its plywood track, using the
  alignment lips, and cure it flat.

**Go/no-go:** the gears run smoothly, holes and bearings fit, the splice lies
flat and the glue joint holds.

## Stage 4: Large fabrication queue

Start once Stage 3 passes, running laser and printer in parallel.

| Laser | Print |
| --- | --- |
| Eight base plate sectors | 11 X splice plates and 10 bars |
| Eight rear retainer ring sectors | 16 rear ring base standoffs |
| Eight front retainer backers | Front retainer number-face sectors |
| Hour, minute, seconds and millisecond bearing tracks and backers | Matching printed gear sectors |
| Bearing-tab reinforcement plates | Gear trains, support posts, sleeves and brackets |

## Stage 5: Assembly order

1. **Base:** bolt the eight sectors together with the X plates and bars,
   64 x M3 x 14 with heads at the front and washers and nuts behind. Place the
   five 3 mm axle spacers first. Check flatness.
2. **Clock-side French cleat** (4 x M3 x 25) and the two lower
   spacers.
3. **Hall mounts**, before the rings and rear retainer block access: hour and
   millisecond M3 x 35, minute M3 x 40, seconds M3 x 45. The fourth seconds
   mount reuses a cleat screw.
4. **Pico pedestal halves** on the base through their exterior tabs with
   4 x M3 x 15. Slide in the guides, arrange the wires and fit the clamps
   with 4 x M3 x 12 screws and nuts. Then fit the cover halves, deck,
   retaining bars and scale halves with their sleeves. Fit the 4 x M3 x 30
   keeper screws and rear nuts before the Pico. The docs do not say whether the
   scale goes before or after the rings; dry-fit first.
5. **Gear trains**, with these constraints:
   - minute A-axle screws before the minute ring;
   - the ten seconds front-headed screws before the seconds ring;
   - millisecond input bracket screws before the B gears and millisecond ring;
   - optional motor brackets before the hour gear.
6. **Motor and pinion** on the rear retainer's plywood tabs. The original motor
   ears use countersunk screws, which conflicts with the standard
   socket-head requirement and is unresolved in the hardware list.
7. **Rear retainer ring** with its 16 M3 x 40 standoffs, then the 608 bearings
   with sleeves, spacers and M3 x 25 axles.
8. **Rings and hands:** seat each ring on its bearings and fit its retainer
   plates. Add the hands last, hour first. Rotate the hour hand clear to reach
   the minute bearing screws.
9. **Front face:** glue the numbered printed sectors to their backers and mount.
10. **Wall:** do not hang the clock until the load path is assessed. Use
    suitable anchors or structure, not bare drywall.

## Watch in the first tests

- Gear mesh margins are tight: about 0.3 mm in places and 0.2 mm at the hour
  gear boss.
- The Pico mounting does not meet the manufacturer's antenna keep-out. This is
  accepted: the supports are plastic and wood and the antenna is exposed on the
  front. Still note Wi-Fi range during the first powered tests.
- Documented wire routes intersect posts and need local detours.
- Print orientation of Hall arms, hands and brackets is as modeled; choose your
  own for supports and layer direction.
- Nominal CAD checks do not establish torque, backlash, tolerance stack-up or
  strength.
