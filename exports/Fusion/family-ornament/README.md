# Family crossword baubles

Four name versions share the same rear (ORN01) and frame (ORN02); only the
floating insert differs. Each version is in its own Fusion document, separate
from the clock assembly.

- Version 1 (ORN03): JOHN, JAMES, LEXIS, LOUIE and a paw, from
  `signal-2026-12-09-112841.jpeg`.
- Version 2 (ORN04): HANNAH, SAM, ABBY, SUZY, JOSEPH, PAIGE and EMILY, from
  `signal-2026-12-11-114956.jpeg`.
- Version 3 (ORN05): SHIA, AGNES, KATIE, MOLLY, TIGER, PINKY and DIXIE, with
  chicken and paw pictograms.
- Version 4 (ORN06): JOSEPH, SAMUEL, EMILY, HANNAH, ABIGAIL, SUZANNE and
  PAIGE, from `signal-2026-12-11-123313.jpeg`, with ABIGAIL spelled as requested.

## Parts and dimensions

| ID | Part | Material | Quantity |
| --- | --- | --- | --- |
| ORN01 | Solid rear bauble with hanging loop | 3 mm walnut plywood | 1 per ornament (4 for all versions) |
| ORN02 | Separate front bauble frame | 3 mm walnut plywood | 1 per ornament (4 for all versions) |
| ORN03 | Version 1 floating crossword and paw insert, 81 x 64.8 mm | 3 mm walnut plywood | 1 |
| ORN04 | Version 2 floating crossword insert, 64.8 x 89.1 mm | 3 mm walnut plywood | 1 |
| ORN05 | Version 3 floating animal crossword insert, 72.9 x 72.9 mm | 3 mm walnut plywood | 1 |
| ORN06 | Version 4 floating full-name crossword insert, 98.28 x 56.16 mm | 3 mm walnut plywood | 1 |

- Circular bauble: 120 mm diameter; total height including loop: 131 mm.
- Assembled thickness: 6 mm, excluding glue.
- Hanging hole: 5 mm diameter, aligned through both layers.
- Frame: 5 mm radial width; tiles: 8.1 mm square for ORN03-05, 7.02 mm for ORN06.
- ORN03-05 use 8.1 mm tiles (90% of the initial layout). ORN06 is uniformly
  scaled to 78% to fit its wider reference layout. Minimum
  insert-to-frame clearance is approximately 3.13 mm for ORN03 and 4.25 mm for
  ORN04, 13.30 mm for ORN05, and 3.89 mm for ORN06 (at least the requested 2 mm). Each front is
  two independent pieces.
- Names use the installed **Scrabbles** font, including its tile borders and scores.
  The font's duplicate contours were removed to avoid repeated laser passes.
- The paw is engraved in an additional matching tile immediately after LOUIE.
  Version 2 has no paw. ABBY is included as the sketch's connecting word.
- Version 3 has a chicken tile after each of SHIA, AGNES and KATIE, and a paw
  tile after each of MOLLY, TIGER, PINKY and DIXIE.
- ORN06's center is open to the solid rear bauble. A 0.3 mm corner notch
  prevents JOSEPH and HANNAH from meeting at a single point.
- Render only: the inserts have a pale basswood-style appearance, based on Fusion's
  available Pine texture, for contrast against the walnut. Dark engraving is
  retained. The fabrication specification remains 3 mm walnut plywood.
- In the ORN03 and ORN04 Fusion models, engraving is represented by a nominal
  0.15 mm recess, not a prescribed laser depth. ORN05 and ORN06 have no 3D engraving:
  their embedded flat decals are visualizations only. Use their vector DXFs or SVGs for
  actual laser engraving, and test the settings on the plywood.

```text
        L O U I E [paw]
        E
        X
        I
J A M E S
O
H
N
```

```text
            S
    H A N N A H
J     B     M
O     B
S U Z Y
E
P A I G E
H       M
        I
        L
        Y
```

```text
             K
             A
     T       T               M
 D   I   X   I   E  [p]      O
 A   G   N   E   S  [c]      L
     E      [c]  H           L
     R       P   I   N   K   Y  [p]
    [p]          A          [p]
                [c]
```

In the diagram `[c]` is a chicken tile and `[p]` a paw tile; follow the names
across or down to their final symbol.

## Laser files

Version 4 reference layout:

```text
  J O S E P H
      A       H
      M       A
    S U Z A N N E       P
      E       N         A
E M I L Y     A B I G A I L
              H         G
                        E
```

**Red = line cut; black = filled engraving.**

- `orn03-insert-cut-and-engrave-x1.dxf`, `orn04-insert-cut-and-engrave-x1.dxf`
  `orn05-insert-cut-and-engrave-x1.dxf` and `orn06-insert-cut-and-engrave-x1.dxf`:
  each insert's cut and engraving in one aligned DXF. Layer `CUT` (ACI 1, red)
  holds the insert perimeter; layer `ENGRAVE` (ACI 7, black/white) holds closed
  outlines for filled engraving, not through-cutting or an outline-only pass.
  Entities also carry the matching explicit colors.
- `orn03-insert-cut-and-engrave-x1.svg`, `orn04-insert-cut-and-engrave-x1.svg`
  `orn05-insert-cut-and-engrave-x1.svg` and `orn06-insert-cut-and-engrave-x1.svg`:
  the same layouts as SVG.
- `orn01-rear-cut-x1.dxf` / `.svg`: rear cuts only.
- `orn02-front-cut-x1.dxf` (frame only, legacy name) and `orn02-frame-cut-x1.svg`:
  frame cuts only.
- `orn02-frame-with-orn03-assembly-preview.svg` and
  `orn02-frame-with-orn04-assembly-preview.svg`, and
  `orn02-frame-with-orn05-assembly-preview.svg`, and
  `orn02-frame-with-orn06-assembly-preview.svg`: assembled-position glue/check
  references. Do not cut them in addition to the individual part files.
- `family-crossword-ornament-120mm-walnut.f3d` (version 1) and
  `hannah-crossword-ornament-120mm-walnut.f3d` (version 2), and
  `shia-family-crossword-ornament-120mm-walnut.f3d` (version 3), and
  `joseph-full-name-crossword-ornament-120mm-walnut.f3d` (version 4): native Fusion
  archives with three solid bodies. Versions 1 and 2 have shallow engraving;
  versions 3 and 4 use flat, embedded engraving-preview decals instead.

All vectors are in millimeters at 1:1, without kerf compensation. SVG canvases
are 120 x 131 mm. DXFs share the same origin; do not independently center the
engraving and front-cut drawings. Check scale after import. Engrave the front
first, cut internal openings next, and cut its perimeter last. Use settings
tested for the actual plywood and laser; small tile scores may need testing.
Glue ORN02 to ORN01 with their perimeters and hanging holes aligned. Glue ORN03
or ORN04, ORN05 or ORN06 directly onto ORN01 in the centered layout shown in the matching
assembly preview; the insert does not touch the frame.

## Reproduction and change record

Generator: [family_ornament.py](../../../cad/fusion/scripts/family_ornament/family_ornament.py).
Local preparation requires the installed `fontTools` and `ezdxf` packages and
the user's installed `Scrabbles.ttf`; the font binary is not distributed.
Versions 3 and 4 also use Pillow to generate a temporary decal PNG beside their payload.

1. Run the generator with `--font <font-file> --variant john|hannah|shia|joseph
   --payload <temporary-json-file>` using the local Python environment.
2. In Fusion Python, load the generator using `runpy.run_path` with a
   non-`__main__` run name, and call its `run(payload_path, output_path)` function.
   This creates a new document and exports its F3D archive and an intermediate
   insert cut DXF; the `john` variant also exports the shared ORN01/ORN02 DXFs.
   The engraving for versions 1 and 2 may take Fusion several minutes, during
   which Windows may report Fusion as not responding. Versions 3 and 4 use the
   generated PNG as a flat embedded decal instead of 3D engraving.
3. Locally run the generator with `--finish --output <this-directory>
   --payload <same-json-file>` to create the layered insert DXF and SVGs; this
   removes the intermediate insert cut DXF.

### Revision: 2026-12-10 23:40 -06:00

Separated the former ORN02 frame/crossword into ORN02 (unchanged frame) and
ORN03 (90%-scale crossword/paw insert). Removed the four connecting bridges
and scaled all lettering and paw engraving with the insert. ORN01 is unchanged.
Replaced the native archive and affected vectors; removed superseded full-size
front engraving files. No clock objects or FreeCAD reference objects were
changed; no clock synchronization is required.

### Render appearance: 2026-12-10 23:47 -06:00

Applied the pale basswood-style visualization to ORN03 only. ORN01 and ORN02
retain walnut. No geometry, laser vectors, or fabrication materials changed.

### Revision: 2026-12-11 12:10 -06:00

Added version 2 with new insert ORN04 (HANNAH, SAM, ABBY, SUZY, JOSEPH,
PAIGE, EMILY; no paw) in a new Fusion document/archive, sharing unchanged
ORN01/ORN02. Combined each insert's cut and engraving into one layered DXF
(`CUT`, `ENGRAVE`). The ORN03 engraving was regenerated and matched the
previous export exactly. Removed superseded `orn03-insert-cut-x1.dxf`,
`orn03-insert-engrave-x1.dxf/.svg` and `orn02-front-cut-and-engrave-x1.svg`
(renamed as the ORN03 assembly preview). No clock or FreeCAD objects changed.

### Revision: 2026-12-11 13:08 -06:00

Added version 3, ORN05, with SHIA, AGNES, KATIE, MOLLY, TIGER, PINKY and
DIXIE, three chicken tiles and four paw tiles. It shares ORN01/ORN02, and has
its own layered insert DXF, SVGs and Fusion archive. At the user's request the
Fusion engraving is a flat, embedded visualization rather than a 3D recess;
the laser files retain all vector engraving. No clock or FreeCAD objects changed.

### Revision: 2026-12-11 13:31 -06:00

Preserved the ORN05 archive and added ORN06 as a separate Fusion document and
archive, with the confirmed full-name reference layout and no animal symbols.
Reduced its tiles to 7.02 mm to maintain 2.82 mm clearance from the shared frame.
Exported the aligned CUT/ENGRAVE DXF and SVGs. Fusion uses an embedded flat
engraving preview; all fabrication lettering remains in the vector files.
No clock or FreeCAD objects changed.

### Revision: 2026-12-11 13:33 -06:00

Corrected ORN06's enclosed empty region to be a through-opening instead of
solid material. Re-exported its Fusion archive, layered DXF and SVGs; cut the
inner loop before the perimeter. The insert remains one connected piece.
ORN01 and ORN02 are unchanged; no clock or FreeCAD objects need synchronization.

### Revision: 2026-12-11 13:42 -06:00

Shifted HANNAH down one tile so SUZANNE crosses its first N; shifted ABIGAIL
and PAIGE down to preserve their intersections. A 0.3 mm notch on JOSEPH's
final H avoids a point contact with HANNAH's first H. The center remains open,
but is no longer an enclosed cutout. Replaced the ORN06 archive and laser
vectors; ORN01 and ORN02 remain unchanged. No clock or FreeCAD synchronization
is required.
