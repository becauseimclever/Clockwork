# Smaller Mk2 fabrication files

The printer build volume is 248 x 205 x 270 mm (X x Y x Z). The exported
T001, T002 and T003 parts each fit individually in their exported
orientations; check slicer placement, supports, brim and any batch layout.
See the [measured STL dimensions](../../../docs/smaller-mk2.md#printer-build-volume).
Fusion shows printed parts as black plastic and plywood as a pale
basswood-style grain; STL and DXF files do not carry these appearances.

The [MK2-P001 base-quarter DXF](dxf/MK2-P001-dovetailed-base-quarter-rear-x3.dxf)
contains one quarter; use three with one
[MK2-P003 drive-side quarter](dxf/MK2-P003-shaft-opening-base-quarter-rear-x1.dxf)
for the nominal 300 mm base and 15 mm central wire opening. Each includes
one pedestal mounting hole and one radial bearing adjustment slot. P003
also has a 6.2 mm shaft pilot opening. Both are **experimental**, not
released fabrication designs: joint reinforcement and the motor mount are
not yet designed. The P003 pilot does not accommodate the motor's locating
boss; do not cut the final base until its mounting interface is established.

The DXF is in millimetres, viewed from the rear, with a closed `CUT` outline,
one closed mounting-hole contour, one closed slot, and closed `ENGRAVE`
contours for the underside identifier. P003 also has one circular shaft
opening. Engrave before
cutting, using even-odd handling for the lettering. The geometry is nominal
and not kerf compensated. Test the identifier and a joint in the actual
6.35 mm plywood, then check fit, flatness, strength and laser settings before
cutting the full set. See the [Mk2 design notes](../../../docs/smaller-mk2.md).

Print one [MK2-T001 Pico pedestal](stl/MK2-T001-pico-wire-cover-pedestal-x1.stl).
Its assembly-coordinate STL needs to be centred and dropped onto the bed;
support its raised cover and bosses. Test the actual Pico, M2 inserts, mounting
hardware and wire routing before relying on it.

Cut one [MK2-P002 hour gear](dxf/MK2-P002-one-piece-250t-hour-gear-rear-x1.dxf)
from nominal 3 mm plywood. This 270 mm OD one-piece ring has a 250-tooth
internal contour and rear identifier; engrave before cutting. The millimetre
DXF has two closed `CUT` contours and closed `ENGRAVE` lettering. The teeth
are approximated by straight segments and the file is not kerf compensated.
Test material flatness, kerf, tooth strength and fit with a separately
validated pinion before relying on it.

Print eight [MK2-T002 bearing stops](stl/MK2-T002-623-bearing-axial-retainer-x8.stl).
Test one pair with an actual 623 bearing and standard M3 screw first. Confirm
that only the bearing inner race is clamped, the outer race spins freely and
the lip and bore clearances print correctly. The small identifier may need a
fine print setting. The four bearings, screws, rear washers and nuts are
purchased parts; their fit and screw length are not validated.

Adjust the four bearings without preload and check the whole ring revolution
for drag and runout. All dimensions and clearances are provisional; see the
[Mk2 design notes](../../../docs/smaller-mk2.md).

Print one [MK2-T003 motor pinion](stl/MK2-T003-20t-clamping-motor-pinion-x1.stl).
The STL uses assembly Z coordinates: drop its flat gear face onto the bed.
It has a 5.2 mm nominal shaft bore and a top-loading M3 nut pocket for a
radial socket-head screw. Check printability of the small identifier, screw
hole and thin pocket floor. Test the actual shaft, screw, nut, grip and
tooth mesh before using it; the motor mount and final drive remain undecided.
