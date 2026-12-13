"""PETG clamping and shipping case for one 120 mm family ornament."""

import json
import math
from pathlib import Path


WIDTH = 148.0
Y_MIN, Y_MAX = -70.0, 90.0
FLOOR = 3.0
POCKET_DEPTH = 5.85
LID = 2.4
SCREWS = [(-67, -63), (67, -63), (-67, 82), (67, 82)]
HOLE_RADIUS = 1.7
HEAD_RADIUS = 3.3
NUT_AF = 5.9
NUT_DEPTH = 2.0
DOCUMENT = "Ornament PETG glue clamp and shipping case"
ARCHIVE = "ornament-clamping-shipping-case.f3d"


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
    document.name = DOCUMENT
    root = design.rootComponent
    point = adsk.core.Point3D.create
    value = adsk.core.ValueInput.createByReal
    operation = adsk.fusion.FeatureOperations

    def component(name):
        occurrence = root.occurrences.addNewComponent(adsk.core.Matrix3D.create())
        occurrence.component.name = name
        return occurrence.component

    def sketch(comp, name, z):
        plane = comp.xYConstructionPlane
        if z:
            data = comp.constructionPlanes.createInput()
            data.setByOffset(plane, value(z / 10))
            plane = comp.constructionPlanes.add(data)
        sk = comp.sketches.add(plane)
        sk.name = name
        return sk

    def rectangle(sk, x0, y0, x1, y1):
        sk.sketchCurves.sketchLines.addTwoPointRectangle(
            point(x0 / 10, y0 / 10, 0), point(x1 / 10, y1 / 10, 0)
        )

    def circles(sk, positions, radius):
        for x, y in positions:
            sk.sketchCurves.sketchCircles.addByCenterRadius(
                point(x / 10, y / 10, 0), radius / 10
            )

    def extrude(comp, sk, distance, name, cut=False, taper=0, join=False):
        profiles = adsk.core.ObjectCollection.create()
        for profile in sk.profiles:
            profiles.add(profile)
        if not profiles.count:
            raise RuntimeError(f"No profiles for {name}")
        op = (operation.CutFeatureOperation if cut else
              operation.JoinFeatureOperation if join else operation.NewBodyFeatureOperation)
        inp = comp.features.extrudeFeatures.createInput(profiles, op)
        extent = adsk.fusion.DistanceExtentDefinition.create(value(abs(distance) / 10))
        direction = (
            adsk.fusion.ExtentDirections.PositiveExtentDirection if distance > 0
            else adsk.fusion.ExtentDirections.NegativeExtentDirection
        )
        if not inp.setOneSideExtent(extent, direction, value(taper)):
            raise RuntimeError(f"Could not set extent for {name}")
        feature = comp.features.extrudeFeatures.add(inp)
        if not feature:
            raise RuntimeError(f"Could not create {name}")
        feature.name = name
        sk.isVisible = False
        return feature

    def blank(comp, z, thickness):
        sk = sketch(comp, "Case outline", z)
        rectangle(sk, -WIDTH / 2, Y_MIN, WIDTH / 2, Y_MAX)
        return extrude(comp, sk, thickness, "Case plate").bodies.item(0)

    def label(comp, text, z):
        sk = sketch(comp, f"{text} identifier", z)
        inp = sk.sketchTexts.createInput3(f"'{text}'", value(0.35))
        if not inp.setAsMultiLine(
            point(-1.3, 7.9, 0), point(1.3, 8.8, 0),
            adsk.core.HorizontalAlignments.CenterHorizontalAlignment,
            adsk.core.VerticalAlignments.MiddleVerticalAlignment, 0
        ):
            raise RuntimeError(f"Could not position {text} label")
        text_entity = sk.sketchTexts.add(inp)
        cut = comp.features.extrudeFeatures.createInput(
            text_entity, operation.CutFeatureOperation
        )
        extent = adsk.fusion.DistanceExtentDefinition.create(value(0.03))
        cut.setOneSideExtent(extent, adsk.fusion.ExtentDirections.NegativeExtentDirection)
        feature = comp.features.extrudeFeatures.add(cut)
        if not feature:
            raise RuntimeError(f"Could not engrave {text} label")
        feature.name = f"Engrave {text} identifier"
        sk.isVisible = False

    base = component("OSC01 Ornament cradle - PETG - qty 1")
    base_body = blank(base, 0, FLOOR + POCKET_DEPTH)
    for feature_name, kind in (("Main round recess", "disk"),
                               ("Neck clearance", "neck"),
                               ("Hanging loop clearance", "loop")):
        sk = sketch(base, feature_name, FLOOR)
        if kind == "disk":
            circles(sk, [(0, 0)], 61)
        elif kind == "neck":
            rectangle(sk, -8, 55, 8, 65)
        else:
            circles(sk, [(0, 65)], 7.5)
        extrude(base, sk, POCKET_DEPTH, feature_name, cut=True)
    sk = sketch(base, "M3 through clearance", 0)
    circles(sk, SCREWS, HOLE_RADIUS)
    extrude(base, sk, FLOOR + POCKET_DEPTH, "Cradle bolt holes", cut=True)
    sk = sketch(base, "M3 nut pockets", 0)
    radius = NUT_AF / math.sqrt(3)
    for x, y in SCREWS:
        vertices = [
            point((x + radius * math.cos(i * math.pi / 3)) / 10,
                  (y + radius * math.sin(i * math.pi / 3)) / 10, 0)
            for i in range(6)
        ]
        for a, b in zip(vertices, vertices[1:] + vertices[:1]):
            sk.sketchCurves.sketchLines.addByTwoPoints(a, b)
    extrude(base, sk, NUT_DEPTH, "Underside M3 hex nut recesses", cut=True)
    label(base, "OSC01", FLOOR + POCKET_DEPTH)
    base_body.name = "OSC01 Ornament cradle, shaped cavity - PETG - qty 1"

    lid = component("OSC02 Ornament pressure lid - PETG - qty 1")
    lid_z = FLOOR + POCKET_DEPTH
    lid_body = blank(lid, lid_z, LID)
    sk = sketch(lid, "M3 through clearance", lid_z)
    circles(sk, SCREWS, HOLE_RADIUS)
    extrude(lid, sk, LID, "Lid bolt holes", cut=True)
    sk = sketch(lid, "90 degree countersink mouths", lid_z + LID)
    circles(sk, SCREWS, HEAD_RADIUS)
    extrude(lid, sk, -(HEAD_RADIUS - HOLE_RADIUS),
            "M3 countersunk head seats", cut=True, taper=-math.pi / 4)
    for axis, offsets in (("x", (-40, 0, 40)), ("y", (-35, 0, 35))):
        for offset in offsets:
            sk = sketch(lid, f"Pressure lid {axis} stiffener {offset}", lid_z + LID)
            if axis == "x":
                rectangle(sk, offset - 1.5, -55, offset + 1.5, 75)
            else:
                rectangle(sk, -57, offset - 1.5, 57, offset + 1.5)
            extrude(lid, sk, 3, f"Pressure lid {axis} stiffener {offset}", join=True)
    label(lid, "OSC02", lid_z + LID)
    lid_body.name = "OSC02 Flat clamping and protective lid - PETG - qty 1"

    for body in (base_body, lid_body):
        if not body.isSolid or body.lumps.count != 1:
            raise RuntimeError(f"Invalid solid: {body.name}")
    errors = [
        feature.name for comp in (base, lid) for feature in comp.features
        if feature.healthState != adsk.fusion.FeatureHealthStates.HealthyFeatureHealthState
    ]
    if errors:
        raise RuntimeError(f"Unhealthy features: {errors}")

    for body, filename in (
        (base_body, "osc01-ornament-cradle-x1.stl"),
        (lid_body, "osc02-pressure-lid-x1.stl"),
    ):
        opts = design.exportManager.createSTLExportOptions(body, str(output / filename))
        opts.meshRefinement = adsk.fusion.MeshRefinementSettings.MeshRefinementHigh
        if not design.exportManager.execute(opts):
            raise RuntimeError(f"Could not export {filename}")
    archive = output / ARCHIVE
    pending = output / "ornament-clamping-shipping-case-pending.f3d"
    if not design.exportManager.execute(
        design.exportManager.createFusionArchiveExportOptions(str(pending))
    ):
        raise RuntimeError("Fusion archive export failed")
    if not pending.is_file() or pending.stat().st_size == 0:
        raise RuntimeError("Fusion archive was not written")
    pending.replace(archive)
    app.activeViewport.fit()
    result = {
        "document": document.name,
        "bodies": [body.name for body in (base_body, lid_body)],
        "case_mm": [WIDTH, Y_MAX - Y_MIN, FLOOR + POCKET_DEPTH + LID + 3],
        "nominal_ornament_mm": 6,
        "cavity_mm": POCKET_DEPTH,
        "archive": str(archive),
    }
    print(json.dumps(result))
    return result
