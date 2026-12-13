# Ornament glue clamp and shipping case

PETG case for one 120 mm family ornament, with a shaped cradle and a broad,
rib-stiffened lid. Designed for the four versions in `family-ornament`.

| Part | Description | Print |
| --- | --- | --- |
| OSC01 | Shaped cradle, 148 x 160 x 8.85 mm | 1 |
| OSC02 | Flat pressure lid with external ribs, 148 x 160 x 5.4 mm | 1 |

Use four standard **M3 x 12 mm countersunk screws** (length includes the
countersunk head) and four standard M3 hex nuts. The lid has 90-degree
countersinks with 6.6 mm mouths and 3.4 mm clearance holes. The underside nut
pockets are 5.9 mm across flats and 2 mm deep; nominal 2.4 mm-thick nuts and
screw tips project slightly below the cradle. Check your actual hardware and
print tolerances before loading the ornament; do not force an oversized nut.

The assembled case is approximately 148 x 160 x 14.25 mm with its edges
closed. Each part requires a 148 x 160 mm build area. Print each flat in PETG,
cradle floor down and lid's flat ornament-contacting face down, with no
supports. Use sufficient walls and infill for a firm lid and rim; for example,
four perimeters and at least 25% infill. Check flatness after cooling.

## Gluing and shipping

1. Measure the combined plywood thickness first. The cradle is 5.85 mm deep,
   so with a nominal 6 mm stack the lid initially stands about 0.15 mm above
   the rim. If the stack is 5.85 mm or thinner, the lid can bottom out without
   clamping it; do not rely on it without a suitable flat shim. Variations in
   wood and print dimensions also affect pressure.
2. Seat nuts in the four underside recesses. Place the backer in the recess,
   then align the glued frame and crossword insert. The 122 mm diameter cavity
   gives the 120 mm rear outline nominally 1 mm radial room.
3. Keep glue squeeze-out away from the contact surfaces. Although PETG can
   release PVA, adhesion varies: test with your glue and printed surface first.
   A thin release film, if available, is safer; account for its thickness.
4. Put the lid's flat face against the ornament. Start all four M3 x 12 screws,
   then tighten in a criss-cross pattern only until the lid makes even contact
   and the pieces no longer shift. Do not overtighten, crush the wood, or
   squeeze out all the glue. Verify the lid actually touches both the frame
   and the floating names; their actual thickness may differ.
5. Follow the glue manufacturer's curing instructions. The case may remain
   closed during curing. Once cured, inspect the bond and case for movement
   before shipping. The screw tips and nuts can protrude below the case.

The case is a rigid protective enclosure, not tested as a drop-rated shipping
container. It has no cushioning or shock-isolation material; avoid relying on
it alone against crushing, impacts or bending in the mail. Put it in an
appropriately protective outer shipping carton, protect the protruding screw
tips, and follow the carrier's packing requirements. No shipping test was
performed.

## Files and reproduction

- `osc01-ornament-cradle-x1.stl`: cradle.
- `osc02-pressure-lid-x1.stl`: pressure lid; orient its large flat face on the bed.
- `ornament-clamping-shipping-case.f3d`: Fusion archive with separate named
  components, features, countersinks, and engraved part identifiers.
- Generator: `cad/fusion/scripts/ornament_shipping/ornament_shipping.py`.
  Load with `runpy.run_path(..., run_name='fusion_case')` in Fusion and call
  `run(output_path)`.

### Revision: 2026-12-12 11:51 -06:00

Created OSC01 and OSC02 as a separate Fusion document. The case geometry was
checked against all four existing ornament models with zero cradle interference;
both STL meshes were checked closed. M3 countersinks were checked in Fusion.
This does not validate printed fit, clamping force, glue release, or shipping
impact resistance. No clock or FreeCAD objects changed; no clock synchronization
is needed.
