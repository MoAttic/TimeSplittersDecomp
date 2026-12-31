"""Regression checks for the proof of alignment fill. The committed maps are read, so no dump is needed."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from alignment import proven_fill, version_fill  # noqa: E402
from project import unit_rows  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]


def units(*spans):
    return [("%d.c" % i, 0, ".text", start, end) for i, (start, end) in enumerate(spans)]


def functions(*spans):
    return [("f", start, end - start, "f") for start, end in spans]


class ProofRule(unittest.TestCase):
    def test_hole_inside_one_object_must_be_shorter_than_eight(self):
        self.assertEqual(proven_fill(units((0x100, 0x140)), functions((0x100, 0x10c), (0x110, 0x118), (0x120, 0x140))),
                         [(0x10c, 0x110)])

    def test_hole_before_another_object_takes_the_alignment_of_its_start(self):
        self.assertEqual(proven_fill(units((0x100, 0x200), (0x200, 0x210)), functions((0x100, 0x1e0), (0x200, 0x210))),
                         [(0x1e0, 0x200)])
        self.assertEqual(proven_fill(units((0x100, 0x1f0), (0x1f0, 0x200)), functions((0x100, 0x1e0), (0x1f0, 0x200))),
                         [])

    def test_bytes_after_the_last_function_are_refused(self):
        self.assertEqual(proven_fill(units((0x100, 0x110)), functions((0x100, 0x10c))), [])

    def test_function_outside_every_unit_stops(self):
        with self.assertRaisesRegex(SystemExit, "no .text unit"):
            proven_fill(units((0x100, 0x110)), functions((0x110, 0x118)))


class CommittedMaps(unittest.TestCase):
    def test_each_edition_proves_its_fill_and_refuses_both_ends(self):
        for version, expected in (("us-2.0", 5100), ("us-1.1", 4912), ("eu", 5104)):
            with self.subTest(version=version):
                holes = version_fill(ROOT, version)
                self.assertEqual(sum(end - start for start, end in holes), expected)
                text_end = max(end for _p, _o, region, _s, end in unit_rows(ROOT / "versions" / version / "units.tsv")
                               if region == ".text")
                self.assertNotIn(0x200000, [start for start, _end in holes])
                self.assertLess(max(end for _start, end in holes), text_end)


if __name__ == "__main__":
    unittest.main()
