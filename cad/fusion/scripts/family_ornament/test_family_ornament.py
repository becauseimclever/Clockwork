import math
import unittest
from types import SimpleNamespace

import family_ornament as ornament


class ShiaOrnamentTests(unittest.TestCase):
    def test_names_and_animal_tiles(self):
        layout = ornament.cells("shia")
        chickens = {"SHIA", "AGNES", "KATIE"}
        dogs = {"MOLLY", "TIGER", "PINKY", "DIXIE"}
        words = ornament.VARIANTS["shia"]["words"]
        self.assertEqual({word for word, *_ in words}, chickens | dogs)
        for word, column, row, dx, dy in words:
            with self.subTest(word=word):
                actual = "".join(
                    layout[column + i * dx, row + i * dy]
                    for i in range(len(word))
                )
                self.assertEqual(actual, word)
                self.assertEqual(
                    layout[column + len(word) * dx, row + len(word) * dy],
                    "CHICKEN" if word in chickens else "PAW",
                )
        self.assertEqual(list(layout.values()).count("CHICKEN"), 3)
        self.assertEqual(list(layout.values()).count("PAW"), 4)

    def test_insert_is_connected_and_clears_frame(self):
        for variant in ("shia", "joseph"):
            with self.subTest(variant=variant):
                self.check_insert_fit(variant)

    def check_insert_fit(self, variant):
        layout = ornament.cells(variant)
        scale = ornament.VARIANTS[variant].get("scale", ornament.INSERT_SCALE)
        visited = set()
        pending = [next(iter(layout))]
        while pending:
            tile = pending.pop()
            if tile in visited:
                continue
            visited.add(tile)
            column, row = tile
            pending.extend(
                neighbor for neighbor in (
                    (column + 1, row), (column - 1, row),
                    (column, row + 1), (column, row - 1),
                ) if neighbor in layout and neighbor not in visited
            )
        self.assertEqual(visited, set(layout))
        radius = max(
            math.hypot(
                (ornament.center(layout, column, row)[0] + sx * ornament.PITCH / 2)
                * scale,
                (ornament.center(layout, column, row)[1] + sy * ornament.PITCH / 2)
                * scale,
            )
            for column, row in layout for sx in (-1, 1) for sy in (-1, 1)
        )
        self.assertGreaterEqual(55 - radius, 2)

    def test_full_names_and_reference_intersections(self):
        layout = ornament.cells("joseph")
        words = ornament.VARIANTS["joseph"]["words"]
        self.assertEqual(
            {word for word, *_ in words},
            {"JOSEPH", "SAMUEL", "EMILY", "HANNAH", "ABIGAIL", "SUZANNE", "PAIGE"},
        )
        for word, column, row, dx, dy in words:
            with self.subTest(word=word):
                self.assertEqual("".join(
                    layout[column + i * dx, row + i * dy]
                    for i in range(len(word))
                ), word)
        for tile, letter in {
            (2, 0): "S", (2, 3): "U", (2, 5): "L",
            (6, 3): "N", (6, 5): "A", (11, 5): "I",
        }.items():
            self.assertEqual(layout[tile], letter)
        positions = {word: (column, row, dx, dy) for word, column, row, dx, dy in words}
        column, row, dx, dy = positions["HANNAH"]
        self.assertEqual((column + 2 * dx, row + 2 * dy), (6, 3))
        column, row, dx, dy = positions["SUZANNE"]
        self.assertEqual((column + 5 * dx, row + 5 * dy), (6, 3))
        self.assertTrue(all(len(letter) == 1 for letter in layout.values()))

    def test_corner_clearance_is_limited_to_joseph_h(self):
        layout = ornament.cells("joseph")
        self.assertEqual(ornament.VARIANTS["joseph"]["corner_clearance"], ((5, 0), 0.3))
        self.assertEqual(layout[(5, 0)], "H")
        self.assertEqual(layout[(6, 1)], "H")
        self.assertNotIn((6, 0), layout)
        self.assertNotIn((5, 1), layout)

    def test_selects_tiles_not_enclosed_empty_region(self):
        scale = ornament.VARIANTS["joseph"]["scale"]
        tile_area = (ornament.PITCH * scale / 10) ** 2
        class Profile:
            def __init__(self, area):
                self.area = area

            def areaProperties(self):
                return SimpleNamespace(area=self.area)

        opening = Profile(6 * tile_area)
        tiles = Profile(36 * tile_area)
        self.assertIs(ornament.tile_profile([opening, tiles], 36, scale), tiles)
        with self.assertRaises(RuntimeError):
            ornament.tile_profile([opening], 36, scale)


if __name__ == "__main__":
    unittest.main()
