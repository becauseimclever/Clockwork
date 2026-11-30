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

## Optional motor positions

Three additional sets of printed brackets attach to new holes in the rear
retainer. Their motor shafts are at +Y, -X, and approximately (195.63, 41.58):
the last is 12 degrees from 03 toward 00 to clear the minute bearing. Motor,
pinion and ear-hardware references are hidden because these motors are
optional. Each position uses two separate printed brackets and two M3 x 8
ring anchors; their socket heads face rearward and nuts forward to clear the
hour gear. The anchors use a 1 mm washer under each head. If a motor is
installed, two M3 x 6 screws retain its ears with socket heads forward and
nuts behind.

The optional motor references sit 1.2 mm lower than the original motor;
their shaft ends are at Z=33.8. The bracket head recesses leave 1.7 mm of
printed material below the heads. Install and access the brackets and motor
ear screws before the hour gear. At the modeled rearward hour-gear limit,
the boss-to-gear axial clearance is only about 0.2 mm. Twenty-four hour-gear
positions at three axial offsets cleared the new brackets and hardware;
24 coupled pinion phases per position had no detected tooth-volume overlap.
Key-path probes also cleared at the modeled assembly stage. Check actual
tools, fasteners, shaft engagement, printed strength and tolerances.

The original motor mount still has the earlier countersunk screw references;
those are not the standard socket-head hardware selected by the user. Extra
drivers, wiring, electrical power, motor synchronization and load sharing
are not designed, and multiple motors must not be assumed to share torque
automatically.

## Rear splice revision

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
the specified M2 x 6 mm x 3.5 mm OD heat-set inserts. The manufacturer did
not specify a bore size, so this is not a validated fit. The insert envelopes
intentionally overlap the smaller bores; M2 screw length remains unspecified.

The printed deck has 40 grooves on 2.54 mm pitch, 1.5 mm wide and 1.2 mm
deep, for the measured 1.25 mm insulated wire. Removable bars retain the
straight wire-fan references; the modeled nominal compression is 0.05 mm.
A two-piece 3 mm plywood lower cover forms an underside storage cavity.
Four integral 3 mm thick radial spokes on the pedestal replace the separate
spacing sleeves. The four M3 x 30 keeper screws also fasten the shared scale,
as described above, and align the deck to the pedestal; no glue is specified.
The spokes occupy part of the cavity and divide the available space, so wire
storage and routing still need to be designed around them.
Four upper openings connect the cavity to the hollow pedestal, and four
4.8 mm wide by 1.6 mm high openings exit at base level. Each base exit can
fit at most three 1.25 mm wires side by side, before adding any separation
or manufacturing allowance; the final routing and exit capacity are not
resolved.

Mount the pedestal to the base first. Slide the two plywood cover halves
around the pedestal below its spokes, position the deck, bars, scale sleeves
and scale halves, and install the keeper screws and rear nuts before mounting
the Pico. The two formerly plugged
access holes in the wire fan have been removed, restoring the grooves through
those positions. Two access holes remain under the Pico, but mounting the
pedestal does not depend on reaching through the deck. Removing the pedestal
later requires removing the platform. The cover split is modeled with
coincident cut edges; account for the 0.1 mm laser kerf and verify the fit
when generating cut paths.

Print the deck flat with its underside on the bed and its standoffs upward;
its central opening now passes through the deck to avoid an 18 mm underside
bridge. Print the pedestal upside down with the spoke tops on the bed. Its
base flange has a nominal 45-degree taper; the pedestal openings and screw
accesses still require short bridges, so verify them with the intended
printer, material and orientation. Neither part has been test printed.

The four-hole mounting choice places plastic and metal near the Pico W
antenna, despite a shallow recess. It does not satisfy the manufacturer's
antenna keep-out recommendation; wireless performance is unverified.
The simplified Pico reference does not include pad geometry or solder joints.
The close spacing between the insert standoffs and the end pins requires
verification with the actual board, wire and soldering arrangement.

The 40 modeled wire bodies show **straight surface segments only**. The
connections from the Pico pads, bend paths around the edge, stored and
insulated unused ends, and protected paths along the base to the still
unlocated ULN2003 driver are not yet modeled. The straight cardinal routes
intersect existing posts, so the final routes require local detours. The
current center is a layout, not a completed wiring or assembly design.

At nominal position, the split pedestal and deck had no detected solid
intersections with other modeled bodies except the intentional insert-bore
overlaps. The four keeper-shaft paths and four upper wire-passage probes
cleared the split parts. A nominal L-key probe cleared the pedestal's base
screws with the deck absent, and simple radial handle probes cleared existing
bodies at the cover nuts. These checks do not guarantee real tool fit or
assembly under tolerances. The 40 straight wire envelopes clear the deck;
the restored groove floors were sampled at both former access holes. Conservative
concentric envelopes around the pedestal and upper deck cleared existing
bodies, but full wire-bend, routing, assembly, wireless and structural
checks remain.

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
