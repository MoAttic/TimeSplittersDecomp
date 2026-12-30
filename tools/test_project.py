"""Unit tests for the project tables and the map the tools write: python3 -I tools/test_project.py"""
import os
import sys
import unittest
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from project import assembler_units, load, sdk_units  # noqa: E402
from test_tree import blob_faults  # noqa: E402


class MapBlobTests(unittest.TestCase):
    def test_a_map_the_site_reads_has_no_fault(self):
        self.assertEqual(blob_faults({"rom_size": 16, "blobs": [["a", 0, 8, "code"], ["b", 8, 8, "text"]]}), [])

    def test_each_map_the_site_refuses_is_a_fault(self):
        for said, m in {
            "ROM size": {"blobs": []},
            "ROM size is 0": {"rom_size": 0, "blobs": []},
            "ROM size is 1.5": {"rom_size": 1.5, "blobs": []},
            "no list of blobs": {"rom_size": 16},
            "['a', 0, 8] is not": {"rom_size": 16, "blobs": [["a", 0, 8]]},
            "['', 0, 8, 'x'] is not": {"rom_size": 16, "blobs": [["", 0, 8, "x"]]},
            "None] is not": {"rom_size": 16, "blobs": [["a", 0, 8, None]]},
            "blob a is outside": {"rom_size": 16, "blobs": [["a", 9, 8, "x"]]},
            "blob b is outside": {"rom_size": 16, "blobs": [["b", -1, 8, "x"]]},
        }.items():
            with self.subTest(m=m):
                (fault,) = blob_faults(m)
                self.assertIn(said, fault)


class SdkUnits(unittest.TestCase):
    """The list of units that the earlier SDK compiler builds."""

    @staticmethod
    def project(*units):
        return {"toolchain": {"sdk": {"units": list(units)}}}

    def test_library_units_stand(self):
        self.assertEqual(sdk_units(self.project("lib/sce/glue.c")), ["lib/sce/glue.c"])

    def test_other_units_are_refused(self):
        for units in (("em/em.c",), ("lib/newlib/libc/stdlib/strtod.c",), ("lib/gcc/libgcc2.c",), ("lib/sce/libscf.c",),
                      ("lib/sce/glue.c", "lib/sce/glue.c")):
            with self.assertRaises(SystemExit):
                sdk_units(self.project(*units))

    def test_the_tree_names_units_that_exist(self):
        root = Path(__file__).resolve().parents[1]
        for unit in sdk_units(load(str(root))):
            self.assertTrue((root / "src" / unit).is_file(), unit)


class AssemblerUnits(unittest.TestCase):
    """The list of units that the assembler of the compiler release builds."""

    @staticmethod
    def project(*units):
        return {"toolchain": {"sdk": {"units": ["lib/sce/glue.c"]}, "assembler": {"units": list(units)}}}

    def test_units_of_the_game_compiler_stand(self):
        self.assertEqual(assembler_units(self.project("lib/gcc/libgcc2.c")), ["lib/gcc/libgcc2.c"])

    def test_sdk_units_and_repeats_are_refused(self):
        for units in (("lib/sce/glue.c",), ("lib/gcc/libgcc2.c", "lib/gcc/libgcc2.c")):
            with self.assertRaises(SystemExit):
                assembler_units(self.project(*units))

    def test_the_tree_names_units_that_exist(self):
        root = Path(__file__).resolve().parents[1]
        for unit in assembler_units(load(str(root))):
            self.assertTrue((root / "src" / unit).is_file(), unit)


if __name__ == "__main__":
    unittest.main()
