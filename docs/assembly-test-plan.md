# First mechanical test and assembly plan

**Motor transition:** The mechanical motor parts and installation steps in
this plan are for the former 28BYJ-48 drive, not the NEMA 17 replacement. Do not
use them for the new motor; the mount remains to be designed. Firmware now uses
DRV8825 STEP/DIR/EN signals, but wiring and motion calibration are not yet
validated. See the [drive transition](primary-drive-layout.md#nema-17-transition)
and [firmware wiring guide](../firmware/README.md#drv8825-expansion-board-control-wiring).

This plan covers the first physical build from the exports of Fusion
`Clockwork - experiment v13`. The design is provisional and nothing has been
test-printed, so each stage is a go/no-go check. If a check fails, stop and
revise before committing more material.

Assembly-order constraints come from the
[millisecond experiment notes](millisecond-experiment.md), the
[project specification](project-spec.md) and the
[hardware list](hardware-bom.md). Files are in [exports/Fusion/stl](../exports/Fusion/stl)
and [exports/Fusion/dxf](../exports/Fusion/dxf); see the notes beside them for quantities.

## Stage 0: Parts to have on hand

- Pico 2 W, NEMA 17 motor and DRV8825 driver; the motor supply and safe wiring
  remain to be designed.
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
4. Defer the motor pinion until the NEMA 17 drive is redesigned.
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
5. Before wiring a motor, identify the control-board S/V/G pinout and follow the
   [DRV8825 wiring table](../firmware/README.md#drv8825-expansion-board-control-wiring):
   EN/S to GP16, STEP/S to GP17, DIR/S to GP18, and G to Pico GND. Leave the V
   row disconnected from the Pico until the exact board documentation confirms
   its role. Hall sensors use GP0-15.
6. Power the A3144 sensors from 5 V. Never pull an input up to 5 V; the
   firmware's pull-ups are 3.3 V.
7. Follow the firmware README before building or flashing. Clock motion is
   disabled until calibrated; the separate hardware-test program starts the
   motor automatically, so do not run it until wiring is verified. Do not leave
   the first powered tests unattended.
8. Put a magnet in the printed pocket and sweep it past an A3144 in its arm.
   Check polarity, slot fit, and that it triggers at the modeled gaps: about
   5.5 mm (hour), 2.1 mm (minute and seconds) and 1.8 mm (millisecond).

**Go/no-go:** inserts hold, wires fit, and the sensors trigger at the modeled
gaps.

## Stage 3: Coupons before the large parts

Run these while the large parts print and cut.

- **Gear mesh:** print one hour-gear tooth sector and the motor pinion. Set the
  200 mm centre distance with a jig, as described in the
  [tooth-sector test note](../exports/Fusion/stl/hour-gear-tooth-sector-test-v21.md).
  Check binding and backlash.
- **Kerf:** cut one small plywood part and measure it. The DXFs are not kerf
  compensated (laser kerf 0.1 mm).
- **Bearings:** press a 608 into its sleeve and spacer in a reinforcement plate,
  and a 623 into its post.
- **Splice:** test-cut a stepped base-quarter joint in the actual plywood.
  Check kerf, fit, flatness, hole edge distances and alignment, then bolt it
  with the existing X plates and bars. The joint remains removable.
- **Glue joint:** dry-fit two adjacent 90-degree plywood track quarters by their
  dovetail and check that the outside edge is flush; sand the key if it is too
  tight. Then glue one printed gear sector across that seam, using the
  2.5 mm alignment lips, and cure it flat. Spin it against a 608 and confirm
  the seam no longer catches.

**Go/no-go:** the gears run smoothly, holes and bearings fit, the splice lies
flat and the glue joint holds.

### Hour ring drag and experimental idlers

1. With power off, support the clock and ring safely. Disconnect the motor
   and all meshing pinions, and turn the ring through a full revolution.
   Record where resistance changes. Measure radial and axial movement at
   several positions, preferably with a dial indicator; record both total
   movement and tight spots before adjusting anything.
2. Inspect the plywood track and seams for steps, and check ring flatness,
   rubbing at the axial stops or hardware, and contact with each 608.
   Individually spin each bearing; check alignment and that tightened
   fasteners clamp its inner race and spacer, not the outer race. Correct
   the identified rubbing or bearing fault before adding idler load. Do not
   add lubricant until the contact materials and compatibility are known.
3. Print one T110 gear and its support first. Check the actual 623 bearing
   fits and stays in the pocket without cracking it; check the ledge does not
   contact the inner race or shields. Assemble the four specified 5 mm OD
   washers and confirm they clear the 5.4 mm gear bore and bear only on the
   bearing's inner race. Check screw, nut, slot and tool access; with the axle
   tightened, the gear must spin freely. Revise any failed fit before printing
   the remaining idlers.
4. Fit the supports using existing base holes and check LED-wire clearance.
   Set each gear with a little backlash, not forced into the ring. Rotate the
   ring a full revolution, checking all meshes, sector seams, drag and radial
   play. Lock the adjusters and repeat: tightening can shift their setting.
   If any mesh binds, or the needed movement exceeds the available adjustment,
   stop and measure the ring before modifying the design. These idlers cannot
   remove runout caused by an out-of-round or misaligned ring.

### Sectors 1 and 2 test-fit set

The [quarter-assembly exports](../exports/Fusion/test-fit-sectors-01-02/) are a
snapshot of saved Fusion v23, plus the 12 overlapping v24 LED wire clips,
for base sectors 01 and 02 (the upper-right
quarter, X > 0 and Y > 0). The folder contains 110 STL files and 24 DXF
files. Its two base-sector DXFs and diagonal splice and spacer STLs are
obsolete: use the current P03-P04 quarter DXF and current splice quantities
instead. Other parts remain historical snapshots and require
reconciliation with the current model. Print or cut each applicable file once, except cut the
[minute bearing retainer plate](../exports/Fusion/test-fit-sectors-01-02/dxf/minute-bearing-1-plywood-axial-retainer-plate.dxf)
twice: it also serves as the identical seconds retainer plate. Print one
[minute pointer](../exports/Fusion/stl/minute-inward-pointer-with-mounting-tab.stl)
from the main exports; it is identical to the former test-fit copy. Other
separately named instances are still required once each.

Whole parts with solid overlap in that quarter are included, not cropped
pieces: the hour, minute, seconds and millisecond ring sections, front and
rear retainers, local gears, sleeves, posts, splices and mounting pieces.
Boundary-crossing gears and motors also have their associated supports
included, even where those supports extend into a neighboring base sector.
This is a local fit check, not a complete working clock or full-ring support
assembly. Purchased hardware, bearings and nylon washers are not fabrication
files and must be supplied separately.

STLs are millimeters in assembly coordinates; center and drop each whole
part onto the print bed. The outer-bearing sleeve includes the v23 rear
flange and uses an M3 x 30 axle screw. DXFs are millimeters with the
lower-left of each part at 0,0, uncompensated for kerf: use 6.35 mm plywood
for the current base quarter and 3 mm for the other parts. Preserve the `CUT`
and `ENGRAVE` layers on the base quarter and the two scale halves.

### LED clip fit coupon (v24)

Print one [three-wire LED clip](../exports/Fusion/stl/led-three-wire-ca-clip-30awg-0.8mm-od-x49.stl)
glue-face down as exported. Check all three 0.8 mm channels with the actual
insulated 30 AWG wire: the 0.6 mm throats must admit and retain it without
cutting insulation or needing excessive force. Do not glue all 49 until grip
and adhesive compatibility have been tested. CA only the continuous flat
face to the plywood underside; the unmounted PCBs must remain removable.

Use the [LED placement table](project-spec.md#rear-ring-led-underglow-wire-clips-v24)
for the two clips beside each of the 24 LEDs and the extra north-entry clip.
The sector test-fit folder has one file for each of its 12 clips; print each
once and orient its glue face down rather than using its assembly position.
Do not also print 49 copies of the master STL for the quarter test.
Leave relaxed bends at the solder pads, insulate the joints, and verify
floating-board and wire clearance with the mechanisms unpowered before any
rotation test. Hours 03 and 15 have special offset positions to clear gears.
Low-brightness intent does not constitute a current limit: the electrical
budget and LED firmware still need implementation and testing.

## Stage 4: Large fabrication queue

Start once Stage 3 passes, running laser and printer in parallel.

| Laser | Print |
| --- | --- |
| Four keyed base plate quarters | 5 X splice plates and 6 bars |
| Four notched rear retainer quarters | 16 rear ring base standoffs |
| Four notched front retainer backers | Front retainer number-face sectors |
| Hour, minute, seconds and millisecond bearing tracks and backers | Matching printed gear sectors |
| Bearing-tab reinforcement plates | Gear trains, support posts, sleeves and brackets |

## Stage 5: Assembly order

1. **Base:** fit the four keyed quarters and bolt them with the retained X plates and bars,
   32 x M3 x 14 with heads at the front and washers and nuts behind. Place the
   three remaining 3 mm axle spacers first. Check flatness.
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
   - dry-fit the experimental hour idlers and their axle tools before the
     minute ring; final assembly access remains to be verified;
   - the ten seconds front-headed screws before the seconds ring;
   - millisecond input bracket screws before the B gears and millisecond ring;
   - motor installation order remains to be established for the NEMA 17.
6. **Motor and pinion:** defer installation until the south mount and drive
   are redesigned and validated for the NEMA 17.
7. **Rear retainer ring** with its 16 M3 x 40 standoffs, then the 608 bearings
   with rear-flanged sleeves, spacers and M3 x 30 axles. Insert each sleeve
   from behind: its 14 mm OD x 2 mm flange must bear on the back of the
   reinforcement plate. Put the rear M3 washer and nut behind that flange.
   The sleeve tip ends 0.2 mm below the upper inner-race spacer; confirm
   free bearing rotation and that the plywood is captured when tightened.
   Do not use the earlier unflanged sleeves.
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
