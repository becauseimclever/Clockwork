# Part identifiers

Working inventory for the editable Fusion copy of `Clockwork - experiment
v25`, now saved as `Clockwork - experiment v19`. Quantities are per clock unless
noted. P identifies plywood, T identifies printed parts, and H identifies
purchased hardware or supplies. Identifiers identify part types, not positions.
The export inventories are provisional snapshots, so their groupings and
quantities must still be reconciled with the current model before fabrication.

Motor-related parts in this inventory describe the former 28BYJ-48 assembly;
the NEMA 17 mount, pinion and cable routing are not yet designed. See the
[drive transition](primary-drive-layout.md#nema-17-transition).

## Plywood labels under review

Use the files linked below. Earlier P01/P02 rear-ID DXFs placed all entities
on layer `0`; those superseded files have been removed. The failed P01/P02
emboss features were replaced with verified shallow recesses.

| ID | Part | Qty | Fusion bodies | Fabrication file |
| --- | --- | ---: | --- | --- |
| P01-P02 | Front retainer, notched 3 mm plywood quarter | 4 | Quarters 01-04 | [Rear-engraved DXF](../exports/Fusion/dxf/front-retainer-quarter-p01-p02-rear-x4.dxf) |
| P03-P04 | Base plate, 6.35 mm plywood, keyed quarter | 1 | Former sectors 01-02 | [Rear-engraved DXF](../exports/Fusion/dxf/base-plate-quarter-p03-p04-x1.dxf) |
| P05-P06 | Base plate, 6.35 mm plywood, keyed quarter | 1 | Former sectors 03-04 | [Rear-engraved DXF](../exports/Fusion/dxf/base-plate-quarter-p05-p06-x1.dxf) |
| P07-P08 | Base plate, 6.35 mm plywood, keyed quarter | 1 | Former sectors 05-06 | [Rear-engraved DXF](../exports/Fusion/dxf/base-plate-quarter-p07-p08-x1.dxf) |
| P09-P10 | Base plate, 6.35 mm plywood, keyed quarter | 1 | Former sectors 07-08 | [Rear-engraved DXF](../exports/Fusion/dxf/base-plate-quarter-p09-p10-x1.dxf) |
| P11 | Bearing tab reinforcement plate, 3 mm plywood | 4 | Plates 01-04 | [Rear-engraved DXF](../exports/Fusion/dxf/outer-bearing-tab-3-mm-plywood-reinforcement-plate-p11-rear-id-x4.dxf) |
| P12 | Hour gear - 3 mm plywood bearing track, 90-degree dovetailed quarter | 4 | Quarters 01-04 | [Rear-engraved DXF](../exports/Fusion/dxf/hour-gear-p12-dovetail-quarter-rear-x4.dxf) |
| P15 | Minute gear, 3 mm plywood backer | 7 | Sectors 01-07 | [Rear-engraved DXF](../exports/Fusion/dxf/minute-gear-plywood-backer-p15-rear-id-x7.dxf) |
| P16 | Minute gear, 3 mm plywood backer with hand slot | 1 | Sector 08 | [Rear-engraved DXF](../exports/Fusion/dxf/minute-gear-plywood-backer-p16-rear-id-x1.dxf) |
| P17 | Minute ring, plywood axial retainer plate | 3 | Bearing plates 1-3 | [Rear-engraved DXF](../exports/Fusion/dxf/minute-ring-axial-retainer-p17-rear-id-x3.dxf) |
| P19-P20 | Rear retainer, notched 3 mm plywood quarter | 1 | Former sectors 01-02 | [Rear-engraved DXF](../exports/Fusion/dxf/rear-retainer-quarter-p19-p20-rear-x1.dxf) |
| P20-P21 | Rear retainer, notched 3 mm plywood quarter | 1 | Former sectors 03-04 | [Rear-engraved DXF](../exports/Fusion/dxf/rear-retainer-quarter-p20-p21-rear-x1.dxf) |
| P21-P22 | Rear retainer, notched 3 mm plywood quarter | 1 | Former sectors 05-06 | [Rear-engraved DXF](../exports/Fusion/dxf/rear-retainer-quarter-p21-p22-rear-x1.dxf) |
| P23-P24 | Rear retainer, notched 3 mm plywood quarter | 1 | Former sectors 07-08 | [Rear-engraved DXF](../exports/Fusion/dxf/rear-retainer-quarter-p23-p24-rear-x1.dxf) |

The four front-retainer quarters match after rotation. Each front and rear
quarter retains both former sector identifiers, recessed 0.2 mm into its rear
face: together they identify one quarter, not two separate pieces. Each
former base sector likewise has a 3 mm-high rear identifier.
The linked DXFs use the same rear-face identifiers
and projected profiles, with one part per file. Engraving contours are closed;
sampled clearances to the outer profile and holes are at least 8.8 mm for the
base quarters. Use `ENGRAVE` for a shallow fill/raster
mark with even-odd island handling and `CUT` for through cuts; engrave the
rear face before cutting. Test text and laser settings on scrap.

P11 has a 2 mm-high identifier recessed 0.2 mm into each rear face. Its DXF
contains one rear-view profile with three holes on `CUT` and identifier
outlines on `ENGRAVE`; make four. The exported profile differs from the
previous cut file's approximation by less than 0.01 mm, and the identifier
outlines clear the profile and holes by at least 9 mm.

P12 quarters each have a 3 mm-high, 0.2 mm-deep rear identifier. The
rear-view DXF has six printed-lip cutouts on `CUT` and a closed P12 mark on
`ENGRAVE`; make four. Test the lettering and dovetail fit on scrap.

The rear-retainer quarters use the paired P19-P24 labels shown in the table;
make one of each. Their DXFs contain the new notched outlines and through holes
on `CUT` and closed rear-label contours on `ENGRAVE`. Test the zero-clearance
notches with the actual kerf and plywood before cutting the full set.

P15 and P16 have 3 mm-high rear identifiers; P17 has a 1.5 mm-high rear
identifier. All are recessed 0.2 mm. Their DXFs contain one rear-view part
with closed `CUT` and `ENGRAVE` contours; engrave before cutting. Sampled
clearance to cut contours is at least 5.9 mm for P15/P16 and 1.3 mm for P17.
Text curves are approximated to 0.002 mm; test the small P17 text on scrap.

For the remaining plywood parts listed below, identifiers are assignments
only: Fusion placement, clearances and labeled exports still need work.

## Remaining plywood: identifier assigned, engraving pending

These links are the existing **unmarked** cut files. Do not treat them as labeled exports.

| ID | Part / Fusion component | Qty | Existing cut file |
| --- | --- | ---: | --- |
| P13 | Millisecond 3 mm plywood front retainer plates | 3 | [millisecond-3-mm-plywood-front-retainer-plates-01-x3.dxf](../exports/Fusion/dxf/millisecond-3-mm-plywood-front-retainer-plates-01-x3.dxf) |
| P14 | Millisecond gear - 3 mm plywood bearing track | 6 | [millisecond-plywood-track-sector-01-x6.dxf](../exports/Fusion/dxf/millisecond-plywood-track-sector-01-x6.dxf) |
| P18 | Pico wire cavity 3 mm plywood lower cover | 2 | [plywood-cavity-cover-opposite-side-x2.dxf](../exports/Fusion/dxf/plywood-cavity-cover-opposite-side-x2.dxf) |
| P25 | Seconds 3 mm plywood front retainer plates | 3 | [seconds-plywood-retainer-plate-1-x3.dxf](../exports/Fusion/dxf/seconds-plywood-retainer-plate-1-x3.dxf) |
| P26 | Seconds gear - 3 mm plywood bearing track | 1 | [seconds-gear-3-mm-plywood-track-sector-01.dxf](../exports/Fusion/dxf/seconds-gear-3-mm-plywood-track-sector-01.dxf) |
| P27 | Seconds gear - 3 mm plywood bearing track | 5 | [seconds-gear-3-mm-plywood-track-sector-02-x5.dxf](../exports/Fusion/dxf/seconds-gear-3-mm-plywood-track-sector-02-x5.dxf) |
| P28 | Stationary shared minute and seconds scale - plywood | 1 | [shared-minute-second-scale-plywood-half-lower.dxf](../exports/Fusion/dxf/shared-minute-second-scale-plywood-half-lower.dxf) |
| P29 | Stationary shared minute and seconds scale - plywood | 1 | [shared-minute-second-scale-plywood-half-upper.dxf](../exports/Fusion/dxf/shared-minute-second-scale-plywood-half-upper.dxf) |

## Printed parts

T073 optional motor brackets, the three optional motor-tab pairs, and the
T002/T003 motor-wire combs are retired. Their Fusion history is retained.

The following extremely small parts are identified in their Fusion body names
only, as requested; they are not physically marked: T026, T042, T045-T048,
T053-T055, T058, T066, T068, T070, T082, T086, and T091, T101-T103. The original STL
geometry is unchanged for these body-name-only parts. T012-T019 now have
recessed identifiers. T072 has a verified identifier recess and an export
for the old motor only.

Unless otherwise noted, the STL files below are existing **unmarked** exports.
The T012-T019, T056, T057, T059-T061, T063-T065, T067, T071
and T072 links are labeled exports.

Experimental T110-T113 also have 1 mm-high identifiers recessed 0.2 mm into
their undersides. Print one test set before committing to the full quantities.

The retired T002 and T003 have 2 mm-high identifiers recessed 0.2 mm into
their flat exteriors. T072 has the same size recess on the front hub face.
The T072 export is a historical one-part reference for the 28BYJ-48 and must
not be printed for the NEMA 17 replacement.

T059-T061 have 2 mm-high identifiers recessed 0.2 mm into their rear-facing
flat gear faces, clear of the bores and teeth. Each STL contains one gear;
print two for the primary and opposite minute trains.

T056 and T057 have 2 mm-high identifiers recessed 0.2 mm into the rear of
each printed minute-gear sector. T063-T065 have identifiers of the same size
recessed into the undersides of their support posts. T058 is a name-only
magnet cover. Each linked STL contains one part; print the quantity shown.
The plywood backers and axial retaining plates are listed above.

T053-T055 are 4.8 mm-diameter lower inner-race spacers, identified in their
body names only. Their STL files each contain one spacer; the 623 bearings
are purchased parts and are not included.

T067 and T071 have 2 mm-high identifiers recessed 0.2 mm into the undersides
of the support posts. T067 is shared by the A and B axles in both trains;
T069 is retired and must not be used. The former underside nut recesses are
filled, leaving continuous 3.4 mm axle holes. T066, T068 and T070 are small axle sleeves
identified in their body names only; the M3 nylon thrust washers are purchased
parts and are not included in the STL files. Each support or sleeve STL
contains one part; print the quantity in the table for each part.

T020-T023 have 1.8 mm-high identifiers recessed 0.2 mm into the side of
each hour sensor post. Each STL contains one printed arm, without the A3144
sensor reference; print one of each.

T109 is an optional repair part, not an addition to the normal gear count.
Two identical halves replace one ordinary T024 sector when the assembly has
two suitable 30-degree gaps. Each has a recessed identifier on the flat face
opposite its alignment lips.

| ID | Part / Fusion component | Qty | Print file |
| --- | --- | ---: | --- |
| T001 | CA-glued clips beneath rear retainer; three 0.8 mm channels on 1.8 mm pitch, 0.6 mm throats; no PCB holders | 49 | [led-three-wire-ca-clip-30awg-0.8mm-od-x49.stl](../exports/Fusion/stl/led-three-wire-ca-clip-30awg-0.8mm-od-x49.stl) |
| T002 | Motor wire retainer saddle | 0 | Retired |
| T003 | Motor wire retainer top bracket | 0 | Retired |
| T004 | Additional visual idler through-bolt support posts | 2 | [additional-visual-idler-through-bolt-support-posts-14.0x14.0x9.8mm-x2.stl](../exports/Fusion/stl/additional-visual-idler-through-bolt-support-posts-14.0x14.0x9.8mm-x2.stl) |
| T005 | Bearing M3 rear-flanged axle sleeves | 4 | [Refreshed labeled STL](../exports/Fusion/stl/outer-bearing-m3-axle-sleeve-01-x4.stl) |
| T006 | Bearing M3 inner-race and rear washers | 4 | [Refreshed labeled STL](../exports/Fusion/stl/outer-bearing-upper-inner-race-spacer-and-front-axial-stop-x4.stl) |
| T007 | Bearing inner-race spacers - provisional | 4 | [Refreshed labeled STL](../exports/Fusion/stl/outer-bearing-lower-inner-race-spacer-and-rear-axial-stop-01-x4.stl) |
| T008 | French cleat - clock | 1 | [clock-side-french-cleat-rail.stl](../exports/Fusion/stl/clock-side-french-cleat-rail.stl) |
| T009 | French cleat - lower spacers | 1 | [lower-wall-spacer-01.stl](../exports/Fusion/stl/lower-wall-spacer-01.stl) |
| T010 | French cleat - lower spacers | 1 | [lower-wall-spacer-02.stl](../exports/Fusion/stl/lower-wall-spacer-02.stl) |
| T011 | French cleat - wall | 1 | [wall-side-french-cleat-rail.stl](../exports/Fusion/stl/wall-side-french-cleat-rail.stl) |
| T012 | Front retainer - printed 24 hour face | 1 | [front-retainer-printed-raised-number-face-sector-01-id-verified.stl](../exports/Fusion/stl/front-retainer-printed-raised-number-face-sector-01-id-verified.stl) |
| T013 | Front retainer - printed 24 hour face | 1 | [front-retainer-printed-raised-number-face-sector-02-id-verified.stl](../exports/Fusion/stl/front-retainer-printed-raised-number-face-sector-02-id-verified.stl) |
| T014 | Front retainer - printed 24 hour face | 1 | [front-retainer-printed-raised-number-face-sector-03-id-verified.stl](../exports/Fusion/stl/front-retainer-printed-raised-number-face-sector-03-id-verified.stl) |
| T015 | Front retainer - printed 24 hour face | 1 | [front-retainer-printed-raised-number-face-sector-04-id-verified.stl](../exports/Fusion/stl/front-retainer-printed-raised-number-face-sector-04-id-verified.stl) |
| T016 | Front retainer - printed 24 hour face | 1 | [front-retainer-printed-raised-number-face-sector-05-id-verified.stl](../exports/Fusion/stl/front-retainer-printed-raised-number-face-sector-05-id-verified.stl) |
| T017 | Front retainer - printed 24 hour face | 1 | [front-retainer-printed-raised-number-face-sector-06-id-verified.stl](../exports/Fusion/stl/front-retainer-printed-raised-number-face-sector-06-id-verified.stl) |
| T018 | Front retainer - printed 24 hour face | 1 | [front-retainer-printed-raised-number-face-sector-07-id-verified.stl](../exports/Fusion/stl/front-retainer-printed-raised-number-face-sector-07-id-verified.stl) |
| T019 | Front retainer - printed 24 hour face | 1 | [front-retainer-printed-raised-number-face-sector-08-id-verified.stl](../exports/Fusion/stl/front-retainer-printed-raised-number-face-sector-08-id-verified.stl) |
| T020 | Hour 01h Hall sensor arm - printed | 1 | [Labeled arm STL](../exports/Fusion/stl/hour-01h-sensor-riser-and-arm-t020-id-x1.stl) |
| T021 | Hour 07h Hall sensor arm - printed | 1 | [Labeled arm STL](../exports/Fusion/stl/hour-07h-sensor-riser-and-arm-t021-id-x1.stl) |
| T022 | Hour 13h Hall sensor arm - printed | 1 | [Labeled arm STL](../exports/Fusion/stl/hour-13h-sensor-riser-and-arm-t022-id-x1.stl) |
| T023 | Hour 19h Hall sensor arm - printed | 1 | [Labeled arm STL](../exports/Fusion/stl/hour-19h-sensor-riser-and-arm-t023-id-x1.stl) |
| T024 | Hour gear - printed 60-degree tooth sectors | 5 | [Refreshed STL](../exports/Fusion/stl/hour-gear-420t-printed-60-deg-tooth-sector-01-x5.stl) |
| T025 | Hour gear - printed 60-degree tooth sector, hand slot and magnet pocket | 1 | [Refreshed STL](../exports/Fusion/stl/hour-gear-420t-printed-60-deg-tooth-sector-02-hand-slot-and-magnet.stl) |
| T026 | Hour gear - printed tooth sectors | 1 | [Refreshed STL](../exports/Fusion/stl/hour-gear-magnet-cover-0.3-mm-printed-disk.stl) |
| T027 | Hour hand - separate glued part | 1 | [Refreshed STL](../exports/Fusion/stl/hour-hand-with-integral-mounting-tab.stl) |
| T028 | Millisecond 008.333ms Hall sensor arm - printed | 1 | [millisecond-008.333ms-printable-sensor-riser-and-arm.stl](../exports/Fusion/stl/millisecond-008.333ms-printable-sensor-riser-and-arm.stl) |
| T029 | Millisecond 258.333ms Hall sensor arm - printed | 1 | [millisecond-258.333ms-printable-sensor-riser-and-arm.stl](../exports/Fusion/stl/millisecond-258.333ms-printable-sensor-riser-and-arm.stl) |
| T030 | Millisecond 508.333ms Hall sensor arm - printed | 1 | [millisecond-508.333ms-printable-sensor-riser-and-arm.stl](../exports/Fusion/stl/millisecond-508.333ms-printable-sensor-riser-and-arm.stl) |
| T031 | Millisecond 623 bearing posts and rear stops | 3 | [millisecond-623-bearing-posts-and-rear-stops-01-x3.stl](../exports/Fusion/stl/millisecond-623-bearing-posts-and-rear-stops-01-x3.stl) |
| T032 | Millisecond 758.333ms Hall sensor arm - printed | 1 | [millisecond-758.333ms-printable-sensor-riser-and-arm.stl](../exports/Fusion/stl/millisecond-758.333ms-printable-sensor-riser-and-arm.stl) |
| T033 | Millisecond A - 64T and seconds-input 20T | 2 | [seconds-a-compound-gear-20t-input-and-64t-wheel-x2.stl](../exports/Fusion/stl/seconds-a-compound-gear-20t-input-and-64t-wheel-x2.stl) |
| T034 | Millisecond A offset input brackets with captive nuts | 2 | [millisecond-a-offset-input-brackets-with-captive-nuts-33.8x24.8x14.0mm-x2.stl](../exports/Fusion/stl/millisecond-a-offset-input-brackets-with-captive-nuts-33.8x24.8x14.0mm-x2.stl) |
| T035 | Millisecond B-E through-bolt support posts | 2 | [millisecond-b-e-through-bolt-support-posts-19.8x14.0x14.0mm-x2.stl](../exports/Fusion/stl/millisecond-b-e-through-bolt-support-posts-19.8x14.0x14.0mm-x2.stl) |
| T036 | Millisecond B-E through-bolt support posts | 2 | [millisecond-b-e-through-bolt-support-posts-14.8x14.0x14.0mm-x2.stl](../exports/Fusion/stl/millisecond-b-e-through-bolt-support-posts-14.8x14.0x14.0mm-x2.stl) |
| T037 | Millisecond B-E through-bolt support posts | 4 | [millisecond-b-e-through-bolt-support-posts-14.0x14.0x9.8mm-x4.stl](../exports/Fusion/stl/millisecond-b-e-through-bolt-support-posts-14.0x14.0x9.8mm-x4.stl) |
| T038 | Millisecond D - 48T and 20T compound gear | 2 | [millisecond-48t-and-20t-compound-gear-x2.stl](../exports/Fusion/stl/millisecond-48t-and-20t-compound-gear-x2.stl) |
| T039 | Millisecond E - 20T output compound gear | 2 | [seconds-e-compound-gear-20t-and-20t-x2.stl](../exports/Fusion/stl/seconds-e-compound-gear-20t-and-20t-x2.stl) |
| T040 | Millisecond driven visual idler 50T | 4 | [50t-driven-visual-idler-x4.stl](../exports/Fusion/stl/50t-driven-visual-idler-x4.stl) |
| T041 | Millisecond driven visual idler 60T | 2 | [60t-driven-visual-idler-x2.stl](../exports/Fusion/stl/60t-driven-visual-idler-x2.stl) |
| T042 | Millisecond gear - 240T printed sectors | 1 | [millisecond-magnet-cover-0.3-mm-printed-disk.stl](../exports/Fusion/stl/millisecond-magnet-cover-0.3-mm-printed-disk.stl) |
| T043 | Millisecond gear - 240T printed sectors | 1 | [millisecond-printed-sector-01.stl](../exports/Fusion/stl/millisecond-printed-sector-01.stl) |
| T044 | Millisecond gear - 240T printed sectors | 5 | [millisecond-printed-sector-02-x5.stl](../exports/Fusion/stl/millisecond-printed-sector-02-x5.stl) |
| T045 | Millisecond train sleeves and thrust washers | 2 | [millisecond-train-sleeves-and-thrust-washers-12.8x5.0x5.0mm-x2.stl](../exports/Fusion/stl/millisecond-train-sleeves-and-thrust-washers-12.8x5.0x5.0mm-x2.stl) |
| T046 | Millisecond train sleeves and thrust washers | 2 | [millisecond-train-sleeves-and-thrust-washers-20.4x5.0x5.0mm-x2.stl](../exports/Fusion/stl/millisecond-train-sleeves-and-thrust-washers-20.4x5.0x5.0mm-x2.stl) |
| T047 | Visual idler sleeves and washers | 6 | [idler-printed-sleeve-5.0x5.0x3.2mm-x6.stl](../exports/Fusion/stl/idler-printed-sleeve-5.0x5.0x3.2mm-x6.stl) |
| T048 | Millisecond train sleeves and thrust washers | 6 | [millisecond-train-sleeves-and-thrust-washers-8.2x5.0x5.0mm-x6.stl](../exports/Fusion/stl/millisecond-train-sleeves-and-thrust-washers-8.2x5.0x5.0mm-x6.stl) |
| T049 | Minute 00m30s Hall sensor arm - printed | 1 | [minute-00m30s-printable-sensor-riser-and-arm.stl](../exports/Fusion/stl/minute-00m30s-printable-sensor-riser-and-arm.stl) |
| T050 | Minute 15m30s Hall sensor arm - printed | 1 | [minute-15m30s-printable-sensor-riser-and-arm.stl](../exports/Fusion/stl/minute-15m30s-printable-sensor-riser-and-arm.stl) |
| T051 | Minute 30m30s Hall sensor arm - printed | 1 | [minute-30m30s-printable-sensor-riser-and-arm.stl](../exports/Fusion/stl/minute-30m30s-printable-sensor-riser-and-arm.stl) |
| T052 | Minute 45m30s Hall sensor arm - printed | 1 | [minute-45m30s-printable-sensor-riser-and-arm.stl](../exports/Fusion/stl/minute-45m30s-printable-sensor-riser-and-arm.stl) |
| T053 | Minute bearing 1 - lower inner-race spacer | 1 | [Spacer STL, name-only ID](../exports/Fusion/stl/minute-bearing-1-lower-race-spacer-t053-name-only-x1.stl) |
| T054 | Minute bearing 2 - lower inner-race spacer | 1 | [Spacer STL, name-only ID](../exports/Fusion/stl/minute-bearing-2-lower-race-spacer-t054-name-only-x1.stl) |
| T055 | Minute bearing 3 - lower inner-race spacer | 1 | [Spacer STL, name-only ID](../exports/Fusion/stl/minute-bearing-3-lower-race-spacer-t055-name-only-x1.stl) |
| T056 | Minute drive - 360T internal output gear sector 01 | 1 | [Labeled sector STL](../exports/Fusion/stl/minute-gear-toothed-sector-01-t056-id-x1.stl) |
| T057 | Minute drive - 360T internal output gear sectors 02-08 | 7 | [Labeled sector STL](../exports/Fusion/stl/minute-gear-toothed-sector-02-t057-id-x7.stl) |
| T058 | Minute drive - magnet cover | 1 | [Magnet cover STL, name-only ID](../exports/Fusion/stl/minute-gear-magnet-cover-t058-name-only-x1.stl) |
| T059 | Minute drive A - 20T hour pinion and 90T | 2 | [Labeled A gear STL](../exports/Fusion/stl/minute-train-a-compound-gear-20t-hour-pinion-and-90t-wheel-t059-id-x2.stl) |
| T060 | Minute drive B - 20T and 96T | 2 | [Labeled B gear STL](../exports/Fusion/stl/minute-train-b-compound-gear-20t-and-96t-wheels-t060-id-x2.stl) |
| T061 | Minute drive C - 21T and 20T | 2 | [Labeled C gear STL](../exports/Fusion/stl/minute-train-c-compound-gear-21t-wheel-and-20t-minute-pinion-t061-id-x2.stl) |
| T062 | Minute hand - inward pointer | 1 | [minute-inward-pointer-with-mounting-tab.stl](../exports/Fusion/stl/minute-inward-pointer-with-mounting-tab.stl) |
| T063 | Minute rim bearing 1 - through-bolt support | 1 | [Labeled support post STL](../exports/Fusion/stl/minute-bearing-1-support-post-t063-id-x1.stl) |
| T064 | Minute rim bearing 2 - through-bolt support | 1 | [Labeled support post STL](../exports/Fusion/stl/minute-bearing-2-support-post-t064-id-x1.stl) |
| T065 | Minute rim bearing 3 - through-bolt support | 1 | [Labeled support post STL](../exports/Fusion/stl/minute-bearing-3-support-post-t065-id-x1.stl) |
| T066 | Minute train axle A - M3 sleeve | 2 | [Sleeve STL, name-only ID](../exports/Fusion/stl/minute-train-axle-a-sleeve-name-only-t066-x2.stl) |
| T067 | Minute train axles A and B - shared through-bolt post | 4 | [Shared labeled support post STL](../exports/Fusion/stl/minute-train-axle-ab-shared-support-post-t067-id-x4.stl) |
| T068 | Minute train axle B - M3 sleeve | 2 | [Sleeve STL, name-only ID](../exports/Fusion/stl/minute-train-axle-b-sleeve-name-only-t068-x2.stl) |
| T070 | Minute train axle C - M3 sleeve | 2 | [Sleeve STL, name-only ID](../exports/Fusion/stl/minute-train-axle-c-sleeve-name-only-t070-x2.stl) |
| T071 | Minute train axle C - through-bolt post | 2 | [Labeled support post STL](../exports/Fusion/stl/minute-train-axle-c-support-post-t071-through-hole-id-x2.stl) |
| T072 | Old 28BYJ-48 motor pinion - module 1 20 teeth | 1 historical | [Labeled pinion STL](../exports/Fusion/stl/motor-pinion-module-1-20t-t072-id-x1.stl); not for NEMA 17 |
| T074 | Pico center pedestal, east half | 1 | [H-bar, marked STL](../exports/Fusion/stl/pico-center-pedestal-east-t074-h-bars-x1.stl) |
| T075 | Pico center pedestal, west half | 1 | [H-bar, marked STL](../exports/Fusion/stl/pico-center-pedestal-west-t075-h-bars-x1.stl) |
| T076 | Removable east guide, 20 wires | 1 | [pico-wire-guide-east-20-channel.stl](../exports/Fusion/stl/pico-wire-guide-east-20-channel.stl) |
| T077 | Removable west guide, 20 wires | 1 | [pico-wire-guide-west-20-channel.stl](../exports/Fusion/stl/pico-wire-guide-west-20-channel.stl) |
| T078 | East opposing clamp | 1 | [pico-wire-clamp-east.stl](../exports/Fusion/stl/pico-wire-clamp-east.stl) |
| T079 | West opposing clamp | 1 | [pico-wire-clamp-west.stl](../exports/Fusion/stl/pico-wire-clamp-west.stl) |
| T080 | Pico center - provisional | 1 | [pico-grooved-wire-fan-deck-with-m2-standoffs.stl](../exports/Fusion/stl/pico-grooved-wire-fan-deck-with-m2-standoffs.stl) |
| T081 | Pico wire-fan removable retaining bars | 2 | [pico-wire-fan-removable-retaining-bars-1-x2.stl](../exports/Fusion/stl/pico-wire-fan-removable-retaining-bars-1-x2.stl) |
| T082 | Rear axle 3 mm spacer sleeves for splice relief | 3 | [rear-axle-3-mm-spacer-02-x3.stl](../exports/Fusion/stl/rear-axle-3-mm-spacer-02-x3.stl) |
| T083 | Rear ring base standoffs | 16 | [Refreshed labeled STL](../exports/Fusion/stl/rear-retainer-ring-base-standoff-01-x16.stl) |
| T084 | Rear splice plates - paired straight bars | 6 | [seam-crossing-bar-x-200-y-0-outer-radial-x6.stl](../exports/Fusion/stl/seam-crossing-bar-x-200-y-0-outer-radial-x6.stl) |
| T085 | Rear splice plates - printed X | 5 | [x-shaped-printed-rear-splice-at-seam-x-90-y-0-x5.stl](../exports/Fusion/stl/x-shaped-printed-rear-splice-at-seam-x-90-y-0-x5.stl) |
| T086 | Scale standoffs - four 9.3 mm printed sleeves | 4 | [scale-standoff-sleeve-01-x4.stl](../exports/Fusion/stl/scale-standoff-sleeve-01-x4.stl) |
| T087 | Seconds 00s Hall sensor arm - printed | 1 | [seconds-00s-printable-sensor-riser-and-arm.stl](../exports/Fusion/stl/seconds-00s-printable-sensor-riser-and-arm.stl) |
| T088 | Seconds 15s Hall sensor arm - printed | 1 | [seconds-15s-printable-sensor-riser-and-arm.stl](../exports/Fusion/stl/seconds-15s-printable-sensor-riser-and-arm.stl) |
| T089 | Seconds 30s Hall sensor arm - printed | 1 | [seconds-30s-printable-sensor-riser-and-arm.stl](../exports/Fusion/stl/seconds-30s-printable-sensor-riser-and-arm.stl) |
| T090 | Seconds 45s Hall sensor arm - printed | 1 | [seconds-45s-printable-sensor-riser-and-arm.stl](../exports/Fusion/stl/seconds-45s-printable-sensor-riser-and-arm.stl) |
| T091 | Seconds gear - 300T printed sectors | 1 | [seconds-gear-magnet-cover-0.3-mm-printed-disk.stl](../exports/Fusion/stl/seconds-gear-magnet-cover-0.3-mm-printed-disk.stl) |
| T092 | Seconds gear - 300T printed sectors | 1 | [seconds-gear-printed-sector-01-50-teeth.stl](../exports/Fusion/stl/seconds-gear-printed-sector-01-50-teeth.stl) |
| T093 | Seconds gear - 300T printed sectors | 5 | [seconds-gear-printed-sector-02-50-teeth-x5.stl](../exports/Fusion/stl/seconds-gear-printed-sector-02-50-teeth-x5.stl) |
| T094 | Seconds hand - inward pointer | 1 | [seconds-inward-pointer-with-mounting-tab.stl](../exports/Fusion/stl/seconds-inward-pointer-with-mounting-tab.stl) |
| T095 | Seconds radial bearing posts with rear stops | 3 | [seconds-bearing-post-1-with-rear-axial-stop-x3.stl](../exports/Fusion/stl/seconds-bearing-post-1-with-rear-axial-stop-x3.stl) |
| T096 | Seconds train A - 20T input and 64T wheel | 2 | [seconds-a-compound-gear-20t-input-and-64t-wheel-x2-2.stl](../exports/Fusion/stl/seconds-a-compound-gear-20t-input-and-64t-wheel-x2-2.stl) |
| T097 | Seconds train B - 50T and 20T compound gear | 4 | [seconds-b-compound-gear-50t-and-20t-x4.stl](../exports/Fusion/stl/seconds-b-compound-gear-50t-and-20t-x4.stl) |
| T098 | Seconds train C - 50T and 20T compound gear | 4 | [seconds-c-compound-gear-50t-and-20t-x4.stl](../exports/Fusion/stl/seconds-c-compound-gear-50t-and-20t-x4.stl) |
| T099 | Seconds train D - 50T and 20T compound gear | 2 | [seconds-d-compound-gear-50t-and-20t-x2.stl](../exports/Fusion/stl/seconds-d-compound-gear-50t-and-20t-x2.stl) |
| T100 | Seconds train E - 20T and 20T compound gear | 2 | [seconds-e-compound-gear-20t-and-20t-x2-2.stl](../exports/Fusion/stl/seconds-e-compound-gear-20t-and-20t-x2-2.stl) |
| T101 | Seconds train axle sleeves and thrust washers | 2 | [seconds-a-printed-axle-sleeve-primary-x2.stl](../exports/Fusion/stl/seconds-a-printed-axle-sleeve-primary-x2.stl) |
| T102 | Seconds train axle sleeves and thrust washers | 6 | [seconds-b-printed-axle-sleeve-primary-x6.stl](../exports/Fusion/stl/seconds-b-printed-axle-sleeve-primary-x6.stl) |
| T103 | Seconds train axle sleeves and thrust washers | 2 | [seconds-e-printed-axle-sleeve-primary-x2.stl](../exports/Fusion/stl/seconds-e-printed-axle-sleeve-primary-x2.stl) |
| T104 | Seconds train through-bolt support posts | 2 | [seconds-a-m3-support-post-primary-x2.stl](../exports/Fusion/stl/seconds-a-m3-support-post-primary-x2.stl) |
| T105 | Seconds train through-bolt support posts | 2 | [seconds-b-m3-support-post-primary-x2.stl](../exports/Fusion/stl/seconds-b-m3-support-post-primary-x2.stl) |
| T106 | Seconds train through-bolt support posts | 2 | [seconds-c-m3-support-post-primary-x2.stl](../exports/Fusion/stl/seconds-c-m3-support-post-primary-x2.stl) |
| T107 | Seconds train through-bolt support posts | 4 | [seconds-d-m3-support-post-primary-x4.stl](../exports/Fusion/stl/seconds-d-m3-support-post-primary-x4.stl) |
| T108 | Visual idler through-bolt support posts | 4 | [visual-idler-through-bolt-support-posts-14.0x14.0x9.8mm-x4.stl](../exports/Fusion/stl/visual-idler-through-bolt-support-posts-14.0x14.0x9.8mm-x4.stl) |
| T109 | Hour gear - optional 30-degree repair tooth sector, 35 teeth and two alignment lips | 2 for repair | [Repair sector STL](../exports/Fusion/stl/hour-gear-420t-30-deg-repair-sector-t109-id-x2.stl) |
| T110 | Experimental 20-tooth hour idler gear for 623 bearing | 3 | [Idler gear STL](../exports/Fusion/stl/hour-ring-bearing-idler-20t-t110-id-x3.stl) |
| T111 | Experimental north adjustable hour-idler support | 1 | [North support STL](../exports/Fusion/stl/hour-ring-adjustable-idler-support-north-t111-id-x1.stl) |
| T112 | Experimental west adjustable hour-idler support | 1 | [West support STL](../exports/Fusion/stl/hour-ring-adjustable-idler-support-west-t112-id-x1.stl) |
| T113 | Experimental east adjustable hour-idler support | 1 | [East support STL](../exports/Fusion/stl/hour-ring-adjustable-idler-support-east-t113-id-x1.stl) |

## Purchased hardware and supplies

Identify these by their container or packaging; no engraving of purchased
hardware is represented in the model. Counts and specifications below are
provisional and follow the [hardware BOM](hardware-bom.md). TBD items are not
finalized selections.

| ID | Item | Quantity per clock | Notes |
| --- | --- | ---: | --- |
| H01 | M3 x 8 socket-head screw | 0 | Retired optional bracket anchors |
| H02 | M3 x 10 socket-head screw | 8 | |
| H03 | M3 x 12 socket-head screw | 4 | |
| H04 | M3 x 14 socket-head screw | 41 | Includes 9 experimental hour-idler screws |
| H05 | M3 x 15 socket-head screw | 4 | |
| H06 | M3 x 16 socket-head screw | 0 | Retired motor-wire combs |
| H07 | M3 x 20 socket-head screw | 10 | |
| H08 | M3 x 25 socket-head screw | 10 | |
| H09 | M3 x 30 socket-head screw | 10 | |
| H10 | M3 x 35 socket-head screw | 16 | |
| H11 | M3 x 40 socket-head screw | 26 | |
| H12 | M3 x 45 socket-head screw | 5 | |
| H13 | M3 x 50 socket-head screw | 9 | |
| H14 | M3 x 55 socket-head screw | 5 | |
| H15 | M3 x 60 socket-head screw | 3 | |
| H16 | M3 hex nut | 151 plus 2 provisional | Includes 9 experimental hour-idler nuts; old motor-ear pair depends on the new mount |
| H17 | 7 x 0.5 mm M3 washer | 95 plus 2 provisional | Includes 6 experimental hour-idler mounting washers; old motor-ear pair depends on the new mount |
| H18 | 7 x 1 mm M3 washer | 20 | |
| H19 | 6 x 1 mm M3 washer | 27 | |
| H20 | 5 x 0.5 mm M3 inner-race washer | 24 | Includes 12 experimental hour-idler washers |
| H21 | M3 nylon thrust washer, 7 x 0.95 mm | 32 | Check actual bore and clearance |
| H22 | 608 bearing | 4 | 8 x 22 x 7 mm |
| H23 | 623 bearing | 12 | 3 x 10 x 4 mm; includes 3 experimental hour idlers |
| H24 | NEMA 17 motor | 1 | Verify actual motor dimensions and rating |
| H25 | DRV8825 motor driver and expansion board | 1 set | Verify wiring, supply, current limit and cooling |
| H26 | Raspberry Pi Pico 2 W | 1 | |
| H27 | M2 heat-set insert | 4 | 6 mm long, 3.5 mm OD |
| H28 | M2 Pico mounting screw | 4 | Length and head fit TBD |
| H29 | 6 x 2 mm disc magnet | 4 | Polarity and grade TBD |
| H30 | A3144 Hall-effect switch | 16 | Four per ring |
| H31 | M3 pinion set screw | TBD | Historical concept, not an approved selection |
| H32 | Insulated 22 AWG wire | Length TBD | 1.25 mm insulation OD |
| H33 | Motor leads | Length TBD | New motor cable and routing TBD |
| H34 | Sensor interface, pull-ups, connectors and insulation | TBD | Final circuit not designed |
| H35 | Supplies and power wiring/connectors | TBD | Not yet sized for driver, controller and LEDs |
| H36 | Wall rail screws | 2 locations | Select for wall and load |
| H37 | Wall anchors or structural support | TBD | Select for wall and load |
| H38 | Adhesive | Amount/type TBD | Use only at approved joints; see BOM |
| H39 | WS2812B carrier board | 24 | 9 x 9 mm, 2.6 mm central height |
| H40 | 30 AWG LED link wire | Length TBD | 0.8 mm insulation OD |
| H41 | LED data interface and power protection | TBD | Final electrical design not established |
| H42 | M3 x 6 socket-head screw | 0 | Retired optional motor-ear reference |

The original motor-ear countersunk screw references are not approved
fasteners. Their replacement is unresolved; do not order them as part of H01.
