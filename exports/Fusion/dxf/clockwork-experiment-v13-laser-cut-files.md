# Laser-cut DXF files

This inventory originated with experiment v13 and includes later replacements.
The [part identifier inventory](../../../docs/part-identifiers.md) is the
current source for fabrication quantities and identifier status. Dimensions
below are historical and may not reflect the orientation of replacement files.

The retained south motor tabs are for the old 28BYJ-48, not a validated NEMA 17
mount. The motor-wire combs are retired, but their base holes remain. See the
[drive transition](../../../docs/primary-drive-layout.md#nema-17-transition).

- Source: Fusion `Clockwork - experiment v13`, saved model. Every body with the
  light-wood appearance, except reference hardware, is exported.
- The base plate and Pico cavity cover reflect the pedestal redesign in
  `Clockwork - experiment v19`.
- The base retains the 38 earlier motor-wire comb holes; the combs are retired
  and these holes are not needed for them.
- Three P19-P22 rear-retainer quarters were re-exported after removing the
  optional motor tabs and six holes. The P23-P24 quarter is unchanged.
- Identical parts are exported once; the `-xN` suffix
  is the quantity to cut. Parts that differ slightly (hole patterns, tabs) have separate files.
- The retained south 28BYJ-48 tabs have two 3.4 mm motor holes. Their modeled
  6 mm, 90-degree countersinks are not encoded in the DXFs. The NEMA 17
  mount is not designed; do not assume these holes or countersinks will fit.
- Units: millimeters. One closed outline per loop on layer `CUT`.
  Circles are true circles; arcs and splines are polylines with 0.005 mm chord deviation.
  Exception: the new hour-retainer and hour-gear quarters use closed polylines
  for all cut and engraving contours, sampled to 0.001 mm chord deviation.
- Thickness: 6.35 mm for base plate sectors; 3 mm for everything else. The
  thickness is not stored in the DXF.
- Kerf: **not compensated.** The files are nominal finished geometry; the stated
  laser kerf is 0.1 mm. Check fit on scrap before cutting the full set.
- Cover clearance: a previous cavity-cover test cut fit too tightly.
  `plywood-cavity-cover-opposite-side-x2.dxf` retains 0.15 mm extra clearance
  per side, giving a 26.7 x 56.7 mm cutout when the two halves are joined.
  The model opening is 26.4 x 56.4 mm; test the revised fit before cutting.
- The four pedestal mounting holes moved to (+-20, +-26) mm in base sectors
  02, 03, 06 and 07. Older base and cavity-cover cuts do not match.
- Fit: the new base quarters require the upgraded 12 x 12 inch
  (304.8 x 304.8 mm) cutting area. The largest is 258 x 258 mm before
  kerf and machine margins; check actual usable travel and sheet size.
  The older parts were laid out for the 200 x 300 mm TS3 envelope.
- Layers: `CUT` (through-cut outlines) and `ENGRAVE` for identifiers or,
  in the scale halves, tick marks and numerals.
  Each `ENGRAVE` shape is a closed outline of the area to fill; use a fill/raster
  engrave on that layer, with island shapes such as the inside of 0, 6, 8 and 9
  handled by even-odd fill. Everything else is through-cut. Countersinks and other
  non-through features are not in these files.
- The front and rear hour-retainer backers now use notched quarters, replacing
  their former eight-sector files. Each fits within 256.14 x 255 mm and the
  279.4 mm square usable area after the 12.7 mm edge buffer. The front
  [P01-P02 quarter](front-retainer-quarter-p01-p02-rear-x4.dxf) is cut four
  times; cut each of the four rear quarters once. Their notches are nominally
  zero-clearance and not kerf-compensated: test them on scrap.
  Earlier LightBurn jobs for the rear-retainer layouts were retired; import
  the current DXFs to create new machine projects.
  Fill/raster
  `ENGRAVE` with even-odd island handling on the rear face before through
  cutting `CUT`; test the small lettering and laser settings on scrap.
- The four new base quarters have rear-view identifier files listed below,
  one of each. Each quarter carries both former sector IDs.
  Their 32 obsolete diagonal splice-bolt holes have been removed; the 32
  fastener holes for the remaining joints and all other modeled holes remain.
  Engrave the rear `ENGRAVE` layer before cutting `CUT`, using the
  same even-odd fill and scrap test as for the backers. The stepped joints
  are nominally zero-clearance and are not kerf-compensated: test them in the
  actual plywood before cutting the set. The old individual-sector LightBurn
  jobs and the v23 quarter test-fit base DXFs are obsolete for this design.
- The [P12 hour-track quarter](hour-gear-p12-dovetail-quarter-rear-x4.dxf)
  replaces the six 60-degree sectors; cut four. Its rear P12 identifier is
  on `ENGRAVE`, and its six printed-lip cutouts are on `CUT`. The nominal
  dovetails are not kerf-compensated; test them in the actual plywood.
  The old P12 sector LightBurn jobs are obsolete.
- Provisional design: fit, strength and clearances are unverified. See the
  [project specification](../../../docs/project-spec.md).

| File | Qty | Thickness (mm) | Size (mm) | Component |
| --- | ---: | ---: | --- | --- |
| [base-plate-quarter-p03-p04-x1.dxf](base-plate-quarter-p03-p04-x1.dxf) | 1 | 6.35 | 258 x 258 | Base plate keyed quarter 01 |
| [base-plate-quarter-p05-p06-x1.dxf](base-plate-quarter-p05-p06-x1.dxf) | 1 | 6.35 | 258 x 258 | Base plate keyed quarter 02 |
| [base-plate-quarter-p07-p08-x1.dxf](base-plate-quarter-p07-p08-x1.dxf) | 1 | 6.35 | 250 x 250 | Base plate keyed quarter 03 |
| [base-plate-quarter-p09-p10-x1.dxf](base-plate-quarter-p09-p10-x1.dxf) | 1 | 6.35 | 257 x 250 | Base plate keyed quarter 04 |
| [outer-bearing-tab-3-mm-plywood-reinforcement-plate-p11-rear-id-x4.dxf](outer-bearing-tab-3-mm-plywood-reinforcement-plate-p11-rear-id-x4.dxf) | 4 | 3 | 49.4 x 40.7 | Bearing tab reinforcement plates - 3 mm plywood |
| [front-retainer-quarter-p01-p02-rear-x4.dxf](front-retainer-quarter-p01-p02-rear-x4.dxf) | 4 | 3 | 256.14 x 255 | Front retainer - notched plywood quarter |
| [hour-gear-p12-dovetail-quarter-rear-x4.dxf](hour-gear-p12-dovetail-quarter-rear-x4.dxf) | 4 | 3 | 257 x 250 | Hour gear - dovetailed plywood bearing-track quarter |
| [millisecond-3-mm-plywood-front-retainer-plates-01-x3.dxf](millisecond-3-mm-plywood-front-retainer-plates-01-x3.dxf) | 3 | 3 | 18.0 x 18.0 | Millisecond 3 mm plywood front retainer plates |
| [millisecond-plywood-track-sector-01-x6.dxf](millisecond-plywood-track-sector-01-x6.dxf) | 6 | 3 | 30.5 x 130.0 | Millisecond gear - 3 mm plywood bearing track |
| [minute-gear-plywood-backer-p15-rear-id-x7.dxf](minute-gear-plywood-backer-p15-rear-id-x7.dxf) | 7 | 3 | 108.6 x 108.6 | Minute drive - 3 mm plywood 360T backer |
| [minute-gear-plywood-backer-p16-rear-id-x1.dxf](minute-gear-plywood-backer-p16-rear-id-x1.dxf) | 1 | 3 | 28.3 x 145.4 | Minute drive - 3 mm plywood 360T backer |
| [minute-ring-axial-retainer-p17-rear-id-x3.dxf](minute-ring-axial-retainer-p17-rear-id-x3.dxf) | 3 | 3 | 14.0 x 14.0 | Minute ring - plywood axial retainer plates |
| [plywood-cavity-cover-opposite-side-x2.dxf](plywood-cavity-cover-opposite-side-x2.dxf) | 2 | 3 | 86.0 x 43.0 | Pico wire cavity 3 mm plywood lower cover |
| [rear-retainer-quarter-p19-p20-rear-x1.dxf](rear-retainer-quarter-p19-p20-rear-x1.dxf) | 1 | 3 | 256.14 x 255 | Rear retainer - optional motor tabs removed |
| [rear-retainer-quarter-p20-p21-rear-x1.dxf](rear-retainer-quarter-p20-p21-rear-x1.dxf) | 1 | 3 | 255 x 256.14 | Rear retainer - optional motor tabs removed |
| [rear-retainer-quarter-p21-p22-rear-x1.dxf](rear-retainer-quarter-p21-p22-rear-x1.dxf) | 1 | 3 | 256.14 x 255 | Rear retainer - optional tab removed, south tab retained |
| [rear-retainer-quarter-p23-p24-rear-x1.dxf](rear-retainer-quarter-p23-p24-rear-x1.dxf) | 1 | 3 | 255 x 256.14 | Rear retainer - south tab retained |
| [seconds-plywood-retainer-plate-1-x3.dxf](seconds-plywood-retainer-plate-1-x3.dxf) | 3 | 3 | 14.0 x 14.0 | Seconds 3 mm plywood front retainer plates |
| [seconds-gear-3-mm-plywood-track-sector-01.dxf](seconds-gear-3-mm-plywood-track-sector-01.dxf) | 1 | 3 | 34.7 x 160.0 | Seconds gear - 3 mm plywood bearing track |
| [seconds-gear-3-mm-plywood-track-sector-02-x5.dxf](seconds-gear-3-mm-plywood-track-sector-02-x5.dxf) | 5 | 3 | 138.3 x 87.9 | Seconds gear - 3 mm plywood bearing track |
| [shared-minute-second-scale-plywood-half-lower.dxf](shared-minute-second-scale-plywood-half-lower.dxf) | 1 | 3 | 209.1 x 118.7 | Stationary shared minute and seconds scale - plywood |
| [shared-minute-second-scale-plywood-half-upper.dxf](shared-minute-second-scale-plywood-half-upper.dxf) | 1 | 3 | 209.1 x 118.7 | Stationary shared minute and seconds scale - plywood |
