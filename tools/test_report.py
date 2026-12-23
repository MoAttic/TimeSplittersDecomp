"""Regression checks for partial C matches in the progress report."""
import io
import json
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
from report import DATA, main, report_version  # noqa: E402
from split import Splitter, read_units  # noqa: E402

import report as report_module  # noqa: E402

# These fixtures are not ELF images: the blob decoders have their own tests in test_blobs.py.
report_module.decode_blobs = lambda _data: []
report_module.require_blob_total = lambda _version, _spans, _total: 0

UNITS_HEAD ="path\tobject\tbinary_name\tregion\tstart\tend\tkind\n"
SYMBOLS_HEAD = "name\taddress\tsize\tkind\tunit\tbinding\n"


def program(sections, size, **extra):
    """A stand in for cakeunbake's Elf with the sections the report reads."""
    return SimpleNamespace(data=bytes(size), segments=[None], entry=0x100, sections=list(sections.values()),
                           section=sections.get, **extra)


def reader(elf):
    return SimpleNamespace(read=lambda _path: elf)


class PartialCMatches(unittest.TestCase):
    def test_generated_progress_splits_only_matched_bytes(self):
        repo = Path(__file__).resolve().parents[1]
        with tempfile.TemporaryDirectory(dir=repo) as scratch:
            root = Path(scratch)
            v = root / "versions/eu"
            v.mkdir(parents=True)
            src = root / "src"
            src.mkdir()
            (root / "cakeunbake.toml").write_text((repo / "cakeunbake.toml").read_text())
            (root / "README.md").write_text("before\n<!-- progress -->old<!-- /progress -->\nafter")
            (v / "units.tsv").write_text(
                UNITS_HEAD +
                "mixed.c\t0\tmixed\t.text\t100\t170\tcode\n"
                "hand.S\t0\thand\t.text\t170\t180\tcode\n"
                "mixed.c\t0\tmixed\t.data\t200\t210\tdata\n"
                "clean.c\t0\tclean\t.data\t210\t230\tdata\n"
                "raw.c\t0\traw\t.data\t230\t240\tdata\n"
                "fallback.c\t0\tfallback\t.data\t240\t250\tdata\n"
                "hand.S\t0\thand\t.data\t250\t260\tdata\n"
            )
            (v / "asm_fallback.txt").write_text("fallback.c.0\n")
            (v / "symbols.tsv").write_text(
                SYMBOLS_HEAD +
                "clean\t0x100\t32\tfunc\tmixed.c\tglobal\n"
                "pin\t0x120\t16\tfunc\tmixed.c\tglobal\n"
                "barrier\t0x130\t16\tfunc\tmixed.c\tglobal\n"
                "offset\t0x140\t16\tfunc\tmixed.c\tglobal\n"
                "plain\t0x150\t16\tfunc\tmixed.c\tglobal\n"
                "stub\t0x160\t16\tfunc\tmixed.c\tglobal\n"
                "original\t0x170\t16\tfunc\thand.S\tglobal\n"
            )
            (src / "mixed.c").write_text(r'''
int clean(void) {
    /* } __asm__ { */ const char *s = "\"asm } __asm__";
    if (*s == '{') { return 1; } // asm __asm__ }
#ifdef VERSION_US_2_0
    __asm__("nop");
#endif
    return 0;
}
void pin(void) { register int x __asm__("$19"); }
void barrier(void) { if (1) { } __asm__ volatile(""); }
void offset(void) { __asm__(".pushsection .data"); }
void plain(void) { register int hit asm("$23"); }
__asm__(".include \"asm/fn/stub.s\"");
__asm__(".include \"asm/data/mixed.c.0/data.s\"");
''')
            (src / "clean.c").write_text("int value = 1;\n")
            (src / "raw.c").write_text('#include "asm/data/raw.c.0/data.s"\n')
            sections = {name: SimpleNamespace(offset=0, size=0) for name in DATA}
            sections[".text"] = SimpleNamespace(addr=0x100, offset=0x80, size=0x80)
            sections[".data"] = SimpleNamespace(addr=0x200, offset=0x100, size=0x60)
            elf = program(sections, 0x200)
            with (patch("report.dump", return_value=src / "clean.c"),
                  patch("report.Elf", reader(elf)), patch.object(sys, "argv", ["report", scratch, "eu"]),
                  patch("sys.stdout", new_callable=io.StringIO) as output):
                main()
            result = json.loads((root / "progress.json").read_text())
            self.assertEqual(result["schema"], 2)
            cart, = result["carts"]
            self.assertEqual(set(cart), {"id", "version", "kind", "rom_size", "header", "blobs",
                                         "code", "functions", "data"})
            self.assertEqual(cart["functions"], dict(matched=6, exact=2, fuzzy=4, asm=1, total=7))
            self.assertEqual(cart["code"], dict(matched=112, exact=48, fuzzy=64, asm=16, total=128))
            self.assertEqual(cart["data"], dict(matched=64, exact=48, fuzzy=16, total=96))
            readme = (root / "README.md").read_text()
            self.assertTrue(readme.startswith("before\n<!-- progress -->"))
            self.assertTrue(readme.endswith("<!-- /progress -->\nafter"))
            self.assertNotIn("Matched = exact + fuzzy", readme)
            self.assertNotIn("exact 2   fuzzy 4", readme)
            self.assertIn("all  [███▒▒▒░░░░░░░░░░░░░░]  18.75% (~34.38%)  96 of 512 bytes", readme)
            self.assertIn("code      [███████▒▒▒▒▒▒▒▒▒▒░░░]  37.50% (~87.50%)  48 of 128", readme)
            self.assertIn("data      [██████████▒▒▒░░░░░░░]  50.00% (~66.67%)  48 of 96", readme)
            self.assertIn("functions [█████▒▒▒▒▒▒▒▒▒▒▒▒░░░]  28.57% (~85.71%)  2 of 7", readme)
            for key in ("functions", "code", "data"):
                m = cart[key]
                self.assertEqual(m["exact"] + m["fuzzy"], m["matched"])
                self.assertIn("(exact {exact}, fuzzy {fuzzy})".format(**m), output.getvalue())

    def test_repeated_objects_compile_and_count_only_their_own_bodies(self):
        repo = Path(__file__).resolve().parents[1]
        with tempfile.TemporaryDirectory(dir=repo) as scratch:
            root = Path(scratch)
            version = "eu"
            v = root / "versions" / version
            build = root / "build" / version
            for directory in (v, build, root / "src/lib/sce", root / "tools"):
                directory.mkdir(parents=True)
            (root / "cakeunbake.toml").write_text((repo / "cakeunbake.toml").read_text())
            (v / "units.tsv").write_text(
                UNITS_HEAD +
                "lib/sce/graphdev.c\t0\tgraphdev.c\t.text\t130\t140\tcode\n"
                "lib/sce/graphdev.c\t1\tgraphdev.c\t.text\t100\t120\tcode\n"
                "lib/sce/graphdev.c\t10\tgraphdev.c\t.text\t120\t130\tcode\n"
            )
            (v / "symbols.tsv").write_text(
                SYMBOLS_HEAD +
                "helper\t0x100\t16\tfunc\tlib/sce/graphdev.c\tlocal\n"
                "remaining\t0x110\t16\tfunc\tlib/sce/graphdev.c\tglobal\n"
                "helper\t0x120\t16\tfunc\tlib/sce/graphdev.c\tlocal\n"
                "other\t0x130\t16\tfunc\tlib/sce/graphdev.c\tglobal\n"
            )
            src = "src/lib/sce/graphdev.c"
            (root / src).write_text(r'''#ifdef OBJECT_0
__asm__(".include \"asm/lib/sce/graphdev.c.0.s\"");
#elif defined(OBJECT_1) && defined(VERSION_EU)
int helper(void) { return 1; }
__asm__(".include \"asm/fn/remaining.s\"");
#elif defined(OBJECT_10)
int helper(void) { return 10; }
#endif
''')
            sections = {name: SimpleNamespace(offset=0, size=0) for name in DATA}
            sections[".text"] = SimpleNamespace(addr=0x100, offset=0x80, size=0x40)
            sections[".reginfo"] = object()
            split = Splitter.__new__(Splitter)
            split.root, split.version, split.fallback = root, version, set()
            split.units = read_units(v / "units.tsv")
            split.data_paths = set()
            split.elf = program(sections, 0x100, section_bytes=lambda _: bytes(24))
            with patch("split.SECTIONS", [".text"]):
                split.write_build(build)
            base = "build/eu/obj/lib/sce/graphdev.c."
            script = (build / "link.ld").read_text()
            offsets = [script.index(base + str(o) + ".o") for o in (1, 10, 0)]
            self.assertEqual(offsets, sorted(offsets))
            self.assertIn("ASM_OBJS := " + base + "0.o\n", (build / "units.mk").read_text())

            # Use the host compiler at the EE adapter boundary and exercise the real Make rule.
            (root / "tools/cc.py").write_text(
                "import subprocess, sys\n"
                "args = sys.argv[4:]\n"
                "subprocess.run(args[:args.index('--')] + ['-c', sys.argv[2], '-o', sys.argv[1]], check=True)\n"
            )
            (root / "asm/fn").mkdir(parents=True)
            (root / "asm/fn/remaining.s").touch()
            objects = [base + str(o) + ".o" for o in (1, 10)]
            subprocess.run(["make", "-f", str(repo / "Makefile"), "-o", "build/eu/units.mk",
                            "VERSION=eu", "CC=cc", "CFLAGS=", *objects], cwd=root, check=True)
            (root / "main.c").write_text("int helper(void);\nint main(void) { return helper(); }\n")
            for obj, result in zip(objects, (1, 10)):
                subprocess.run(["cc", "main.c", obj, "-o", "sample"], cwd=root, check=True)
                self.assertEqual(subprocess.run(["./sample"], cwd=root).returncode, result)

            project = {"version": [{"name": version, "program": "TEST_000.00", "country": "EU"}]}
            with patch("report.dump", return_value=root / src), patch("report.Elf", reader(split.elf)):
                cart = report_version(root, project, version)
            self.assertEqual(cart["functions"], dict(matched=2, exact=2, fuzzy=0, asm=0, total=4))
            self.assertEqual(cart["code"], dict(matched=0x20, exact=0x20, fuzzy=0, asm=0, total=0x40))
            rows = json.loads((root / "docs/Artifacts/map-eu.json").read_text())["fns"]
            self.assertEqual([row[3:] for row in rows], [
                [100.0, src, 4], [0.0, None, None], [100.0, src, 7], [0.0, None, None],
            ])

    def test_condition_call_leaves_assembly_stub_unmatched(self):
        with tempfile.TemporaryDirectory(dir=Path(__file__).resolve().parents[1]) as scratch:
            root = Path(scratch)
            version = "us-2.0"
            version_dir = root / "versions" / version
            version_dir.mkdir(parents=True)
            (version_dir / "units.tsv").write_text(
                UNITS_HEAD +
                "stats.c\t0\tstats\t.text\t100\t130\tcode\n"
                "other.c\t0\tother\t.text\t130\t140\tcode\n"
            )
            (version_dir / "symbols.tsv").write_text(
                SYMBOLS_HEAD +
                "StatsGetMax\t0x100\t32\tfunc\tstats.c\tlocal\n"
                "StatsGet\t0x120\t16\tfunc\tstats.c\tglobal\n"
                "StatsGetMax\t0x130\t16\tfunc\tother.c\tlocal\n"
            )
            (root / "src").mkdir()
            (root / "src" / "stats.c").write_text(r'''
float StatsGet(int stat, int player);
int StatsGetMax(int stat, int player) {
    if (StatsGet(stat, player) > 0.0f) {
        return player;
    }
    return -1;
}
__asm__(".include \"asm/fn/StatsGet.s\"");
'''.lstrip())
            (root / "src" / "other.c").write_text(r'__asm__(".include \"asm/fn/StatsGetMax__00000130.s\"");')
            rom = root / "program"
            rom.touch()
            sections = {name: SimpleNamespace(offset=0, size=0) for name in DATA}
            sections[".text"] = SimpleNamespace(addr=0x100, offset=0x80, size=0x40)
            elf = program(sections, 0x100)
            project = {"version": [{"name": version, "program": "TEST_000.00", "country": "US"}]}

            with patch("report.dump", return_value=rom), patch("report.Elf", reader(elf)):
                cart = report_version(root, project, version)

            self.assertEqual(cart["functions"], dict(matched=1, exact=1, fuzzy=0, asm=0, total=3))
            self.assertEqual(cart["code"], dict(matched=0x20, exact=0x20, fuzzy=0, asm=0, total=0x40))
            function_map = json.loads((root / "docs" / "Artifacts" / f"map-{version}.json").read_text())
            self.assertEqual(function_map["fns"], [
                ["StatsGetMax__00000100", 0x80, 0x20, 100.0, "src/stats.c", 2],
                ["StatsGet", 0xA0, 0x10, 0.0, None, None],
                ["StatsGetMax__00000130", 0xB0, 0x10, 0.0, None, None],
            ])
            self.assertEqual((root / "build" / version / "functions.tsv").read_text(), (
                "name\taddress\tsize\tunit\tstate\tscore\tsource\n"
                "StatsGetMax__00000100\t0x00000100\t32\tstats.c\texact\t100.0\tsrc/stats.c\n"
                "StatsGet\t0x00000120\t16\tstats.c\tunmatched\t0.0\t\n"
                "StatsGetMax__00000130\t0x00000130\t16\tother.c\tunmatched\t0.0\t\n"
            ))


if __name__ == "__main__":
    unittest.main()
