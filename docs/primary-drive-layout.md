# Primary drive layout

## NEMA 17 transition

The selected replacement is one
[Iverntech NEMA 17 motor](https://www.amazon.com/dp/B07PMWQ21T?th=1).
The listing identifies a 1.8-degree, four-wire motor. Its drawing shows a
42.3 mm maximum square body, 23 mm maximum body length, 31 mm mounting-hole
spacing, four M3 holes at least 4.5 mm deep, a 5 mm shaft extending
22 +/- 0.5 mm, and a 22 mm locating boss 2 mm high. The listing advertises
both 1 A and 1.5 A per phase. Confirm the actual motor's nameplate, dimensions,
coil pairs, current rating and holding torque before fabrication or power-up.

The existing pinion, south motor tabs and motor hardware describe the old
motor. The other three motor positions and the motor-wire combs are retired.
The retained south mount is a reference, not a NEMA 17 design.
The [firmware](../firmware/README.md) now uses STEP, DIR and active-low EN
signals for a DRV8825, but clock motion remains disabled until its calibration
is measured. Confirm the expansion board's pinout and logic levels before
connecting it. The selected
[DIYables DRV8825 module and expansion board](https://www.amazon.com/dp/B0FF44DF9Q)
require a compatible motor supply, verified board pinout, current limit,
cooling and cable routing. The DRV8825 IC uses STEP/DIR and supports up to
1/32 microstepping; its 8.2-45 V motor supply range and current capability
do not establish the limits of this particular carrier or expansion board.
Verify the actual board and instructions before wiring. Do not treat the
28BYJ-48's ULN2003 board as a bipolar stepper driver.

A hidden `NEMA 17 motor envelope - provisional reference` component is saved
in `Clockwork - experiment` at the old south drive axis, X=0, Y=-200 mm,
with the front face at Z=28 mm. Its conservative square housing extends from
Z=5 to 28 mm; separate simple shaft and boss envelopes are references, not
fabricated parts. The housing intersects the P21-P22 and P23-P24 rear-retainer
quarters in a static check of visible assembly bodies, excluding the old motor
and pinion. No mount, connector envelope, tapped holes, moving clearances or
complete assembly clearance are modeled. This position and the original 21:1
ratio are not approved as the final design.

Do not assume the motor change alone fixes the reported hour-ring runout and
pinion slipping. Measure the assembled ring's radial runout and resistance,
then verify the new mount, pinion engagement and support over a full revolution.
The 21:1 motor-to-hour-ring ratio below is only a starting point: assuming
the listing's 200 full steps per revolution and no motor gearbox, it gives
4,200 full steps per day, or about 2.92 full steps per seconds-ring revolution.
At 1/32 microstepping that is about 93.3 commanded microsteps per seconds-ring
revolution and 1.56 per revolution of the experimental one-revolution-per-second
ring, not a guarantee of equally spaced physical movement. Smooth seconds and
the experimental ring are both desired. Select the overall reduction and
drive mode after defining an acceptable motion increment and validating torque,
speed, backlash and ring loads.

## Intended arrangement

The reset design is a wall-mounted clock with a 500 mm primary gear contact
diameter. The provisional rear retainer's main ring is 500 mm OD, with
outboard bearing tabs extending beyond it. A solid circular base plate,
assembled from laser-cut pieces using bolted printed splice plates, supports the
mechanism. Each laser-cut piece must fit the 200 x 300 mm cutting envelope.

In the existing model, the **5 V 28BYJ-48** motor is mounted to the rear
retainer ring for the outermost gear and driven by a **ULN2003**. The outer gear rotates and carries
the hour indicator. The retainer supports that gear rather than serving as the
rotating hour carrier. A provisional bottom motor position and rear retainer
with integral motor tabs and flush screw heads are modeled. A provisional
internal-tooth hour gear and motor pinion are also modeled; coupling and
clearances need physical validation.

A fixed-axle compound gear train multiplies the hour ring's rotation to drive
the next inner concentric ring carrying the minute indicator. A second pair
of fixed-axle trains drives the seconds ring from the minute ring. Hour numbers stay stationary on the outer retention
ring; they do not rotate with the hour gear. Four provisional 608 bearing
envelopes contact the outside of the 500 mm reference circle, with centers at
radius 261 mm, on plywood-reinforced tabs with printed sleeves and M3 bolt axles.
The provisional front and rear retention rings are intended to keep the gear
axially in place. The front uses a segmented 3 mm plywood backer and a printed
numbered face; glue between the face and its plywood backer is approved, but
bond strength, retention, and clearance to the modeled gear need physical
testing. The existing outboard bearing-axle bolts are retained; do not add
face bolts over the hour gear. The printed face is retained for its raised
numerals. Prefer plywood for other simple flat parts; gears remain printed.
See the
[project specification](project-spec.md#rear-retainer-and-motor) for
dimensions and outstanding fit checks.

For the retained 24-hour dial, intended indicator speeds are one revolution
per 24 hours, hour, and minute respectively. The required output speed
multiplications are therefore 24:1 from hour to minute and 60:1 from minute to
second, with all indicators moving in the same display direction. Keep the
center free of mechanism, maximize the opening, minimize the gaps between the
rings, and keep gear motion visible. Do not reduce the tooth size below module
1 mm. Additional gears and rings and stacking toward the base are acceptable,
provided there is space for wiring and LEDs. The 24:1 stage is modeled
provisionally, as are the 60:1 stage and its seconds-ring support.
The [v24 LED clip layout](project-spec.md#rear-ring-led-underglow-wire-clips-v24)
provides 24 floating carrier positions beneath the rear retainer, but complete
wiring, board-motion control and the electrical current limit remain unresolved.
Clearance, loads, and motor capability remain to be validated.

## Provisional direct hour-to-minute train

The existing 420-tooth hour gear meshes directly with a 20-tooth pinion. Its
90-tooth compound wheel drives a 20-tooth wheel, whose 96-tooth compound wheel
drives a 21-tooth wheel. A 20-tooth pinion on that last axle drives the
360-tooth internal minute gear. The ideal ratio is
`(420 / 20) x (90 / 20) x (96 / 21) x (20 / 360) = 24` in the same direction.
Each of the two opposite, identical trains has three compound gears on fixed
axles bolted through the base. Their socket heads face forward and their nuts
are behind the base; install the A-axle screws before the minute ring. Their
viewing openings and placement behind the
rings expose more motion without adding the previous intermediate drive ring
or its overhead brackets; an orbiting planetary train is no longer planned.
The parallel gear paths need phase, backlash and
load-sharing validation.

The widened minute gear has an integral 400 mm OD bearing track instead of a
separate elevated rim. Three plywood plates and integral post shoulders
provide front and rear axial stops at the existing bearing axles. The front
plates are round so their retention does not depend on orientation. Shallow
printed lips align the staggered plywood sectors, with approved glue as the
primary attachment; the printed band is trimmed so the plywood can be
inserted straight in. Its
front-projected radial gap to the hour-gear tooth
tips is approximately 9 mm. A separate two-ended minute hand slots
into the minute gear; its tab is approved for glue and its inner tip stops
short of the center. Its pointer is raised 1 mm to clear the standard socket
heads on the three minute-bearing retainer plates.
See the [project specification](project-spec.md#provisional-direct-hour-to-minute-gear-train)
for the axial arrangement, sampled interference checks, and limitations.

## Provisional minute-to-seconds train

Two opposite five-axle fixed trains connect the 360-tooth minute ring to a
300-tooth seconds ring. Each has a 20/64 input compound gear, three 20/50
compound gears, and a 20/20 output compound gear. The ideal ratio is
`(360 / 20) x (64 / 20) x (50 / 20)^3 x (20 / 300) = 60`, with the same
rotation direction. The parallel paths still need phase and load-sharing
assessment.

The seconds ring is 320 mm OD, with a 290 mm plywood opening. Six printed
tooth sectors and six staggered 3 mm plywood sectors use shallow locating
lips and approved glue. Three outside 623 bearings with rear post shoulders
and round front plywood plates support and retain it. A separate glued,
two-ended hand reaches inward to radius 75 mm and outward to 198 mm. Its
raised pointer clears the minute hand in the sampled CAD checks. The center
inside that 150 mm swept diameter is available for further planning, with the
solid base behind it; the larger ring opening is not entirely unobstructed.
See the [project specification](project-spec.md#provisional-minute-to-seconds-gear-train)
for the stack, access order, and sampled checks.

## Existing Fusion layout

The existing [primary drive script](../cad/fusion/scripts/primary_drive_layout/primary_drive_layout.py)
creates an earlier reference layout, not this design. It uses a NEMA 17
envelope and a 20-tooth pinion driving a 100-tooth internal ring, module
1.5 mm, with a 170 mm ring outside diameter. Its dimensions, placement, and
5:1 reduction are superseded and must not be used as requirements or
fabrication geometry for the reset design.

The script creates a planar reference in a new Fusion design; it does not
model teeth, bearings, mounting, axial spacing, or motion, and does not export
manufacturing files.

The current Fusion model instead has a 420-tooth internal hour gear and a
20-tooth motor pinion, module 1 mm, at a 200 mm center distance. The 21:1
reduction needs 21 motor output-shaft revolutions per day for the hour ring.
The hour gear uses four dovetailed 90-degree plywood bearing-track quarters
(500 mm OD) and six 70-tooth printed sectors with snug 2.5 mm alignment lips
and glue as the primary attachment.
The existing 608 bearing spacers incorporate round front and rear axial stops
without additional fasteners or glue.
A separate printed hour hand is approved to be glued into a slot in a tooth
sector and rises over the numbered face. Alignment fit and bond strength
need testing. This is a preliminary mesh
and assembly, not validated manufacturing geometry. See the
[project specification](project-spec.md#provisional-hour-gear-and-motor-pinion)
for the modeled stack, sampled mesh checks, and outstanding work.
