# Millisecond ring experiment

This describes the `Clockwork - experiment` Fusion design, not the saved
"Seconds assembly complete" milestone.
Dimensions are nominal in mm; Z=0 is the front face of the base.
The earlier sections describe v11; the homing layout was saved as v13.
See the [hardware BOM](hardware-bom.md) for the v13 purchased-part inventory
and unresolved fastener choices.

## Ring

- 260 OD, 230 plywood ID, with six 40-tooth printed sectors and six staggered
  3 mm plywood sectors. The module-1 internal gear has 240 teeth.
- The printed teeth occupy Z=28.4–30.8 and the plywood Z=30.8–33.8.
  Twelve 2 x 6 x 1 alignment lips fit 2.2 x 6.2 through-slots. The approved
  printed-to-plywood joint is glued.
- A short inward arrow indicator is integral to a printed sector, not a
  separately glued hand. It projects to radius 105 and sits at Z=34.8–36.8.
- Three 623 bearing references are centered at radius 135 at 15, 120 and
  255 degrees. Their printed rear stops and plywood front plates limit ring
  travel to approximately 0.3 rearward and 0.5 forward. Each uses a standard
  M3 x 50 socket-head screw, front head and rear nut.

## Drives and mounting

Two opposite fixed-axle trains connect the seconds ring to the new ring:

`300/20 x 64/20 x 50/20 x 50/20 x 48/20 x 20/240 = 60`

The four external meshes preserve direction, so the new ring turns once per
second when the seconds ring turns once per minute. This does not imply
smooth or accurate millisecond indication: the existing single stepper's
discrete motion and the additional load remain significant limitations.

Primary axle coordinates follow; the opposite train is rotated 180 degrees.

| Axle | X | Y | Gear | Axle screw |
| --- | ---: | ---: | --- | --- |
| A | -29.611 | 136.833 | 64T / 20T | M3 x 35, captive nut |
| B | -25.116 | 95.074 | 50T / 20T | M3 x 40 |
| C | -14.138 | 61.840 | 50T / 20T | M3 x 35 |
| D | 8.514 | 88.522 | 48T / 20T | M3 x 35 |
| E | 39.419 | 102.694 | 20T / 20T | M3 x 45 |

Both A posts use offset printed brackets to avoid the rear French cleat.
Their axle nuts are captive in side-entry pockets; each bracket has a
separate M3 x 20 through-bolt and rear nut. Install the bracket mounting
screws before the B gears and millisecond ring, which obstruct vertical
key access afterward. Both D bolts now pass through individual 3 mm rear
spacers instead of the reshaped splice plates, with their washers and nuts
behind those spacers. The other axle screws have front socket heads and rear
nuts.

Six additional supported idlers, three per side, mesh from D through
50T–60T–50T gears. They are driven by the train rather than decorative
stationary wheels. Their standard axle screws are M3 x 25, with heads
forward and nuts behind the base.

The seconds B axles were moved outward in this experiment to
(-157.327, 100.557) and its opposite, with new base holes. Their old base
holes remain. The seconds trains and seconds ring were rephased; the saved
milestone was not changed.

## Checks and limitations

- After recompute, 24 coupled positions of each seconds train and each
  millisecond train had no detected tooth-volume overlap. The three
  successive idler meshes were also sampled at 24 positions per side.
- Sampled stop checks cleared at -0.29 and +0.49 axial travel and detected
  engagement just beyond the nominal -0.3 and +0.5 stops.
- Four tooth phases at the input and output cleared the ring and plywood at
  both modeled ring-travel limits and both axle-travel limits. The output
  pinion is only 2 mm thick: its minimum calculated axial tooth overlap is
  approximately 1.1 mm at the ring's forward limit.
- The closest calculated pinion-to-plywood axial clearance at combined travel
  limits is approximately 0.3 mm at both the seconds input and millisecond
  output. These are tight nominal dimensions, not tolerance guarantees.
- Nominal solid-interference checks found no overlaps for the added supports,
  hardware and idlers against the existing assembly. Front key probes found
  no blockers for the gear-axle heads at the modeled position; the offset
  bracket anchors require the earlier assembly order above.
- The indicator and gears occupy part of the central opening. These ring
  checks predate the stationary center; its full swept clearances remain to
  be verified.

These are geometric and sampled-motion checks, not a motor torque, stiffness,
backlash, wear, or fabrication-tolerance validation. No Fusion motion joints
or firmware have been added.

## Shared minute and seconds scale

A stationary, 3 mm plywood ring spans radii 92–105 at Z=46.8–49.8. It
has 60 engraved ticks and shared 00, 05, ... 55 numerals; 00 is at +Y.
Two laser-cut halves, each approximately 210 x 119 mm, fit the stated
300 x 200 mm laser envelope when oriented accordingly. Four integral arms
and 9.3 mm printed sleeves support the scale from the Pico center's four
keeper positions. M3 x 30 screws replace the former M3 x 16 screws and
clamp the scale, sleeves, wire bars, deck, pedestal spokes and lower cover,
with heads at the front and nuts behind.

All four indicators use a 7 mm shaft and a 16 mm wide arrowhead. The hour
hand points outward to radius 244.5 and extends inward to radius 188, at
Z=50–52. The minute, seconds and millisecond indicators point inward to
radius 105, the scale's outer edge. Their upper pointers are at Z=59–61,
54.6–56.6 and 34.8–36.8 respectively. The seconds hand now has a single
3 x 5 mm riser directly above its existing glued ring tab, rather than a
lower radial arm and an inner riser. Its upper arrow joins that riser.
Modeled appearances are white for hours, yellow for minutes, cyan for
seconds and orange for milliseconds. The millisecond indicator is integral
to a printed gear sector: its orange faces represent a finish or multicolor
print, not a separate part.

The minute and seconds hands and the millisecond pointer each cleared the
other currently visible modeled bodies at 360 sampled angular positions and
three axial offsets, excluding their own co-rotating gear. The simplified
seconds hand also cleared its own ring at the nominal position and the
minute hand at 360 relative angles and nine combinations of axial offsets.
The hour hand's earlier 72-position check also excluded its co-rotating gear.
The minute and seconds upper pointers have at least 1.42 mm axial separation
at the sampled travel extremes. The hour pointer has approximately 0.97 mm radial
clearance to the minute hand's outer end and 0.51 mm axial clearance to the
minute bearing screw heads at its rearward limit. Rotate the hour hand clear
for access to those screws. These are sampled CAD checks, not continuous
motion guarantees.

Sketches, construction geometry, origins and joint markers are hidden in the
assembly view; bodies retain their existing visibility settings.

## Optional motor positions (retired)

The following describes the earlier 28BYJ-48 design. All three optional tab
pairs, holes and countersinks are now suppressed; the south position remains.

The three optional positions are direct mounts on integral tabs in the four
P19-P24 rear-retainer quarters: +Y, -X, and 12 degrees from +X toward +Y.
They replace the six T073 printed brackets and their ring-anchor hardware.
Each position has two 3.4 mm through-holes with 6 mm, 90-degree countersinks
from the ring front. Countersinks are a post-laser operation. Install an
optional motor with the same two M3 x 8 countersunk screws, rear washers and
nuts as the primary motor. The six old bracket-anchor holes are filled.

The three optional motor occurrences now sit in the primary motor plane;
their shaft ends are at Z=35 mm. These locations are alternatives, not
simultaneously engaged drives. The former 1.2 mm offset and 0.2 mm bracket
clearance no longer describe the model. At the current assembly position,
interference checks found no positive-volume intersections between each
optional motor and pinion, the rear retainer, the printed hour-gear sectors,
or the plywood bearing track. This is a static CAD check only; it does not
verify full gear travel, assembly access, tooth load, actual fastener fit,
plywood strength or tolerances.

The original motor mount still has the earlier countersunk screw references;
those are not the standard socket-head hardware selected by the user. Extra
drivers, wiring, electrical power, motor synchronization and load sharing
are not designed, and multiple motors must not be assumed to share torque
automatically.

## Rear splice revision

This section records the earlier eight-sector design. The subsequent
four-quarter base cleanup retained five X pieces, six bars and three axle
spacers; use the [current part inventory](part-identifiers.md).

The 16 former plywood splice plates are now two repeatable printed shapes:
11 identical X-shaped pieces and 10 identical straight bars, used in five
pairs. The X pieces are 40 x 40 x 3 mm. Each bar is 40 x 13 x 3 mm, with
two 3.4 mm holes on 24 mm centers and a common 7.6 mm diameter edge relief.
Orient each bar's relief toward the middle of its splice. Each bar crosses the
seam and uses two of the original M3 fasteners, one in each base sector. The
five paired locations avoid intervening axle bolts; five separate 3 mm printed
axle spacers preserve the existing rear clamping stacks. No splice glue is
specified.

CAD solid-intersection comparisons confirm that all 11 X pieces match each
other and all 10 bars match each other after rotation and translation. The
notch edge is at least 10.09 mm from either bar fastener center. All 64
existing splice-fastener washer footprints had nominal plate support before
standardizing the notches. Verify printed strength, fit and actual joint
loading.

## Provisional Pico center

The provisional center is an 86 mm diameter printed deck above a separate
hollow base-mounted pedestal. The saved v3 retains the original one-piece
center. A
simplified 51 x 21 x 1 mm Pico 2 W reference has its USB end toward 00 (+Y).
Four mounting standoffs have 6 mm deep, provisional 3.2 mm insert bores for
the specified M2 x 6 mm x 3.5 mm OD heat-set inserts, each with a 0.4 mm x 45
degree lead-in chamfer at the open end to ease insert alignment. The manufacturer did
not specify a bore size, so this is not a validated fit. The insert envelopes
intentionally overlap the smaller bores; M2 screw length remains unspecified.

The printed deck has 40 grooves on 2.54 mm pitch, 1.5 mm wide and 1.2 mm
deep, for the measured 1.25 mm insulated wire. Removable bars retain the
straight wire-fan references; the modeled nominal compression is 0.05 mm.
A two-piece 3 mm plywood lower cover forms an underside storage cavity.
Four integral 3 mm thick spokes on the pedestal halves replace the separate
spacing sleeves. Following breakage during build-plate removal, T074 and T075
have straight bars in the z 29-32 mm layer, forming an H in top view instead
of diagonal arms. Each bar is 12.2 mm wide in Y, with rounded keeper eyelets
preserved. The existing top and bottom levels are unchanged so the plywood
cover remains below the bars and the deck sits flush.
The four M3 x 30 keeper screws also fasten the shared scale, as described
above, and align the deck to the pedestal; no glue is specified.
The spokes occupy part of the cavity and divide the available space, so wire
storage and routing still need to be designed around them.
The pedestal is rectangular: a 26 x 56 mm post (hollow 20 x 50 mm) on a
32 x 62 x 3 mm base flange with a 45 degree taper. The N/S walls are solid.
On the +X and -X sides, the H bars reduce the effective top wire-entry
width from approximately 50 mm to 36.8 mm at z 29-32, the 3 mm layer
between the plywood cover and the deck underside. The deck closes the top.
50 mm wide by 5 mm high base exits (z 3-8) on the same sides lead the wires out
over the base plate. The pedestal floor is open; the plywood base beneath it
remains solid. Final routing and bends are not yet modeled.

The pedestal is split into east and west halves, each with two arms and two
external mounting tabs. Four M3 x 15 base screws at (+-20, +-26) mm have
their heads on the tabs and rear washers and nuts behind the base plate.
The four base-plate holes are in sectors 02, 03, 06 and 07. The arms attach
along the solid N/S walls and carry the keeper-screw holes.

Each half has a removable grooved guide and an opposing clamp bar. Each guide
has **one row of 20** vertical 1.4 mm-wide grooves on 1.8 mm pitch, for 40
wires total. Two M3 x 12 socket-head screws per side pass through the pedestal
wall and guide to M3 nuts in the clamp bar; the heads face outward. End stops
limit the nominal gap in each 0.8 mm-deep groove to 1.2 mm, approximately
0.05 mm compression on 1.25 mm insulated wire. Tighten carefully and verify
the fit on actual wire: printed tolerances, compression and retention are
untested. The grooves are open at both ends so selected wires can pass down
and out. Individually insulate unused ends; these parts are not electrical
connectors or strain relief. Leave slack to remove the deck.

Mount both pedestal halves to the base, slide the grooved guides into their
side-wall slots, and position the wires and clamp bars. Fit the nuts and
clamp screws from the sides. Slide the two plywood cover halves
(26.4 x 56.4 mm modeled rectangular opening) around the pedestal below its arms,
position the deck, bars, scale sleeves
and scale halves, and install the keeper screws and rear nuts before mounting
the Pico. The two formerly plugged
access holes in the wire fan have been removed, restoring the grooves through
those positions. The deck's under-Pico access pockets were removed because
the pedestal mounting screws are on the outside tabs. Removing the pedestal
later requires removing the platform, guides and clamps. The cover split is modeled with
coincident cut edges; account for the 0.1 mm laser kerf and verify the fit
when generating cut paths.

Print the deck flat with its underside on the bed and its standoffs upward;
its central opening now passes through the deck to avoid an 18 mm underside
bridge. Print the pedestal halves upside down with the arm tops on the bed.
Inspect guide and clamp orientation and supports in the slicer, and test the
grooves and clamping with actual wire before fitting the full set. The base
flange has a nominal 45-degree taper; only the base exit notches may need
short bridges, so verify them with the intended printer, material and
orientation. The reinforced halves have not been test printed. Let the bed
cool and release the parts without prying on the arms; check strength, cover
fit, wire routing, and base-screw tool access during assembly. The base
mounting and keeper holes were checked open in the model, but tool access has
not been validated.

The four-hole mounting choice places plastic and metal near the Pico W
antenna, despite a shallow recess. It does not satisfy the manufacturer's
antenna keep-out recommendation. This is accepted: the supports are plastic and
wood, and the antenna is exposed on the front side, so interference is expected
to be minimal. Wireless performance is unverified; check Wi-Fi range on the
first powered tests.
The simplified Pico reference does not include pad geometry or solder joints.
The close spacing between the insert standoffs and the end pins requires
verification with the actual board, wire and soldering arrangement.

The 40 modeled wire bodies show **straight surface segments only**. The
connections from the Pico pads, bend paths around the edge, stored and
insulated unused ends, and protected paths along the base to the still
unlocated ULN2003 driver are not yet modeled. The separate motor-lead retainers
below provide detoured paths from all four motor positions toward the center;
they do not complete the Pico-to-driver wiring. The current center remains a
layout, not a completed wiring or assembly design.

At nominal position, the pedestal halves, guides, clamps and modeled clamp
hardware had no detected solid intersections with nearby modeled bodies.
Twenty 1.248 mm wire cross-sections per side cleared the parts at six sampled
heights. These checks do not establish wire bends, retention or real tool fit or
assembly under tolerances. The 40 straight wire envelopes clear the deck;
the restored groove floors were sampled at both former access holes. Conservative
concentric envelopes around the pedestal and upper deck cleared existing
bodies, but full wire-bend, routing, assembly, wireless and structural
checks remain.

## Motor-wire retainers (v21)

Historical only: all 19 motor-wire combs and their hardware are retired and
hidden. Their existing base holes remain, but the combs are not required.

All body and occurrence visibility was restored, including the optional motor
references. The new **Motor wire retainers - four routes** group contains 19
two-piece printed retainers: five each south, west and east, and four north.
Drivers remain unplaced; these routes stop near the center pedestal.

Each saddle is 24 mm across the wires, 8 mm along them and 2.6 mm high.
The removable top bracket is 24 x 8 x 2 mm. Complementary grooves form five
1.4 mm circular passages on 2 mm pitch for the measured 1 mm insulated motor
leads. The entrances flare to 1.9 mm diameter. These are loose wire guides,
not compression clamps, electrical connectors or verified strain relief.
The assembled plastic is 4.6 mm high and standard socket heads reach z=7.6 mm.

Two M3 x 16 socket screws per assembly pass through 3.4 mm holes on 18 mm
centers, the saddle and the 6.35 mm base. Heads face forward; a 7 mm OD x
0.5 mm rear washer and standard 5.5 mm AF x 2.4 mm M3 nut sit behind the
base. The nominal stack leaves 2.15 mm of screw beyond the nut. No special
head or cut-length fastener is needed. The 38 base holes are in sectors
01 (10), 02 (1), 03 (7), 05 (10) and 07 (10).

Retainer centers below are model XY coordinates in millimeters, with the
clock center at (0,0), north +Y and east +X. Grooves run N/S on the north
and south routes and E/W on the east and west routes.

| Route | Retainer centers, outside toward center |
| --- | --- |
| South | (35,-185), (35,-158), (55,-115), (35,-80), (25,-45) |
| North | (-35,185), (0,122), (-35,73), (-25,45) |
| West | (-177,-20), (-150,-20), (-115,-20), (-65,-20), (-40,-20) |
| East | (175,20), (145,20), (120,20), (65,20), (40,20) |

Provisional wire centerlines, in the same coordinates:

- South: (15,-198) -> (35,-198) -> (35,-158) -> (35,-152) ->
  (55,-152) -> (55,-108) -> (35,-86) -> (35,-74) -> (25,-51) -> (25,-35).
- North: (0,198) -> (-35,198) -> (-35,179) -> (0,148) -> (0,116) ->
  (-4,110) -> (-4,84.4) -> (-35,84.4) -> (-35,73) -> (-35,67) ->
  (-25,51) -> (-25,45) -> (-25,35).
- West: (-198,-8) -> (-198,-20) -> (-177,-20) -> (-115,-20) ->
  (-65,-20) -> (-40,-20).
- East: (198,35) -> (184,20) -> (175,20) -> (120,20) -> (65,20) -> (40,20).

These are layout corridors, not modeled wire bends. Keep leads straight
through each retainer before turning. The north crossing at y=84.4 mm,
x=-4 to -35 mm needs the five leads bunched within 5.5 mm before fanning
back to the grooves. Its nominal obstacle margin is only about 0.9 mm;
other route margins are also tight. Actual wire bend radius and installation
tolerances still need checking.

Print saddles flat with grooves upward. Flip top brackets onto their flat
exteriors so their grooves also print upward. Fit the retainers and rear
hardware before overlying gears, lay the five leads in each saddle, then
fit the removable brackets without crushing the insulation. Leave slack at
motors and center; do not assume front hex-key access through assembled gears.

The 152 new solid bodies (38 printed parts and 114 hardware references) had
no detected positive-volume intersections with existing or new bodies.
One-millimeter wire probes cleared all five channels in a representative pair.
The lowest modeled gear/hand/track body is at z=10 mm, giving 2.4 mm nominal
axial separation above the screw heads; this does not establish full running
clearance under tolerances. Base material removal matched 38 complete holes.
Both STL meshes were checked for closed, consistently oriented edges and
correct millimeter dimensions; exported base circles match the model.
Test-print one pair and check wire fit, bending, tool access, fastening and
running clearance before making the full set.

## Homing layout (v13)

Each printed ring gear has a concealed 6 mm diameter by 2 mm thick magnet
pocket directly beneath its indicator. The pocket diameters are 6.2 mm and
the four separate printed covers are 6.15 mm diameter and 0.3 mm thick.
The magnet and cover references sit flush or recessed at the back of each
gear. CA glue was approved for retaining the magnets; the separate covers'
retention remains to be finalized. The pockets leave approximately 0.45 mm
of material above them in the nominal tooth-layer thickness.

Four A3144 body references and printed arm-and-riser mounts are positioned
90 degrees apart for each ring. The listed times are nominal geometric
magnet-to-sensor alignments, measured clockwise from 00 at +Y:

| Ring | Magnet radius | Sensor offset | Nominal alignments |
| --- | ---: | ---: | --- |
| Hour | 222 mm | 15 degrees | 01:00, 07:00, 13:00, 19:00 |
| Minute | 189 mm | 3 degrees | 00:30, 15:30, 30:30, 45:30 within the hour |
| Seconds | 155 mm | 0 degrees | 0, 15, 30, 45 seconds |
| Millisecond | 125 mm | 3 degrees | 8.333, 258.333, 508.333, 758.333 ms |

These are not guaranteed electrical switching points: sensor sensitivity,
polarity, hysteresis, direction, magnet grade and ring travel affect the
trigger. The nominal magnet-to-package-face gaps are approximately 5.5 mm
for hours, 2.1 mm for minutes and seconds, and 1.8 mm for milliseconds;
the hour sensor sits behind the plywood rear retainer. Confirm that the
actual magnets and sensors switch reliably over their full travel before
relying on the layout.

Fifteen 3.4 mm base holes and front socket-head M3 hardware are modeled.
The four hour and four millisecond mounts use M3 x 35 screws; the minute
mounts use M3 x 40 and three seconds mounts use M3 x 45. The remaining
seconds mount reuses a cleat fastener with a 4 mm printed foot and an
M3 x 25 replacement. Install the mounts before the rings and rear retainer
obstruct screw access. The straight risers and arms can be printed on their
sides; most 7.5 mm posts step down to 6 mm arms, and the bores and sensor
slots may need short bridges or limited support. The sensor slot and its
retention are nominal, not a verified fit for the actual A3144 package.

At the assembled position, the mounts, sensor bodies and mounting hardware
had no detected solid intersections with visible bodies or the optional motor
references. These checks do not prove clearance throughout motion or assembly.
The sensor references have no pins: straight 8 mm lead probes hit gears at
the minute 45:30 and millisecond 8.333 positions. Short leads bent downward
just outside the arm cleared the current-position probes there, but full
insulated wire routing, bend clearance during motion and solder joints are
not modeled. The A3144 requires a suitable supply and open-collector output
interface; a Pico input must not be pulled up to 5 V. Switching gap, magnet
polarity, electrical design, lead routing and print fit remain unverified.
