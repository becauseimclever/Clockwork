# Laser-cut DXF files

This inventory originated with experiment v13 and includes later replacements.
The [part identifier inventory](../../../docs/part-identifiers.md) is the
current source for fabrication quantities and identifier status. Dimensions
below are historical and may not reflect the orientation of replacement files.

- Source: Fusion `Clockwork - experiment v13`, saved model. Every body with the
  light-wood appearance, except reference hardware, is exported.
- The base sectors and Pico cavity cover reflect the pedestal redesign in
  `Clockwork - experiment v19`.
- Base sectors 01, 02, 03, 05 and 07 additionally reflect the motor-wire
  retainers in saved `Clockwork - experiment v21`: respectively 10, 1, 7, 10
  and 10 new 3.4 mm through-holes (38 total). Existing outlines and holes are
  retained; sectors 04, 06 and 08 are unchanged by this update. Earlier base
  cuts need the new holes before fitting the retainers.
- Identical parts are exported once; the `-xN` suffix
  is the quantity to cut. Parts that differ slightly (hole patterns, tabs) have separate files.
- Units: millimeters. One closed outline per loop on layer `CUT`.
  Circles are true circles; arcs and splines are polylines with 0.005 mm chord deviation.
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
- Fit: every part fits the TwoTrees TS3 200 x 300 mm envelope, with the 250 x 177 mm
  base plate sectors the largest. Orient them landscape and nest in your laser software.
- Layers: `CUT` (through-cut outlines) and `ENGRAVE` for identifiers or,
  in the scale halves, tick marks and numerals.
  Each `ENGRAVE` shape is a closed outline of the area to fill; use a fill/raster
  engrave on that layer, with island shapes such as the inside of 0, 6, 8 and 9
  handled by even-odd fill. Everything else is through-cut. Countersinks and other
  non-through features are not in these files.
- The front-retainer backers use rear-view identifier files:
  [P01](front-retainer-3-mm-plywood-backer-p01-rear-id-verified-x4.dxf) and
  [P02](front-retainer-3-mm-plywood-backer-p02-rear-id-verified-x4.dxf), four each.
  Fill/raster
  `ENGRAVE` with even-odd island handling on the rear face before through
  cutting `CUT`; test the small lettering and laser settings on scrap.
- The base sectors also have rear-view identifier files:
  [P03](base-plate-6.35-mm-plywood-sector-01-p03-rear-id-verified.dxf),
  [P04](base-plate-6.35-mm-plywood-sector-02-p04-rear-id-verified.dxf),
  [P05](base-plate-6.35-mm-plywood-sector-03-p05-rear-id-verified.dxf),
  [P06](base-plate-6.35-mm-plywood-sector-04-p06-rear-id-verified.dxf),
  [P07](base-plate-6.35-mm-plywood-sector-05-p07-rear-id-verified.dxf),
  [P08](base-plate-6.35-mm-plywood-sector-06-p08-rear-id-verified.dxf),
  [P09](base-plate-6.35-mm-plywood-sector-07-p09-rear-id-verified.dxf), and
  [P10](base-plate-6.35-mm-plywood-sector-08-p10-rear-id-verified.dxf), one each.
  Engrave the rear `ENGRAVE` layer before cutting `CUT`, using the
  same even-odd fill and scrap test as for the backers.
- Provisional design: fit, strength and clearances are unverified. See the
  [project specification](../../../docs/project-spec.md).

| File | Qty | Thickness (mm) | Size (mm) | Component |
| --- | ---: | ---: | --- | --- |
| [base-plate-6.35-mm-plywood-sector-01-p03-rear-id-verified.dxf](base-plate-6.35-mm-plywood-sector-01-p03-rear-id-verified.dxf) | 1 | 6.35 | 250.0 x 176.8 | Base plate - eight provisional sectors |
| [base-plate-6.35-mm-plywood-sector-02-p04-rear-id-verified.dxf](base-plate-6.35-mm-plywood-sector-02-p04-rear-id-verified.dxf) | 1 | 6.35 | 176.8 x 250.0 | Base plate - eight provisional sectors |
| [base-plate-6.35-mm-plywood-sector-03-p05-rear-id-verified.dxf](base-plate-6.35-mm-plywood-sector-03-p05-rear-id-verified.dxf) | 1 | 6.35 | 176.8 x 250.0 | Base plate - eight provisional sectors |
| [base-plate-6.35-mm-plywood-sector-04-p06-rear-id-verified.dxf](base-plate-6.35-mm-plywood-sector-04-p06-rear-id-verified.dxf) | 1 | 6.35 | 250.0 x 176.8 | Base plate - eight provisional sectors |
| [base-plate-6.35-mm-plywood-sector-05-p07-rear-id-verified.dxf](base-plate-6.35-mm-plywood-sector-05-p07-rear-id-verified.dxf) | 1 | 6.35 | 250.0 x 176.8 | Base plate - eight provisional sectors |
| [base-plate-6.35-mm-plywood-sector-06-p08-rear-id-verified.dxf](base-plate-6.35-mm-plywood-sector-06-p08-rear-id-verified.dxf) | 1 | 6.35 | 176.8 x 250.0 | Base plate - eight provisional sectors |
| [base-plate-6.35-mm-plywood-sector-07-p09-rear-id-verified.dxf](base-plate-6.35-mm-plywood-sector-07-p09-rear-id-verified.dxf) | 1 | 6.35 | 176.8 x 250.0 | Base plate - eight provisional sectors |
| [base-plate-6.35-mm-plywood-sector-08-p10-rear-id-verified.dxf](base-plate-6.35-mm-plywood-sector-08-p10-rear-id-verified.dxf) | 1 | 6.35 | 250.0 x 176.8 | Base plate - eight provisional sectors |
| [outer-bearing-tab-3-mm-plywood-reinforcement-plate-p11-rear-id-x4.dxf](outer-bearing-tab-3-mm-plywood-reinforcement-plate-p11-rear-id-x4.dxf) | 4 | 3 | 49.4 x 40.7 | Bearing tab reinforcement plates - 3 mm plywood |
| [front-retainer-3-mm-plywood-backer-p01-rear-id-verified-x4.dxf](front-retainer-3-mm-plywood-backer-p01-rear-id-verified-x4.dxf) | 4 | 3 | 100.6 x 176.8 | Front retainer - 3 mm plywood backer |
| [front-retainer-3-mm-plywood-backer-p02-rear-id-verified-x4.dxf](front-retainer-3-mm-plywood-backer-p02-rear-id-verified-x4.dxf) | 4 | 3 | 176.8 x 94.4 | Front retainer - 3 mm plywood backer |
| [hour-gear-3-mm-plywood-bearing-track-60-deg-dovetail-sector-01-x6.dxf](hour-gear-3-mm-plywood-bearing-track-60-deg-dovetail-sector-01-x6.dxf) | 6 | 3 | 93.3 x 242.0 | Hour gear - 3 mm plywood bearing track, 60-degree dovetailed sectors (replaced from saved `Clockwork - experiment v5`; outlines are bulge arcs) |
| [millisecond-3-mm-plywood-front-retainer-plates-01-x3.dxf](millisecond-3-mm-plywood-front-retainer-plates-01-x3.dxf) | 3 | 3 | 18.0 x 18.0 | Millisecond 3 mm plywood front retainer plates |
| [millisecond-plywood-track-sector-01-x6.dxf](millisecond-plywood-track-sector-01-x6.dxf) | 6 | 3 | 30.5 x 130.0 | Millisecond gear - 3 mm plywood bearing track |
| [minute-gear-plywood-backer-p15-rear-id-x7.dxf](minute-gear-plywood-backer-p15-rear-id-x7.dxf) | 7 | 3 | 108.6 x 108.6 | Minute drive - 3 mm plywood 360T backer |
| [minute-gear-plywood-backer-p16-rear-id-x1.dxf](minute-gear-plywood-backer-p16-rear-id-x1.dxf) | 1 | 3 | 28.3 x 145.4 | Minute drive - 3 mm plywood 360T backer |
| [minute-ring-axial-retainer-p17-rear-id-x3.dxf](minute-ring-axial-retainer-p17-rear-id-x3.dxf) | 3 | 3 | 14.0 x 14.0 | Minute ring - plywood axial retainer plates |
| [plywood-cavity-cover-opposite-side-x2.dxf](plywood-cavity-cover-opposite-side-x2.dxf) | 2 | 3 | 86.0 x 43.0 | Pico wire cavity 3 mm plywood lower cover |
| [rear-retainer-ring-3-mm-plywood-sector-01-id-verified.dxf](rear-retainer-ring-3-mm-plywood-sector-01-id-verified.dxf) | 1 | 3 | 100.6 x 176.8 | Rear retainer ring - eight sectors |
| [rear-retainer-ring-3-mm-plywood-sector-02-x2-id-verified.dxf](rear-retainer-ring-3-mm-plywood-sector-02-x2-id-verified.dxf) | 2 | 3 | 176.8 x 94.4 | Rear retainer ring - eight sectors |
| [rear-retainer-ring-3-mm-plywood-sector-03-x2-id-verified.dxf](rear-retainer-ring-3-mm-plywood-sector-03-x2-id-verified.dxf) | 2 | 3 | 176.8 x 100.6 | Rear retainer ring - eight sectors |
| [rear-retainer-ring-3-mm-plywood-sector-06-id-verified.dxf](rear-retainer-ring-3-mm-plywood-sector-06-id-verified.dxf) | 1 | 3 | 176.8 x 94.4 | Rear retainer ring - eight sectors |
| [rear-retainer-ring-3-mm-plywood-sector-07-id-verified.dxf](rear-retainer-ring-3-mm-plywood-sector-07-id-verified.dxf) | 1 | 3 | 176.8 x 100.6 | Rear retainer ring - eight sectors |
| [rear-retainer-ring-3-mm-plywood-sector-08-id-verified.dxf](rear-retainer-ring-3-mm-plywood-sector-08-id-verified.dxf) | 1 | 3 | 94.4 x 176.8 | Rear retainer ring - eight sectors |
| [seconds-plywood-retainer-plate-1-x3.dxf](seconds-plywood-retainer-plate-1-x3.dxf) | 3 | 3 | 14.0 x 14.0 | Seconds 3 mm plywood front retainer plates |
| [seconds-gear-3-mm-plywood-track-sector-01.dxf](seconds-gear-3-mm-plywood-track-sector-01.dxf) | 1 | 3 | 34.7 x 160.0 | Seconds gear - 3 mm plywood bearing track |
| [seconds-gear-3-mm-plywood-track-sector-02-x5.dxf](seconds-gear-3-mm-plywood-track-sector-02-x5.dxf) | 5 | 3 | 138.3 x 87.9 | Seconds gear - 3 mm plywood bearing track |
| [shared-minute-second-scale-plywood-half-lower.dxf](shared-minute-second-scale-plywood-half-lower.dxf) | 1 | 3 | 209.1 x 118.7 | Stationary shared minute and seconds scale - plywood |
| [shared-minute-second-scale-plywood-half-upper.dxf](shared-minute-second-scale-plywood-half-upper.dxf) | 1 | 3 | 209.1 x 118.7 | Stationary shared minute and seconds scale - plywood |
