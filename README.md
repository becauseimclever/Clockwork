# Clockwork

A motor-driven mechanical clock, with Fusion CAD scripts, Raspberry Pi Pico SDK
firmware, and fabrication files in one repository.

The immediate goal is to drive a NEMA 17 stepper motor continuously at a controlled
step rate. The longer-term design is a wall-mounted, 24-hour mechanical clock with
laser-cut gears, coaxial hands, and potentially 3D-printed components.

## Repository layout

```text
cad/
  fusion/
    scripts/       Fusion script source and script manifests
docs/
  project-spec.md  Working design specification and bill of materials
exports/
  dxf/             Laser-cutting exports
  stl/             3D-printing exports
firmware/          Pico SDK firmware and firmware-specific documentation
LICENSE
README.md
```

## Where things belong

- **Fusion scripts:** Put each script in its own folder under
  [cad/fusion/scripts](cad/fusion/scripts), keeping its entry point, Fusion
  manifest, and resources together. These scripts run inside Fusion.
- **Firmware:** Keep embedded source and build configuration under
  [firmware](firmware). See the [firmware roadmap](firmware/README.md) for the
  first bring-up milestone.
- **Laser cutting:** Commit intentional, fabrication-ready DXF exports under
  [exports/dxf](exports/dxf).
- **3D printing:** Commit intentional STL exports under
  [exports/stl](exports/stl).
- **Design documentation:** Keep specifications, mechanical calculations, and
  hardware decisions under [docs](docs).

Keep editable source separate from exported manufacturing files. For each export,
record its source design/script and revision, units, and fabrication assumptions
in an adjacent Markdown note. For DXFs, include material thickness and whether
kerf compensation has been applied; for STLs, include intended material and any
critical print orientation. Use descriptive lowercase, hyphenated names such as
`motor-mount.stl` or `chassis-front.dxf`.

Build output, local SDK downloads, Python caches, and machine-local configuration
do not belong in version control. DXF and STL files are deliberately not ignored.

## Current status and next steps

The first [Fusion layout script](cad/fusion/scripts/primary_drive_layout/primary_drive_layout.py)
creates a parametric reference layout for the motor pinion and internal ring gear.
See the [primary drive layout](docs/primary-drive-layout.md) for the agreed
placement, provisional dimensions, and how to run it. There are no modeled gear
teeth, fabrication-ready exports, or runnable firmware yet.

1. Confirm the controller/SDK board definition, motor driver wiring, GPIO
   assignments, motor current limits, and microstepping configuration.
2. Bring up continuous, deterministic STEP/DIR output with the Pico SDK,
   initially at a conservative, configurable rate.
3. Validate motor motion on the bench, then calculate the operating step rate
   from the chosen motor, microstepping, and verified gear ratios.
4. Develop the Fusion scripts and publish fabrication exports alongside their
   source revisions.
5. Add homing, timekeeping, and synchronization after basic motion is reliable.

The [working specification and BOM](docs/project-spec.md) preserve the original
V11 proposal. Treat it as design input, not a validated build or wiring guide;
gear ratios, electrical compatibility, and power safety still need verification.

## License

See [LICENSE](LICENSE) for the GNU Affero General Public License v3.