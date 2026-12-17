# Smaller Mk2 clock

## Initial design

The Mk2 is a separate, provisional 24-hour clock with a nominal 300 mm
diameter; projections may extend beyond that diameter. It retains hour,
minute and seconds indicators, driven from the hour ring, and omits the
millisecond ring. It uses the same selected NEMA 17, DRV8825, Pico 2 W and
A3144 sensor concept as the large clock, but its gears may be redesigned.
The motor mount and final drive ratio are not yet established for either clock.
Do not connect the existing 28BYJ/ULN2003 firmware to the DRV8825.

The Pico stays at the centre, with a base opening for routing to electronics
behind the clock. Each of the three rings is intended to have one magnet
and four stationary sensors at the cardinal directions. The 24-hour dial
keeps 00 at the top, 06 right, 12 bottom and 18 left.

## Fusion documents

In the `Clockwork / Smaller Mk2` Fusion folder:

| Document | Initial role |
| --- | --- |
| `MK2-P001 Dovetailed plywood base quarter` | One part definition, used three times |
| `MK2-P003 shaft-opening plywood base quarter` | Drive-side quarter with a provisional shaft opening |
| `MK2-S001 Dovetailed base subassembly` | Three externally linked P001 occurrences and one P003 |
| `MK2-H001 Pico 2 W reference envelope` | Simplified, nonfabricated PCB and USB envelopes |
| `MK2-T001 Pico wire-cover pedestal` | One printed Pico support and wire-passage cover |
| `MK2-P002 one-piece 250T hour gear` | One laser-cut plywood internal gear |
| `MK2-H002 623 bearing reference` | Simplified purchased bearing envelope |
| `MK2-T002 623 bearing axial retainer` | One printed bearing stop, used eight times |
| `MK2-S002 hour ring bearing subassembly` | Externally linked P002, four H002 and eight T002 occurrences |
| `MK2-H003 motor shaft reference` | Simplified, nonfabricated 5 mm shaft envelope |
| `MK2-T003 20T clamping motor pinion` | Printed pinion with a radial M3 screw and nut pocket |
| `MK2-A001 Smaller clock full assembly` | Externally links the subassemblies, references and printed parts; contains the provisional layout sketch |

Part and body names begin with their identifiers, as do manufacturing
filenames. Keep parts, subassemblies and the full assembly in separate linked
documents as the design grows. Respect the Fusion personal-use editable-file
limit and mark documents read-only as needed.

The plywood parts use a pale basswood-style wood-grain appearance; Fusion's
available Pine texture is a visual approximation, not a material assignment.
Printed parts use matte black plastic. The Pico reference is green with a
metal USB connector, and the bearing and shaft references are satin steel.

## Base and layout

Three P001 pieces and one derived P003 piece form a 300 mm OD, 6.35 mm thick
plywood base with a 15 mm diameter central wire opening. Each quarter has one male and one female
dovetail: the opening is 12 mm wide at the neck and 16 mm at the head,
with a 6 mm depth, centred at radius 76 mm. The ideal mating profiles are
coincident: nominal CAD tests found no positive-volume overlap, and a
5-6 mm-high annular slice contained no gaps. This is not a laser-kerf,
wood-tolerance, deformation, strength or physical fit test. The joints do
not by themselves restrain axial separation; removable joint reinforcement
and its fasteners are still to be designed.

The P001 and P003 undersides have 2 mm-high, 0.2 mm-deep identifiers readable
from the rear. Their [provisional DXFs and instructions](../exports/Fusion/smaller-mk2/README.md)
are for an initial joint test, not a released base. Actual plywood thickness,
laser kerf, fit, strength and flatness must be checked before cutting four.
Each quarter has one 3.4 mm pedestal mounting hole and one radial bearing
adjustment slot; P003 also has a provisional motor-shaft opening. No dedicated
joint reinforcement holes are included yet.

The Pico envelope is centred above T001, with USB toward 00. The pedestal's
solid cover hides the wire hole from the front while leaving a 4.65 mm-high
space beneath the cover for wires to turn sideways. Four nominal 3.2 mm
pockets accept the previously specified 3.5 mm OD x 6 mm M2 heat-set inserts
at the Pico's mounting holes. Four 3.4 mm bores at (+/-22, +/-22) mm align
with the base holes. Candidate mounting hardware is four stock M3 x 20
socket-head screws, with rear washers and nuts; they protrude behind the
base, so check wall clearance. The Pico requires four M2 mounting screws;
verify their length, head clearance and engagement with the actual board
and inserts.

The 15 mm hole and side passage are provisional for loose wires, not sized
for connectors. Check the actual wire count, insulation, bend radius, solder
protrusion, heat-set insert fit, electrical isolation, service access and
clearance before assembly. T001 needs print supports beneath its raised
cover and bosses. The rear electronics and wiring are not yet designed.
The full assembly's three
construction circles at radii 85, 105 and 125 mm and their twelve cardinal
points are layout placeholders only, not validated gear pitch circles or
sensor placements. The current base seams also run along the cardinal axes,
so the sensor mounts and seam reinforcement will need a coordinated layout;
do not drill the indicated points as mounting holes.

## Provisional hour ring and bearings

P002 is a one-piece, nominally 3 mm plywood ring, 270 mm outside diameter,
with 250 internal module-1 teeth at a 20-degree pressure angle. Its pitch
radius is 125 mm; nominal tooth tip and root radii are 124 and 126.25 mm.
The profile has approximately 0.05 mm extra space per flank; its involute
flanks and arcs are approximated by straight segments. A one-piece ring
eliminates gear joints and fits the previously stated 279.4 mm square laser
area, but exceeds the 248 x 205 mm printer bed when laid flat. Its rear has a 0.2 mm-deep
identifier. This is an experimental laser-cut gear, not a released drive.

Four 623 bearings (nominal 3 x 10 x 4 mm) guide the outside of the ring at
diagonal positions, with their centres at radius 140 mm. Each base quarter
has a 3.4 mm-wide radial slot, with end centres at radii 138.8 and 141.2 mm.
The nominal edge distance beyond a slot is 7.1 mm. Each bearing is between
two identical T002 stops: a 13 mm OD flange with a 3.4 mm bore, a 4.8 mm OD
inner-race seat and a raised lip with a 10.4 mm ID. The 0.8 mm-high identifier
is recessed into the outward face; check that it prints legibly.

With the base top at Z=6.35 mm, bearings occupy Z=9.35-13.35 mm and the ring
Z=9.85-12.85 mm. The lips extend to Z=9.55 and 13.15 mm, leaving nominal
0.3 mm axial clearance on each side of the ring. At nominal size the lips
clear the bearing OD radially by 0.2 mm. The stops' outer faces are at
Z=6.35 and 16.35 mm; a 3 mm-high standard M3 socket head would reach
Z=19.35 mm, 13 mm above the base. This does **not** establish that the
complete clock or motor fits within 23 mm.

Use four standard M3 socket-head screws from the front, with rear washers
and nuts; select the stock length after measuring the actual stack. An M3 x
25 mm screw is a candidate, not a validated selection. The stops must clamp
the **inner** races without contacting the rotating outer races or shields.
Verify the actual bearing race dimensions, printed bore and lip clearances,
stop stiffness, screw-head and rear-washer fit, and accessible adjustment.
The four supports are statically overconstrained: adjust without preloading
the ring, and check its entire revolution for binding. Clearance necessarily
permits some movement; zero runout is not guaranteed.

The saved assembly has no positive-volume interference among its 22 modeled
bodies at nominal positions. Check laser kerf,
actual plywood thickness and flatness, tooth durability, outer-ring
roundness, bearing drag and axial movement on real parts before building the
remaining trains. Thin plywood may warp and the ring may bind despite the
nominal clearances.

## Provisional motor shaft and pinion

The motor is intended to sit behind the base, but its body, mount and
locating boss are not modeled. H003 represents only a nominal 5 mm diameter
shaft extending 22 mm from a motor face at Z=0. Its centre is at radius
115 mm, 22.5 degrees counterclockwise from +X, or approximately
X=106.246, Y=44.009 mm. P003 has a concentric 6.2 mm through-opening.
This is a **shaft-only pilot opening**, not a finished motor opening: the
selected motor's listed locating boss is larger and requires a separately
designed clearance or recess. Verify the motor and its mount before cutting
the final base.

T003 has 20 module-1 teeth, with pitch radius 10 mm and tooth material from
Z=9.85 to 12.85 mm, aligned with the hour ring. Its 5.2 mm nominal bore
fits around the shaft envelope; a radial standard M3 socket-head screw and
captured M3 nut are intended to grip the shaft. The 19 mm OD hub ends at
Z=20 mm, with a 0.35 mm axial step above the gear. An M3 x 8 mm screw is
a candidate, subject to the actual screw, nut and shaft dimensions. The
small top identifier, print tolerances, nut retention, screw access and
shaft grip—including whether the shaft has a suitable flat—need physical
testing. A screw pressing directly on the shaft can mar it or slip.

The modeled pinion and shaft are statically positioned, not motion-jointed.
A sampled numerical check of the actual approximated profiles found no
overlap over one coupled tooth cycle; nominal CAD checks also found no solid
interference in the saved assembly. A standard-size M3 screw and hex-nut
envelope cleared the pinion in a separate nominal fit check. None of these
checks validates physical backlash, strength, grip, assembly access or a
full revolution. Direct 20T-to-250T drive gives 12.5:1; torque, motor control,
smooth seconds and possible further reduction remain unresolved.

## Printer build volume

The printer build volume is 248 x 205 x 270 mm (X x Y x Z). The current
Mk2 printed STL bounding boxes, in their exported orientations, are:

| Part | X x Y x Z (mm) |
| --- | --- |
| T001 pedestal | 54.0 x 60.0 x 8.65 |
| T002 bearing stop | 13.0 x 13.0 x 3.2 |
| T003 pinion | 22.0 x 22.0 x 10.15 |

Each fits individually in that orientation, with substantial bed margin for
supports or a brim. Centre the STL and place it on the bed in the slicer;
check the actual support, brim and batch layout before printing.

## Still to design and verify

- Minute and seconds rings, 24:1 and 60:1 trains, bearings, retention and
  axial clearances; validate the hour ring, smooth seconds, torque and backlash.
- NEMA 17 mount, boss clearance and reduction; motor and DRV8825 dimensions, current
  limits, supply, cooling and wiring.
- Actual A3144 mounts and magnets at the cardinal directions, including
  clearance from gear trains, wiring and moving parts.
- Pico support fit, rear electronics accommodation, cable routing, wall
  clearance, joint reinforcement, service access and assembly order.
- Manufacturing tolerances and fit for all dovetails and moving parts.

Nothing in this initial layout establishes that the complete mechanism fits,
that the electronics fit behind it, or that the clock operates.
