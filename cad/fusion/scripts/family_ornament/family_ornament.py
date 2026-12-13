"""Build two-layer family crossword ornaments; local steps use fontTools/ezdxf."""

import argparse
import json
import math
from pathlib import Path


PITCH = 9.0
INSERT_SCALE = 0.9
VARIANTS = {
    "john": {
        "words": (
            ("LOUIE", 4, 0, 1, 0),
            ("LEXIS", 4, 0, 0, 1),
            ("JAMES", 0, 4, 1, 0),
            ("JOHN", 0, 4, 0, 1),
        ),
        "extras": {(9, 0): "PAW"},
        "insert": "orn03-insert",
        "body": "ORN03 Floating family crossword and paw insert - 3 mm walnut - qty 1",
        "document": "Family crossword ornament - 120 mm - 2 x 3 mm walnut",
        "archive": "family-crossword-ornament-120mm-walnut.f3d",
    },
    "hannah": {
        "words": (
            ("HANNAH", 2, 1, 1, 0),
            ("SAM", 6, 0, 0, 1),
            ("ABBY", 3, 1, 0, 1),
            ("SUZY", 0, 4, 1, 0),
            ("JOSEPH", 0, 2, 0, 1),
            ("PAIGE", 0, 6, 1, 0),
            ("EMILY", 4, 6, 0, 1),
        ),
        "extras": {},
        "insert": "orn04-insert",
        "body": "ORN04 Floating Hannah, Sam, Abby, Suzy, Joseph, Paige and Emily "
                "crossword insert - 3 mm walnut - qty 1",
        "document": "Hannah crossword ornament - 120 mm - 2 x 3 mm walnut",
        "archive": "hannah-crossword-ornament-120mm-walnut.f3d",
    },
    "shia": {
        "flat_preview": True,
        "words": (
            ("PINKY", 0, 0, 1, 0),
            ("SHIA", 1, -2, 0, 1),
            ("MOLLY", 4, -4, 0, 1),
            ("AGNES", -3, -2, 1, 0),
            ("TIGER", -2, -4, 0, 1),
            ("DIXIE", -3, -3, 1, 0),
            ("KATIE", 0, -6, 0, 1),
        ),
        "extras": {
            (5, 0): "PAW",
            (1, 2): "CHICKEN",
            (4, 1): "PAW",
            (2, -2): "CHICKEN",
            (-2, 1): "PAW",
            (2, -3): "PAW",
            (0, -1): "CHICKEN",
        },
        "insert": "orn05-insert",
        "body": "ORN05 Shia Agnes Katie Molly Tiger Pinky Dixie animal crossword "
                "insert - 3 mm walnut - qty 1",
        "document": "Shia family animal crossword ornament - 120 mm",
        "archive": "shia-family-crossword-ornament-120mm-walnut.f3d",
    },
    "joseph": {
        "words": (
            ("JOSEPH", 0, 0, 1, 0),
            ("SAMUEL", 2, 0, 0, 1),
            ("SUZANNE", 1, 3, 1, 0),
            ("HANNAH", 6, 1, 0, 1),
            ("EMILY", -1, 5, 1, 0),
            ("ABIGAIL", 6, 5, 1, 0),
            ("PAIGE", 11, 3, 0, 1),
        ),
        "extras": {},
        "scale": 0.78,
        "corner_clearance": ((5, 0), 0.3),
        "flat_preview": True,
        "insert": "orn06-insert",
        "body": "ORN06 Joseph Samuel Emily Hannah Abigail Suzanne Paige crossword "
                "insert - 3 mm walnut - qty 1",
        "document": "Joseph full-name crossword ornament - 120 mm",
        "archive": "joseph-full-name-crossword-ornament-120mm-walnut.f3d",
    },
}


def cells(variant):
    result = {}
    for word, column, row, dx, dy in VARIANTS[variant]["words"]:
        for index, letter in enumerate(word):
            key = (column + index * dx, row + index * dy)
            if key in result and result[key] != letter:
                raise ValueError(f"Conflicting crossword intersection at {key}")
            result[key] = letter
    for key, symbol in VARIANTS[variant]["extras"].items():
        if key in result:
            raise ValueError(f"Symbol overlaps a name at {key}")
        result[key] = symbol
    for column in range(min(c for c, _ in result) - 1, max(c for c, _ in result) + 1):
        for row in range(min(r for _, r in result) - 1, max(r for _, r in result) + 1):
            # Diagonal-only contact would pinch the connected insert at one vertex.
            tl, tr = (column, row) in result, (column + 1, row) in result
            bl, br = (column, row + 1) in result, (column + 1, row + 1) in result
            relief = VARIANTS[variant].get("corner_clearance")
            relieved = relief and (column, row) == relief[0] and tl and br
            if not relieved and ((tl and br and not tr and not bl) or (
                tr and bl and not tl and not br
            )):
                raise ValueError(f"Diagonal-only tile contact near {(column, row)}")
    return result


def center(layout, column, row):
    columns = [key[0] for key in layout]
    rows = [key[1] for key in layout]
    return (
        (column - (min(columns) + max(columns)) / 2) * PITCH,
        ((min(rows) + max(rows)) / 2 - row) * PITCH,
    )


def tile_profile(profiles, tile_count, scale, corner_clearance=0):
    expected_area = tile_count * (PITCH * scale / 10) ** 2
    expected_area -= (corner_clearance / 10) ** 2 / 2
    matches = [
        profile for profile in profiles
        if math.isclose(profile.areaProperties().area, expected_area, rel_tol=1e-8)
    ]
    if len(matches) != 1:
        raise RuntimeError("Could not identify the connected crossword tile profile.")
    return matches[0]


def inside(point, polygon):
    x, y = point
    result = False
    for a, b in zip(polygon, polygon[1:] + polygon[:1]):
        if (a[1] > y) != (b[1] > y):
            crossing = a[0] + (y - a[1]) * (b[0] - a[0]) / (b[1] - a[1])
            if x < crossing:
                result = not result
    return result


def prepare(font_path, variant, payload_path):
    from fontTools.pens.basePen import BasePen
    from fontTools.ttLib import TTFont
    import ezdxf

    font = TTFont(font_path)
    if font["name"].getDebugName(1) != "Scrabbles":
        raise ValueError("The specified font must be Scrabbles.")
    glyphs = font.getGlyphSet()

    class OutlinePen(BasePen):
        def __init__(self):
            super().__init__(glyphs)
            self.contours = []
            self.current = []

        def _moveTo(self, point):
            self.current = [point]

        def _lineTo(self, point):
            self.current.append(point)

        def _qCurveToOne(self, control, end):
            start = self.current[-1]
            deviation = math.dist(control, (
                (start[0] + end[0]) / 2, (start[1] + end[1]) / 2
            ))
            steps = max(2, math.ceil(math.sqrt(deviation * 0.02 / 0.01)))
            for index in range(1, steps + 1):
                t = index / steps
                self.current.append(tuple(
                    (1 - t) ** 2 * start[axis]
                    + 2 * (1 - t) * t * control[axis]
                    + t * t * end[axis]
                    for axis in (0, 1)
                ))

        def _closePath(self):
            if self.current[-1] == self.current[0]:
                self.current.pop()
            contour = []
            for point in self.current:
                if not contour or math.dist(point, contour[-1]) > 1e-7:
                    contour.append(point)
            if contour not in self.contours:
                self.contours.append(contour)

    layout = cells(variant)
    scale = VARIANTS[variant].get("scale", INSERT_SCALE)
    outlines = []
    groups = []
    for (column, row), letter in layout.items():
        cx, cy = center(layout, column, row)
        if letter in ("PAW", "CHICKEN"):
            # Use the same border as the real font, without its letter/score.
            pen = OutlinePen()
            glyphs[font.getBestCmap()[ord("L")]].draw(pen)
            contours = pen.contours[:2]
        else:
            pen = OutlinePen()
            glyphs[font.getBestCmap()[ord(letter)]].draw(pen)
            contours = pen.contours
        transformed = [
            [[cx + (x - 222) * 8 / 404, cy + (y - 200) * 8 / 404]
             for x, y in contour]
            for contour in contours
        ]
        if letter == "PAW":
            for ox, oy, rx, ry in (
                (-2.0, 1.1, 0.65, 0.95),
                (-0.75, 2.0, 0.65, 0.9),
                (0.75, 2.0, 0.65, 0.9),
                (2.0, 1.1, 0.65, 0.95),
            ):
                transformed.append([
                    [cx + ox + rx * math.cos(t * math.tau / 32),
                     cy + oy + ry * math.sin(t * math.tau / 32)]
                    for t in range(32)
                ])
            transformed.append([
                [cx + x, cy + y] for x, y in (
                    (-1.9, -1.6), (-1.8, -0.9), (-1.25, -0.1),
                    (-0.65, 0.5), (0, 0.7), (0.65, 0.5), (1.25, -0.1),
                    (1.8, -0.9), (1.9, -1.6), (1.5, -2.0),
                    (0.75, -1.95), (0, -1.65), (-0.75, -1.95), (-1.5, -2.0),
                )
            ])
        elif letter == "CHICKEN":
            # Side-view hen silhouette, with a comb, beak, tail, legs and eye.
            transformed.append([
                [cx + x, cy + y] for x, y in (
                    (-2.6, 0.6), (-2.1, 0.0), (-1.9, -0.8), (-1.3, -1.3),
                    (-0.8, -1.45), (-0.8, -2.0), (-1.2, -2.0), (-1.2, -2.25),
                    (-0.2, -2.25), (-0.2, -2.0), (-0.55, -2.0), (-0.55, -1.5),
                    (0.35, -1.5), (0.35, -2.0), (0.0, -2.0), (0.0, -2.25),
                    (1.0, -2.25), (1.0, -2.0), (0.65, -2.0), (0.65, -1.4),
                    (1.3, -1.1), (1.65, -0.5), (1.65, 0.05), (2.5, 0.4),
                    (1.65, 0.75), (1.5, 1.3), (1.2, 1.6), (1.25, 2.15),
                    (0.9, 1.95), (0.65, 2.35), (0.4, 2.0), (0.1, 2.15),
                    (0.1, 1.6), (-0.2, 1.25), (-0.35, 0.8), (-1.1, 0.5),
                    (-1.8, 0.65), (-2.5, 1.25),
                )
            ])
            transformed.append([
                [cx + 1.12 + 0.18 * math.cos(t * math.tau / 16),
                 cy + 0.9 + 0.18 * math.sin(t * math.tau / 16)]
                for t in range(16)
            ])
        transformed = [
            [[x * scale, y * scale] for x, y in contour]
            for contour in transformed
        ]
        groups.append(transformed)
        for contour in transformed:
            depth = sum(
                inside(contour[0], other)
                for other in transformed if other is not contour
            )
            outlines.append({"points": contour, "engrave": depth % 2 == 0})

    payload_path.write_text(
        json.dumps({"variant": variant, "outlines": outlines, "groups": groups}),
        encoding="utf-8",
    )
    if VARIANTS[variant].get("flat_preview", False):
        from PIL import Image, ImageChops, ImageDraw

        mask = Image.new("1", (1200, 1200))
        for group in groups:
            for contour in group:
                shape = Image.new("1", mask.size)
                ImageDraw.Draw(shape).polygon(
                    [(600 + x * 10, 600 - y * 10) for x, y in contour], fill=1
                )
                mask = ImageChops.logical_xor(mask, shape)
        image = Image.new("RGBA", mask.size, (0, 0, 0, 0))
        image.putalpha(mask.convert("L"))
        image.save(payload_path.with_suffix(".png"))
    print(json.dumps({
        "variant": variant, "tiles": len(layout), "contours": len(outlines),
        "segments": sum(len(outline["points"]) for outline in outlines),
        "font": font["name"].getDebugName(1),
    }))


def finish_exports(output, payload_path):
    import ezdxf

    payload = json.loads(Path(payload_path).read_text(encoding="utf-8"))
    insert = VARIANTS[payload["variant"]]["insert"]
    part = insert.split("-")[0].upper()

    def read_cut(filename):
        drawing = ezdxf.readfile(output / filename)
        if drawing.units != 4 or drawing.audit().errors:
            raise RuntimeError(f"Invalid millimeter cut drawing: {filename}")
        shapes = []
        for entity in drawing.modelspace():
            if entity.dxftype() == "CIRCLE":
                shapes.append(("CIRCLE", tuple(entity.dxf.center)[:2], entity.dxf.radius))
            elif entity.dxftype() == "LWPOLYLINE" and entity.closed:
                shapes.append(("LWPOLYLINE", [tuple(v) for v in entity.get_points("xyb")]))
            else:
                raise RuntimeError(f"Unexpected cut entity: {entity.dxftype()}")
        return shapes

    def svg_cut(shapes):
        result = []
        for shape in shapes:
            if shape[0] == "CIRCLE":
                (x, y), radius = shape[1], shape[2]
                data = (
                    f"M {x + radius},{-y} "
                    f"A {radius},{radius} 0 1 0 {x - radius},{-y} "
                    f"A {radius},{radius} 0 1 0 {x + radius},{-y} Z"
                )
            else:
                vertices = shape[1]
                data = f"M {vertices[0][0]},{-vertices[0][1]}"
                for a, b in zip(vertices, vertices[1:] + vertices[:1]):
                    bulge = a[2]
                    if abs(bulge) < 1e-12:
                        data += f" L {b[0]},{-b[1]}"
                    else:
                        angle = abs(4 * math.atan(bulge))
                        radius = math.dist(a[:2], b[:2]) / (2 * math.sin(angle / 2))
                        data += (
                            f" A {radius},{radius} 0 {int(angle > math.pi)} "
                            f"{int(bulge < 0)} {b[0]},{-b[1]}"
                        )
                data += " Z"
            result.append(f'<path d="{data}"/>')
        return "".join(result)

    intermediate = output / f"{insert}-cut-x1.dxf"
    insert_cut = read_cut(intermediate.name)
    drawing = ezdxf.new("R2010")
    drawing.units = 4
    drawing.layers.new("CUT", dxfattribs={"color": 1})
    drawing.layers.new("ENGRAVE", dxfattribs={"color": 7})
    space = drawing.modelspace()
    for shape in insert_cut:
        # Explicit colors help laser software that ignores DXF layers.
        attributes = {"layer": "CUT", "color": 1}
        if shape[0] == "CIRCLE":
            space.add_circle(shape[1], shape[2], dxfattribs=attributes)
        else:
            space.add_lwpolyline(shape[1], format="xyb", close=True, dxfattribs=attributes)
    for outline in payload["outlines"]:
        space.add_lwpolyline(
            outline["points"], close=True, dxfattribs={"layer": "ENGRAVE", "color": 7}
        )
    combined = output / f"{insert}-cut-and-engrave-x1.dxf"
    drawing.saveas(combined)
    check = ezdxf.readfile(combined)
    counts = {}
    for entity in check.modelspace():
        counts[entity.dxf.layer] = counts.get(entity.dxf.layer, 0) + 1
    if check.audit().errors or counts != {
        "CUT": len(insert_cut), "ENGRAVE": len(payload["outlines"])
    }:
        raise RuntimeError(f"Combined DXF verification failed: {counts}")

    header = (
        '<svg xmlns="http://www.w3.org/2000/svg" width="120mm" height="131mm" '
        'viewBox="-60 -71 120 131">'
    )
    cut_style = 'fill="none" stroke="#ff0000" stroke-width="0.05"'
    rear = svg_cut(read_cut("orn01-rear-cut-x1.dxf"))
    front = svg_cut(read_cut("orn02-front-cut-x1.dxf"))
    insert_svg = svg_cut(insert_cut)
    fills = "".join(
        '<path d="' + " ".join(
            "M " + " L ".join(f"{x:.5f},{-y:.5f}" for x, y in contour) + " Z"
            for contour in contours
        ) + '" fill-rule="evenodd"/>'
        for contours in payload["groups"]
    )
    (output / "orn01-rear-cut-x1.svg").write_text(
        header + f'<g id="CUT" {cut_style}>{rear}</g></svg>', encoding="utf-8"
    )
    (output / "orn02-frame-cut-x1.svg").write_text(
        header + f'<g id="CUT" {cut_style}>{front}</g></svg>', encoding="utf-8"
    )
    (output / f"orn02-frame-with-{part.lower()}-assembly-preview.svg").write_text(
        header + f'<g id="ENGRAVE" fill="#000000">{fills}</g>'
        f'<g id="CUT" {cut_style}>{front}{insert_svg}</g></svg>', encoding="utf-8"
    )
    (output / f"{insert}-cut-and-engrave-x1.svg").write_text(
        header + f'<g id="ENGRAVE" fill="#000000">{fills}</g>'
        f'<g id="CUT" {cut_style}>{insert_svg}</g></svg>', encoding="utf-8"
    )
    intermediate.unlink()
    print(json.dumps({"combined_dxf": str(combined), "layers": counts}))


def run(payload_path, output_path):
    import adsk.core
    import adsk.fusion

    output = Path(output_path)
    payload = json.loads(Path(payload_path).read_text(encoding="utf-8"))
    config = VARIANTS[payload["variant"]]
    scale = config.get("scale", INSERT_SCALE)
    layout = cells(payload["variant"])
    outlines = payload["outlines"]
    app = adsk.core.Application.get()
    document = app.documents.add(adsk.core.DocumentTypes.FusionDesignDocumentType)
    design = adsk.fusion.Design.cast(app.activeProduct)
    design.designType = adsk.fusion.DesignTypes.ParametricDesignType
    design.unitsManager.distanceDisplayUnits = adsk.fusion.DistanceUnits.MillimeterDistanceUnits
    root = design.rootComponent
    document.name = config["document"]
    point = adsk.core.Point3D.create
    operation = adsk.fusion.FeatureOperations

    def sketch(name, z=0):
        plane = root.xYConstructionPlane
        if z:
            plane_input = root.constructionPlanes.createInput()
            plane_input.setByOffset(plane, adsk.core.ValueInput.createByReal(z / 10))
            plane = root.constructionPlanes.add(plane_input)
        result = root.sketches.add(plane)
        result.name = name
        return result

    def rectangle(target, x0, y0, x1, y1):
        target.sketchCurves.sketchLines.addTwoPointRectangle(
            point(x0 / 10, y0 / 10, 0), point(x1 / 10, y1 / 10, 0)
        )

    def extrude(target, distance, name, profiles=None, cut=False, body=None):
        collection = adsk.core.ObjectCollection.create()
        for profile in profiles if profiles is not None else list(target.profiles):
            collection.add(profile)
        if collection.count == 0:
            raise RuntimeError(f"No profiles found for {name}")
        feature_input = root.features.extrudeFeatures.createInput(
            collection, operation.CutFeatureOperation if cut else operation.NewBodyFeatureOperation
        )
        feature_input.setDistanceExtent(
            False, adsk.core.ValueInput.createByReal(distance / 10)
        )
        if body:
            feature_input.participantBodies = [body]
        result = root.features.extrudeFeatures.add(feature_input)
        result.name = name
        target.isVisible = False
        return result.bodies.item(0)

    def disk(name, x, y, radius, z):
        target = sketch(name, z)
        target.sketchCurves.sketchCircles.addByCenterRadius(
            point(x / 10, y / 10, 0), radius / 10
        )
        return extrude(target, 3, name)

    def box(name, bounds, z):
        target = sketch(name, z)
        rectangle(target, *bounds)
        return extrude(target, 3, name)

    def join(target, tools, name):
        collection = adsk.core.ObjectCollection.create()
        for tool in tools:
            collection.add(tool)
        combine_input = root.features.combineFeatures.createInput(target, collection)
        combine_input.operation = operation.JoinFeatureOperation
        feature = root.features.combineFeatures.add(combine_input)
        feature.name = name
        return feature.bodies.item(0)

    def blank(z, front):
        target = sketch("Front frame annulus" if front else "Rear circular backer", z)
        circles = target.sketchCurves.sketchCircles
        circles.addByCenterRadius(point(0, 0, 0), 6)
        if front:
            circles.addByCenterRadius(point(0, 0, 0), 5.5)
        profiles = [
            profile for profile in target.profiles if profile.profileLoops.count == 2
        ] if front else None
        body = extrude(target, 3, "5 mm frame" if front else "3 mm walnut backer", profiles)
        body = join(body, [
            box("Bauble cap and loop neck", (-7, 57, 7, 65), z),
            disk("Hanging loop outside", 0, 65, 6, z),
        ], "Unite bauble neck and hanging loop")
        hole = sketch("5 mm hanging hole", z)
        hole.sketchCurves.sketchCircles.addByCenterRadius(point(0, 6.5, 0), 0.25)
        extrude(hole, 3, "Cut 5 mm hanging hole", cut=True, body=body)
        return body

    rear = blank(0, False)
    rear.name = "ORN01 Rear bauble and hanging loop - 3 mm walnut - qty 1"
    front = blank(3, True)
    lattice = sketch("Crossword tile silhouette", 3)
    lattice.isComputeDeferred = True
    for column, row in layout:
        cx, cy = center(layout, column, row)
        relief = config.get("corner_clearance")
        relief_points = []
        corner = (cx + 4.5, cy - 4.5)
        for neighbor, a, b in (
            ((column - 1, row), (cx - 4.5, cy - 4.5), (cx - 4.5, cy + 4.5)),
            ((column + 1, row), (cx + 4.5, cy + 4.5), (cx + 4.5, cy - 4.5)),
            ((column, row - 1), (cx - 4.5, cy + 4.5), (cx + 4.5, cy + 4.5)),
            ((column, row + 1), (cx + 4.5, cy - 4.5), (cx - 4.5, cy - 4.5)),
        ):
            if neighbor not in layout:
                if relief and (column, row) == relief[0]:
                    if a == corner or b == corner:
                        endpoint, other = (a, b) if a == corner else (b, a)
                        distance = math.dist(endpoint, other)
                        clipped = tuple(
                            endpoint[i] + (other[i] - endpoint[i])
                            * relief[1] / scale / distance for i in (0, 1)
                        )
                        if a == corner:
                            a = clipped
                        else:
                            b = clipped
                        relief_points.append(clipped)
                lattice.sketchCurves.sketchLines.addByTwoPoints(
                    point(a[0] * scale / 10, a[1] * scale / 10, 0),
                    point(b[0] * scale / 10, b[1] * scale / 10, 0),
                )
        if relief and (column, row) == relief[0]:
            if len(relief_points) != 2:
                raise RuntimeError("Corner clearance must meet two exposed tile edges.")
            a, b = relief_points
            lattice.sketchCurves.sketchLines.addByTwoPoints(
                point(a[0] * scale / 10, a[1] * scale / 10, 0),
                point(b[0] * scale / 10, b[1] * scale / 10, 0),
            )
    lattice.isComputeDeferred = False
    clearance_notch = config["corner_clearance"][1] if config.get("corner_clearance") else 0
    profiles = [tile_profile(lattice.profiles, len(layout), scale, clearance_notch)]
    tiles = extrude(
        lattice, 3, f"Floating connected {PITCH * scale:g} mm crossword tiles",
        profiles=profiles,
    )
    front.name = "ORN02 Separate front bauble frame - 3 mm walnut - qty 1"
    tiles.name = config["body"]
    if root.bRepBodies.count != 3:
        raise RuntimeError(f"Expected three separate pieces, got {root.bRepBodies.count}")
    clearance = 55 - max(
        math.hypot(vertex.geometry.x * 10, vertex.geometry.y * 10)
        for vertex in tiles.vertices
    )
    if clearance < 2:
        raise RuntimeError(f"Insert/frame clearance below 2 mm: {clearance}")

    def export_cut(body, name, z):
        target = sketch(name, z)
        face = max(
            (face for face in body.faces
             if isinstance(face.geometry, adsk.core.Plane)
             and abs(face.boundingBox.minPoint.z - z / 10) < 1e-6
             and abs(face.boundingBox.maxPoint.z - z / 10) < 1e-6),
            key=lambda face: face.area,
        )
        target.project2([face], True)
        options = design.exportManager.createDXFSketchExportOptions(
            str(output / f"{name}.dxf"), target
        )
        if not design.exportManager.execute(options):
            raise RuntimeError(f"Could not export {name}")
        target.isVisible = False

    if payload["variant"] == "john":
        # The rear and frame are shared by every variant; export them once.
        export_cut(rear, "orn01-rear-cut-x1", 0)
        export_cut(front, "orn02-front-cut-x1", 3)
    export_cut(tiles, f"{config['insert']}-cut-x1", 3)
    batches = [] if config.get("flat_preview", False) else [outlines]
    engraving_features = []
    profile_count = 0
    for index, batch in enumerate(batches, 1):
        engraving = sketch(f"Scrabbles and symbols - engraving {index}", 6)
        engraving.isComputeDeferred = True
        for outline in batch:
            vertices = outline["points"]
            for a, b in zip(vertices, vertices[1:] + vertices[:1]):
                line = engraving.sketchCurves.sketchLines.addByTwoPoints(
                    point(a[0] / 10, a[1] / 10, 0),
                    point(b[0] / 10, b[1] / 10, 0),
                )
                line.attributes.add("family_ornament", "fill", str(outline["engrave"]))
        engraving.isComputeDeferred = False
        profiles = []
        for profile in engraving.profiles:
            outer = next(loop for loop in profile.profileLoops if loop.isOuter)
            entity = outer.profileCurves.item(0).sketchEntity
            attribute = entity.attributes.itemByName("family_ornament", "fill")
            if attribute is None:
                raise RuntimeError("An engraving contour lost its fill classification.")
            if attribute.value == "True":
                profiles.append(profile)
        profile_count += len(profiles)
        tiles = extrude(engraving, -0.15, f"Engrave tile details {index}",
                        profiles, cut=True, body=tiles)
        engraving_features.append(root.features.extrudeFeatures.item(
            root.features.extrudeFeatures.count - 1
        ))
    for body in (rear, front, tiles):
        if not body.isSolid or body.lumps.count != 1:
            raise RuntimeError(f"Invalid solid: {body.name}")
    walnut = next(
        appearance for library in app.materialLibraries
        for appearance in library.appearances if appearance.name == "Walnut"
    )
    appearance = design.appearances.addByCopy(walnut, "3 mm walnut plywood")
    rear.appearance = appearance
    front.appearance = appearance
    tiles.appearance = appearance
    light_wood = next(
        appearance for library in app.materialLibraries
        for appearance in library.appearances if appearance.name == "Pine"
    )
    basswood = design.appearances.addByCopy(
        light_wood, "Pale basswood-style insert - render only"
    )
    tiles.appearance = basswood
    matte_black = next(
        appearance for library in app.materialLibraries
        for appearance in library.appearances if appearance.name == "Plastic - Matte (Black)"
    )
    char = design.appearances.addByCopy(matte_black, "Laser-charred engraving - visualization")
    for engraving_feature in engraving_features:
        for face in engraving_feature.faces:
            if isinstance(face.geometry, adsk.core.Plane) and abs(face.geometry.normal.z) > 0.99:
                face.appearance = char
    if config.get("flat_preview", False):
        top_face = max(
            (face for face in tiles.faces
             if isinstance(face.geometry, adsk.core.Plane)
             and abs(face.boundingBox.minPoint.z - 0.6) < 1e-6
             and abs(face.boundingBox.maxPoint.z - 0.6) < 1e-6),
            key=lambda face: face.area,
        )
        decal_input = root.decals.createInput(
            str(Path(payload_path).with_suffix(".png")), [top_face], point(0, 0, 0.6)
        )
        if not decal_input:
            raise RuntimeError("Could not create engraving visualization decal input.")
        transform = adsk.core.Matrix3D.create()
        transform.setWithCoordinateSystem(
            point(0, 0, 0.6),
            adsk.core.Vector3D.create(12, 0, 0),
            adsk.core.Vector3D.create(0, 12, 0),
            adsk.core.Vector3D.create(0, 0, 1),
        )
        decal_input.transform = transform
        decal_input.isChainFaces = False
        decal = root.decals.add(decal_input)
        if not decal:
            raise RuntimeError("Could not add engraving visualization decal.")
        decal.name = f"{config['insert'].split('-')[0].upper()} engraving preview - visual only"
    errors = [
        feature.name for feature in root.features
        if feature.healthState == adsk.fusion.FeatureHealthStates.ErrorFeatureHealthState
    ]
    if errors:
        raise RuntimeError(f"Fusion feature errors: {errors}")
    camera = app.activeViewport.camera
    camera.isFitView = True
    camera.viewOrientation = adsk.core.ViewOrientations.TopViewOrientation
    camera.isSmoothTransition = False
    app.activeViewport.camera = camera
    archive = output / config["archive"]
    pending_archive = output / "family-crossword-ornament-pending.f3d"
    if not design.exportManager.execute(
        design.exportManager.createFusionArchiveExportOptions(str(pending_archive))
    ):
        raise RuntimeError("Fusion archive export failed.")
    if not pending_archive.is_file() or pending_archive.stat().st_size == 0:
        raise RuntimeError("Fusion archive export did not create a file.")
    pending_archive.replace(archive)
    app.activeViewport.fit()
    result = {
        "bodies": [
            {"name": body.name, "volume_mm3": body.volume * 1000,
             "bounds_mm": [
                 [getattr(body.boundingBox.minPoint, axis) * 10 for axis in "xyz"],
                 [getattr(body.boundingBox.maxPoint, axis) * 10 for axis in "xyz"],
             ]}
            for body in (rear, front, tiles)
        ],
        "minimum_frame_clearance_mm": clearance,
        "engraved_profiles": profile_count,
        "archive": str(archive),
    }
    print(json.dumps(result))
    return result


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--font", type=Path)
    parser.add_argument("--variant", choices=sorted(VARIANTS), default="john")
    parser.add_argument("--output", type=Path)
    parser.add_argument("--payload", type=Path, required=True)
    parser.add_argument("--finish", action="store_true")
    args = parser.parse_args()
    if args.finish:
        if args.output is None:
            parser.error("--output is required with --finish")
        finish_exports(args.output, args.payload)
    else:
        if args.font is None:
            parser.error("--font is required for preparation")
        prepare(args.font, args.variant, args.payload)
