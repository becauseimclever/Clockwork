# Offcut glue-up tray

A PETG jig for edge-gluing squared laser offcuts into new sheets that can be
cut again. It fits the Prusa Core One+ INDX bed (248 x 205 mm). The Fusion model
is a separate document, independent of the clock assembly.

Rebuild it in Fusion by running `run(<this folder>)` from
[`offcut_tray.py`](../../../cad/fusion/scripts/offcut_tray/offcut_tray.py).
The geometry tests are in the same folder
(`python -m unittest test_offcut_tray`).

## Parts

All parts are PETG, quantity 1. Each has its identifier recessed 0.4 mm into its top face.

| ID | Part | Print orientation | File |
| --- | --- | --- | --- |
| OCJ01 | Tray, 240 x 196 x 13 mm | Floor down | [STL](ocj01-tray-petg-x1.stl) |
| OCJ02 | Right pressure bar, serrated, with front lip | As modeled, flat | [STL](ocj02-x-pressure-bar-petg-x1.stl) |
| OCJ03 | Right serrated wedge driver | As modeled, flat | [STL](ocj03-x-wedge-driver-petg-x1.stl) |
| OCJ04 | Back pressure bar, serrated, with front lip | As modeled, flat | [STL](ocj04-y-pressure-bar-petg-x1.stl) |
| OCJ05 | Back serrated wedge driver | As modeled, flat | [STL](ocj05-y-wedge-driver-petg-x1.stl) |
| OCJ06 | Ribbed top caul, 203.6 x 159.6 x 10 mm | Ribs up, so the flat face presses the work | [STL](ocj06-caul-petg-x1.stl) |

Fusion archive: [offcut-glue-up-tray-petg.f3d](offcut-glue-up-tray-petg.f3d). In
the model, the caul is raised 30 mm above the tray so the tray stays visible.

## Key dimensions

- Working area: 202.6 x 158.6 mm with the wedges retracted, closing to
  198.6 x 154.6 mm at full clamp travel.
- Clamp: 1:5 (11.3 degree) serrated folding wedges with 30 mm teeth. A 20 mm push
  moves each pressure bar 4 mm inward. The angle is chosen to be self-locking in
  PETG, so the wedges hold without a latch.
- Pressure-bar lips are 2.5 mm high, below the 3 mm stock, so the caul passes
  over them and bears on the full sheet for both 3 mm and 6 mm stock. Glue one
  thickness per sheet.
- The front-left inside corner is square and has a 3 mm corner relief, so a
  square piece seats fully without catching on glue or dust.
- Six 10 mm push-out holes let you press the finished sheet up from below.
- Sliding clearance between printed parts is 0.3 mm.

## Use

1. Cover the tray floor and the bottom of the caul with packing tape or baking
   paper. PETG resists wood glue but is not glue-proof.
2. Pull both drivers fully out. The first full tooth stops against the wall.
3. Dry-fit squares from the front-left corner. Fill the last row or column with
   a strip cut to width on the laser, so the layout is within 4 mm of the lips.
4. Glue the edges, lay the squares back in, and set the caul on top.
5. Push or tap the OCJ03 head (right side) toward the front, and the OCJ05 head
   (back left) toward the right, until the joints close.
6. Weight or clamp the caul and let the glue cure.
7. To release, pull the drivers back out by their heads, then press the sheet
   out through the floor holes.

The fit of the 0.3 mm clearances and the wedge's holding force are nominal CAD
values. Test them on the first print.
