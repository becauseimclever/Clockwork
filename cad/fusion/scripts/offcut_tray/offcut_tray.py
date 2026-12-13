"""PETG gluing jig for edge-joining squared laser offcuts into new sheets.

Origin is the outer front-left corner of OCJ01, +X right, +Y back, +Z up, mm.
Squares butt into the fixed front-left reference corner. Serrated folding wedges
(OCJ03, OCJ05) push the lipped pressure bars (OCJ02, OCJ04) inward; the OCJ06
caul rides over the bar lips to keep the joints flat.
"""

import json
import math
from pathlib import Path


BED = (248.0, 205.0)              # Prusa Core One+ INDX
LENGTH, WIDTH = 240.0, 196.0      # OCJ01 outer footprint
WALL = 8.0
FLOOR = 3.0
HEIGHT = 10.0                     # walls, bars and drivers above the floor
CLEARANCE = 0.3                   # sliding gap between printed parts
TAPER = 0.2                       # 1:5 wedge, ~11.3 deg, self-locking in PETG
PITCH = 30.0
RISE = TAPER * PITCH
DRIVER_BASE = 4.0
BAR_BASE = 5.0
LIP_WIDTH = 6.0
LIP_HEIGHT = 2.5                  # below 3 mm stock so the caul can bear on it
STROKE = 20.0
TRAVEL = TAPER * STROKE
HEAD = 18.0
PUSH_HOLE = 10.0
CAUL_PLATE = 3.0
CAUL_RIB = (3.0, 7.0)
CAUL_LIFT = 30.0                  # exploded above the tray for review
STOCK = (3.0, 6.0)
LABEL = {"height": 3.0, "depth": 0.4}

X_IN, Y_IN = LENGTH - WALL, WIDTH - WALL
X_RIDGE = X_IN - CLEARANCE - DRIVER_BASE
Y_RIDGE = Y_IN - CLEARANCE - DRIVER_BASE
HALF = CLEARANCE / 2

PARTS = {
    "OCJ01": ("tray", "OCJ01 Offcut glue-up tray - PETG - qty 1", 1),
    "OCJ02": ("x-pressure-bar", "OCJ02 Right pressure bar, serrated - PETG - qty 1", 1),
    "OCJ03": ("x-wedge-driver", "OCJ03 Right serrated wedge driver - PETG - qty 1", 1),
    "OCJ04": ("y-pressure-bar", "OCJ04 Back pressure bar, serrated - PETG - qty 1", 1),
    "OCJ05": ("y-wedge-driver", "OCJ05 Back serrated wedge driver - PETG - qty 1", 1),
    "OCJ06": ("caul", "OCJ06 Ribbed top caul - PETG - qty 1", 1),
}
DOCUMENT = "Offcut glue-up tray - PETG"
ARCHIVE = "offcut-glue-up-tray-petg.f3d"


def interface_x(y):
    """Right-side wedge contact line at rest; falls by RISE across each tooth."""
    return X_RIDGE - TAPER * ((y - WALL) % PITCH)


def interface_y(x):
    """Back-side wedge contact line at rest; rises by RISE across each tooth."""
    return Y_RIDGE - RISE + TAPER * ((x - WALL) % PITCH)


def boundaries(start, stop):
    edge = WALL + (int((start - WALL) // PITCH) + 1) * PITCH
    while edge < stop:
        yield edge
        edge += PITCH


X_BAR_FRONT = X_RIDGE - RISE - HALF - BAR_BASE
X_LIP_FRONT = X_BAR_FRONT - LIP_WIDTH
Y_BAR_FRONT = Y_RIDGE - RISE - HALF - BAR_BASE
Y_LIP_FRONT = Y_BAR_FRONT - LIP_WIDTH
X_BAR_SPAN = (WALL + CLEARANCE, Y_IN - CLEARANCE)
Y_BAR_SPAN = (WALL + CLEARANCE, X_LIP_FRONT - TRAVEL - CLEARANCE)
X_DRIVER_SPAN = (WALL + STROKE + CLEARANCE, WIDTH + STROKE + HEAD)
Y_DRIVER_SPAN = (-STROKE - HEAD, Y_BAR_SPAN[1] - STROKE)
WORK_AT_REST = (X_LIP_FRONT - WALL, Y_LIP_FRONT - WALL)
WORK_CLAMPED = (WORK_AT_REST[0] - TRAVEL, WORK_AT_REST[1] - TRAVEL)
CAUL = (WALL + 0.5, WALL + 0.5, X_BAR_FRONT - TRAVEL - 0.5, Y_BAR_FRONT - TRAVEL - 0.5)


def x_bar():
    y0, y1 = X_BAR_SPAN
    back = [(interface_x(y0) - HALF, y0)]
    for edge in boundaries(y0, y1):
        back += [(X_RIDGE - RISE - HALF, edge), (X_RIDGE - HALF, edge)]
    back.append((interface_x(y1) - HALF, y1))
    return [(X_BAR_FRONT, y0)] + back + [(X_BAR_FRONT, y1)]


def x_driver():
    y0, y_head = X_DRIVER_SPAN[0], WIDTH + STROKE
    back, thin = X_IN - CLEARANCE, X_RIDGE + HALF
    teeth = [(interface_x(y0) + HALF, y0)]
    for edge in boundaries(y0, Y_IN):
        teeth += [(X_RIDGE - RISE + HALF, edge), (thin, edge)]
    teeth.append((X_RIDGE - RISE + HALF, Y_IN))
    return [(back, y0), (back, y_head), (LENGTH, y_head), (LENGTH, X_DRIVER_SPAN[1]),
            (thin, X_DRIVER_SPAN[1]), (thin, Y_IN)] + teeth[::-1]


def y_bar():
    x0, x1 = Y_BAR_SPAN
    back = [(x0, interface_y(x0) - HALF)]
    for edge in boundaries(x0, x1):
        back += [(edge, Y_RIDGE - HALF), (edge, Y_RIDGE - RISE - HALF)]
    back.append((x1, interface_y(x1) - HALF))
    return [(x0, Y_BAR_FRONT)] + back + [(x1, Y_BAR_FRONT)]


def y_driver():
    x1, x_head = Y_DRIVER_SPAN[1], -STROKE
    back, thin = Y_IN - CLEARANCE, Y_RIDGE + HALF
    teeth = [(WALL, Y_RIDGE - RISE + HALF)]
    for edge in boundaries(WALL, x1):
        teeth += [(edge, thin), (edge, Y_RIDGE - RISE + HALF)]
    teeth.append((x1, interface_y(x1) + HALF))
    return [(Y_DRIVER_SPAN[0], thin), (WALL, thin)] + teeth + [
        (x1, back), (x_head, back), (x_head, WIDTH), (Y_DRIVER_SPAN[0], WIDTH)]


def slots():
    """Open-top wall notches the drivers slide through, (x0, y0, x1, y1)."""
    return {
        "x": (X_RIDGE - HALF, Y_IN - 0.01, X_IN + 0.01, WIDTH + 0.01),
        "y": (-0.01, Y_RIDGE - HALF, WALL + 0.01, Y_IN + 0.01),
    }


def push_holes():
    xs = [WALL + WORK_CLAMPED[0] * f for f in (0.25, 0.5, 0.75)]
    ys = [WALL + WORK_CLAMPED[1] * f for f in (0.3, 0.7)]
    return [(x, y) for x in xs for y in ys]


def caul_ribs():
    x0, y0, x1, y1 = CAUL
    width = CAUL_RIB[0]
    ribs = [(x0, y0, x1, y0 + width), (x0, y1 - width, x1, y1),
            (x0, y0, x0 + width, y1), (x1 - width, y0, x1, y1)]
    for i in range(1, 4):
        x = x0 + (x1 - x0) * i / 4
        ribs.append((x - width / 2, y0, x + width / 2, y1))
    for i in range(1, 3):
        y = y0 + (y1 - y0) * i / 3
        ribs.append((x0, y - width / 2, x1, y + width / 2))
    return ribs


def layout():
    return {
        "work_at_rest_mm": [round(v, 2) for v in WORK_AT_REST],
        "work_clamped_mm": [round(v, 2) for v in WORK_CLAMPED],
        "clamp_travel_mm": TRAVEL,
        "wedge_angle_deg": round(math.degrees(math.atan(TAPER)), 2),
        "tray_mm": [LENGTH, WIDTH, FLOOR + HEIGHT],
        "caul_mm": [round(CAUL[2] - CAUL[0], 2), round(CAUL[3] - CAUL[1], 2),
                    CAUL_PLATE + CAUL_RIB[1]],
    }


def run(output_path):
    import adsk.core
    import adsk.fusion

    output = Path(output_path)
    output.mkdir(parents=True, exist_ok=True)
    app = adsk.core.Application.get()
    document = app.documents.add(adsk.core.DocumentTypes.FusionDesignDocumentType)
    design = adsk.fusion.Design.cast(app.activeProduct)
    design.designType = adsk.fusion.DesignTypes.ParametricDesignType
    design.unitsManager.distanceDisplayUnits = adsk.fusion.DistanceUnits.MillimeterDistanceUnits
    root = design.rootComponent
    document.name = DOCUMENT
    point = adsk.core.Point3D.create
    operation = adsk.fusion.FeatureOperations
    planes = {}

    def sketch(name, z):
        if z not in planes:
            plane_input = root.constructionPlanes.createInput()
            plane_input.setByOffset(root.xYConstructionPlane,
                                    adsk.core.ValueInput.createByReal(z / 10))
            planes[z] = root.constructionPlanes.add(plane_input)
            planes[z].name = f"Z {z:g} mm"
            planes[z].isLightBulbOn = False
        result = root.sketches.add(planes[z])
        result.name = name
        return result

    def polygon(target, points):
        lines = target.sketchCurves.sketchLines
        for (x0, y0), (x1, y1) in zip(points, points[1:] + points[:1]):
            lines.addByTwoPoints(point(x0 / 10, y0 / 10, 0), point(x1 / 10, y1 / 10, 0))

    def rectangle(target, x0, y0, x1, y1):
        polygon(target, [(x0, y0), (x1, y0), (x1, y1), (x0, y1)])

    def extrude(target, distance, name, cut=False, join=False, body=None, keep=None):
        collection = adsk.core.ObjectCollection.create()
        for profile in target.profiles:
            centroid = profile.areaProperties().centroid
            if keep is None or keep(centroid.x * 10, centroid.y * 10):
                collection.add(profile)
        if collection.count == 0:
            raise RuntimeError(f"No profiles found for {name}")
        mode = (operation.CutFeatureOperation if cut else
                operation.JoinFeatureOperation if join else operation.NewBodyFeatureOperation)
        feature_input = root.features.extrudeFeatures.createInput(collection, mode)
        feature_input.setDistanceExtent(False, adsk.core.ValueInput.createByReal(distance / 10))
        if body:
            feature_input.participantBodies = [body]
        feature = root.features.extrudeFeatures.add(feature_input)
        feature.name = name
        target.isVisible = False
        return body if (cut or join) else feature.bodies.item(0)

    def label(body, text, x, y, z, vertical=False):
        target = sketch(f"{text} label", z)
        long_half, short_half = LABEL["height"] * 2.4, LABEL["height"] * 0.8
        if vertical:
            corners = (point((x + short_half) / 10, (y - long_half) / 10, 0),
                       point((x - short_half) / 10, (y + long_half) / 10, 0))
        else:
            corners = (point((x - long_half) / 10, (y - short_half) / 10, 0),
                       point((x + long_half) / 10, (y + short_half) / 10, 0))
        text_input = target.sketchTexts.createInput2(text, LABEL["height"] / 10)
        text_input.setAsMultiLine(
            *corners, adsk.core.HorizontalAlignments.CenterHorizontalAlignment,
            adsk.core.VerticalAlignments.MiddleVerticalAlignment, 0)
        if vertical:
            text_input.angle = math.pi / 2
        sketch_text = target.sketchTexts.add(text_input)
        feature_input = root.features.extrudeFeatures.createInput(
            sketch_text, operation.CutFeatureOperation)
        feature_input.setDistanceExtent(
            False, adsk.core.ValueInput.createByReal(-LABEL["depth"] / 10))
        feature_input.participantBodies = [body]
        feature = root.features.extrudeFeatures.add(feature_input)
        feature.name = f"{text} label recess"
        target.isVisible = False

    def prism(name, points, lip=None):
        target = sketch(f"{name} outline", FLOOR)
        polygon(target, points)
        body = extrude(target, HEIGHT, f"{name} body")
        if lip:
            lip_sketch = sketch(f"{name} lip", FLOOR)
            rectangle(lip_sketch, *lip)
            extrude(lip_sketch, LIP_HEIGHT, f"{name} lip", join=True, body=body)
        body.name = PARTS[name][1]
        return body

    top = FLOOR + HEIGHT
    tray_sketch = sketch("OCJ01 footprint", 0)
    rectangle(tray_sketch, 0, 0, LENGTH, WIDTH)
    tray = extrude(tray_sketch, top, "OCJ01 blank")
    pocket = sketch("OCJ01 pocket", top)
    rectangle(pocket, WALL, WALL, X_IN, Y_IN)
    extrude(pocket, -HEIGHT, "OCJ01 pocket", cut=True, body=tray)
    for axis, bounds in slots().items():
        notch = sketch(f"OCJ01 {axis} driver slot", top)
        rectangle(notch, *bounds)
        extrude(notch, -HEIGHT, f"OCJ01 {axis.upper()} driver slot", cut=True, body=tray)
    relief = sketch("OCJ01 reference corner relief", top)
    relief.sketchCurves.sketchCircles.addByCenterRadius(point(WALL / 10, WALL / 10, 0), 0.15)
    extrude(relief, -HEIGHT, "OCJ01 reference corner relief", cut=True, body=tray)
    holes = sketch("OCJ01 push-out holes", FLOOR)
    for x, y in push_holes():
        holes.sketchCurves.sketchCircles.addByCenterRadius(
            point(x / 10, y / 10, 0), PUSH_HOLE / 20)
    extrude(holes, -FLOOR, "OCJ01 push-out holes", cut=True, body=tray)
    tray.name = PARTS["OCJ01"][1]

    x0, x1 = X_BAR_SPAN
    x_bar_body = prism("OCJ02", x_bar(), lip=(X_LIP_FRONT, x0, X_BAR_FRONT + 0.01, x1))
    x_driver_body = prism("OCJ03", x_driver())
    y0, y1 = Y_BAR_SPAN
    y_bar_body = prism("OCJ04", y_bar(), lip=(y0, Y_LIP_FRONT, y1, Y_BAR_FRONT + 0.01))
    y_driver_body = prism("OCJ05", y_driver())

    caul_z = FLOOR + STOCK[0] + CAUL_LIFT
    caul_sketch = sketch("OCJ06 plate", caul_z)
    rectangle(caul_sketch, *CAUL)
    caul = extrude(caul_sketch, CAUL_PLATE, "OCJ06 plate")
    rib_sketch = sketch("OCJ06 ribs", caul_z + CAUL_PLATE)
    for rib in caul_ribs():
        rectangle(rib_sketch, *rib)
    extrude(rib_sketch, CAUL_RIB[1], "OCJ06 ribs", join=True, body=caul,
            keep=lambda x, y: any(r[0] <= x <= r[2] and r[1] <= y <= r[3] for r in caul_ribs()))
    caul.name = PARTS["OCJ06"][1]

    label(tray, "OCJ01", 24, WALL / 2, top)
    label(x_bar_body, "OCJ02", X_BAR_FRONT + BAR_BASE / 2, 100, top, vertical=True)
    label(x_driver_body, "OCJ03", (X_RIDGE + LENGTH) / 2, WIDTH + STROKE + HEAD / 2,
          top, vertical=True)
    label(y_bar_body, "OCJ04", 100, Y_BAR_FRONT + BAR_BASE / 2, top)
    label(y_driver_body, "OCJ05", -STROKE - HEAD / 2, (Y_RIDGE + WIDTH) / 2, top)
    label(caul, "OCJ06", CAUL[0] + (CAUL[2] - CAUL[0]) / 8,
          (CAUL[1] + CAUL[3]) / 2 - 15, caul_z + CAUL_PLATE)

    errors = [f.name for f in root.features
              if f.healthState == adsk.fusion.FeatureHealthStates.ErrorFeatureHealthState]
    if errors:
        raise RuntimeError(f"Fusion feature errors: {errors}")

    bodies = {"OCJ01": tray, "OCJ02": x_bar_body, "OCJ03": x_driver_body,
              "OCJ04": y_bar_body, "OCJ05": y_driver_body, "OCJ06": caul}
    exports = []
    for key, body in bodies.items():
        slug, _, qty = PARTS[key]
        path = output / f"{key.lower()}-{slug}-petg-x{qty}.stl"
        options = design.exportManager.createSTLExportOptions(body, str(path))
        options.meshRefinement = adsk.fusion.MeshRefinementSettings.MeshRefinementHigh
        if not design.exportManager.execute(options) or not path.is_file():
            raise RuntimeError(f"STL export failed for {key}")
        exports.append(path.name)
    archive = output / ARCHIVE
    if not design.exportManager.execute(
            design.exportManager.createFusionArchiveExportOptions(str(archive))):
        raise RuntimeError("Fusion archive export failed.")

    camera = app.activeViewport.camera
    camera.viewOrientation = adsk.core.ViewOrientations.IsoTopRightViewOrientation
    camera.isFitView = True
    camera.isSmoothTransition = False
    app.activeViewport.camera = camera
    result = {
        "bodies": [{
            "name": body.name, "volume_mm3": round(body.volume * 1000, 1),
            "bounds_mm": [[round(getattr(body.boundingBox.minPoint, a) * 10, 2) for a in "xyz"],
                          [round(getattr(body.boundingBox.maxPoint, a) * 10, 2) for a in "xyz"]],
        } for body in bodies.values()],
        "exports": exports,
        "layout": layout(),
    }
    print(json.dumps(result))
    return result
