import unittest

import offcut_tray as tray


def inside(point, polygon):
    x, y = point
    hit = False
    for (x0, y0), (x1, y1) in zip(polygon, polygon[1:] + polygon[:1]):
        if (y0 > y) != (y1 > y) and x < x0 + (y - y0) * (x1 - x0) / (y1 - y0):
            hit = not hit
    return hit


def shift(polygon, dx=0.0, dy=0.0):
    return [(x + dx, y + dy) for x, y in polygon]


def overlaps(a, b, steps):
    """Grid-sample the shared bounding box; steps are (dx, dy) in mm."""
    lo = [max(min(p[i] for p in a), min(p[i] for p in b)) for i in (0, 1)]
    hi = [min(max(p[i] for p in a), max(p[i] for p in b)) for i in (0, 1)]
    if lo[0] >= hi[0] or lo[1] >= hi[1]:
        return False
    counts = [int((hi[i] - lo[i]) / steps[i]) + 1 for i in (0, 1)]
    points = ((lo[0] + i * steps[0], lo[1] + j * steps[1])
              for i in range(counts[0]) for j in range(counts[1]))
    return any(inside(p, a) and inside(p, b) for p in points)


def span(polygon, axis):
    values = [p[axis] for p in polygon]
    return max(values) - min(values)


class WedgeTests(unittest.TestCase):
    def check_pair(self, bar, driver, drive, push):
        for stroke in (0.0, tray.STROKE / 2, tray.STROKE):
            with self.subTest(stroke=stroke):
                moved_driver = shift(driver, *(d * stroke for d in drive))
                moved_bar = shift(bar, *(p * tray.TAPER * stroke for p in push))
                steps = tuple(0.05 if p else 0.5 for p in push)
                self.assertFalse(overlaps(moved_bar, moved_driver, steps))
                pressed = shift(moved_bar, *(-p * (tray.CLEARANCE + 0.1) for p in push))
                self.assertTrue(overlaps(pressed, moved_driver, steps), "wedges lost contact")

    def test_right_wedge_pushes_bar_inward_without_collision(self):
        self.check_pair(tray.x_bar(), tray.x_driver(), (0, -1), (-1, 0))

    def test_back_wedge_pushes_bar_inward_without_collision(self):
        self.check_pair(tray.y_bar(), tray.y_driver(), (1, 0), (0, -1))

    def test_back_parts_clear_right_bar_at_full_travel(self):
        right_lip = tray.X_LIP_FRONT - tray.TRAVEL
        self.assertLess(max(x for x, _ in tray.y_bar()), right_lip)
        self.assertLess(max(x for x, _ in tray.y_driver()) + tray.STROKE, right_lip)

    def test_drivers_never_hit_tray_walls(self):
        def in_wall(x, y):
            if not (0 <= x <= tray.LENGTH and 0 <= y <= tray.WIDTH):
                return False
            # Face contact is allowed: the first full tooth is the driver's retract stop.
            if tray.WALL <= x <= tray.X_IN and tray.WALL <= y <= tray.Y_IN:
                return False
            return not any(x0 < x < x1 and y0 < y < y1
                           for x0, y0, x1, y1 in tray.slots().values())

        for driver, drive in ((tray.x_driver(), (0, -1)), (tray.y_driver(), (1, 0))):
            for stroke in (0.0, tray.STROKE / 2, tray.STROKE):
                moved = shift(driver, *(d * stroke for d in drive))
                xs, ys = [p[0] for p in moved], [p[1] for p in moved]
                hits = [
                    (x, y)
                    for x in [min(xs) + 0.1 * i for i in range(int((max(xs) - min(xs)) / 0.1))]
                    for y in [min(ys) + 0.25 * j for j in range(int((max(ys) - min(ys)) / 0.25))]
                    if in_wall(x, y) and inside((x, y), moved)
                ]
                self.assertEqual(hits, [], (drive, stroke))


class FitTests(unittest.TestCase):
    def test_every_part_fits_the_bed(self):
        bed = sorted(tray.BED)
        caul = (tray.CAUL[2] - tray.CAUL[0], tray.CAUL[3] - tray.CAUL[1])
        sizes = [(tray.LENGTH, tray.WIDTH), caul] + [
            (span(p, 0), span(p, 1))
            for p in (tray.x_bar(), tray.x_driver(), tray.y_bar(), tray.y_driver())]
        for size in sizes:
            self.assertTrue(all(s < b for s, b in zip(sorted(size), bed)), size)

    def test_caul_covers_stock_edges_and_clears_bars_for_both_thicknesses(self):
        x0, y0, x1, y1 = tray.CAUL
        self.assertLess(tray.LIP_HEIGHT, min(tray.STOCK))
        for travel in (0.0, tray.TRAVEL):
            self.assertGreaterEqual(x1, tray.X_LIP_FRONT - travel)
            self.assertGreaterEqual(y1, tray.Y_LIP_FRONT - travel)
            self.assertLess(x1, tray.X_BAR_FRONT - travel)
            self.assertLess(y1, tray.Y_BAR_FRONT - travel)
        self.assertGreater(x0, tray.WALL)
        self.assertGreater(y0, tray.WALL)


if __name__ == "__main__":
    unittest.main()
