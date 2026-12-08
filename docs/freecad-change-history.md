# FreeCAD Change History

This log records clock model changes for synchronization between the FreeCAD
translation and the active Fusion project. Entries identify the affected
objects and the follow-up needed in the other model.

## 2026-12-07

### 1. Imported the active Fusion project into FreeCAD

- **FreeCAD target:** `exports/FreeCAD/Clockwork-FreeCAD.FCStd`
- **Fusion source:** `Clockwork - experiment v6`
- **Reference STEP:** `exports/Fusion/Clockwork-experiment-v6.step`
- **Top-level structure:** `Clockwork_Assembly`
- **Imported component containers:** 131
- **Imported objects:** 2,491
- **Result:** STEP reference geometry imported successfully; no invalid shapes were
  detected.
- **Limitation:** Fusion feature history and parametric sketches are not
  represented in STEP and have not yet been reconstructed as native FreeCAD
  features.
- **Fusion follow-up:** Recreate or apply any later FreeCAD structural or
  dimensional edits in the `Clockwork - experiment v6` source, or in a current
  Fusion revision, using this log.

### 2. Separated Fusion and FreeCAD exports

- **Change:** Moved existing Fusion-derived animation, DXF, STL, test-fit,
  and STEP exports under `exports/Fusion/`.
- **FreeCAD location:** `exports/FreeCAD/`
- **FreeCAD document moved:** `exports/FreeCAD/Clockwork-FreeCAD.FCStd`
- **Internal reference updated:** `Clockwork_Assembly.ReferenceSTEP` now points
  to `exports/Fusion/Clockwork-experiment-v6.step`.
- **Reason:** Keep source-specific outputs separate and make future FreeCAD
  exports a distinct set.
- **Fusion follow-up:** No geometry change. Fusion source or script output
  paths may need to target `exports/Fusion/`.

### 3. Added P01 identifiers in Fusion

**Correction:** The geometry and depth claims below were not verified and are
superseded by the audit in entry 8. Do not reproduce the claimed recesses yet.

- **Change:** Renamed all four P01 front-retainer plywood backers by prefixing
  `P01 ` to the existing Fusion body names.
- **Geometry:** Added recessed `P01` text to the rear/hidden face of each P01
  plywood backer in sectors 01, 03, 05, and 07.
- **Engraving depth:** 0.20 mm recess.
- **Text height:** 1.50 mm.
- **Fusion bodies:** `P01 Front retainer 3 mm plywood backer sector 01`,
  sector 03, sector 05, and sector 07.
- **Fabrication export:** Refreshed
  `exports/Fusion/dxf/front-retainer-3-mm-plywood-backer-p01-rear-id-x4.dxf`
  from the P01 profile and rear-ID sketches.
- **FreeCAD follow-up:** Apply the body-name prefix and the 0.20 mm rear
  recesses to the P01 four-sector geometry in `Clockwork_Assembly` when
  synchronizing the FreeCAD reference with the active Fusion model.

### 4. Added P02 identifiers in Fusion

**Correction:** The geometry and depth claims below were not verified and are
superseded by the audit in entry 8. Do not reproduce the claimed recesses yet.

- **Change:** Renamed all four P02 front-retainer plywood backers by prefixing
  `P02 ` to the existing Fusion body names.
- **Geometry:** Added recessed `P02` text to the rear/hidden face of each P02
  plywood backer in sectors 02, 04, 06, and 08.
- **Engraving depth:** 0.20 mm recess.
- **Text height:** 1.50 mm.
- **Fusion bodies:** `P02 Front retainer 3 mm plywood backer sector 02`,
  sector 04, sector 06, and sector 08.
- **Fabrication export:** Refreshed
  `exports/Fusion/dxf/front-retainer-3-mm-plywood-backer-p02-rear-id-x4.dxf`
  from the P02 profile and rear-ID sketches.
- **FreeCAD follow-up:** Apply the body-name prefix and the 0.20 mm rear
  recesses to the P02 four-sector geometry in `Clockwork_Assembly` when
  synchronizing the FreeCAD reference with the active Fusion model.

### 5. Added P03 identifiers in Fusion

- **Change:** Renamed the P03 base plate sector 01 body by prefixing `P03 ` to
  the existing Fusion body name.
- **Geometry:** The existing `P03` identifier sketch and DXF were retained.
  An actual recess in the body and the DXF geometry have not been verified.
- **Fusion body:** `P03 Base plate 6.35 mm plywood sector 01`.
- **Fabrication export:** Existing P03 rear-ID DXF remains:
  `exports/Fusion/dxf/base-plate-6.35-mm-plywood-sector-01-p03-rear-id.dxf`.
- **FreeCAD follow-up:** Apply the body-name prefix and existing P03 rear
  identifier to the sector 01 base plate in `Clockwork_Assembly` when
  synchronizing the FreeCAD reference with the active Fusion model.

### 6. Identified P04-P10 base sectors in Fusion

- **Time:** 2026-12-07 17:50 -06:00.
- **Change:** Prefixed the existing names of base plate sectors 02-08 with
  their respective identifiers P04-P10, and added them to the cumulative
  P01-P10 view.
- **Geometry and exports:** No geometry or fabrication files changed. The
  existing part inventory already maps each identifier to its sector and DXF.
- **FreeCAD follow-up:** Apply the same identifier prefixes to the corresponding
  seven base-sector objects when synchronizing the FreeCAD reference.

### 7. Identified P11 bearing-tab reinforcement plates in Fusion

- **Time:** 2026-12-07 17:52 -06:00.
- **Change:** Prefixed the names of all four `Outer bearing tab 3 mm plywood
  reinforcement plate` bodies (01-04) with `P11 ` and added them to the
  cumulative P01-P11 view.
- **Geometry and export:** No geometry changed. The existing P11 DXF remains
  an unmarked cut file.
- **FreeCAD follow-up:** Apply the P11 prefix to the four corresponding
  reinforcement plate objects when synchronizing the FreeCAD reference.

### 8. Audited P01-P11 label status

- **Time:** 2026-12-07 17:57 -06:00.
- **Affected objects:** P01/P02 front-retainer backers, P03-P10 base sectors,
  and P11 bearing-tab reinforcement plates.
- **Finding:** Fusion reports that all 16 P01/P02 emboss features fall outside
  their selected faces. Their claimed recesses and depths in entries 3 and 4
  must not be relied on. Emboss1-8 specify -0.20 mm, but Emboss9-16 specify
  -5.00 mm, which exceeds the 3 mm stock thickness. The P01/P02 rear-ID DXFs
  contain only layer `0`, without separate cut and engraving layers; do not
  use them for fabrication.
- **Finding:** P03-P10 DXFs contain `CUT` and `ENGRAVE` layers, but their
  geometry, orientation, and corresponding model recesses were not verified.
  P11 still has no identified model recess or labeled DXF.
- **Changes:** Documentation corrected; no Fusion geometry or exports changed
  during this audit.
- **FreeCAD follow-up:** Synchronize the verified body-name prefixes only;
  wait for verified model marks and exports before copying recess geometry.

### 9. Removed failed P01/P02 emboss features in Fusion

- **Time:** 2026-12-07 17:57 -06:00.
- **Change:** With user approval, removed `Emboss1` through `Emboss16` from
  `Front retainer - 3 mm plywood backer` and saved the Fusion document.
- **Verification:** All 16 features were removed. All 26 component sketches
  remain, and the eight P01/P02 bodies retained their names and volumes.
- **Outstanding:** Replacement physical identifiers and corrected, separated
  cut/engrave DXFs are still needed.
- **FreeCAD follow-up:** Do not create the failed emboss features. Apply
  replacement marks only after they have been created and verified in Fusion.

### 10. Added P11 rear identifiers in Fusion

- **Time:** 2026-12-07 18:03 -06:00.
- **Objects:** P11 bearing-tab reinforcement plates 01-04.
- **Change:** Added a 2 mm-high `P11` text sketch and a 0.2 mm-deep rear
  recess on each plate. The four cuts report healthy and remove equal,
  nonzero volumes; text bounding regions were checked against their faces.
  Saved the Fusion document.
- **Export:** Added
  `exports/Fusion/dxf/outer-bearing-tab-3-mm-plywood-reinforcement-plate-p11-rear-id-x4.dxf`
  with one rear-view profile on `CUT` and the identifier outlines on
  `ENGRAVE`. Quantity is four. The cut profile and three hole positions were
  compared with the previous cut file; maximum sampled profile difference
  was 0.0091 mm. Engraving contours are closed and clear holes and the outer
  profile by at least 9 mm.
- **FreeCAD follow-up:** Add the four matching shallow rear identifiers and
  preserve their orientations when synchronizing the model.

### 11. Added P03-P10 rear identifiers in Fusion

- **Time:** 2026-12-07 18:09 -06:00 (recorded after the edits).
- **Objects:** P03-P10, base plate sectors 01-08.
- **Change:** Cut each existing 3 mm identifier sketch 0.2 mm into its
  corresponding rear face. All eight features report healthy and remove
  nonzero volume. Saved the Fusion document.
- **Export:** Added the eight `*-rear-id-verified.dxf` files linked in the
  part inventory, one of each. They contain projected rear profiles and the
  actual identifier sketches on separate `CUT` and `ENGRAVE` layers.
  Identifier curves have paired endpoints and sampled clearance to profiles
  and holes is at least 8.8 mm. Projected net areas differ from the pre-cut
  model-derived areas by at most 0.05 mm².
- **FreeCAD follow-up:** Add the matching 0.2 mm-deep rear identifiers,
  retaining each sector's orientation.

### 12. Replaced P01/P02 rear identifiers in Fusion

- **Time:** 2026-12-07 18:09 -06:00 (recorded after the edits).
- **Objects:** P01 backers in sectors 01, 03, 05, 07; P02 backers in
  sectors 02, 04, 06, 08.
- **Change:** Added new 3 mm-high identifier sketches on the rear faces and
  cut each 0.2 mm deep. All eight features report healthy and remove nonzero
  volume; saved the Fusion document. The older misplaced sketches were
  retained but are not used by the replacement features.
- **Export:** Added the P01 and P02 `*-rear-id-verified-x4.dxf` files linked
  in the part inventory, four of each. They use projected rear profiles and
  the matching canonical identifier sketches on separate `CUT` and
  `ENGRAVE` layers. Identifier curves have paired endpoints and sampled
  profile and hole clearance is at least 6.4 mm. Projected net areas differ
  from the pre-cut model-derived areas by less than 0.09 mm².
- **FreeCAD follow-up:** Reproduce the new rear marks and their rotational
  placement on the eight backers, not the failed embosses or old sketches.

### 13. Identified Pico pedestal halves in Fusion

- **Time:** 2026-12-07 18:56 -06:00.
- **Objects:** `T074 Pico center pedestal - east half` and
  `T075 Pico center pedestal - west half` in `Pico center - provisional`.
- **Change:** Prefixed the two body names with their existing inventory IDs,
  made both visible alongside the previously visible parts, and saved the
  Fusion document as v12.
- **At this point:** The user had reported that the two arms on each printed
  half broke during removal from the build plate. Reinforcement, physical
  identifiers, and replacement exports were completed in entry 14.
- **FreeCAD follow-up:** Apply the body-name prefixes and the changes in
  entry 14.

### 14. Reinforced and marked the Pico pedestal halves in Fusion

- **Time:** 2026-12-07 19:05 -06:00 (recorded after the edits).
- **Objects:** T074 east and T075 west pedestal halves in
  `Pico center - provisional`.
- **Change:** Widened both arms on each half and added exterior root braces,
  retaining the 3 mm arm layer at z 29-32 mm. At x = +/-20 mm the continuous
  arm section increased from approximately 9.7 to 14.1 mm in Y. Added a
  2 mm-high, 0.2 mm-deep T074 or T075 identifier on each inside north wall.
  Saved the Fusion document as v13.
- **FreeCAD follow-up:** This reinforcement was superseded by entry 15; do
  not reproduce it. The recessed identifiers were restored in entry 15.
- **Verification:** New features are healthy, each half remains one solid,
  and the added material has no detected intersection with other modeled
  components. Cylinders of 3.3 mm diameter clear the four keeper holes and
  four base holes. Strength, actual screw/tool access and wire routing remain
  untested.
- **Export:** Added the quantity-one T074 and T075 reinforced STLs linked in
  the inventory. Both meshes are closed and connected; their volumes agree
  with Fusion within 1.1 mm³. These exports were superseded by entry 15.

### 15. Replaced the Pico pedestal reinforcement with outer lips

- **Time:** 2026-12-07 19:20 -06:00 (recorded after the edits).
- **Objects:** T074 east and T075 west pedestal halves in
  `Pico center - provisional`.
- **Change:** Suppressed the earlier widening and root-brace features, then
  joined a continuous sideways lip along each outer top edge. The original
  identifier cuts were suppressed as dependent features and recreated on the
  inside north walls, 2 mm high and 0.2 mm deep. Both halves remain visible.
  Saved Fusion v14; the plywood cover and deck were not modified.
- **FreeCAD follow-up:** This lip shape was corrected in entry 16; do not
  reproduce it without that correction. Starting from the original pedestal
  arms rather than entry 14, mirror this positive-X, positive-Y lip polygon
  in X and Y
  (coordinates in mm): `(0,27.8), (22.7,27.8), (26.15,30.5),
  (26.15,33.35), (21.77,30.6), (0,30.6)`. Extrude from z 29 to 32 mm and
  join to each corresponding half. Add the shallow T074/T075 identifiers on
  the inner north wall near x = +/-5, y = 25, z = 16 mm.
- **Verification:** New features are healthy; each half is one solid. At
  x = +/-20 mm, the arm spans approximately 12.2 mm in Y, versus 9.7 mm
  originally. Boolean checks found no overlap with the deck, plywood cover,
  opposite half or the checked nearby components, and 3.3 mm cylinders clear
  the keeper and base holes. Strength, physical fit, wire routing and
  base-screw tool access remain untested.
- **Export:** Added quantity-one outer-lip STLs;
  both meshes are closed and connected, with volume within 1.1 mm³ of Fusion.
  They supersede the earlier pedestal exports but are themselves superseded
  by entry 16.

### 16. Removed the Pico pedestal lip protrusions

- **Time:** 2026-12-07 19:34 -06:00 (recorded after the edits).
- **Objects:** T074 east and T075 west pedestal halves in
  `Pico center - provisional`.
- **Change:** Trimmed the triangular projection at each of the four keeper
  eyelets, retaining the straight outer lip and the original rounded eyelets.
  The arms remain in z 29-32 mm, the inside-wall identifiers remain, and the
  plywood cover and deck were unchanged. Saved Fusion v15.
- **FreeCAD follow-up:** This arm shape is superseded by entry 17. To reproduce
  the intermediate trim after entry 15, mirror the triangle with vertices
  `(21.77,30.6), (26.15,33.35), (26.15,30.6)` in X and Y. Subtract the
  portions outside the corresponding 3 mm-radius eyelet centered at
  `(±28,±28.5)`, through z 29-32 mm. Keep the eyelet and its keeper hole.
- **Verification:** The trim and identifier features are healthy, and both
  halves remain visible and solid. Sampled points show no remaining
  protrusion outside the straight edge and eyelet; 3.3 mm cylinders clear
  the keeper and base holes. Boolean checks found no overlap with the deck,
  plywood cover or opposite half. Actual print strength, fit, wire routing and
  screw-tool access remain untested.
- **Export:** The quantity-one straight-lip STLs superseded the previous
  pedestal STLs but are superseded by entry 17. Both meshes are closed and
  connected; their volumes differ from Fusion by approximately 1.04 mm³.

### 17. Replaced the Pico pedestal diagonal arms with H bars

- **Time:** 2026-12-07 19:47 -06:00 (recorded after the edits).
- **Objects:** T074 east and T075 west pedestal halves in
  `Pico center - provisional`.
- **Change:** Replaced the diagonal arms with straight 12.2 mm-wide bars
  between the existing keeper holes, forming an H in top view. The two
  halves, hollow center, rounded eyelets, mounting holes, inside-wall
  identifiers, plywood cover and deck remain. Saved Fusion v16 and corrected
  edge-only bar-root contacts in v17. The bars narrow the effective top
  wire-entry opening to approximately 36.8 mm.
- **FreeCAD follow-up:** Starting from the corrected geometry through entry
  16, join rectangles x = 13-28, y = 18.4-30.6 mm, mirrored in X and Y,
  at z = 29-32 mm. Exclude the 3.4 mm-diameter keeper-hole circles centered
  at (±28, ±28.5) mm. Cut diagonal arm material in x = 13-31.1,
  y = -18.4-18.4 mm, mirrored in X, through the same z layer. Join root
  overlaps x = 12.8-13.1, y = 18.4-24.8 mm, mirrored in X and Y, at
  z = 29-32 mm to avoid edge-only contact. Preserve both keeper and base
  holes, eyelets and the internal identifiers.
- **Verification:** New features report healthy and both halves remain solid
  and visible. Before the root-overlap correction, 3.3 mm cylinders cleared
  keeper and base holes, and Boolean checks found no overlap with the deck,
  cover, opposite half or other checked bodies. The added root overlaps were
  separately checked against other modeled bodies. Both final STL meshes are
  closed and connected and differ from Fusion volumes by less than 1 mm³.
  Strength, physical fit, print orientation, support needs and wire routing
  still require physical testing.
- **Export:** The quantity-one H-bar STLs linked in the part inventory
  supersede the straight-lip pedestal exports.
