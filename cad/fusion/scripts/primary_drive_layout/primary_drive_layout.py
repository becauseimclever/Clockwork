from __future__ import annotations

import json

import adsk.core
import adsk.fusion


def run(_context: str) -> None:
    app = adsk.core.Application.get()
    document = app.documents.add(adsk.core.DocumentTypes.FusionDesignDocumentType)
    design = adsk.fusion.Design.cast(document.products.itemByProductType("DesignProductType"))
    if not design:
        raise RuntimeError("The new document does not contain a Fusion design.")

    design.designType = adsk.fusion.DesignTypes.ParametricDesignType
    design.unitsManager.distanceDisplayUnits = adsk.fusion.DistanceUnits.MillimeterDistanceUnits
    root = design.rootComponent
    parameters = design.userParameters
    definitions = (
        ("cw_module", "1.5 mm", "mm", "Provisional gear module; no teeth modeled."),
        ("cw_pinion_teeth", "20", "", "Positive integer motor pinion tooth count."),
        ("cw_ring_teeth", "100", "", "Internal ring tooth count; greater than pinion."),
        ("cw_ring_od", "170 mm", "mm", "Provisional outside boundary, not a tooth profile."),
        ("cw_motor_width", "42 mm", "mm", "Reference square motor body; verify hardware."),
        ("cw_pinion_pd", "cw_module * cw_pinion_teeth", "mm", "Pinion pitch diameter."),
        ("cw_ring_pd", "cw_module * cw_ring_teeth", "mm", "Ring pitch diameter."),
        ("cw_center_distance", "(cw_ring_pd - cw_pinion_pd) / 2", "mm", "Internal mesh shaft spacing."),
        ("cw_reduction", "cw_ring_teeth / cw_pinion_teeth", "", "Motor speed divided by ring speed."),
    )
    for name, expression, units, description in definitions:
        parameter = parameters.add(
            name, adsk.core.ValueInput.createByString(expression), units, description
        )
        if not parameter:
            raise RuntimeError(f"Could not create parameter {name}.")

    sketch = root.sketches.add(root.xYConstructionPlane)
    sketch.name = "Primary drive - 00 top, motor at numeral 12 - NO TEETH"
    origin = sketch.originPoint
    point = adsk.core.Point3D.create
    orientation = adsk.fusion.DimensionOrientations
    constraints = sketch.geometricConstraints
    dimensions = sketch.sketchDimensions
    distance = parameters.itemByName("cw_center_distance").value
    width = parameters.itemByName("cw_motor_width").value

    centerline = sketch.sketchCurves.sketchLines.addByTwoPoints(
        origin, point(0, -distance, 0)
    )
    centerline.isConstruction = True
    constraints.addVertical(centerline)
    dimension = dimensions.addDistanceDimension(
        origin, centerline.endSketchPoint,
        orientation.VerticalDimensionOrientation, point(3, -distance / 2, 0)
    )
    dimension.parameter.expression = "cw_center_distance"

    circles = sketch.sketchCurves.sketchCircles
    for parameter_name, center, construction, label in (
        ("cw_ring_od", origin, False, point(8, 8, 0)),
        ("cw_ring_pd", origin, True, point(-8, 6, 0)),
        ("cw_pinion_pd", centerline.endSketchPoint, True, point(3, -distance, 0)),
    ):
        radius = parameters.itemByName(parameter_name).value / 2
        circle = circles.addByCenterRadius(center.geometry, radius)
        circle.isConstruction = construction
        constraints.addCoincident(circle.centerSketchPoint, center)
        dimension = dimensions.addDiameterDimension(circle, label)
        dimension.parameter.expression = parameter_name

    rectangle = sketch.sketchCurves.sketchLines.addTwoPointRectangle(
        point(-width / 2, -distance - width / 2, 0),
        point(width / 2, -distance + width / 2, 0),
    )
    for edge in rectangle:
        edge.isConstruction = True
    constraints.addHorizontal(rectangle.item(0))
    constraints.addVertical(rectangle.item(1))
    constraints.addHorizontal(rectangle.item(2))
    constraints.addVertical(rectangle.item(3))

    corner = rectangle.item(0).startSketchPoint
    for start, end, direction, expression, label in (
        (rectangle.item(0).startSketchPoint, rectangle.item(0).endSketchPoint,
         orientation.HorizontalDimensionOrientation, "cw_motor_width",
         point(0, -distance - width, 0)),
        (rectangle.item(1).startSketchPoint, rectangle.item(1).endSketchPoint,
         orientation.VerticalDimensionOrientation, "cw_motor_width",
         point(-width, -distance, 0)),
        (origin, corner, orientation.HorizontalDimensionOrientation,
         "cw_motor_width / 2", point(-width / 4, 2, 0)),
        (origin, corner, orientation.VerticalDimensionOrientation,
         "cw_center_distance + cw_motor_width / 2", point(-width * 1.5, -distance / 2, 0)),
    ):
        dimension = dimensions.addDistanceDimension(start, end, direction, label)
        dimension.parameter.expression = expression

    if not sketch.isFullyConstrained:
        raise RuntimeError("The primary-drive layout is not fully constrained.")

    camera = app.activeViewport.camera
    camera.viewOrientation = adsk.core.ViewOrientations.TopViewOrientation
    camera.isFitView = True
    app.activeViewport.camera = camera
    app.activeViewport.refresh()
    print(json.dumps({
        "layout": sketch.name,
        "fully_constrained": sketch.isFullyConstrained,
        "center_distance_mm": distance * 10,
        "reduction": parameters.itemByName("cw_reduction").value,
        "saved": False,
    }))
