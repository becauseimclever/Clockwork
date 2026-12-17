# 3D-print STL files

This inventory originated with experiment v13 and includes later replacements.
The [part identifier inventory](../../../docs/part-identifiers.md) is the
current source for fabrication quantities and identifier status. Bounding
boxes below are historical and may not reflect the orientation of replacements.

The old motor pinion is for the 28BYJ-48 and is not approved for the NEMA 17.
The motor-wire combs are retired and their exports removed; see the
[drive transition](../../../docs/primary-drive-layout.md#nema-17-transition).

- Source: Fusion `Clockwork - experiment v13`, saved model. The printed bodies
  (plus colored hands, Hall sensor arms and magnet covers) are exported except
  retired parts and reference hardware.
- The split pedestal halves, wire guides and clamps reflect the pedestal
  redesign in `Clockwork - experiment v19`.
- The outer-bearing axle sleeve STL is replaced from saved Fusion v23.
  Print four rear-flanged sleeves: 14 mm OD x 2 mm flange, 7.9 mm OD x
  13.8 mm tube, 3.4 mm through bore, 15.8 mm overall length. Orient the rear
  flange flat on the bed, tube upward. These replace the old unflanged sleeves
  and require stock M3 x 30 axle screws. The plywood DXFs are unchanged.
- Saved Fusion v24 adds 49 identical glue-on three-wire LED clips. Print one
  first and test with the actual 0.8 mm OD 30 AWG insulated wire before making
  the rest. The clip STL is normalized with the flat glue face on the bed,
  channels upward; it is the exception to the assembly-coordinate exports.
  The 24 floating LED carrier envelopes are references, not printed holders.
- Identical parts are exported once; the `-xN` suffix
  is the quantity to print. Where a count says `x1`, that part is unique or its siblings differ
  slightly (e.g. hole pattern).
- Binary STL, millimeters, import at 100% scale. Fusion mesh refinement: High.
  Parts are in their model orientation and position; center and drop each to the
  bed in the slicer.
- Orientation: most gears, sectors and plates are flat and print as modeled. Posts,
  sleeves, Hall sensor arms, hands and brackets are exported as modeled; choose a
  print orientation that suits supports and layer direction.
- Material and printer settings are not decided. Gears carry mechanical load; print
  them in a material and orientation you have tested (see the older
  [tooth-sector test](hour-gear-tooth-sector-test-v21.md)). Every part fits
  the stated 210 x 210 mm bed by nominal bounding box (largest: the 200 mm clock cleat),
  except the 60-degree hour gear tooth sectors, which must be placed diagonally
  (about 164 x 164 mm footprint).
- Not exported: bodies drawn as steel hardware (screws, nuts, washers, bearings),
  all thrust washers (minute, seconds, millisecond and idler: purchased nylon M3
  washers, 0.95 mm thick), motor and Pico references, and wire references.
  The 6 idler sleeves (5 x 3.2 mm) are printed and included.
  See [the hardware list](../../../docs/hardware-bom.md).
- Provisional design: gear mesh, clearances and strength are unverified.
- Optional T109 repair: print two identical 30-degree sectors instead of one
  ordinary T024 sector. The file contains one piece, flat face down and lips
  up. Confirm both actual gaps, lip fit and tooth alignment before gluing.
- Fusion v60 adds experimental T110-T113 hour idlers. Print one gear and
  support first; test the 623 pocket, washer clearance, adjuster and tooth mesh
  before printing the rest. The files retain assembly coordinates; place the
  marked underside of each on the bed and check support requirements.

| File | Qty | Bounding box (mm) | Component |
| --- | ---: | --- | --- |
| [led-three-wire-ca-clip-30awg-0.8mm-od-x49.stl](led-three-wire-ca-clip-30awg-0.8mm-od-x49.stl) | 49 | 6 x 8 x 1.7 | CA-glued clips beneath rear retainer; three 0.8 mm channels on 1.8 mm pitch, 0.6 mm throats; no PCB holders |
| [additional-visual-idler-through-bolt-support-posts-14.0x14.0x9.8mm-x2.stl](additional-visual-idler-through-bolt-support-posts-14.0x14.0x9.8mm-x2.stl) | 2 | 14 x 14 x 9.8 | Additional visual idler through-bolt support posts |
| [outer-bearing-m3-axle-sleeve-01-x4.stl](outer-bearing-m3-axle-sleeve-01-x4.stl) | 4 | 15.8 x 14 x 14 | Bearing M3 rear-flanged axle sleeves |
| [outer-bearing-upper-inner-race-spacer-and-front-axial-stop-x4.stl](outer-bearing-upper-inner-race-spacer-and-front-axial-stop-x4.stl) | 4 | 28 x 28 x 1.5 | Bearing M3 inner-race and rear washers |
| [outer-bearing-lower-inner-race-spacer-and-rear-axial-stop-01-x4.stl](outer-bearing-lower-inner-race-spacer-and-rear-axial-stop-01-x4.stl) | 4 | 28 x 28 x 3.5 | Bearing inner-race spacers - provisional |
| [clock-side-french-cleat-rail.stl](clock-side-french-cleat-rail.stl) | 1 | 200 x 45 x 15 | French cleat - clock |
| [lower-wall-spacer-01.stl](lower-wall-spacer-01.stl) | 1 | 50 x 40 x 15 | French cleat - lower spacers |
| [lower-wall-spacer-02.stl](lower-wall-spacer-02.stl) | 1 | 50 x 40 x 15 | French cleat - lower spacers |
| [wall-side-french-cleat-rail.stl](wall-side-french-cleat-rail.stl) | 1 | 200 x 25 x 10 | French cleat - wall |
| [front-retainer-printed-raised-number-face-sector-01-id-verified.stl](front-retainer-printed-raised-number-face-sector-01-id-verified.stl) | 1 | 169.62 x 122.21 x 2.8 | Front retainer - printed 24 hour face |
| [front-retainer-printed-raised-number-face-sector-02-id-verified.stl](front-retainer-printed-raised-number-face-sector-02-id-verified.stl) | 1 | 184.82 x 75.46 x 2.8 | Front retainer - printed 24 hour face |
| [front-retainer-printed-raised-number-face-sector-03-id-verified.stl](front-retainer-printed-raised-number-face-sector-03-id-verified.stl) | 1 | 169.62 x 122.21 x 2.8 | Front retainer - printed 24 hour face |
| [front-retainer-printed-raised-number-face-sector-04-id-verified.stl](front-retainer-printed-raised-number-face-sector-04-id-verified.stl) | 1 | 184.82 x 75.46 x 2.8 | Front retainer - printed 24 hour face |
| [front-retainer-printed-raised-number-face-sector-05-id-verified.stl](front-retainer-printed-raised-number-face-sector-05-id-verified.stl) | 1 | 169.62 x 122.21 x 2.8 | Front retainer - printed 24 hour face |
| [front-retainer-printed-raised-number-face-sector-06-id-verified.stl](front-retainer-printed-raised-number-face-sector-06-id-verified.stl) | 1 | 184.82 x 75.46 x 2.8 | Front retainer - printed 24 hour face |
| [front-retainer-printed-raised-number-face-sector-07-id-verified.stl](front-retainer-printed-raised-number-face-sector-07-id-verified.stl) | 1 | 169.62 x 122.21 x 2.8 | Front retainer - printed 24 hour face |
| [front-retainer-printed-raised-number-face-sector-08-id-verified.stl](front-retainer-printed-raised-number-face-sector-08-id-verified.stl) | 1 | 184.82 x 75.46 x 2.8 | Front retainer - printed 24 hour face |
| [hour-01h-sensor-riser-and-arm-t020-id-x1.stl](hour-01h-sensor-riser-and-arm-t020-id-x1.stl) | 1 | 24.7 x 22.75 x 7.5 | T020 hour 01h Hall sensor arm - printed |
| [hour-07h-sensor-riser-and-arm-t021-id-x1.stl](hour-07h-sensor-riser-and-arm-t021-id-x1.stl) | 1 | 24.7 x 23.72 x 12.41 | T021 hour 07h Hall sensor arm - printed |
| [hour-13h-sensor-riser-and-arm-t022-id-x1.stl](hour-13h-sensor-riser-and-arm-t022-id-x1.stl) | 1 | 24.7 x 22.75 x 7.5 | T022 hour 13h Hall sensor arm - printed |
| [hour-19h-sensor-riser-and-arm-t023-id-x1.stl](hour-19h-sensor-riser-and-arm-t023-id-x1.stl) | 1 | 24.7 x 22.75 x 7.5 | T023 hour 19h Hall sensor arm - printed |
| [hour-gear-420t-printed-60-deg-tooth-sector-01-x5.stl](hour-gear-420t-printed-60-deg-tooth-sector-01-x5.stl) | 5 | 226 x 44.4 x 5.3 along chord; place diagonally | Hour gear - printed 60-degree tooth sectors (replaced from saved `Clockwork - experiment v5`) |
| [hour-gear-420t-printed-60-deg-tooth-sector-02-hand-slot-and-magnet.stl](hour-gear-420t-printed-60-deg-tooth-sector-02-hand-slot-and-magnet.stl) | 1 | 226 x 44.7 x 5.3 along chord; place diagonally | Hour gear - printed 60-degree tooth sector with hand slot and magnet pocket |
| [hour-gear-420t-30-deg-repair-sector-t109-id-x2.stl](hour-gear-420t-30-deg-repair-sector-t109-id-x2.stl) | 2 for repair | 43.7 x 113.3 x 5.3 as exported | T109 optional 30-degree repair sector; replaces half of an ordinary T024 sector |
| [hour-ring-bearing-idler-20t-t110-id-x3.stl](hour-ring-bearing-idler-20t-t110-id-x3.stl) | 3 | 21.61 x 21.61 x 5 | T110 623-bearing hour idler |
| [hour-ring-adjustable-idler-support-north-t111-id-x1.stl](hour-ring-adjustable-idler-support-north-t111-id-x1.stl) | 1 | 56 x 27 x 27.5 | T111 north adjustable hour-idler support |
| [hour-ring-adjustable-idler-support-west-t112-id-x1.stl](hour-ring-adjustable-idler-support-west-t112-id-x1.stl) | 1 | 35 x 41 x 27.5 | T112 west adjustable hour-idler support |
| [hour-ring-adjustable-idler-support-east-t113-id-x1.stl](hour-ring-adjustable-idler-support-east-t113-id-x1.stl) | 1 | 32.63 x 42.57 x 27.5 | T113 east adjustable hour-idler support |
| [hour-gear-magnet-cover-0.3-mm-printed-disk.stl](hour-gear-magnet-cover-0.3-mm-printed-disk.stl) | 1 | 6.15 x 6.15 x 0.3 | Hour gear - printed tooth sectors |
| [hour-hand-with-integral-mounting-tab.stl](hour-hand-with-integral-mounting-tab.stl) | 1 | 55.56 x 22.7 x 22 | Hour hand - separate glued part |
| [millisecond-008.333ms-printable-sensor-riser-and-arm.stl](millisecond-008.333ms-printable-sensor-riser-and-arm.stl) | 1 | 27.6 x 16.75 x 7.5 | Millisecond 008.333ms Hall sensor arm - printed |
| [millisecond-258.333ms-printable-sensor-riser-and-arm.stl](millisecond-258.333ms-printable-sensor-riser-and-arm.stl) | 1 | 27.6 x 16.75 x 7.5 | Millisecond 258.333ms Hall sensor arm - printed |
| [millisecond-508.333ms-printable-sensor-riser-and-arm.stl](millisecond-508.333ms-printable-sensor-riser-and-arm.stl) | 1 | 27.6 x 17.17 x 15.94 | Millisecond 508.333ms Hall sensor arm - printed |
| [millisecond-623-bearing-posts-and-rear-stops-01-x3.stl](millisecond-623-bearing-posts-and-rear-stops-01-x3.stl) | 3 | 29.8 x 18 x 18 | Millisecond 623 bearing posts and rear stops |
| [millisecond-758.333ms-printable-sensor-riser-and-arm.stl](millisecond-758.333ms-printable-sensor-riser-and-arm.stl) | 1 | 27.6 x 16.75 x 7.5 | Millisecond 758.333ms Hall sensor arm - printed |
| [seconds-a-compound-gear-20t-input-and-64t-wheel-x2.stl](seconds-a-compound-gear-20t-input-and-64t-wheel-x2.stl) | 2 | 66 x 66 x 12.4 | Millisecond A - 64T and seconds-input 20T |
| [millisecond-a-offset-input-brackets-with-captive-nuts-33.8x24.8x14.0mm-x2.stl](millisecond-a-offset-input-brackets-with-captive-nuts-33.8x24.8x14.0mm-x2.stl) | 2 | 33.83 x 24.8 x 14 | Millisecond A offset input brackets with captive nuts |
| [millisecond-b-e-through-bolt-support-posts-19.8x14.0x14.0mm-x2.stl](millisecond-b-e-through-bolt-support-posts-19.8x14.0x14.0mm-x2.stl) | 2 | 19.8 x 14 x 14 | Millisecond B-E through-bolt support posts |
| [millisecond-b-e-through-bolt-support-posts-14.8x14.0x14.0mm-x2.stl](millisecond-b-e-through-bolt-support-posts-14.8x14.0x14.0mm-x2.stl) | 2 | 14.8 x 14 x 14 | Millisecond B-E through-bolt support posts |
| [millisecond-b-e-through-bolt-support-posts-14.0x14.0x9.8mm-x4.stl](millisecond-b-e-through-bolt-support-posts-14.0x14.0x9.8mm-x4.stl) | 4 | 14 x 14 x 9.8 | Millisecond B-E through-bolt support posts |
| [millisecond-48t-and-20t-compound-gear-x2.stl](millisecond-48t-and-20t-compound-gear-x2.stl) | 2 | 51.95 x 51.95 x 7.8 | Millisecond D - 48T and 20T compound gear |
| [seconds-e-compound-gear-20t-and-20t-x2.stl](seconds-e-compound-gear-20t-and-20t-x2.stl) | 2 | 24.04 x 24.04 x 20 | Millisecond E - 20T output compound gear |
| [50t-driven-visual-idler-x4.stl](50t-driven-visual-idler-x4.stl) | 4 | 52.89 x 52.83 x 2.8 | Millisecond driven visual idler 50T |
| [60t-driven-visual-idler-x2.stl](60t-driven-visual-idler-x2.stl) | 2 | 62.19 x 62.19 x 2.8 | Millisecond driven visual idler 60T |
| [millisecond-magnet-cover-0.3-mm-printed-disk.stl](millisecond-magnet-cover-0.3-mm-printed-disk.stl) | 1 | 6.15 x 6.15 x 0.3 | Millisecond gear - 240T printed sectors |
| [millisecond-printed-sector-01.stl](millisecond-printed-sector-01.stl) | 1 | 112.47 x 69.7 x 8.4 | Millisecond gear - 240T printed sectors |
| [millisecond-printed-sector-02-x5.stl](millisecond-printed-sector-02-x5.stl) | 5 | 130 x 26.49 x 3.4 | Millisecond gear - 240T printed sectors |
| [millisecond-train-sleeves-and-thrust-washers-12.8x5.0x5.0mm-x2.stl](millisecond-train-sleeves-and-thrust-washers-12.8x5.0x5.0mm-x2.stl) | 2 | 12.8 x 5 x 5 | Millisecond train sleeves and thrust washers |
| [millisecond-train-sleeves-and-thrust-washers-20.4x5.0x5.0mm-x2.stl](millisecond-train-sleeves-and-thrust-washers-20.4x5.0x5.0mm-x2.stl) | 2 | 20.4 x 5 x 5 | Millisecond train sleeves and thrust washers |
| [idler-printed-sleeve-5.0x5.0x3.2mm-x6.stl](idler-printed-sleeve-5.0x5.0x3.2mm-x6.stl) | 6 | 5 x 5 x 3.2 | Visual idler sleeves and washers |
| [millisecond-train-sleeves-and-thrust-washers-8.2x5.0x5.0mm-x6.stl](millisecond-train-sleeves-and-thrust-washers-8.2x5.0x5.0mm-x6.stl) | 6 | 8.2 x 5 x 5 | Millisecond train sleeves and thrust washers |
| [minute-00m30s-printable-sensor-riser-and-arm.stl](minute-00m30s-printable-sensor-riser-and-arm.stl) | 1 | 30.9 x 17.93 x 10.86 | Minute 00m30s Hall sensor arm - printed |
| [minute-15m30s-printable-sensor-riser-and-arm.stl](minute-15m30s-printable-sensor-riser-and-arm.stl) | 1 | 30.9 x 17.88 x 14.22 | Minute 15m30s Hall sensor arm - printed |
| [minute-30m30s-printable-sensor-riser-and-arm.stl](minute-30m30s-printable-sensor-riser-and-arm.stl) | 1 | 30.9 x 17.88 x 14.22 | Minute 30m30s Hall sensor arm - printed |
| [minute-45m30s-printable-sensor-riser-and-arm.stl](minute-45m30s-printable-sensor-riser-and-arm.stl) | 1 | 30.9 x 16.75 x 7.5 | Minute 45m30s Hall sensor arm - printed |
| [minute-bearing-1-lower-race-spacer-t053-name-only-x1.stl](minute-bearing-1-lower-race-spacer-t053-name-only-x1.stl) | 1 | 4.8 x 4.8 x 1 | Minute bearing 1 - 623 and lower race spacer |
| [minute-bearing-2-lower-race-spacer-t054-name-only-x1.stl](minute-bearing-2-lower-race-spacer-t054-name-only-x1.stl) | 1 | 4.8 x 4.8 x 1 | Minute bearing 2 - 623 and lower race spacer |
| [minute-bearing-3-lower-race-spacer-t055-name-only-x1.stl](minute-bearing-3-lower-race-spacer-t055-name-only-x1.stl) | 1 | 4.8 x 4.8 x 1 | Minute bearing 3 - 623 and lower race spacer |
| [minute-gear-toothed-sector-01-t056-id-x1.stl](minute-gear-toothed-sector-01-t056-id-x1.stl) | 1 | 141.48 x 72.37 x 10.6 | Minute drive - 360T internal output gear sectors |
| [minute-gear-toothed-sector-02-t057-id-x7.stl](minute-gear-toothed-sector-02-t057-id-x7.stl) | 7 | 141.32 x 72.83 x 10.6 | Minute drive - 360T internal output gear sectors |
| [minute-gear-magnet-cover-t058-name-only-x1.stl](minute-gear-magnet-cover-t058-name-only-x1.stl) | 1 | 6.15 x 6.15 x 0.3 | Minute drive - 360T internal output gear sectors |
| [minute-train-a-compound-gear-20t-hour-pinion-and-90t-wheel-t059-id-x2.stl](minute-train-a-compound-gear-20t-hour-pinion-and-90t-wheel-t059-id-x2.stl) | 2 | 92 x 92 x 12 | Minute drive A - 20T hour pinion (0.1 mm flank backlash relief) and 90T |
| [minute-train-b-compound-gear-20t-and-96t-wheels-t060-id-x2.stl](minute-train-b-compound-gear-20t-and-96t-wheels-t060-id-x2.stl) | 2 | 98 x 98 x 7.8 | Minute drive B - 20T and 96T |
| [minute-train-c-compound-gear-21t-wheel-and-20t-minute-pinion-t061-id-x2.stl](minute-train-c-compound-gear-21t-wheel-and-20t-minute-pinion-t061-id-x2.stl) | 2 | 22.97 x 22.92 x 9.8 | Minute drive C - 21T and 20T |
| [minute-inward-pointer-with-mounting-tab.stl](minute-inward-pointer-with-mounting-tab.stl) | 1 | 81.13 x 28.2 x 25.11 | Minute hand - inward pointer |
| [minute-bearing-1-support-post-t063-id-x1.stl](minute-bearing-1-support-post-t063-id-x1.stl) | 1 | 37.3 x 18 x 18 | Minute rim bearing 1 - through-bolt support |
| [minute-bearing-2-support-post-t064-id-x1.stl](minute-bearing-2-support-post-t064-id-x1.stl) | 1 | 37.3 x 18 x 18 | Minute rim bearing 2 - through-bolt support |
| [minute-bearing-3-support-post-t065-id-x1.stl](minute-bearing-3-support-post-t065-id-x1.stl) | 1 | 37.3 x 18 x 18 | Minute rim bearing 3 - through-bolt support |
| [minute-train-axle-a-sleeve-name-only-t066-x2.stl](minute-train-axle-a-sleeve-name-only-t066-x2.stl) | 2 | 12.4 x 5 x 5 | Minute train axle A - M3 sleeve and washer |
| [minute-train-axle-ab-shared-support-post-t067-id-x4.stl](minute-train-axle-ab-shared-support-post-t067-id-x4.stl) | 4 | 19.8 x 18 x 18 | Minute train axles A and B - shared through-bolt post |
| [minute-train-axle-b-sleeve-name-only-t068-x2.stl](minute-train-axle-b-sleeve-name-only-t068-x2.stl) | 2 | 8.2 x 5 x 5 | Minute train axle B - M3 sleeve and washer |
| [minute-train-axle-c-sleeve-name-only-t070-x2.stl](minute-train-axle-c-sleeve-name-only-t070-x2.stl) | 2 | 10.2 x 5 x 5 | Minute train axle C - M3 sleeve and washer |
| [minute-train-axle-c-support-post-t071-through-hole-id-x2.stl](minute-train-axle-c-support-post-t071-through-hole-id-x2.stl) | 2 | 24.8 x 18 x 18 | Minute train axle C - through-bolt post |
| [motor-pinion-module-1-20t-t072-id-x1.stl](motor-pinion-module-1-20t-t072-id-x1.stl) | 1 historical | 21.6 x 21.6 x 7.3 | Old 28BYJ-48 pinion; not for NEMA 17 |
| [pico-center-pedestal-east-t074-h-bars-x1.stl](pico-center-pedestal-east-t074-h-bars-x1.stl) | 1 | 31 x 63 x 32 | T074 east pedestal, marked H-bar revision from Fusion v17 |
| [pico-center-pedestal-west-t075-h-bars-x1.stl](pico-center-pedestal-west-t075-h-bars-x1.stl) | 1 | 31 x 63 x 32 | T075 west pedestal, marked H-bar revision from Fusion v17 |
| [pico-wire-guide-east-20-channel.stl](pico-wire-guide-east-20-channel.stl) | 1 | 3.9 x 49.6 x 18 | Removable east guide, 20 wires |
| [pico-wire-guide-west-20-channel.stl](pico-wire-guide-west-20-channel.stl) | 1 | 3.9 x 49.6 x 18 | Removable west guide, 20 wires |
| [pico-wire-clamp-east.stl](pico-wire-clamp-east.stl) | 1 | 4.45 x 49.6 x 18 | East opposing clamp |
| [pico-wire-clamp-west.stl](pico-wire-clamp-west.stl) | 1 | 4.45 x 49.6 x 18 | West opposing clamp |
| [pico-grooved-wire-fan-deck-with-m2-standoffs.stl](pico-grooved-wire-fan-deck-with-m2-standoffs.stl) | 1 | 86 x 86 x 10 | Pico center - provisional |
| [pico-wire-fan-removable-retaining-bars-1-x2.stl](pico-wire-fan-removable-retaining-bars-1-x2.stl) | 2 | 63 x 6 x 1.5 | Pico wire-fan removable retaining bars |
| [rear-axle-3-mm-spacer-02-x3.stl](rear-axle-3-mm-spacer-02-x3.stl) | 3 | 6.8 x 6.8 x 3 | Rear axle 3 mm spacer sleeves for retained splice relief |
| [rear-retainer-ring-base-standoff-01-x16.stl](rear-retainer-ring-base-standoff-01-x16.stl) | 16 | 25 x 16 x 16 | Rear ring base standoffs |
| [seam-crossing-bar-x-200-y-0-outer-radial-x6.stl](seam-crossing-bar-x-200-y-0-outer-radial-x6.stl) | 6 | 40 x 13 x 3 | Rear splice plates - paired straight bars |
| [x-shaped-printed-rear-splice-at-seam-x-90-y-0-x5.stl](x-shaped-printed-rear-splice-at-seam-x-90-y-0-x5.stl) | 5 | 40 x 40 x 3 | Rear splice plates - printed X |
| [scale-standoff-sleeve-01-x4.stl](scale-standoff-sleeve-01-x4.stl) | 4 | 9.3 x 7 x 7 | Scale standoffs - four 9.3 mm printed sleeves |
| [seconds-00s-printable-sensor-riser-and-arm.stl](seconds-00s-printable-sensor-riser-and-arm.stl) | 1 | 72.98 x 34.5 x 18.98 | Seconds 00s Hall sensor arm - printed |
| [seconds-15s-printable-sensor-riser-and-arm.stl](seconds-15s-printable-sensor-riser-and-arm.stl) | 1 | 34.5 x 17.93 x 10.86 | Seconds 15s Hall sensor arm - printed |
| [seconds-30s-printable-sensor-riser-and-arm.stl](seconds-30s-printable-sensor-riser-and-arm.stl) | 1 | 34.5 x 16.75 x 7.5 | Seconds 30s Hall sensor arm - printed |
| [seconds-45s-printable-sensor-riser-and-arm.stl](seconds-45s-printable-sensor-riser-and-arm.stl) | 1 | 34.5 x 17.93 x 10.86 | Seconds 45s Hall sensor arm - printed |
| [seconds-gear-magnet-cover-0.3-mm-printed-disk.stl](seconds-gear-magnet-cover-0.3-mm-printed-disk.stl) | 1 | 6.15 x 6.15 x 0.3 | Seconds gear - 300T printed sectors |
| [seconds-gear-printed-sector-01-50-teeth.stl](seconds-gear-printed-sector-01-50-teeth.stl) | 1 | 138.84 x 84.04 x 3.8 | Seconds gear - 300T printed sectors |
| [seconds-gear-printed-sector-02-50-teeth-x5.stl](seconds-gear-printed-sector-02-50-teeth-x5.stl) | 5 | 160 x 30.64 x 3.8 | Seconds gear - 300T printed sectors |
| [seconds-inward-pointer-with-mounting-tab.stl](seconds-inward-pointer-with-mounting-tab.stl) | 1 | 51.17 x 18.1 x 16.12 | Seconds hand - inward pointer |
| [seconds-bearing-post-1-with-rear-axial-stop-x3.stl](seconds-bearing-post-1-with-rear-axial-stop-x3.stl) | 3 | 37.4 x 14 x 14 | Seconds radial bearing posts with rear stops |
| [seconds-a-compound-gear-20t-input-and-64t-wheel-x2-2.stl](seconds-a-compound-gear-20t-input-and-64t-wheel-x2-2.stl) | 2 | 66 x 66 x 9.8 | Seconds train A - 20T input and 64T wheel |
| [seconds-b-compound-gear-50t-and-20t-x4.stl](seconds-b-compound-gear-50t-and-20t-x4.stl) | 4 | 67.24 x 67.21 x 7.8 | Seconds train B - 50T and 20T compound gear |
| [seconds-c-compound-gear-50t-and-20t-x4.stl](seconds-c-compound-gear-50t-and-20t-x4.stl) | 4 | 68.96 x 68.92 x 7.8 | Seconds train C - 50T and 20T compound gear |
| [seconds-d-compound-gear-50t-and-20t-x2.stl](seconds-d-compound-gear-50t-and-20t-x2.stl) | 2 | 64.8 x 64.76 x 7.8 | Seconds train D - 50T and 20T compound gear |
| [seconds-e-compound-gear-20t-and-20t-x2-2.stl](seconds-e-compound-gear-20t-and-20t-x2-2.stl) | 2 | 27.8 x 23.11 x 23.11 | Seconds train E - 20T and 20T compound gear |
| [seconds-a-printed-axle-sleeve-primary-x2.stl](seconds-a-printed-axle-sleeve-primary-x2.stl) | 2 | 10.2 x 5 x 5 | Seconds train axle sleeves and thrust washers |
| [seconds-b-printed-axle-sleeve-primary-x6.stl](seconds-b-printed-axle-sleeve-primary-x6.stl) | 6 | 8.2 x 5 x 5 | Seconds train axle sleeves and thrust washers |
| [seconds-e-printed-axle-sleeve-primary-x2.stl](seconds-e-printed-axle-sleeve-primary-x2.stl) | 2 | 28.2 x 5 x 5 | Seconds train axle sleeves and thrust washers |
| [seconds-a-m3-support-post-primary-x2.stl](seconds-a-m3-support-post-primary-x2.stl) | 2 | 24.8 x 14 x 14 | Seconds train through-bolt support posts |
| [seconds-b-m3-support-post-primary-x2.stl](seconds-b-m3-support-post-primary-x2.stl) | 2 | 19.8 x 14 x 14 | Seconds train through-bolt support posts |
| [seconds-c-m3-support-post-primary-x2.stl](seconds-c-m3-support-post-primary-x2.stl) | 2 | 14.8 x 14 x 14 | Seconds train through-bolt support posts |
| [seconds-d-m3-support-post-primary-x4.stl](seconds-d-m3-support-post-primary-x4.stl) | 4 | 14 x 14 x 9.8 | Seconds train through-bolt support posts |
| [visual-idler-through-bolt-support-posts-14.0x14.0x9.8mm-x4.stl](visual-idler-through-bolt-support-posts-14.0x14.0x9.8mm-x4.stl) | 4 | 14 x 14 x 9.8 | Visual idler through-bolt support posts |
