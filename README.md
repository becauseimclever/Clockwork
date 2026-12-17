# Clockwork

A wall-mounted, motor-driven 24-hour clock and kinetic sculpture, with Fusion
CAD scripts, firmware, and fabrication files in one repository.

The primary gear has a 500 mm outside bearing-contact diameter; its outboard
supports extend the clock beyond that size. A solid round base will be assembled
from laser-cut pieces with bolted plywood splice plates. One NEMA 17 stepper
will replace the 28BYJ-48 and drive the concentric indicators through gear
stages; the motor mount, driver, gearing and firmware need redesign. Fixed
hour numbers sit on the outer retention ring.

Clock fasteners are specified as M3; wall-rail screws and drywall anchors are
selected separately for the wall and load. Use standard socket-head screws,
with heads at the front and nuts at the back where possible.

See the [project specification](docs/project-spec.md) and
[primary drive layout](docs/primary-drive-layout.md) for requirements and
unresolved design work.

## Repository layout

```text
cad/
  fusion/
    scripts/       Fusion script source and script manifests
docs/
  project-spec.md  Design requirements and working parts list
exports/
  Fusion/          Exported Fusion source-derived outputs
    animation/     Motion previews
    dxf/           Laser-cutting exports
    stl/           3D-printing exports
  FreeCAD/         Native FreeCAD documents and future FreeCAD exports
firmware/          Firmware and firmware-specific documentation
LICENSE
README.md
```

Keep editable source separate from exported manufacturing files. For each
export, record its source design/script and revision, units, and fabrication
assumptions in an adjacent Markdown note. For DXFs, include material thickness
and whether kerf compensation has been applied; for STLs, include intended
material and any critical print orientation. Use descriptive lowercase,
hyphenated names.

Build output, local SDK downloads, Python caches, and machine-local configuration
do not belong in version control. DXF and STL files are deliberately not ignored.

## Status

The provisional eight-sector base, rear bolted plywood splice plates, French cleat,
rear retainer with the original south motor tabs, outboard bearing tabs and provisional
M3 sleeve axles, bearing envelopes, a plywood-backed printed front retainer
with raised numerals, and a preliminary hybrid hour gear and motor pinion are
modeled in Fusion. The hour bearing spacers incorporate front and rear axial
stops. Flat bearing-tab reinforcements are also plywood; the
numbered face remains printed for its raised numerals. Gears remain printed.
Two preliminary direct 24:1 fixed-axle gear trains with viewing cutouts,
straight-through axle bolts, a widened minute gear with three plywood front
retainers and integral rear stops, and a separate two-ended minute hand are
modeled in Fusion. The minute axle socket heads face forward and their nuts
are behind the base. An orbiting planetary train is no longer planned. A
320 mm OD seconds ring, two fixed-axle 60:1 trains, three bearing supports,
and a separate two-ended seconds hand are also modeled. The seconds hand's
inner tip sweeps a 150 mm diameter circle in front of the solid base; the
center's eventual use remains to be planned. The existing firmware targets
the old motor and needs redesign for the NEMA 17.
Ask before gluing other joints; glue for the hour, minute, and seconds hand
tabs, the stationary printed face to its plywood backer, and the three gears'
printed-to-plywood joints has been approved. The gears use shallow lips for
alignment, not mechanical retention; glue is the primary attachment.
The Fusion browser groups the base and wall mounting, outer supports and
retainers, hour drive, minute drive, and minute ring. The minute drive has
separate primary and opposite train groups plus a shared axle-hardware group.
The base splices, lower wall spacers, rear-ring standoffs, and bearing-tab
reinforcements have simplified standard M3 hardware references.
The seconds C and D axle screws must be installed before the seconds ring.
The existing
[Fusion layout script](cad/fusion/scripts/primary_drive_layout/primary_drive_layout.py)
represents the superseded NEMA 17 concept, not the new clock layout. There are
test-print STLs for the pinion and one tooth sector in [exports/Fusion/stl](exports/Fusion/stl),
but they predate the alignment lips, the 60-degree hour gear sectors and the
pinion backlash relief. Existing motor-related geometry and firmware target
the old 28BYJ-48, not the new motor; see the
[drive transition](docs/primary-drive-layout.md#nema-17-transition).

## License

See [LICENSE](LICENSE) for the GNU Affero General Public License v3.
