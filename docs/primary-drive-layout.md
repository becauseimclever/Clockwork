# Primary drive layout

## Agreed arrangement

- View the clock from the front: XY is the dial plane, +X is right, +Y is up,
  and +Z points toward the viewer.
- Use a 24-hour dial with 00/24 at the top, 06 at the right, 12 at the bottom,
  and 18 at the left. The motor is at the **numeral 12**, not at the top
  position of a conventional 12-hour clock.
- Center the internal ring gear on the clock axis at `(0, 0)`.
- Place the NEMA 17 motor shaft below that axis, on the vertical centerline.
- Fix an external-tooth pinion to the motor shaft. It meshes directly with the
  inward-facing teeth of the larger ring gear.
- With both axes fixed and parallel, this internal gear pair turns in the same
  direction. The motor does not orbit the ring.

## Provisional dimensions

These values were approved for an initial layout, not for fabrication.

| Parameter | Value | Meaning |
| --- | --- | --- |
| Module | 1.5 mm | Shared gear module |
| Pinion teeth | 20 | Motor-shaft gear |
| Ring teeth | 100 | Internal gear |
| Pinion pitch diameter | 30 mm | Module x pinion teeth |
| Ring pitch diameter | 150 mm | Module x ring teeth |
| Shaft center distance | 60 mm | Half the difference of pitch diameters |
| Ring outside diameter | 170 mm | Provisional outer material boundary |
| Motor body width | 42 mm | Square reference envelope, verify against actual motor |
| Reduction | 5:1 | Motor speed / ring speed |

For an internal gear pair, `a = m * (Z_ring - Z_pinion) / 2`.
The motor center is therefore `(0, -60 mm)`. The pitch circles touch at
`(0, -75 mm)`. Ring speed is motor speed multiplied by `20 / 100`.
This primary reduction alone does not determine the clock hand speeds.

The ring's 170 mm outside diameter fits within the existing 200 x 300 mm laser
envelope. That check does not establish tooth strength, kerf allowance, backlash,
or sufficient mounting/bearing clearance.

## Fusion model

Run [primary_drive_layout.py](../cad/fusion/scripts/primary_drive_layout/primary_drive_layout.py)
inside Fusion, or add its containing folder through **Scripts and Add-Ins**.
Each run creates a new design; it does not overwrite the active design.
The script does not save to Fusion cloud storage or export manufacturing files.

The sketch contains:

- The ring outside boundary.
- Construction circles for both gear pitch diameters.
- A construction line between shaft centers.
- A square motor body envelope in construction geometry.

Geometry is dimensioned using `cw_` user parameters. Change these through
Fusion's **Change Parameters** dialog; derived pitch diameters, center distance,
and reduction update from the module and tooth counts. Keep tooth counts positive
integers, ring teeth greater than pinion teeth, and the ring outside diameter
larger than its eventual tooth-root diameter. The initial parameter values fit the
laser envelope; later edits must be checked again.

This is a planar layout only: it has **no tooth profiles, bores, mounting holes,
bearings, axial spacing, extrusions, or motion joints**. The motor envelope is a
reference projected into the dial plane, not a claim that the body and gears
occupy the same axial layer.

## Before modeling actual teeth

The selected motor is **MOT-001**, an Iverntech NEMA 17 42 x 23 mm; see the
[working BOM](project-spec.md#mot-001-motor-selection-and-cad-reference) for its
purchase link and verification status. Its saved Fusion reference is
`NEMA17 42x23 Stepper Motor` in project `Clockwork`, folder `Clockwork`.
The 42 mm layout envelope remains a reference until the CAD and purchased
variant are checked against each other.

Confirm pressure angle, backlash, tooth clearance/root geometry, gear thickness,
motor shaft dimensions and attachment, ring support, and motor mounting from
the selected hardware. Check internal-gear interference and laser kerf before
publishing any cutting files. The supplied motor CAD can be evaluated separately;
this layout does not import it or assume its shaft and mounting dimensions.
