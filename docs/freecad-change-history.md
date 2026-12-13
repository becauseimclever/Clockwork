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
- **Fabrication export:** The then-existing P03 rear-ID DXF, later superseded
  and removed, was:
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

### 18. Labeled and showed the next Pico-center parts in Fusion

- **Time:** 2026-12-08 15:38-18:02 -06:00.
- **Objects:** T076 east 20-wire guide, T077 west 20-wire guide,
  T078 east opposing clamp, T079 west opposing clamp, T080 Pico center
  deck, and T081 retaining bars 1-2 in `Pico center - provisional`.
- **Change:** Prefixed the seven visible solids with their inventory IDs,
  turned on their body visibility, and saved the Fusion document. The T081
  retaining-bar occurrence was hidden, so the bars did not appear even though
  their bodies were on; its parent occurrence is now visible and saved.
  The two extremely small T076-T079 parts and T081 bars are identified by
  their Fusion body names only; no geometry was changed.
- **Verification:** All seven solids are present, solid, and named with T076
  through T081 prefixes. The T081 parent occurrence is visible, and both
  retaining bars are now visible across the center deck in the assembly.
- **FreeCAD follow-up:** Name the corresponding bodies with the same
  identifiers and visibility. No geometry follow-up is required for this
  label-and-visibility-only batch.

### 19. Added outer-retainer identifiers in Fusion

- **Time:** 2026-12-08 18:44 -06:00.
- **Objects:** P19-P24 rear plywood sectors 01, 02, 03, 06, 07, and 08; and
  T012-T019 printed 24-hour face sectors 01-08.
- **Change:** Added 3 mm-high, 0.2 mm-deep rear recesses for P19-P24 and
  verified 0.2 mm identifier recesses for T012-T019. Prefixed the Fusion body
  names with their IDs, made the printed-face component visible, and saved the
  model.
- **Exports:** Created six quantity-aware DXFs with original cut geometry
  preserved on `CUT` and only identifier contours on `ENGRAVE`; P20 and P21
  remain quantity two. Refreshed the eight T012-T019 binary STL exports.
- **Verification:** DXF engraving contours are closed and clear cut profiles
  and holes by at least 6.0 mm; all source `CUT` geometry is unchanged. The
  eight exported STL meshes are closed and have no non-manifold edges.
- **FreeCAD follow-up:** Add the matching identifiers and recesses to P19-P24
  and T012-T019, preserving the sector orientations.

### 20. Completed hour-ring retainer-group identifiers in Fusion

- **Time:** 2026-12-09.
- **Objects:** P12 hour gear plywood bearing-track sectors 01-06; T024 printed
  hour gear tooth sectors 01 and 03-06; T025 tooth sector 02; T026 hour gear
  magnet cover; and T027 hour hand.
- **Change:** Prefixed all P12, T024, T025, T026, and T027 Fusion bodies with
  their part identifiers. Added 3 mm block-form P12 identifier recesses,
  0.2 mm-deep T024/T025/T027 rear recesses, and retained T026 as a body-name-only
  extremely-small part.
- **Verification:** P12 bearing-track sectors remain six solids and the P12
  recess features are present. T024/T025 tooth-sector recess features and the
  T027 hand recess feature are present in the active Fusion document.
- **Fabrication follow-up:** Refresh the P12 quantity-aware DXF and the T024,
  T025, T027 STL exports. T026 remains name-only and requires no geometry.
- **FreeCAD follow-up:** Name the corresponding bodies with P12/T024/T025/
  T026/T027 prefixes and reproduce the shallow recesses after the Fusion
  exports are verified.

### 21. Refreshed hour-ring fabrication exports

- **Time:** 2026-12-09.
- **Objects:** P12, T024, T025, T026, and T027.
- **Change:** Re-exported the T024 representative tooth-sector STL, T025
  hand-slot/magnet-pocket tooth-sector STL, T026 magnet-cover STL, and T027
  hour-hand STL from the updated Fusion bodies. Replaced the P12 x6 DXF with
  a rear-view sector-01 profile containing `CUT` and `ENGRAVE` entity layers.
- **Verification:** Recession features remain present on P12 sectors 01-06,
  T024/T025 tooth sectors, and T027; T026 remains name-only. STL exports and
  the P12 DXF were written to the standard `exports/Fusion/stl` and
  `exports/Fusion/dxf` directories.
- **FreeCAD follow-up:** Synchronize the P12/T024/T025/T027 labels and recesses,
  and retain T026 as a body-name-only identifier.

### 22. Identified hour-retainer outer bearing assemblies

- **Time:** 2026-12-09.
- **Objects:** T005 rear-flanged M3 axle sleeves, T006 upper inner-race
  spacers/front axial stops, and T007 lower inner-race spacers/rear axial
  stops.
- **Change:** Added T005/T006/T007 prefixes to the four corresponding printed
  bodies in each assembly, enabled the assemblies and bodies, and added shallow
  rear identifier recesses.
- **Exports:** Re-exported and merged the four bodies for each assembly into
  `outer-bearing-m3-axle-sleeve-01-x4.stl`,
  `outer-bearing-upper-inner-race-spacer-and-front-axial-stop-x4.stl`, and
  `outer-bearing-lower-inner-race-spacer-and-rear-axial-stop-01-x4.stl`.
- **FreeCAD follow-up:** Add the matching T005/T006/T007 body names and recessed
  identifiers to the corresponding outer-bearing parts.

### 23. Identified rear-retainer support standoffs

- **Time:** 2026-12-09.
- **Objects:** T083 rear ring base standoffs 01-16.
- **Change:** Added T083 prefixes to all 16 standoff body names, made the
  standoff assembly and bodies visible, and added 0.2 mm rear T083 recess
  identifiers.
- **Export:** Re-exported and merged all 16 updated bodies into
  `rear-retainer-ring-base-standoff-01-x16.stl`.
- **FreeCAD follow-up:** Add matching T083 names and shallow recesses to the
  corresponding rear-ring base standoff objects.

### 24. Show installed motor and outer bearings

- **Time:** 2026-12-09 10:55 -06:00.
- **Objects:** Original 28BYJ-48 motor reference and four outer 608 bearing
  envelopes.
- **Change:** Enabled the motor and bearing occurrence and body visibility;
  the three optional motor occurrences remain hidden. No geometry changed.
- **FreeCAD follow-up:** Show the corresponding installed motor and four outer
  bearing references when synchronizing the assembly view.

### 25. Identified motor pinion and wire retainers

- **Time:** 2026-12-09 11:04 -06:00.
- **Objects:** T072 20-tooth motor pinion; 19 T002 five-channel saddles and
  19 T003 removable top brackets across the south, north, west and east routes.
- **Change:** Prefixed the printed body names and cut 2 mm-high identifiers
  0.2 mm deep on the pinion's front hub, the saddles' flat undersides, and
  the brackets' flat exteriors. Enabled the installed pinion and all four
  retainer routes; the three optional pinion occurrences remain hidden.
- **Exports:** Re-exported one representative of each type as the quantity-aware
  T002 x19, T003 x19 and T072 x4 STLs linked from the part inventory.
- **Verification:** All 39 identifier features are healthy and removed
  material from their intended solid. The three exported meshes have no
  unpaired or non-manifold edges. The x4 pinion quantity includes the three
  optional motors.
- **FreeCAD follow-up:** Apply the matching names, shallow text recesses and
  visibility to the corresponding pinion and retainer bodies.

### 26. Identified primary minute-drive gears

- **Time:** 2026-12-09 11:13 -06:00.
- **Objects:** T059 minute train A compound gear, T060 train B compound gear,
  and T061 train C compound gear. Each shared component has one occurrence in
  the primary train and one in the opposite train.
- **Change:** Prefixed each body name and recessed its 2 mm-high identifier
  0.2 mm into its rear-facing flat gear face. The text is centered 5.5 mm
  from the axle center, clear of bores, openings and teeth. Enabled the primary
  train and its three gear occurrences; the opposite train remains hidden.
- **Exports:** Exported one labeled solid per STL, with quantity x2 in each
  filename, as linked in the part inventory.
- **Verification:** All three text cuts are healthy and removed material from
  their intended solids. The exports each form one closed mesh without
  degenerate triangles or non-manifold edges.
- **FreeCAD follow-up:** Reproduce the three body prefixes and rear-face
  recesses on both train instances, and show the primary gears for review.

### 27. Identified minute-train axle supports and showed both trains

- **Time:** 2026-12-09 12:00 -06:00.
- **Objects:** T067, T069 and T071 through-bolt support posts; T066, T068
  and T070 axle sleeves; and the purchased M3 nylon thrust washers.
  Each shared component appears once in each minute train.
- **Change:** Prefixed the printed body names. Recessed 2 mm-high post
  identifiers 0.2 mm into the underside, centered 6.5 mm in the component's
  positive Y direction from the axle center. The small sleeves remain
  name-only, and the purchased washers remain unmarked. Enabled both trains'
  gear, post, sleeve and washer occurrences.
- **Exports:** Exported one post or sleeve per quantity-x2 STL, linked from
  the part inventory. Washer geometry is not included.
- **Verification:** All three cuts are healthy and removed material from
  their intended solids. Both trains and their supports are effectively
  visible. All six exported meshes are single closed solids without
  degenerate triangles or non-manifold edges.
- **FreeCAD follow-up:** Apply the matching prefixes and post recesses to
  the corresponding objects in both trains; keep the sleeves name-only and
  show the gears and support assemblies.

### 28. Identified minute gear sectors and bearing posts

- **Time:** 2026-12-09 14:59 -06:00.
- **Objects:** T056 minute gear sector 01, T057 sectors 02-08, the tiny T058
  magnet cover, and T063-T065 minute-rim bearing support posts.
- **Change:** Prefixed the printed body names and recessed 2 mm-high text
  0.2 mm into each gear sector's rear face at radius 184.5 mm and the middle
  of its 45-degree span, oriented tangentially. Recessed the same size text
  on each post underside, centered 6.5 mm in positive Y from its axle.
  The magnet cover remains name-only. Enabled the printed gear sectors,
  magnet cover, magnet reference and three support posts for review.
- **Exports:** Exported one labeled representative each for T056 x1 and
  T057 x7, one unmarked T058 x1 cover, and one labeled STL for each of
  T063-T065 x1. The plywood backers and bearing assemblies were not changed.
- **Verification:** All 11 identifier cuts are healthy and removed material
  from their intended solids. After rotation, T057 sectors 02-08 match by
  solid intersection. All six exported meshes are single closed solids
  without degenerate triangles or non-manifold edges.
- **FreeCAD follow-up:** Apply the matching prefixes, recessed identifiers and
  visibility to the corresponding minute gear sectors and bearing posts; keep
  T058 name-only.

### 29. Identified minute plywood and bearing assemblies

- **Time:** 2026-12-09 15:09 -06:00.
- **Objects:** P15 plywood backer sectors 01-07, P16 sector 08, P17 axial
  retaining plates 1-3, T053-T055 lower inner-race spacers, and the three
  purchased 623 bearing references.
- **Change:** Prefixed the fabricated bodies. Added 3 mm-high identifiers
  recessed 0.2 mm into the rear of each backer at radius 182.5 mm, centered
  tangentially in its sector. Added 1.5 mm-high P17 rear recesses 0.2 mm deep,
  centered 4.6 mm in positive Y from each plate's axle. The 4.8 mm spacers
  remain name-only, and the purchased bearings remain unmarked. Enabled the
  backers, retaining plates, spacers and bearings for review.
- **Exports:** Produced one rear-view, quantity-aware DXF each for P15 x7,
  P16 x1 and P17 x3, with separate closed `CUT` and `ENGRAVE` contours. Exported
  one name-only spacer STL each for T053-T055 x1; bearings are not included.
- **Verification:** All 11 identifier cuts are healthy. The seven P15 sectors
  and three P17 plates respectively match after alignment. DXF cut profiles
  match the finished Fusion faces; sampled label clearance is at least 5.9 mm
  for the backers and 1.3 mm for the plates. All three spacer STLs are single
  closed meshes without degenerate triangles or non-manifold edges.
- **FreeCAD follow-up:** Apply the body prefixes and rear-face recesses to
  the corresponding plywood parts, keep the small spacers name-only, and show
  the backers, retaining plates and bearing assemblies.

### 30. Removed unused minute-train post nut recesses

- **Time:** 2026-12-09 20:12 -06:00.
- **Objects:** Shared T067 axle A, T069 axle B and T071 axle C support posts,
  used in both minute trains.
- **Change:** Filled the obsolete hexagonal underside recess through each
  post's foot while retaining a continuous 3.4 mm diameter axle hole and the
  existing recessed identifier. The separate rear C-axle captive-nut pockets
  in the cleat and spacer were not changed.
- **Exports:** Re-exported one labeled, quantity-x2 STL for each post; the
  part inventory links the new through-hole versions.
- **Verification:** Each post remains a single solid with a continuous
  3.4 mm bore and healthy identifier. Added volumes match the hex-pocket
  area less the round bore, over the corresponding foot height. All three
  exports are single closed meshes without degenerate or non-manifold edges.
- **FreeCAD follow-up:** Fill the corresponding hexagonal recesses on both
  train instances without closing the axle holes; retain the C rear pockets.

### 31. Standardized minute-train A and B support posts

- **Time:** 2026-12-09 20:19 -06:00.
- **Objects:** Both A and both B minute-train support post instances.
- **Change:** Increased the A post's 18 mm diameter base thickness from 5.6 to
  6.4 mm to match B. Renamed and remarked the B post T067, retiring T069.
  The two native Fusion components retain their assembly placements but now
  represent the same T067 part, with a continuous 3.4 mm bore.
- **Export:** Replaced the inventory links for the old T067 and T069 post
  variants with one labeled T067 STL containing one part; print four.
  The older variants were subsequently removed during export cleanup.
- **Verification:** After alignment, the complete A and B solids including
  their identifier recesses coincide by solid intersection. The added A
  base material has no modeled interference at either A position. The
  exported mesh is one closed solid without degenerate or non-manifold edges.
  This is a nominal CAD check; test the fit of a print.
- **FreeCAD follow-up:** Standardize all four A/B posts to T067, including
  the 6.4 mm base, through-hole and T067 marking; retire T069.

### 32. Identified hour Hall sensor posts

- **Time:** 2026-12-10 14:33 -06:00.
- **Objects:** T020 01h, T021 07h, T022 13h and T023 19h printed hour Hall
  sensor risers and arms, and their A3144 reference bodies.
- **Change:** Prefixed each printed body and component name and recessed its
  1.8 mm-high identifier 0.2 mm into a post side. Enabled the hour arm
  occurrences and their sensor references; other sensor arms remain hidden.
- **Exports:** Replaced the four prior STLs with labeled, quantity-one files
  linked in the part inventory. Each contains the printed arm only.
- **Verification:** All four cuts are healthy, remove material from their
  intended solid and leave the sensor reference unchanged. Each STL is one
  closed mesh without degenerate triangles or non-manifold edges. Sensor
  detection and physical fit remain to be tested.
- **FreeCAD follow-up:** Apply the matching names, post-side recesses and
  visibility to the four hour sensor arms and their references.

## 2026-12-11

### 33. Replaced base sectors with removable keyed quarters

- **Time:** 2026-12-11 20:22 -06:00.
- **Objects:** P03-P10 base plate, original eight-sector component, and
  existing rear printed splice and hardware components.
- **Change:** Created four visible 6.35 mm plywood base-feature solids,
  joining former sectors 01-02, 03-04, 05-06 and 07-08. Preserved the original
  sector component hidden, the existing rear reinforcements, and both former
  rear identifiers on each quarter. The new solids are not parametrically
  linked to the source bodies. Stepped, removable joints offset the remaining
  seams around nearby holes; no base glue is specified.
- **Geometry:** The stepped transfers are: on +X, X=115-135 and 155-175 mm
  to Y=-8 mm, and X=195-210.5 mm to Y=-7 mm; on -X, X=-172 to -158 mm
  to Y=-8 mm; on -Y, Y=-172 to -160 mm to X=-7 mm; on +Y, Y=52-68 mm
  to X=-8 mm and Y=142-158 mm to X=+8 mm. Other portions follow the axes.
  Dimensions are model coordinates, before kerf compensation.
- **Exports:** Four rear-view quantity-one DXFs are linked in the part
  inventory. Each carries both former sector identifiers on `ENGRAVE` and
  the quarter outline and through-holes on `CUT`.
- **Verification:** Four single solids, no nominal overlap, identical total
  volume to the eight originals, and all 192 unique modeled cylindrical
  hole centers retained as complete through-holes. Minimum modeled
  hole-edge-to-seam distance is 3.19 mm; quarter bounds are at most
  258 x 258 mm. DXF net-area errors are 0.027 mm² or less and sampled
  identifier clearance is at least 8.8 mm. Kerf, material margins, assembly
  and strength still require physical testing.
- **FreeCAD follow-up:** Replace the eight visible base sectors with the
  four keyed quarters, preserving the holes, both identifiers per quarter,
  and existing rear reinforcement; retain a reference to the old sectors.

### 34. Removed obsolete diagonal base splices

- **Time:** 2026-12-11 20:40 -06:00.
- **Objects:** The four P03-P10 keyed quarters, T084/T085 rear splices,
  T082 axle spacers, base-splice hardware references and two minute A axle
  rear washers and nuts.
- **Change:** Filled 32 former diagonal-splice clearance holes, eight per
  quarter; removed six X pieces, four bars, their 32 M3 x 14 bolt/washer/nut
  sets, and the two 3 mm spacers at the diagonal minute A axles. Retained
  five X pieces, six bars, 32 bolt sets and three axle spacers at the four
  remaining seams. Moved both minute A rear washers and nuts 3 mm forward to
  bear on the base; their stock M3 x 50 screws are unchanged.
- **Hole locations:** At each former diagonal seam at 45, 135, 225 and 315
  degrees, fill the four holes at each radial station 90 and 200 mm. In local
  radial/tangential coordinates their offsets from each station are
  (+/-12, +/-12) mm; hole diameter was 3.4 mm. Preserve the separate axle
  holes and all other mounting holes.
- **Exports:** Replaced the four quarter DXFs and refreshed the T082 x3,
  T084 x6 and T085 x5 STLs. Labels and quarter outlines are unchanged.
- **Verification:** Four healthy single solids retain 160 full circular
  holes, exactly the prior set less the 32 selected holes. Each filled quarter
  gained 461.224 mm³; the DXFs match the remaining model holes. The three
  STL meshes are closed and their volumes match their Fusion solids within
  0.04%. Reseated washers and nuts have no nominal solid interference.
  Thread engagement, joints, wall clearance and fit still require physical
  verification.
- **FreeCAD follow-up:** Fill the same 32 holes in the four quarters; remove
  the ten diagonal splice pieces, their hardware and two diagonal axle
  spacers. Reposition the two minute A rear washers and nuts 3 mm toward the
  base, retaining the axle holes and stock screws.

## 2026-12-12

### 35. Replaced hour retainer sectors with notched quarters

- **Time:** 2026-12-12 21:55 -06:00.
- **Fusion source:** `Clockwork - experiment v52`.
- **Objects:** Front P01/P02 plywood backer, rear P19-P24 retainer, and their
  original eight-sector components. The eight printed numbered face sectors,
  bearing hardware, motor tabs, standoffs and other supports remain unchanged.
- **Change:** Joined each pair of successive 45-degree sectors into a quarter
  and hid the originals. The visible derived solids are not parametrically
  linked to them. Each cardinal seam has an 8 mm radial by 5 mm tangential
  rectangular transfer at radii 231-239 mm. At each seam the material is
  transferred from the clockwise quarter to the counterclockwise quarter.
  The existing paired rear identifier recesses remain on each quarter.
- **Fabrication:** Four identical P01-P02 front quarters and four distinct
  rear quarters; rear-view DXFs, quantities and labels are in the part
  inventory. No kerf compensation or additional glue is specified.
- **Verification:** Eight single solids, unchanged total volume for each
  ring, no positive-volume overlap at adjacent seams, and front quarters
  identical under rotation. All four front and 38 rear through-hole profiles
  match the original sectors. Model-derived cut and
  engraving contours match the saved solids; DXF net-area errors are at most
  0.039 mm². The maximum nominal piece bounding box is 256.14 x 255 mm,
  within the buffered 279.4 mm square. Notch fit, placement with compensated
  paths, joint strength and assembly remain to be tested physically.
- **FreeCAD follow-up:** Replace both eight-sector plywood retainers with the
  four notched quarters each, preserving all holes, motor features and paired
  rear labels. Keep the printed face and existing mounting hardware.

### 36. Repartitioned the hour gear bearing track

- **Time:** 2026-12-12 22:10 -06:00.
- **Fusion source:** `Clockwork - experiment v53`.
- **Objects:** P12 plywood bearing track. The six printed tooth sectors, hour
  hand, magnet, gear teeth and supporting hardware remain unchanged.
- **Change:** United the six former 60-degree sectors and split the ring into
  four identical 90-degree quarters with seams at 14.5714 + 90k degrees.
  Reused the original dovetail profile at each new seam: 8 mm neck, 12 mm
  head, 7 mm deep, centered at radius 237 mm. The printed seam stagger is
  at least 15 degrees. The original component remains hidden; the new
  base-feature solids are not linked to it.
- **Identifiers:** Each quarter has a 3 mm-high, 0.2 mm-deep rear P12 recess
  centered at radius 235 mm and halfway between its seams, with 0.4 mm block
  strokes. The inspected original P12 solids had no shallow rear recesses,
  despite the earlier feature-presence claims in entries 20 and 21.
- **Fabrication:** Four of the same rear-view P12 DXF, 257 x 250 mm in its
  exported orientation; it fits the buffered 279.4 mm square. The 60-degree
  LightBurn jobs are obsolete. No additional dovetail glue is approved.
- **Verification:** Four single solids and no positive-volume adjacent
  overlaps; identical under 90-degree rotation. All 24 original printed-lip
  cutouts match, and the ring volume before adding the P12 recesses is
  unchanged. Each modeled mark removes 1.384 mm³. The DXF has six cutouts
  and matches the section area within 0.032 mm². Check the dovetail, kerf,
  flatness, bond and bearing-track continuity physically.
- **FreeCAD follow-up:** Replace the six P12 sectors with these four quarters,
  retaining all lip cutouts and the 500 mm bearing surface, adding the four
  rear P12 marks, and leaving the printed tooth sectors unchanged.
