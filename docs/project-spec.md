# Clockwork project specification

## Project goal

Build a wall-mounted, 24-hour analog clock and kinetic sculpture with a primary
gear having a **500 mm smooth outside bearing-contact diameter**. The outboard
bearing tabs make the clock approximately 552 mm across; this increase is
acceptable for the specified bearing placement. The provisional rear retainer's
main ring matches the base at 500 mm OD. The mechanical design and firmware
remain to be developed.

The dial retains the existing 24-hour convention: 00/24 at the top, 06 at the
right, 12 at the bottom, and 18 at the left. Stationary hour numbers are mounted
on the outer retention ring. The hour, minute, and second indicators rotate
concentrically inside it. Keep the center free of mechanism, with the largest
practical opening and small gaps between rings, while showcasing their motion.
The solid base remains behind the open mechanism.

## Structure and fabrication

- Assemble a solid, round base plate from multiple laser-cut pieces, joined with
  bolted printed splice plates. The assembled plate supports the rest of the
  clock.
- The upgraded laser provides a nominal 12 x 12 inch (304.8 x 304.8 mm)
  work envelope. Allow 0.5 inch (12.7 mm) at each edge, leaving an
  11 x 11 inch (279.4 x 279.4 mm) usable area. The 500 mm base is smaller
  than the outboard bearing tabs.
- The provisional Fusion base is 500 mm in diameter, made of four keyed
  quarters in nominal 6.35 mm plywood. Each merges two former 45-degree
  sectors and is at most 258 x 258 mm. Stepped joints align the quarters and
  route around holes near the remaining seams. The pieces meet at the center.
- The existing removable printed X and bar reinforcements and M3 through-bolts
  remain modeled, including those now crossing former seams. The base retains
  their clearance holes. A provisional French cleat and lower
  spacers provide a 15 mm nominal gap behind the plywood. Splice fasteners are
  modeled; verify assembly access, alignment, strength, and flatness.
- Use M3 hardware for all clock fasteners; wall-rail screws and their drywall
  anchors are the exception and must be selected for the wall and load.
- Use standard M3 socket-head screws, with heads at the front and nuts at the
  back where possible. The old south motor mount uses the requested M3 x 8
  countersunk exception; mounting hardware for the NEMA 17 is not yet designed.
- Ask before using glue. Glue is approved for the separately printed hour,
  minute, and seconds hand tabs, the stationary printed numbered face to its plywood backer,
  and the three gears' printed sectors to their plywood backers. Other
  proposed bonded joints still require approval or a mechanical alternative.
- The stated laser kerf is 0.1 mm. Fusion geometry represents nominal finished
  parts, not compensated laser paths. Check the kerf on actual material and
  verify sheet thickness, fit, and usable cutting margins before fabrication.
- Prefer laser-cut plywood for simple flat parts to maximize visible wood.
  Print the mechanically loaded gears and retain other printed parts where
  their geometry or precision calls for it. The raised-number face remains
  printed by choice. Ensure each printed part fits the available printer.

## Drive and indicators

- Replace the 28BYJ-48 with one
  [NEMA 17 stepper](https://www.amazon.com/dp/B07PMWQ21T?th=1). Its
  dimensions and current rating need confirmation; use the selected DRV8825
  bipolar driver and redesign the motor mount, pinion, gearing and wiring.
  The existing 28BYJ-48 model and ULN2003 firmware are not compatible as-is.
  See the [drive transition](primary-drive-layout.md#nema-17-transition).
- Mount the motor to the rear retainer ring for the outermost gear. The
  retainer supports the gear; the outer gear rotates and carries the hour
  indicator. A provisional internal-tooth drive and pinion are modeled; their
  fit, retention, and ability to carry the clock load remain to be tested.
- The intended outer gear support is a set of bearings contacting the gear
  from the outside, with front and rear retention rings providing axial
  retention. Four provisional 608 bearing envelopes, tab mounts, and M3
  sleeve axles are modeled outside the 500 mm contact diameter. A provisional
  front retainer and a segmented gear are modeled; actual clearances remain to
  be tested.
- The outer hour gear directly drives a visible fixed-axle compound gear
  train to the next inner concentric ring, which carries the minute indicator.
  The cutout gears provide the intended visible motion; an orbiting planetary
  train is no longer planned. Two fixed-axle trains connect the minute ring
  to the seconds ring.
- Do not reduce the tooth size below the existing module 1 mm. Additional
  gears, rings, and stacking toward the base are acceptable; leave space for
  wiring and LEDs and showcase the motion.
- For the retained 24-hour dial, the hour indicator makes one revolution per
  24 hours, the minute indicator one per hour, and the seconds indicator one
  per minute. Thus the intended output speed multiplications are 24:1 from
  hour to minute and 60:1 from minute to second, in the same display direction.
  The first gear train has provisional tooth counts, not a validated
  mechanism. The seconds stage is also provisional.
- Validate the gear meshes, supports, clearances, and motor torque and
  speed feasibility. See [primary drive layout](primary-drive-layout.md).

## Electronics and firmware

The Pico 2 W firmware currently controls a 28BYJ-48 through a ULN2003; it
must be redesigned for the selected DRV8825. Board compatibility, supply
selection, wiring, motor current, motion calibration, homing and synchronization
require validation; see the [firmware notes](../firmware/README.md).

## Working parts list

| Item | Status |
| --- | --- |
| NEMA 17 stepper motor | Selected replacement; verify the actual unit, dimensions, phase current and torque |
| DRV8825 bipolar stepper driver and expansion board | Selected; verify board pinout, cooling, current limit and power supply |
| Laser-cut base plate pieces | Four nominal 6.35 mm plywood keyed quarters modeled; verify for fabrication |
| Base plate joinery | Five printed X splices and six bars retained; joint strength and fit TBD |
| M3 bolts, washers, and nuts | Provisional candidates and modeled minute-stage axle and support hardware; see the hardware audit below |
| French cleat and wall supports | Two printed cleat rails and two lower spacers modeled; fasteners and drywall anchors TBD |
| Rear retainer ring and base standoffs | Four notched 3 mm plywood quarters and 16 standoffs modeled; fit and strength TBD |
| Front retainer and numbered face | Four notched 3 mm plywood quarters and eight printed sectors modeled; face-to-backer glue approved, joint strength and retention TBD |
| 608 bearings and axles | Four outer envelopes, 3 mm plywood reinforcement plates, printed sleeves and spacers with integral axial stops, and M3 bolt/nut references modeled |
| 623 bearings and axles | Three each for the minute and seconds rings, with rear post stops, plywood front retaining plates and M3 hardware modeled |
| Motor mount | Existing tabs and fasteners are for the 28BYJ-48; hidden NEMA 17 reference intersects rear ring, mount TBD |
| Hour ring and motor pinion | Existing pinion is for the 28BYJ-48; replacement coupling and ratio TBD; ring fit and strength require validation |
| Hour-to-minute gear train | Two three-axle fixed gear trains and a widened segmented minute gear modeled; validation required |
| Seconds ring and drive | Segmented 300T ring, two five-axle 60:1 trains, supports and separate two-ended hand modeled |
| M3 pinion set screw | Intended; length, thread engagement, and fit TBD |
| Remaining gears and fasteners | Required; details TBD |
| Controller, timekeeping, sensors, and power supply | TBD |

## Fusion base model

The current Fusion document `Clockwork - experiment` has a visible
`Base plate - four removable keyed quarters` component and retains the
original eight-sector component hidden. The new base-feature bodies are
derived copies, not parametrically linked to the old sector pattern or its
diameter and thickness parameters. Rebuild and re-export the quarters if the
source geometry changes. The four quantity-one DXFs are in the
[laser inventory](../exports/Fusion/dxf/clockwork-experiment-v13-laser-cut-files.md).

### Rear retainer and motor

The provisional rear retainer is 500 mm OD, 440 mm ID, and 3 mm plywood,
with four integral outboard bearing tabs. Its rear face is 25 mm in front of
the base's front face. Four visible notched quarters replace the eight
original sectors, which remain hidden in Fusion.
Sixteen 25 mm long, 16 mm OD printed standoffs join the ring to the base, two
per former sector, with matching 3.4 mm holes. The segmented ring and its
mounting need alignment, rigidity, and assembly testing; the standoffs alone
do not establish strength. Standoff fasteners are modeled.

The front and rear quarters have matching 8 mm radial by 5 mm tangential
stepped notches at the four cardinal seams, spanning radii 231-239 mm. They
align the pieces but are not locking dovetails; use the existing attachments
to retain the ring, without adding glue. The nominal joints have no clearance
or kerf compensation. Test the fit, grain direction and joint strength on
scrap. Each quarter fits within 256.14 x 255 mm before kerf compensation,
inside the buffered 279.4 mm square; position it within that area and check
the actual machine travel and compensated paths.

These derived quarter solids are not parametrically linked to the hidden
source sectors; rebuild and re-export them if the source changes.
`cw_rear_ring_thickness` controls the original ring thickness, through-hole
depth, and bearing elevations, not the derived quarters. The motor tab and
countersink planes use fixed
25 mm and 28 mm elevations; revisit them if ring thickness changes. Ring and
support geometry is provisional and is not automatically resized with the
base diameter.

Four provisional 608 bearing envelopes (22 mm OD, 8 mm bore, 7 mm wide) have
their axes at radius 261 mm, tangent to the 500 mm gear contact circle; the
bearing outside edges reach radius 272 mm. Each 30 mm wide plywood tab extends
from radius 245 to 276 mm, with a 15 mm radius rounded outboard end centered on
the bearing axis. That leaves a nominal 4 mm radial border beyond the bearing
OD at the rounded end. A 3 mm thick plywood reinforcement plate underneath has
a matching rounded end and two M3 clearance holes. The tabbed ring reaches
approximately 552 mm across. Reinforcement fasteners are modeled. Check
grain orientation, hole edge distances, bearing load and tear-out strength,
and measured sheet thickness before relying on the plywood plates.

Each bearing sits on a 1 mm high, 11 mm OD printed spacer. A 7.9 mm OD printed
sleeve with a 3.4 mm bore passes through matching 8.2 mm tab and reinforcement
holes and the bearing's 8 mm bore. In saved Fusion v23, each sleeve has an
integral 14 mm OD x 2 mm rear flange beneath the reinforcement plate, at
Z=20-22 mm. The flange bridges the 8.2 mm hole; the 7 mm OD rear M3 washer
bears against the flange rather than disappearing into the plywood hole.
The 13.8 mm long sleeve tube ends at Z=35.8 mm, leaving 0.2 mm to the upper
inner-race spacer so the sleeve does not bypass the bearing clamping stack.
The overall printed sleeve length is 15.8 mm. Four stock M3 x 30 socket-head
screws retain the stack, with heads at the front and washers and nuts behind
the flanges. Nominal screw projection beyond each nut is 4.6 mm.
Both the lower and upper inner-race spacers have integral
round axial stops, described below. The nominal diametral sleeve-to-bearing
clearance is 0.1 mm.
The bearing envelopes and fasteners are simplified, without detailed bearing
races, seals, or threads. Confirm both 11 mm OD race-contact surfaces clear the
actual bearing seals and outer race, test printed sleeve and laser-cut hole fit,
and verify bolt length, thread engagement, clamping, and axle strength. Provide
clearance or adjustability for gear runout and tolerances.

The imported 28BYJ-48 STEP reference sits at bottom center between the base
and ring, with its shaft facing forward. Its flange is at the ring's rear
plane and its shaft axis is 200 mm below the clock center. Two inward tabs are
integral to the 3 mm plywood ring, one on each adjoining sector, and the motor
ears fasten beneath them. The old raised bridge and spacers are removed.
The motor CAD's lowest point is nominally 5.7 mm above the base; check the
physical motor, mounting slots, wiring, and access. Two 3.4 mm holes have
6 mm diameter, 90-degree countersinks; simplified M3 x 8 countersunk screw
heads sit 0.1 mm below the ring front, with washers and nuts behind the motor
ears.
Countersinks require a separate machining operation after laser cutting. Test
the thin plywood around them, the sector joints, and the actual hardware fit.
The three alternative motor-tab pairs, their clearance holes and countersinks
are suppressed; only the original south tabs and holes remain. The previously
filled bracket-anchor holes stay filled. The 19 motor-wire comb assemblies
and their hardware are retired and hidden; their 38 existing base holes
remain. Neither the south mount nor the old pinion is validated for the
replacement NEMA 17.

In the reference CAD the 5 mm diameter, double-flat shaft ends at 35 mm above
the base, 7 mm above the ring front at 28 mm. The bearing envelopes span 29 to
36 mm. The tabs and modeled screw heads do not extend above the ring front,
but the shaft and pinion must do so. The first-pass pinion and gear are
described below. Check the physical shaft, pinion hub and teeth, gear width,
and nearby hardware before deciding whether the drive fits. Bearing-axle,
motor-ear, clock-cleat, standoff and reinforcement fasteners are simplified
references.

### Provisional front retainer

The stationary front retainer has four notched 3 mm plywood backer quarters
and eight 2 mm thick printed face sectors, retained by choice for their raised
numerals, with a 500 mm main OD and 440 mm ID. The retained printed face
bridges the four plywood seams. Glue is approved as a proposed structural bond between this printed
face and its plywood backer; the staggered seams are intended to bridge the
joints. Adhesive selection, bond preparation, overlap strength, alignment,
clamping, and long-term durability need testing. Retain the four existing
bearing-axle bolts on the outboard tabs; do not add face bolts over the hour
gear. The assembly's load path and retention remain unvalidated.

The printed face has raised 0.8 mm high, 11 mm nominal Arial numerals 00 to
23 at 15-degree intervals, upright with 00 at the top, 06 at right, 12 at
bottom, and 18 at left. The four rounded mounting tabs have M3 clearance
holes aligned with the bearing axles. Four stock M3 x 30 axle bolts accommodate
the rear-flanged sleeves; the 11 mm OD inner-race spacers remain beneath the
backer. Their axes are at radius 261 mm and their modeled 5.5 mm heads have
8.25 mm nominal radial separation from the hour gear's 250 mm outside radius.
This is not a tolerance or hand-clearance validation. The new backer quarters fit
the buffered 279.4 x 279.4 mm laser area, and printed sectors
fit the stated 210 x 210 mm bed by their nominal bounding boxes. Verify real
machine margins, material fit, and print orientation. The repaired sleeve STL
is re-exported from saved Fusion v23; the plywood DXFs are unchanged.

With the base front at Z=0, the rear retainer front is at 28 mm, the bearing
envelopes occupy 29 to 36 mm, the front spacers occupy 36 to 37 mm, the
plywood backer occupies 37 to 40 mm, and the printed face occupies 40 to
42 mm before the raised numerals. This leaves 9 mm between the nominal front
and rear retainer planes. The gear fits within this gap; its hour hand rises
through the center opening and extends over the numbered face. The front
retainer must not be assumed to retain the gear safely. Check
actual bearing inner-race and seal clearance, bolt length and engagement,
adhesive thickness, and gear clearance before fabrication.

The v23 repair verifies all four 608 bearing axes are aligned with their
sleeves and the bearing envelopes span Z=29-36 mm. A bounding-box-filtered
solid-intersection check of the four repaired sleeves, four axle screws and
four bearing envelopes against the assembly found no positive-volume
interference in 92 candidate pairs. This is a nominal CAD check, not a
physical fit, bearing-preload or structural validation.

### Provisional hour gear and motor pinion

The rotating hour gear has four 90-degree, 3 mm plywood quarters, with a
nominal 500 mm OD and 440 mm ID, and six 60-degree, 2.8 mm printed sectors
carrying 70 teeth each. The plywood forms the outside bearing track. The
printed sectors reach 452 mm OD and have internal teeth; their 6 mm radial
overlap with the plywood has printed alignment lips and approved glue as the
primary attachment. The printed seams remain at -0.43 + 60k degrees; the
new plywood seams are at 14.57 + 90k degrees. The minimum angular stagger
between a plywood seam and a printed seam is 15 degrees.

The earlier twelve-sector version, held with tape, had seam steps that caught
on the 608 bearings and the screw heads beneath the track. The four plywood
seams each have a laser-cut dovetail key centered at radius 237 mm: an
8 mm neck at the seam, widening to a 12 mm head 7 mm into the neighboring
sector. Each sector has its key at its counter-clockwise end and the mating
socket at its clockwise end, so all four quarters are identical. The key and
socket are line-to-line in CAD; the uncompensated 0.1 mm laser kerf gives
approximately 0.05 mm per side, a nominal snug fit that locks the quarters
radially and tangentially. The key does not resist out-of-plane bending on
its own; the glued printed sector bridging each seam provides that.

Each 60-degree printed sector has four alignment lips at radius 223 mm, two
on either side of each 30-degree plywood position of the previous design.
Each lip is 2.2 x 6.2 mm, with the long dimension tangential to the ring, and
rises 2.5 mm from the printed sector's Z=32 mm face into a 2.2 x 6.2 mm
plywood through-cutout. The lip and cutout are line-to-line in CAD so that
laser kerf, not modeled clearance, provides approximately 0.05 mm per side;
the lip top is 0.5 mm below the plywood front surface. If a lip is too tight,
sand the lip rather than enlarging the cutout.

For an existing assembly with two approximately 30-degree gaps, optional T109
repair sectors split an ordinary T024 sector into two identical 35-tooth
pieces with two lips each. The T025 hand and magnet sector remains necessary.
Dry-fit both repair pieces and check the tooth pitch across all four adjoining
seams before gluing; the actual gaps have not been measured in CAD.

Before installing the retainers, dry-fit the four plywood quarters on a flat
surface with their dovetails engaged and check that the outside edge is
continuous at every seam. Press the printed sectors' lips into their cutouts
with the seams staggered, and glue the printed
sectors to the plywood. Hold the assembly flat while it cures. Lightly sand
any proud plywood seam on the outside edge before spinning it on the
bearings. The existing approval covers bonding the printed sectors to the
plywood; additional glue in the plywood dovetails requires separate approval.

The quarters are derived solids, not parametrically linked to the hidden
original sectors; rebuild and re-export them if the source geometry changes.
Each has six existing lip cutouts and a 3 mm-high P12 identifier recessed
0.2 mm into its rear face.

Fusion interference analysis of the changed hour gear, pinion and minute A
gear bodies against 238 nearby body pairs found no volume interference; lip,
cutout, key and socket faces are coincident by design. These are nominal
checks, not a physical fit or strength test. The cutouts leave approximately
1.9 mm of wood at the inner edge. Test laser kerf, print tolerances, glue
compatibility and thickness, cure and clamping, assembly access, and bond
strength under load before use.

The preliminary mesh uses module 1 mm, 20-degree pressure angle, 420 internal
ring teeth and a 20-tooth external pinion, at the existing 200 mm center
distance. The ring and pinion turn in the same direction, with a nominal 21:1
reduction: one ring revolution per day requires 21 motor output-shaft
revolutions per day, or approximately 0.01458 rpm. The imported motor's
internal reduction and the required step rate must be measured for the actual
motor. Motor torque, bearing friction, load from later stages, and timekeeping
are not validated.

The modeled flanks approximate involutes with straight segments; the pinion
root is simplified and has no modeled fillet. The original nominal
tooth-thickness reductions totaled only 0.08 mm at the pitch circles, which is
too tight for printed module-1 teeth on a ring this size. The motor pinion and
the two minute-train A 20-tooth hour pinions now have their tooth flanks,
tips and roots offset 0.1 mm inward. This thins each pinion tooth by about
0.21 mm at the pitch circle, giving approximately 0.29 mm total nominal
backlash with the unchanged ring teeth, and adds 0.1 mm tip clearance. The
pinion tip diameter is now 21.6 mm. Before this relief, thirteen sampled
coupled positions over one ring tooth pitch, including a printed-sector seam,
showed approximately 0.037-0.038 mm minimum separation; the relief adds
0.1 mm normal to the flanks, and that sampling has not been repeated. This is
not a continuous-motion,
load, or tolerance test. In particular, print accuracy, bearing adjustment,
runout and backlash may cause binding, and the teeth need a physical mesh
test before fabrication.

#### Experimental adjustable hour idlers

Fusion v60 adds three 20-tooth T110 idler gears, on T111 north, T112 west and
T113 east supports, in place of the three retired optional motors. Each gear
uses the relieved T072 tooth profile and rotates on a purchased 623 bearing;
it is not motor-driven. The nominal idler axes are (0, 200), (-200, 0) and
(195.6295, 41.5823) mm. The axes are 200 mm from the hour-ring centre.
The supports reuse two existing 3.4 mm base holes each; no new base holes were
added. The south motor drive remains a separate, unfinished NEMA 17 redesign.

The 2.4 mm-thick feet support 16 mm OD posts, with a radial axle slot of
nominally +/-1.5 mm and a side-entry M3 nut pocket. Each idler has a nominal
10 mm diameter by 4 mm deep bearing pocket, a 5.4 mm through-bore and a
1 mm pocket ledge. From the top of the post, the proposed axle stack is
three 5 mm OD x 0.5 mm M3 washers, one 623 bearing, one matching washer,
then a standard M3 socket head; a stock M3 x 14 screw engages the captive nut.
Each support uses two more M3 x 14 screws, rear washers and nuts. These
washers are not the larger nylon thrust washers. Bearing-pocket retention,
print fit, nut fit, screw projection, inner-race contact, ledge clearance from
the bearing shields and washer clearance from the gear must be checked with
the actual parts. The nominal 5 mm washer in the 5.4 mm bore has only 0.2 mm
radial clearance when centered.

The feet are 8 mm wide along these XY centreline paths (mm); the first two
points in each path are the reused mounting-hole centres:

| Support | Centreline points |
| --- | --- |
| T111 north | (-44, 185), (-26, 185), (-22, 197), (3, 197) |
| T112 west | (-177, -29), (-177, -11), (-180, -1), (-200, 0) |
| T113 east | (175, 11), (175, 29), (195.6295, 41.5823) |

Posts end at Z=27.5 mm; their 3.4 mm-wide axle slots extend down to Z=19 mm.
The side-entry nut pockets occupy Z=22-24.8 mm. These supports are derived
solids; changes to their source study do not update them automatically.

The six labeled bodies were checked against all other modeled assembly bodies:
the only positive-volume overlaps were with the retired optional motors,
pinions and wire combs. At nominal position, the minimum gear-to-ring
separation is about 0.138 mm. Thirteen sampled coupled positions over one
tooth pitch showed no positive-volume tooth intersection; at the outward
1.5 mm adjustment limit, sampled teeth do intersect. Socket-head envelopes
were checked at the slot endpoints and nominal positions; only the retired
motor and pinion references intersected. These are nominal, sampled CAD
checks, not a full-revolution, tolerance, load, or physical fit test.

Set each idler with backlash, not preload; the full slot range is not a
permissible gear-mesh range. The idlers can limit radial play but cannot
guarantee zero runout or correct an out-of-round ring. Check contact and free
rotation through a full revolution after tightening. The north LED feed clip
is clear of the support in CAD, but its wires are not modeled and may need a
detour. Check wiring, assembly order and tool access, particularly before the
minute ring is installed.

With the base front at Z=0, the printed teeth span 29.2-32 mm and the plywood
track spans 32-35 mm. The track lies within the bearing's 29-36 mm height;
nominal clearances to the rear and front retainer planes are 1.2 mm and 2 mm
respectively, but the integrated bearing-spacer stops limit its axial travel.
The printed layer ends at radius 226 mm; the plywood starts above the modeled
31 mm-high standoff and reinforcement screw heads with 1 mm nominal clearance.
At the rear axial limit this reduces to 0.5 mm. Twenty-four sampled hour-gear
rotations at that limit showed no interference with these heads. Actual
hardware and adhesive thickness may change the stack.

Each of the four existing 608 bearing positions has a round front and rear
stop integrated into its printed inner-race spacer. No additional fasteners
or glued parts are required. The 28 mm OD flanges extend 3 mm inside the
250 mm-radius bearing track, independent of spacer orientation. Their
11.3 mm inner radius leaves 0.3 mm nominal radial clearance to the 11 mm
bearing-envelope radius. Thin bridges pass below or above the bearing with
0.2 mm nominal axial clearance; the original inner-race contact remains.
The lower spacer can be printed with its Z=28 mm face on the bed, and the
upper spacer with its Z=37 mm face on the bed.

The rear flange ends at Z=31.5 mm and the front flange starts at Z=35.5 mm,
giving the plywood track nominal axial clearance of 0.5 mm on each side.
The flange's farthest point is radius 275 mm, within the existing 276 mm
outboard tab radius. Sampled CAD checks at four ring angles found 0.4 mm
movement clear in either direction and all four stops engaged at 0.6 mm.
At the assembled angle, the hour assembly cleared all modeled fixed bodies
at nominal and +/-0.49 mm axial positions. The hour hand cleared all modeled
fixed bodies at 72 sampled rotations at both nominal 0.5 mm limits.

The hour hand is a separate printed part, with its tab centered between the
seams of one tooth sector. Its initial position is near 23, approximately
0.43 degrees clockwise from that numeral. The tab is directly beneath the
riser, without a separate foot. The 3.4 x 4.7 mm tab inserts 2 mm into a
3.7 x 5 mm blind slot, 2.2 mm deep: nominal clearance is 0.15 mm per side
and 0.2 mm beneath the tab. The slot leaves 0.6 mm of material beneath it in
the 2.8 mm printed gear sector. Glue the tab into the slot with an adhesive
suitable for the printed material. No adhesive thickness is modeled; test the
printed fit, remaining slot-floor strength, bond strength, alignment,
assembly access, and clearance.

The riser stays within radius 218.9 mm, inside the front ring's 220 mm inner
radius. The hand extends out to radius 244.5 mm across the numbered face; its
underside is at Z=43.6 mm and its top at 45.6 mm. This gives 0.8 mm nominal
vertical clearance over the raised numerals, which reach Z=42.8 mm. The small
riser-to-ring clearance and long overhang require fit and strength testing;
the separate hand may still need support material depending on print
orientation. Its nominal assembled bounding box is 9.71 x 30.41 x 15.6 mm.
Forty-eight sampled positions around a full revolution showed no intersection
with the modeled front retainer, bearing bolts or envelopes, motor, or pinion.
This is not a continuous-motion or tolerance test; check actual runout,
flatness, adhesive thickness, and clearance before use.

The pinion has a 14 mm OD hub and a nominal 5.15 mm diameter, 3.15 mm
across-flats bore for the reference 5 mm diameter, 3 mm across-flats motor
shaft. A 2.5 mm radial pilot at Z=33.5 mm is intended to be tapped for an M3
set screw against a shaft flat; the screw and threads are not modeled. Confirm
the motor's real shaft dimensions, printed hole, tapped thread, screw length,
engagement, and resistance to axial slip. The hub rises to Z=36.5 mm, above
the reference shaft end at 35 mm.

A 90-degree plywood quarter is 257 x 250 mm in its exported orientation,
within the buffered 279.4 x 279.4 mm laser area before kerf compensation.
A 60-degree printed sector is 226 x 45 mm along its chord, so it
must be placed diagonally on a 210 x 210 mm bed, where it takes about
164 x 164 mm. Current exports are
[hour-gear-p12-dovetail-quarter-rear-x4.dxf](../exports/Fusion/dxf/hour-gear-p12-dovetail-quarter-rear-x4.dxf),
[hour-gear-420t-printed-60-deg-tooth-sector-01-x5.stl](../exports/Fusion/stl/hour-gear-420t-printed-60-deg-tooth-sector-01-x5.stl),
[hour-gear-420t-printed-60-deg-tooth-sector-02-hand-slot-and-magnet.stl](../exports/Fusion/stl/hour-gear-420t-printed-60-deg-tooth-sector-02-hand-slot-and-magnet.stl)
and the relieved, labeled [old-motor pinion](../exports/Fusion/stl/motor-pinion-module-1-20t-t072-id-x1.stl),
which is not suitable for the replacement motor without redesign.
The older single-sector and pinion test STLs predate the lips, the 60-degree
sectors and the backlash relief.

### Provisional direct hour-to-minute gear train

The widened minute gear and straight-through axle mounts are in the saved
Fusion document.

The existing 420-tooth hour gear directly meshes with a 20-tooth pinion on
fixed axle A. Its 90-tooth wheel drives the 20-tooth wheel on axle B; B's
96-tooth wheel drives the 21-tooth wheel on axle C. C's 20-tooth pinion drives
the 360-tooth internal minute gear. The ideal speed ratio is
`(420 / 20) x (90 / 20) x (96 / 21) x (20 / 360) = 24`; the two external
meshes reverse direction twice, so the minute ring turns in the same direction
as the hour gear. All teeth are module 1 mm with a 20-degree pressure angle.
The three axles are fixed, not orbiting planets. A second identical train is
rotated 180 degrees about the clock center and engages the same hour and
minute rings. The even tooth counts preserve the nominal phase under that
rotation. This parallel closed gear loop can be sensitive to phase, backlash,
runout and load sharing; it is a first pass, not a proven clock drive.

The 90- and 96-tooth wheels each have four viewing openings. Their axles have
straight-through M3 bolts, printed 5 mm OD sleeves in 5.2 mm gear bores, and
thrust washers. The 90-tooth wheel spans Z=20-22.8 mm,
the 96-tooth wheel Z=25-27.8 mm, and the hour pinion Z=29.2-32 mm. The
360-tooth minute gear's teeth span Z=32-34.8 mm, with a segmented 3 mm plywood
backer above them. Its eight staggered sectors span radii 175-190 mm, giving
the plywood a 15 mm radial width. Each of the eight printed gear sectors
includes a wider, stepped bearing track: its outer radius is 192.5 mm below Z=37.8 mm and
200 mm from Z=37.8-42.6 mm. The upper printed band is trimmed to an inner
radius of 190.3 mm from Z=38-42.6 mm, giving 9.7 mm of visible radial width
and exposing the plywood. The
lower extension clears the motor pinion hub by only 0.5 mm nominally. A
0.3 mm radial gap separates the backer from the printed outer wall at
Z=34.8-37.8 mm; the wall is 2.2 mm thick there. Each C-axle thrust washer clears
the backer's inner edge by only 0.5 mm nominally.

The former separate minute rim and its connectors were removed. The eight
printed sectors and eight plywood sectors have seams staggered by 22.5 degrees.
Each printed sector has two shallow alignment lips at radius 187 mm, one on
each side of its overlapping plywood seam. Each lip is 2 x 6 mm, with its
long dimension tangential, and rises 1 mm from the Z=34.8 mm printed face into
a centered 2.2 x 6.2 mm plywood through-cutout. The nominal clearance is
0.1 mm per side. The lips locate the parts but do not mechanically lock them;
approved glue is the primary attachment.

The trimmed band allows each plywood sector to be lowered straight into
position before installing the hand and retainers. Temporary solid-intersection
checks found no interference at 17 sampled insertion positions for an ordinary
sector and the hand-slot sector against all eight printed sectors; a deliberate
radial offset produced interference as a positive control. The cutouts leave
approximately 1.9 mm of wood at the outer edge. Gear rigidity, the 2.2 mm
wall, bushing friction, shaft alignment and nut access remain to be resolved.

Three provisional 623 bearings, nominally 3 x 10 x 4 mm, support the outside
of the minute gear's integral track on M3 axles and posts. Three small
3 mm plywood plates are secured to the existing bearing axles above the ring;
integral printed shoulders on the posts extend beneath its outer step.
There is no additional retaining ring. Each round plate is 14 mm in diameter
with a 3.4 mm axle hole, spanning radii 198-212 mm at its nominal axle
position. Its circular shape preserves the same overhang in any orientation,
so no printed anti-rotation guide is required.

The plates span Z=43-46 mm, leaving 0.4 mm nominal clearance above the
minute track at Z=42.6 mm. Each rear shoulder spans Z=36.3-37.3 mm,
leaving 0.5 mm below the step at Z=37.8 mm. Both overlap the nominal
200 mm-radius track by approximately 2 mm. Their faces are axial stops,
not surfaces intended to rub continuously. Two 0.5 mm thick, 5 mm OD
washers on each bearing's upper inner race space the plate above the outer
race. The stacks use modeled M3 x 60 socket-head screws with their heads
on the front plates and standard 2.4 mm thick nuts behind the base. The
heads reach Z=49 mm, 1 mm below the raised minute hand's nominal underside.

Temporary solid-intersection checks at three minute-ring angular positions
found 0.3 mm forward and 0.4 mm rearward movement clear of the stops.
At 0.5 mm forward and 0.6 mm rearward, respectively, all three corresponding
stops engaged. Both hands cleared the round plates, posts and bearing hardware
at 72 sampled orientations each; the minute hand also cleared them at both
nominal axial stop positions. After the hardware reversal, 72 sampled
minute-hand rotations cleared the new socket heads at both nominal axial
limits, and 24 sampled minute-gear rotations cleared the new hardware at
both limits. These are sampled nominal CAD checks; assess the full
assembly, stop contact, orientation, and allowable axial movement. The
post outside has only 0.5 mm nominal radial clearance to the hour-gear tooth
tips. The retainers do not join the minute gear sectors; their alignment lips
and glue serve that purpose.

The six train posts and three bearing posts use nine M3 bolts passing through
their axle centers and the base; the offset mounting flanges and their
18 holes were removed. One bearing axle remains between a pair of rear splice
bars with a 3 mm spacer; the two A axles now clamp directly to the base.
The former base-sector seams passed through five axle centers; the new
quarter seams avoid all modeled base holes. Verify the resulting joints and
washers in the physical assembly.

The A, B and C minute-train support posts have continuous 3.4 mm axle holes;
their unused underside hexagonal recesses have been filled. Axle C's separate
rear captive-nut pockets in the cleat and spacer are retained.
The A and B positions use the same T067 post, with an 18 mm diameter base
6.4 mm thick and a 19.8 mm overall height; make four for both trains.
The T071 C post remains distinct.

The two C-axle bolts pass through the clock-side cleat and a lower spacer.
Each existing 6.6 mm diameter, 4 mm deep rear recess continues into a 2 mm
deep, 5.6 mm across-flats captive-nut pocket. The wall rail has a 7 mm wide
open slot for the upper C axle and nut. The M3 x 55 screw tips have 2.35 mm
nominal clearance to the wall plane. The upper C-axle hardware cleared the wall
rail at 0.5 mm increments over 20 mm of simulated hanging movement; this is
not a full cleat-assembly motion check. Verify cleat strength, the full hanging
and removal motion, wall flatness, nut access and actual hardware. Mounts are
bolted, not glued.

A separate two-ended minute hand has a tab glued into a slot in the printed
360-tooth gear, passing through its plywood backer. The user approved glue for
this hand. Its tips reach radii 110 and 244.5 mm; the inner tip stops short of
the center and the outer tip reaches the hour markings. The hand's top bar
spans Z=50-52 mm; its pointer was raised 1 mm while its mounting tab remained
in place to clear the standard bearing screw heads. The gear's 2.7 x 5 mm
blind slot leaves a 0.6 mm floor; the
2.4 x 4.7 mm tab has nominal clearance. Local pads reinforce the slot. Test
fit, bond strength, slot floor, alignment and clearance.

In front projection, the nominal radial gap from the hour-gear tooth tips
to the minute gear's outer track is 9 mm. The seconds assembly now also
occupies part of the former central opening, as described below.

The lowest new rotating gear starts 20 mm above the base. Axle feet and
existing hardware occupy part of that space. The v24 LED clip layout below
checks nominal carrier envelopes and clips, not complete wire bends or
floating-board motion. The tooth flanks are segmented involute
approximations, and printed fit, backlash, tooth roots, segment seams, and
runout are untested. Sixteen coupled positions for each C-to-minute mesh,
24 rotations of each compound gear against fixed bodies, and 48 positions of
the widened minute gear and hand against fixed bodies and the hour components
showed no solid interference. Forty-eight sampled rotations of the widened
plywood backer against other components also showed no solid interference.
The coupled C mesh test uses the correct
relative speeds; the other meshes retain their earlier 16-position checks.
The upper C bolt also cleared the wall rail in 41 sampled translations over
20 mm, but this is not a full cleat-assembly motion check. These are not
continuous-motion, tolerance, or load tests.
The speed increase amplifies required input torque and sensitivity to friction
and backlash. Measure motor torque and validate the complete drive, including
the seconds stage. The widened minute gear sectors have nominal
bounding boxes up to approximately 141.5 x 72.9 mm on the 210 x 210 mm bed.
See the [part inventory](part-identifiers.md) for the status of minute-ring
fabrication exports.

### Provisional minute-to-seconds gear train

Two opposite fixed-axle trains drive a 300-tooth, module 1 internal seconds
gear from the 360-tooth minute gear. Each train uses a 20T input pinion and
64T wheel, three 20T/50T compounds, and a 20T/20T output compound. The ideal
same-direction ratio is `(360 / 20) x (64 / 20) x (50 / 20)^3 x (20 / 300)
= 60`. The two paths require correct phasing and load sharing.

The seconds ring has a 320 mm OD. Its six printed 50-tooth sectors span
Z=35.6-38.4 mm; six 3 mm plywood track sectors span radii 145-160 mm and
Z=38.4-41.4 mm, with seams staggered relative to the printed sectors. Twelve
2 x 6 x 1 mm printed lips fit 2.2 x 6.2 mm plywood cutouts. Glue for the
printed-to-plywood joint is approved and is the primary attachment; the lips
are for alignment. The nominal plywood opening is 290 mm in diameter, but
the gears and hand occupy part of it.

Three 623 bearing envelopes have centers at radius 165 mm and angles 15, 175,
and 270 degrees. They span Z=37.4-41.4 mm. The printed bearing posts have
integral rear stops ending at Z=35.1 mm; round 14 mm OD, 3 mm plywood plates
start at Z=41.9 mm. The stops overlap the 160 mm-radius ring by about 2 mm
and leave 0.5 mm nominal axial clearance on each side. Each axle uses an
M3 x 55 socket-head screw, a front inner-race washer, and a rear washer and
nut. The modeled screw tip projects 0.85 mm beyond the nut.

The five axle centers of the primary train are listed below; the other train
is rotated 180 degrees about the clock center. Each has a 14 mm OD printed
through-bolt post, a 5 mm OD sleeve with a 3.4 mm bore in a 5.2 mm gear
bore, and a front thrust washer. The post ends 0.2 mm below its lower gear.
Install the ten front-headed screws and rear nuts before the seconds ring:
the ring blocks straight-on access to both C and D screw heads.

| Axle | Center X, Y (mm) | Gear layers, Z (mm) | Post top (mm) | Candidate M3 screw |
| --- | --- | --- | ---: | --- |
| A | -120.208, 120.208 | 64T: 25-27.8; 20T: 32-34.8 | 24.8 | 50 mm |
| B | -93.211, 88.034 | 50T: 20-22.8; 20T: 25-27.8 | 19.8 | 40 mm |
| C | -127.679, 81.957 | 50T: 15-17.8; 20T: 20-22.8 | 14.8 | 35 mm |
| D | -136.738, 48.149 | 50T: 10-12.8; 20T: 15-17.8 | 9.8 | 30 mm |
| E | -139.372, 13.248 | 20T: 10-12.8; 20T: 35-37.8 | 9.8 | 50 mm |

The axle screws use standard 5.5 mm OD, 3 mm high socket-head references;
each rear stack has a 1 mm washer and a 2.4 mm nut. Screw sizes are modeled
candidates. The seconds output pinion overlaps the raised ring teeth by
1.7 mm at the ring's forward axial limit. Raising the ring provides 0.1 mm
nominal clearance between its rearward limit and a minute C gear at its
forward limit.

The separate seconds hand has a 3 x 5 mm tab glued into a 3.2 x 5.2 mm
plywood slot at radii 153-156 mm. Its lower arm spans radii 90-156 mm at
Z=43.6-45.6 mm, with an inner riser to the two-ended pointer at Z=54.6-56.6
mm. The tips reach radii 75 and 198 mm. The tab glue is approved. The raised
bar and riser will require appropriate print support and removal access.
The inner tip sweeps a 150 mm diameter circle; a nominal 150 mm diameter
central cylinder above the base had no intersections in the assembled CAD
position. This is a starting envelope for center planning, not a finished
center design.

At 12 sampled ring angles, both axial offsets of 0.49 mm cleared the modeled
stationary bodies, including minute C gears shifted forward by 0.19 mm; all
three corresponding stops engaged at 0.51 mm. The seconds hand cleared
modeled bodies at 72 sampled rotations at nominal and both 0.49 mm axial
offsets, including the raised minute hand. Thirteen coupled phases across
16 minute revolutions at all three seconds-ring axial offsets produced no
solid intersections at the input, compound, or output meshes. Ten train
gears also cleared modeled stationary bodies at 24 rotations each. These
are sampled nominal CAD checks, not continuous-motion, tolerance, or load
validation. Front 2.9 mm diameter tool probes found the C and D screws
obstructed by the seconds ring; rear 8 mm diameter axial probes were clear
at the modeled train nuts. Bearings and fasteners are simplified references;
the motor load, backlash, parallel-train phasing, assembly order and actual
hardware remain to be assessed. No seconds manufacturing exports exist yet.

### Provisional M3 hardware audit

The modeled hole axes align at the following joints. The sizes below are
first-pass candidates, not a purchasing or fabrication specification. Bolt
length is measured from under the head, except countersunk screws, whose
length includes the head. Unless noted otherwise, the length checks assume a
5.5 mm diameter, 3 mm high head, 7 mm OD by 0.5 mm thick washers, a
2.4 mm thick nut, and a fully threaded M3 bolt. The modeled splice, lower
spacer, standoff and reinforcement screws bear directly on the front face
and use a rear washer. Verify the actual hardware
dimensions, plywood thickness, and print before selecting lengths.

| Joint | Count | Nominal clamped material | Candidate bolt | Notes |
| --- | ---: | --- | --- | --- |
| Base splice plates | 32 | 6.35 mm base + 3 mm plate | M3 x 14 | Head at front; rear nut, 1.75 mm thread projection and 7.35 mm wall clearance |
| Clock cleat | 4 | 6.35 mm base + 12.3 mm cleat to nut seat | M3 x 25 | Stock length; head bears directly on base front; 2.35 mm nominal thread engagement; the tip protrudes about 3.65 mm past the nut seat, which is acceptable given the rear clearance (verify against the wall rail) |
| Lower spacers | 8 | 6.35 mm base + 10 mm printed material at recess | M3 x 20 | Front head; rear washer and nut in recess; 0.75 mm thread projection and 1.35 mm wall clearance |
| Rear-ring standoffs | 16 | 6.35 mm base + 25 mm standoff + 3 mm ring | M3 x 40 | Front head; rear nut, 2.75 mm thread projection and 9.35 mm wall clearance |
| Bearing-tab reinforcement | 8 | 3 mm ring + 3 mm plate | M3 x 10 | Front head; rear nut and 1.1 mm thread projection |
| Motor ears to ring tabs | 2 | 3 mm ring + 1 mm motor ear | M3 x 8 countersunk | Modeled 5.8 mm head recessed 0.1 mm, rear 0.5 mm washer and nut; 1.2 mm nominal thread beyond nut |
| Bearing axles | 4 | 2 mm sleeve flange + 6 mm rear plywood + 1 mm lower spacer + 7 mm bearing + 1 mm upper spacer + 3 mm front plywood + 2 mm printed face + 1 mm rear washer | M3 x 30 | Front head, rear 2.4 mm nut; 4.6 mm nominal thread beyond nut. Sleeve tip has 0.2 mm relief; verify actual stack and adhesion |
| Minute train axle A | 2 | Base, post and gear sleeve | M3 x 50 | Front head, rear washer and nut; 7.55 mm thread projection and 4.55 mm wall clearance |
| Minute train axle B | 2 | Base, post and gear sleeve | M3 x 40 | Front head, rear washer and nut; 1.75 mm thread projection |
| Minute train axle C | 2 | Recessed cleat or spacer, base, post and gear sleeve | M3 x 55 | Front head and rear captive nut; 1.25 mm thread projection and 2.35 mm wall clearance |
| Minute bearing axle 1 | 1 | Splice, base, post, 623 bearing and plywood retainer | M3 x 60 | Front head, rear washer and nut; 1.75 mm thread projection |
| Minute bearing axles 2 and 3 | 2 | Base, post, 623 bearing and plywood retainer | M3 x 60 | Front head, rear washer and nut; 4.75 mm thread projection |
| Seconds train axle A | 2 | Base, post and gear sleeve | M3 x 50 | Front head, 1 mm rear washer and nut; 4.25 mm thread projection |
| Seconds train axle B | 2 | Base, post and gear sleeve | M3 x 40 | Front head, 1 mm rear washer and nut; 1.25 mm thread projection |
| Seconds train axle C | 2 | Base, post and gear sleeve | M3 x 35 | Front head, 1 mm rear washer and nut; 1.25 mm thread projection |
| Seconds train axle D | 2 | Base, post and gear sleeve | M3 x 30 | Front head, 1 mm rear washer and nut; 1.25 mm thread projection |
| Seconds train axle E | 2 | Base, post and gear sleeve | M3 x 50 | Front head, 1 mm rear washer and nut; 1.25 mm thread projection |
| Seconds bearing axles | 3 | Base, post, 623 bearing and plywood retainer | M3 x 55 | Front head, 0.5 mm rear washer and nut; 0.85 mm thread projection |

The 32 splice, 12 clock-side wall mount, 16 standoff, 8 reinforcement and
2 motor-ear locations have 3.4 mm nominal M3 clearance holes. The reference
motor ears are slotted, approximately 4 mm wide; use washers and verify the
actual motor's slots. The 8.2 mm bearing-tab holes are for the printed sleeves,
whose 3.4 mm bores clear the M3 axle bolts; they are not M8 bolt holes.
The nine new axle-center holes are nominally 3.4 mm; one passes between a
pair of splice bars and two through the cleat or wall spacer. The minute-axle lengths
are modeled candidates; confirm that the required standard screws are
available. Check thread engagement and use appropriate smooth bearing surfaces rather than
assuming threads are suitable as bearing journals. The closest new and
existing splice-fastener axes are approximately 13.89 mm apart. Other
tool access and real hardware remain to be checked. At the modeled position,
the minute ring obstructs straight-on tool access to the A-axle heads; install
those screws before the minute ring.

The new splice, lower spacer, standoff and reinforcement hardware uses
standard-head reference geometry, including socket recesses. Candidate
envelopes showed no volume interference with the existing modeled solids;
the new fasteners have at least 20 mm between their axes. The standoff and
reinforcement heads were also checked against the hour gear at 24 sampled
rotations at the rear axial limit. These checks do not model threads, tool
access or wiring. Cleat heads reach 3 mm above the base; lower spacer heads
also reach 3 mm. Actual wall flatness, screw-head dimensions, and pads must
preserve the smallest wall clearance. Confirm locking, thread engagement,
print strength, and assembly access; the lower spacers' 0.75 mm thread
projection is especially sensitive to material and washer thickness.
Recalculate lengths for actual parts rather than assuming these candidates fit.
The cleat screws now use stock M3 x 25 (no cut-length screws; longer screws may
protrude behind the clock). The requested countersunk motor heads are a
specific exception to the general socket-head rule; verify stock M3 x 8
countersunk screws and the actual head profile. The pinion set screw remains
unresolved.

### Provisional rear joinery

The `Rear splice plates - printed X and paired straight bars` component now
contains five X plates and six bars at the four remaining seams. The 32
associated M3 clearance holes and fasteners remain; 32 holes, 10 splice
pieces and their fasteners were removed from the former diagonal seams.
Three axle spacers remain at the retained bar pairs. Select hardware and bolt
lengths after measuring the actual plywood and printed plate thickness;
account for front-side clock hardware and rear wall clearance.

The splice and hole layout is fixed for the present 500 mm base and does not
automatically resize or reposition if the diameter parameter changes. It is
for visualization and fit testing, not yet a validated structural or
fabrication design. Test one joint in scrap plywood, including laser-cut hole
accuracy, grain orientation, edge distances, strength, and tolerance, before
producing the set.
The four quarter tips meet at the center without a dedicated hub; assess
support there and interference with later clock components.

For a 0.1 mm full kerf, an ideal centered laser path is offset 0.05 mm into
the waste: outward for the external perimeter and inward for holes. For
example, a nominal 3.4 mm finished circular hole starts with a 3.3 mm
diameter laser centerline. Apply compensation once in the laser workflow,
not both in an export and the cutting software; test real cuts because kerf
and fit vary with material and settings. The modeled diameters are not
kerf-compensated, and no DXF or print export is fabrication-ready.

### Provisional wall mounting

The first-pass 3D-printed French cleat consists of separate
`French cleat - wall` and `French cleat - clock` components. The wall rail is
fixed to the wall first; the clock rail hangs over its 45-degree bevel. Both
are 200 mm long. The wall rail's bevel rises toward the clock, so the clock
rail hooks over it toward the wall. The modeled assembly leaves 0.3 mm vertical
clearance between the bevels for visualization; it must move down to seat.
Check fit and clearance with test prints before making either part.

The wall rail has two 5 mm nominal screw holes, 150 mm apart, with 10 mm
diameter, 5 mm deep recesses. The clock rail uses four existing 3.4 mm M3
clearance holes in the plywood. Each nut is captured at the cleat's outer,
wall-facing face in a 5.6 mm across-flats hex seat, 2.3 mm deep. A 5.4 mm
across-flats, 0.4 mm deep entry throat creates a light press fit to retain the
5.5 mm nut; the seat opens on the wall-facing side, not at the base-facing
interface. The press fit and actual printed tolerance need testing. Four M3
x 21 bolt references bear directly on the base front without washers; their
2.35 mm nominal thread engagement leaves the tips 0.35 mm inside the cleat's
wall-facing face. Verify actual thread reach and wall clearance before use.
Two 40 x 50 x 15 mm lower spacers use eight M3 holes and matching rear
recesses; the modeled screws face forward and the nuts sit in the rear
recesses. The layout is fixed for the
present base dimensions. Test nut insertion, fit, and retention with the actual
print and hardware.

The modeled splice and lower-spacer fasteners keep their rear nuts, washers,
and protruding threads within the nominal 15 mm gap. Check that **all** other
rear hardware also remains within the gap, including the recessed mount
fasteners.
Check the actual wall plane, plate flatness, and any protective pads before
installation. Future motor, wiring, and other rear components must also fit.

The intended wall is drywall; use appropriate rated anchors or a suitable
structural support, not screws relying on bare drywall. The clock's finished
weight, wall screw and anchor type, mounting strength, print orientation, and
load path through the segmented plate are not established. Do not rely on this
preliminary printed mounting for hanging until the complete assembly,
fasteners, wall anchors, print strength, and installation have been assessed
and tested for the actual load. No wall hardware or protective pads are modeled.

### Rear-ring LED underglow wire clips (v24)

Saved Fusion v24 adds 24 floating WS2812B carrier envelopes, one per hour,
and 49 identical printed three-wire clips: DIN and DOUT clips beside each
board plus one north-entry clip. The carrier boards are 9 x 9 mm rounded
squares with a central 5050 LED and 2.6 mm overall central thickness. Their
back pads have separate DIN and DOUT rows. The model uses conservative
combined carrier/LED envelopes, not a measured PCB-thickness or component
model. No PCB holders, adhesive on PCBs, or new ring holes are provided.

The boards face the base beneath the stationary rear plywood retainer.
Only the clips are CA-glued to its Z=25 mm underside. Each clip is 6 mm
along the wires, 8 mm across them and 1.7 mm deep, with a continuous
48 mm2 glue face. Three 0.8 mm nominal round channels on 1.8 mm pitch have
0.6 mm press-in throats and 1.1 mm flared entrances. They are sized for
30 AWG wire with the measured 0.8 mm insulation OD, not bare conductor.
Wire axes are at Z=24 mm; the clip bottom is at Z=23.3 mm. Print the
canonical STL glue-face down; it is already on Z=0 in that orientation.
Prototype one before making all 49: grip, insulation compression, throat
flexibility, CA compatibility and bond strength are unverified.

The nominal floating carrier envelopes span Z=21-23.6 mm. Clips retain the
insulated leads on both sides, not the PCB or bare solder joints. Keep the
inter-clip wire runs tidy, but leave short relaxed bends at the six solder
pads; do not tension the chain through the pads. Insulate exposed joints and
keep CA out of the channels, solder joints and LED packages. Wire stiffness,
slack and board motion must be checked before running the gears.

Placements below are radius in mm / clockwise angle in degrees, viewed from
the front, with 00 at north. The underside view reverses apparent clockwise
direction. Each clip's channels follow its local tangent. The separate
north-entry clip is at X=-22, Y=245 mm, with channels running N/S.

| Hour | Carrier radius / angle | DIN clip radius / angle | DOUT clip radius / angle |
| --- | --- | --- | --- |
| 00 | 235 / 0 | 245 / -2.7 | 245 / 2.7 |
| 01 | 245 / 15 | 245 / 9.0 | 245 / 17.7 |
| 02 | 225 / 30 | 225 / 27.3 | 225 / 36.0 |
| 03 | 246 / 52 | 235 / 49.3 | 245 / 54.7 |
| 04 | 225 / 60 | 225 / 54.0 | 225 / 62.7 |
| 05 | 245 / 75 | 245 / 72.3 | 245 / 81.0 |
| 06 | 235 / 90 | 235 / 87.3 | 235 / 92.7 |
| 07 | 245 / 105 | 245 / 99.0 | 245 / 107.7 |
| 08 | 225 / 120 | 225 / 117.3 | 225 / 126.0 |
| 09 | 235 / 135 | 235 / 132.3 | 235 / 137.7 |
| 10 | 225 / 150 | 225 / 144.0 | 225 / 152.7 |
| 11 | 225 / 165 | 225 / 162.3 | 225 / 171.0 |
| 12 | 235 / 180 | 235 / 177.3 | 235 / 182.7 |
| 13 | 245 / 195 | 245 / 189.0 | 245 / 197.7 |
| 14 | 225 / 210 | 225 / 207.3 | 225 / 216.0 |
| 15 | 246 / 232 | 235 / 229.3 | 245 / 234.7 |
| 16 | 225 / 240 | 225 / 234.0 | 225 / 242.7 |
| 17 | 225 / 255 | 225 / 252.3 | 225 / 261.0 |
| 18 | 235 / 270 | 245 / 267.3 | 245 / 272.7 |
| 19 | 245 / 285 | 245 / 279.0 | 245 / 287.7 |
| 20 | 225 / 300 | 225 / 297.3 | 225 / 306.0 |
| 21 | 235 / 315 | 235 / 312.3 | 235 / 317.7 |
| 22 | 225 / 330 | 225 / 324.0 | 225 / 332.7 |
| 23 | 225 / 345 | 225 / 342.3 | 225 / 351.0 |

Hours 03 and 15 are shifted 7 degrees clockwise and use a 246 mm radius to
clear the two minute-train 90T wheels. Those carrier edges extend about
0.5 mm beyond the main ring OD; the boards remain unattached. Other radial
offsets avoid standoffs and bracket hardware. Every clip's full glue face
fits on a single plywood sector, avoiding holes and sector seams.
Layout selection checked 0.5 mm padded envelopes against nearby parts and
full 46 mm-radius, Z=20-22.8 mm swept envelopes for both 90T wheels.
The actual 49 clips and 24 reference bodies also had no positive-volume
interference in 33 bounding-box candidate pairs. This only validates the
nominal poses, not loose-board motion, full wiring, adhesive or strength.

The intended chain is controller center -> north -> LED 00 DIN, then each
DOUT -> next DIN clockwise through 23; leave the last DOUT unused. Carry
5 V and GND alongside data and verify the markings on both pad rows.
Detour the inter-clip wires around standoffs, gears and motor brackets;
the complete center feed, solder bends and inter-LED wires are not modeled.
Low-brightness operation is intended. A single 30 AWG feed is not approved
for unrestricted full-white operation. Final current/brightness limits,
voltage-drop measurements, supply protection, connectors and any power
injection remain to be designed. Use a suitable 3.3-to-5 V data level
shifter and common ground; LED firmware is not implemented.
