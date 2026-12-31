"""Regression checks for partial C matches in the progress report."""
import io
import json
import re
import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

from cakeunbake.guard import readme as readme_guard
from cakeunbake.guard.lint import hardware_asm
from cakeunbake.project import load as load_project
from cakeunbake_ps2.tables import Span

sys.path.insert(0, str(Path(__file__).resolve().parent))
from report import DATA, HAND_WRITTEN, blank_non_code, body_end, definition_of, require_evidence  # noqa: E402
from report import main, report_version, require_hardware_macros  # noqa: E402
from split import Splitter, read_units  # noqa: E402

import report as report_module  # noqa: E402

# These fixtures are not ELF images: the framework tests its blob decoders.
report_module.decode_blobs = lambda _data: []
report_module.require_container = lambda _version, _spans, outside: outside

UNITS_HEAD ="path\tobject\tbinary_name\tregion\tstart\tend\tkind\n"
SYMBOLS_HEAD = "name\taddress\tsize\tkind\tunit\tbinding\n"


def program(sections, size, **extra):
    """A stand in for cakeunbake's Elf with the sections the report reads."""
    return SimpleNamespace(data=bytes(size), segments=[None], entry=0x100, sections=list(sections.values()),
                           section=sections.get, **extra)


def reader(elf):
    return SimpleNamespace(read=lambda _path: elf)


def write_hardware_header(root, text=None):
    """The fixture tree holds the real shared header unless a test gives its own."""
    path = Path(root) / "include" / "eesync.h"
    path.parent.mkdir(exist_ok=True)
    real = Path(__file__).resolve().parents[1] / "include" / "eesync.h"
    path.write_text(real.read_text() if text is None else text)


HARDWARE = hardware_asm(load_project(Path(__file__).resolve().parents[1]))


def write_program_project(root, repo):
    """The project file of the tree without its [disc] table: a fixture is a program alone, with no disc."""
    text = (repo / "cakeunbake.toml").read_text()
    head, table, rest = text.partition("\n[disc]\n")
    assert table, "cakeunbake.toml holds no [disc] table"
    (root / "cakeunbake.toml").write_text(head + "\n" + rest.partition("\n\n")[2])


class HardwareMacros(unittest.TestCase):
    def test_the_list_holds_nothing_the_compiler_emits(self):
        self.assertTrue(HARDWARE)
        self.assertTrue(HARDWARE.isdisjoint({"mult", "multu", "lq", "sq", "addi", "li", "nop", "mfc1", "mtc1"}))

    def test_shared_header_takes_only_the_listed_instruction(self):
        with tempfile.TemporaryDirectory(dir=Path(__file__).resolve().parents[1]) as scratch:
            write_hardware_header(scratch)
            require_hardware_macros(scratch, HARDWARE)
            for text in ('#define EE_SYNC() __asm__ volatile("nop")\n',
                         '#define EE_SYNC() __asm__ volatile("sync\\n\\tnop")\n',
                         '#define EE_SYNC() \\\n    __asm__ volatile("sync")\n',
                         '#define EE_READ(a) __asm__ volatile("mfc0 %0,$12" : "=r"(a) : : "memory")\n',
                         '#define EE_READ(a) __asm__ volatile("mfc0 %0,$12" : "+r"(a))\n',
                         '#define EE_VU_LOAD(a) __asm__ volatile("lqc2 $vf4,0(%0)" : : "r"(a) : "memory")\n',
                         '#define EE_VU_COPY(a) __asm__ volatile("lqc2 $vf4,0(%0)\\n\\tsqc2 $vf4,16(%0)" : : "r"(a))\n',
                         '#define EE_WRITE(a) __asm__ volatile("mtc0 %0,$12" : : "r"(a))\n'):
                write_hardware_header(scratch, text)
                with self.assertRaisesRegex(SystemExit, "not a listed hardware macro"):
                    require_hardware_macros(scratch, HARDWARE)

    def test_listed_macro_counts_as_c_and_other_inline_assembly_stays_fuzzy(self):
        with tempfile.TemporaryDirectory(dir=Path(__file__).resolve().parents[1]) as scratch:
            root = Path(scratch)
            version_dir = root / "versions" / "eu"
            version_dir.mkdir(parents=True)
            (version_dir / "units.tsv").write_text(
                UNITS_HEAD +
                "waits.c\t0\twaits\t.text\t100\t110\tcode\n"
                "waits.c\t0\twaits\t.data\t200\t210\tdata\n"
                "other.c\t0\tother\t.text\t110\t120\tcode\n"
                "other.c\t0\tother\t.data\t210\t230\tdata\n")
            (version_dir / "symbols.tsv").write_text(
                SYMBOLS_HEAD +
                "waits\t0x100\t16\tfunc\twaits.c\tglobal\n"
                "other\t0x110\t16\tfunc\tother.c\tglobal\n")
            (root / "src").mkdir()
            (root / "src" / "waits.c").write_text("void waits(void) {\n    EE_SYNC();\n}\n")
            (root / "src" / "other.c").write_text('void other(void) {\n    __asm__ volatile("nop");\n}\n')
            rom = root / "program"
            rom.touch()
            sections = {name: SimpleNamespace(offset=0, size=0) for name in DATA}
            sections[".text"] = SimpleNamespace(addr=0x100, offset=0x80, size=0x20)
            sections[".data"] = SimpleNamespace(addr=0x200, offset=0xA0, size=0x30)
            project = {"version": [{"name": "eu", "program": "TEST_000.00", "country": "US",
                                    "hash": "0" * 64, "description": "Test disc."}]}
            with patch("report.dump", return_value=rom), patch("report.Elf", reader(program(sections, 0x100))):
                cart = report_version(root, project, "eu")
            self.assertEqual(cart["functions"], dict(matched=2, exact=1, fuzzy=1, asm=0, total=2))
            self.assertEqual(cart["data"], dict(matched=48, exact=48, fuzzy=0, total=48,
                                                packed=dict(exact=0, total=0)))


class DataByObject(unittest.TestCase):
    def test_file_with_an_unmatched_function_gets_no_data_credit(self):
        with tempfile.TemporaryDirectory(dir=Path(__file__).resolve().parents[1]) as scratch:
            root = Path(scratch)
            write_hardware_header(root)
            version_dir = root / "versions" / "eu"
            version_dir.mkdir(parents=True)
            (version_dir / "units.tsv").write_text(
                UNITS_HEAD +
                "pinned.c\t0\tpinned\t.text\t100\t110\tcode\n"
                "stubbed.c\t0\tstubbed\t.text\t110\t130\tcode\n"
                "pinned.c\t0\tpinned\t.data\t200\t210\tdata\n"
                "stubbed.c\t0\tstubbed\t.data\t210\t230\tdata\n")
            (version_dir / "symbols.tsv").write_text(
                SYMBOLS_HEAD +
                "pinned\t0x100\t16\tfunc\tpinned.c\tglobal\n"
                "other\t0x110\t16\tfunc\tstubbed.c\tglobal\n"
                "missing\t0x120\t16\tfunc\tstubbed.c\tglobal\n")
            (root / "src").mkdir()
            (root / "src" / "pinned.c").write_text('void pinned(void) {\n    __asm__("");\n}\n')
            (root / "src" / "stubbed.c").write_text(
                'void other(void) {\n    __asm__("");\n}\n__asm__(".include \\"asm/fn/missing.s\\"");\n')
            (root / "program").touch()
            sections = {name: SimpleNamespace(offset=0, size=0) for name in DATA}
            sections[".text"] = SimpleNamespace(addr=0x100, offset=0x80, size=0x30)
            sections[".data"] = SimpleNamespace(addr=0x200, offset=0xB0, size=0x30)
            project = {"version": [{"name": "eu", "program": "TEST_000.00", "country": "EU",
                                    "hash": "0" * 64, "description": "Test disc."}]}
            with patch("report.dump", return_value=root / "program"), \
                    patch("report.Elf", reader(program(sections, 0x100))), patch("sys.stdout", io.StringIO()):
                cart = report_version(root, project, "eu")
            self.assertEqual(cart["data"], dict(matched=16, exact=16, fuzzy=0, total=48,
                                                packed=dict(exact=0, total=0)))


    def test_fuzzy_function_keeps_its_data_exact_unless_dump_data_or_fallback_blocks_it(self):
        repo = Path(__file__).resolve().parents[1]
        with tempfile.TemporaryDirectory(dir=repo) as scratch:
            root = Path(scratch)
            write_hardware_header(root)
            v = root / "versions/eu"
            v.mkdir(parents=True)
            (root / "src").mkdir()
            write_program_project(root, repo)
            (root / "README.md").write_text("<!-- progress -->old<!-- /progress -->")
            units, symbols = UNITS_HEAD, SYMBOLS_HEAD
            for index, name in enumerate(("pinned", "dumped", "held")):
                address = 0x100 + 16 * index
                units += "%s.c\t0\t%s\t.text\t%x\t%x\tcode\n" % (name, name, address, address + 16)
                units += "%s.c\t0\t%s\t.data\t%x\t%x\tdata\n" % (name, name, address + 0x100, address + 0x110)
                symbols += "%s\t0x%x\t16\tfunc\t%s.c\tglobal\n" % (name, address, name)
                include = '#include "asm/data/dumped.c.0/data.s"\n' if name == "dumped" else ""
                (root / "src" / (name + ".c")).write_text('void %s(void) {\n    __asm__("");\n}\n%s' % (name, include))
            (v / "units.tsv").write_text(units)
            (v / "symbols.tsv").write_text(symbols)
            (v / "asm_fallback.txt").write_text("held.c\n")
            (root / "program").touch()
            sections = {name: SimpleNamespace(offset=0, size=0) for name in DATA}
            sections[".text"] = SimpleNamespace(addr=0x100, offset=0x80, size=0x30)
            sections[".data"] = SimpleNamespace(addr=0x200, offset=0xB0, size=0x30)
            with patch("report.dump", return_value=root / "program"), \
                    patch("report.Elf", reader(program(sections, 0x200))), \
                    patch.object(sys, "argv", ["report", scratch, "eu"]), patch("sys.stdout", io.StringIO()):
                main()
            cart, = json.loads((root / "progress.json").read_text())["carts"]
            self.assertEqual(cart["data"], dict(matched=16, exact=16, fuzzy=0, total=48,
                                                packed=dict(exact=0, total=0)))
            units = json.loads((root / "docs/Artifacts/report-eu.json").read_text())["units"]
            self.assertEqual({u["name"]: u["measures"]["matched_data"] for u in units},
                             {"pinned.c.0": "16", "dumped.c.0": "0", "held.c.0": "0"})


class InlineAssembly(unittest.TestCase):
    def states(self, files):
        """The state report_version gives each function. files maps a path under the root to its text; every .c
        file of src is one object, and each name in it after "void " is one 16 byte function."""
        with tempfile.TemporaryDirectory(dir=Path(__file__).resolve().parents[1]) as scratch:
            root = Path(scratch)
            write_hardware_header(root)
            for path, text in files.items():
                (root / path).parent.mkdir(parents=True, exist_ok=True)
                (root / path).write_text(text)
            units, symbols, address = UNITS_HEAD, SYMBOLS_HEAD, 0x100
            for path, text in files.items():
                if path.endswith(".c"):
                    name = path.removeprefix("src/")
                    functions = [line.split("(")[0].split()[1] for line in text.splitlines()
                                 if line.startswith("void ")]
                    end = address + 16 * len(functions)
                    units += "%s\t0\t%s\t.text\t%x\t%x\tcode\n" % (name, name, address, end)
                    for function in functions:
                        symbols += "%s\t0x%x\t16\tfunc\t%s\tglobal\n" % (function, address, name)
                        address += 16
            (root / "versions/eu").mkdir(parents=True)
            (root / "versions/eu/units.tsv").write_text(units)
            (root / "versions/eu/symbols.tsv").write_text(symbols)
            (root / "program").touch()
            sections = {name: SimpleNamespace(offset=0, size=0) for name in DATA}
            sections[".text"] = SimpleNamespace(addr=0x100, offset=0x80, size=address - 0x100)
            project = {"version": [{"name": "eu", "program": "TEST_000.00", "country": "EU",
                                    "hash": "0" * 64, "description": "Test disc."}]}
            with patch("report.dump", return_value=root / "program"), \
                    patch("report.Elf", reader(program(sections, 0x400))), patch("sys.stdout", io.StringIO()):
                report_version(root, project, "eu")
            rows = (root / "build/eu/functions.tsv").read_text().splitlines()[1:]
            return {row.split("\t")[0]: row.split("\t")[4] for row in rows}

    def test_register_pin_spelled_asm_is_fuzzy_without_any_other_assembly(self):
        states = self.states({"src/menu.c": 'void menuGfx(void) {\n    register int left asm("$22") = 1;\n}\n'
                                            "void menuTick(void) {\n}\n"})
        self.assertEqual(states, {"menuGfx": "fuzzy", "menuTick": "exact"})

    def test_declared_fakematch_is_fuzzy_without_any_assembly(self):
        text = "void padded(void) {\n    int spare[2];\n}\nvoid clean(void) {\n}\n"
        with patch("report.FAKEMATCHES", frozenset({("frame.c", "padded")})):
            states = self.states({"src/frame.c": text, "src/other.c": "void padded2(void) {\n}\n"})
        self.assertEqual(states, {"padded": "fuzzy", "clean": "exact", "padded2": "exact"})

    def test_declared_fakematch_that_names_no_function_stops_the_report(self):
        with patch("report.FAKEMATCHES", frozenset({("frame.c", "gone")})), self.assertRaisesRegex(SystemExit, "gone"):
            self.states({"src/frame.c": "void clean(void) {\n}\n"})

    def test_assembly_named_only_in_comments_and_strings_stays_exact(self):
        states = self.states({"src/note.c": '// __asm__ and asm(\nvoid note(void) {\n    puts("asm");\n}\n'})
        self.assertEqual(states, {"note": "exact"})

    def test_assembly_hidden_in_macros_is_fuzzy_only_where_used(self):
        states = self.states({
            "include/pins.h": '#define PIN(reg) \\\n    register int pinned asm(reg)\n',
            "src/lib/include/slots.h": '#include "pins.h"\n#define SLOT() { PIN("$3"); }\n'
                                       "#define PLAIN() (1)\n",
            "src/lib/used.c": '#include "include/slots.h"\nvoid nested(void) {\n    SLOT();\n}\n'
                              "void clean(void) {\n    PLAIN();\n}\n",
            "src/lib/unused.c": '#include "include/slots.h"\nvoid unused(void) {\n    PLAIN();\n}\n',
            "src/local.c": '#define BARRIER __asm__("")\nvoid barrier(void) {\n    BARRIER;\n}\n',
            "src/sync.c": '#include "eesync.h"\nvoid waits(void) {\n    EE_SYNC();\n}\n',
            "src/version.c": '#ifdef VERSION_US_2_0\n#define ONLY __asm__("")\n#else\n#define ONLY\n#endif\n'
                             "void elsewhere(void) {\n    ONLY;\n}\n",
        })
        self.assertEqual(states, {"nested": "fuzzy", "clean": "exact", "unused": "exact", "barrier": "fuzzy",
                                  "waits": "exact", "elsewhere": "exact"})

    def test_assembly_hidden_in_inline_functions_is_fuzzy_in_each_caller(self):
        states = self.states({
            "include/irq.h": 'static inline void off(void) {\n    if (1) { __asm__("di"); }\n}\n'
                             "static __inline__ int twice(int a) {\n    return a * 2;\n}\n"
                             "#define QUIET() off()\n",
            "src/irq.c": '#include "irq.h"\nvoid direct(void) {\n    off();\n}\n'
                         "void throughMacro(void) {\n    QUIET();\n}\n"
                         "void plain(void) {\n    twice(1);\n}\n",
        })
        self.assertEqual(states, {"direct": "fuzzy", "throughMacro": "fuzzy", "plain": "exact"})

    def test_include_that_names_no_file_stops_the_report(self):
        with self.assertRaisesRegex(SystemExit, "which is no file"):
            self.states({"src/gone.c": '#include "gone.h"\nvoid gone(void) {\n}\n'})


class HandWritten(unittest.TestCase):
    BODY = 'void spin(void) {\n%s    __asm__("nop");\n}\n'

    def states(self, text):
        with patch("report.HAND_WRITTEN", frozenset({("spin.c", "spin")})):
            return InlineAssembly.states(self, {"src/spin.c": text})

    def test_listed_routine_with_evidence_is_exact(self):
        for comment in ("    /* Hand-written assembly: a fixed register. */\n",
                        "    // Hand-written assembly: a fixed register.\n"):
            self.assertEqual(self.states(self.BODY % comment), {"spin": "exact"})

    def test_listed_routine_without_evidence_fails(self):
        for text in (self.BODY % "",
                     self.BODY % "    /* A fixed register. */\n",
                     self.BODY % "    /* Hand-written assembly: */\n",
                     self.BODY % '    puts("/* Hand-written assembly: a fixed register. */");\n',
                     "/* Hand-written assembly: outside the body. */\n" + self.BODY % ""):
            with self.assertRaisesRegex(SystemExit, "holds no 'Hand-written assembly:' comment"):
                self.states(text)

    def test_listed_name_that_no_source_defines_fails(self):
        with self.assertRaisesRegex(SystemExit, "names no function"):
            self.states("void other(void) {\n}\n")

    def test_the_list_holds_the_26_routines_and_each_states_its_evidence(self):
        self.assertEqual(len(HAND_WRITTEN), 26)
        repo = Path(__file__).resolve().parents[1]
        for path, name in sorted(HAND_WRITTEN):
            text = (repo / "src" / path).read_text()
            source = blank_non_code(text)
            found = definition_of(name).search(source)
            self.assertIsNotNone(found, name)
            require_evidence(path, name, text[found.end():body_end(source, found.end())])


class PartialCMatches(unittest.TestCase):
    def test_generated_progress_splits_only_matched_bytes(self):
        repo = Path(__file__).resolve().parents[1]
        with tempfile.TemporaryDirectory(dir=repo) as scratch:
            root = Path(scratch)
            v = root / "versions/eu"
            v.mkdir(parents=True)
            src = root / "src"
            src.mkdir()
            write_program_project(root, repo)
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
            write_hardware_header(root)
            with (patch("report.dump", return_value=src / "clean.c"),
                  patch("report.Elf", reader(elf)), patch.object(sys, "argv", ["report", scratch, "eu"]),
                  patch("sys.stdout", new_callable=io.StringIO) as output):
                main()
            result = json.loads((root / "progress.json").read_text())
            self.assertEqual(result["schema"], 2)
            self.assertEqual(result["docs"], "docs/Artifacts")
            cart, = result["carts"]
            self.assertEqual(set(cart), {"id", "version", "kind", "rom_size", "header", "blobs",
                                         "code", "functions", "data", "packed_rom", "sha256", "region",
                                         "description", "container"})
            self.assertEqual(cart["packed_rom"], dict(exact=0, fuzzy=0, total=0))
            self.assertEqual(cart["functions"], dict(matched=6, exact=2, fuzzy=4, asm=1, total=7))
            self.assertEqual(cart["code"], dict(matched=112, exact=48, fuzzy=64, asm=16, total=128,
                                                packed=dict(exact=0, fuzzy=0, total=0)))
            self.assertEqual(cart["data"], dict(matched=64, exact=48, fuzzy=16, total=96,
                                                packed=dict(exact=0, total=0)))
            readme = (root / "README.md").read_text()
            self.assertTrue(readme.startswith("before\n<!-- progress -->"))
            self.assertTrue(readme.endswith("<!-- /progress -->\nafter"))
            self.assertNotIn("Matched = exact + fuzzy", readme)
            self.assertNotIn("exact 2   fuzzy 4", readme)
            # There are no blobs, so code weighs 80/92 and data 12/92: (80 * 48/128 + 12 * 48/96) / 92, and with the
            # fuzzy bytes (80 * 112/128 + 12 * 64/96) / 92.
            self.assertIn("all  [███████▒▒▒▒▒▒▒▒▒░░░░]  39.13% (~84.78%)", readme)
            self.assertIn("code      [███████▒▒▒▒▒▒▒▒▒▒░░░]  37.50% (~87.50%)  48 of 128", readme)
            self.assertIn("data      [██████████▒▒▒░░░░░░░]  50.00% (~66.66%)  48 of 96", readme)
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
            write_program_project(root, repo)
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

            # Each object of a source is compiled by itself, with the number in its own name and the version as defines.
            rule = (repo / "Makefile").read_text().split("define C_RULE\n")[1].split("endef")[0]
            self.assertIn("$(1): src/$(basename $(patsubst $(B)/obj/%,%,$(basename $(1)))) ", rule)
            self.assertIn(" $$(VERSION_DEF) -DOBJECT_$(patsubst .%,%,$(suffix $(basename $(1)))) -- ", rule)
            compiled = [line.split()[2:] for line in (build / "units.mk").read_text().splitlines() if line.startswith("C_OBJS := ")]
            self.assertEqual(compiled, [[base + str(o) + ".o" for o in (1, 10)]])

            project = {"version": [{"name": version, "program": "TEST_000.00", "country": "EU",
                                    "hash": "0" * 64, "description": "Test disc."}]}
            with patch("report.dump", return_value=root / src), patch("report.Elf", reader(split.elf)), \
                    patch("report.HAND_WRITTEN", frozenset()):
                cart = report_version(root, project, version)
            self.assertEqual(cart["functions"], dict(matched=2, exact=2, fuzzy=0, asm=0, total=4))
            self.assertEqual(cart["code"], dict(matched=0x20, exact=0x20, fuzzy=0, asm=0, total=0x40,
                                                packed=dict(exact=0, fuzzy=0, total=0)))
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
            project = {"version": [{"name": version, "program": "TEST_000.00", "country": "US",
                                    "hash": "0" * 64, "description": "Test disc."}]}

            spans = [Span("padding", 0, 4, "padding")]
            with patch("report.dump", return_value=rom), patch("report.Elf", reader(elf)), \
                    patch("report.decode_blobs", return_value=spans):
                cart = report_version(root, project, version)

            self.assertEqual(cart["functions"], dict(matched=1, exact=1, fuzzy=0, asm=0, total=3))
            self.assertEqual(cart["code"], dict(matched=0x20, exact=0x20, fuzzy=0, asm=0, total=0x40,
                                                packed=dict(exact=0, fuzzy=0, total=0)))
            function_map = json.loads((root / "docs" / "Artifacts" / f"map-{version}.json").read_text())
            self.assertEqual(function_map["blobs"], [])
            self.assertEqual(cart["blobs"], dict(decoded=0, estimate=0, total=0))
            self.assertEqual(cart["container"]["total"], 0x100 - cart["code"]["total"] - cart["data"]["total"])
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


class Container(unittest.TestCase):
    def cart(self, rom, units, symbols, sources):
        with tempfile.TemporaryDirectory(dir=Path(__file__).resolve().parents[1]) as scratch:
            root = Path(scratch)
            write_hardware_header(root)
            (root / "versions/eu").mkdir(parents=True)
            (root / "versions/eu/units.tsv").write_text(UNITS_HEAD + units)
            (root / "versions/eu/symbols.tsv").write_text(SYMBOLS_HEAD + symbols)
            (root / "src").mkdir()
            for name, text in sources.items():
                (root / "src" / name).write_text(text)
            (root / "program").touch()
            sections = {name: SimpleNamespace(offset=0, size=0) for name in DATA}
            sections[".text"] = SimpleNamespace(addr=0x100, offset=0x80, size=0x30)
            sections[".vutext"] = SimpleNamespace(addr=0x300, offset=0xC0, size=0x10)
            elf = program(sections, 0x100)
            elf.data = rom
            project = {"version": [{"name": "eu", "program": "TEST_000.00", "country": "EU",
                                    "hash": "0" * 64, "description": "Test disc."}]}
            with patch("report.dump", return_value=root / "program"), patch("report.Elf", reader(elf)), \
                    patch("report.HAND_WRITTEN", frozenset()), patch("sys.stdout", io.StringIO()):
                cart = report_version(root, project, "eu")
            return cart, json.loads((root / "docs/Artifacts/report-eu.json").read_text())

    FIXTURE = ("a.c\t0\ta\t.text\t100\t130\tcode\nvu.vsm\t0\tvu\t.vutext\t300\t310\tcode\n",
               "one\t0x100\t12\tfunc\ta.c\tglobal\ntwo\t0x110\t32\tfunc\ta.c\tglobal\n",
               {"a.c": "void one(void) {\n}\nvoid two(void) {\n}\n", "vu.vsm": ""})

    def test_fill_leaves_the_code_and_vu_microcode_is_code(self):
        cart, objdiff = self.cart(bytes(0x100), *self.FIXTURE)
        # 12 and 32 function bytes, a 4 byte hole between them and 16 bytes of microcode.
        self.assertEqual(cart["code"]["total"], 0x30 - 4 + 0x10)
        self.assertEqual(cart["code"]["exact"], cart["code"]["total"])
        self.assertEqual(cart["container"]["alignment"], dict(code=4, data=0))
        self.assertEqual(cart["code"]["total"] + cart["data"]["total"] + cart["container"]["total"], 0x100)
        self.assertEqual(objdiff["measures"]["matched_code"], str(cart["code"]["total"]))

    def test_fill_that_is_not_zero_stops_the_report(self):
        rom = bytearray(0x100)
        rom[0x80 + 12] = 1
        with self.assertRaisesRegex(SystemExit, "not zero bytes"):
            self.cart(bytes(rom), *self.FIXTURE)


class ReadmeCards(unittest.TestCase):
    def test_block_is_one_table_card_per_version_and_passes_the_readme_guard(self):
        repo = Path(__file__).resolve().parents[1]
        carts = json.loads((repo / "progress.json").read_text())["carts"]
        block = report_module.readme_block_from_carts(report_module.load_project(repo), carts)

        lines = block.split("\n")
        heads = [i for i, line in enumerate(lines) if line.startswith("| ") and "SHA256" in line]
        self.assertEqual([lines[i].split()[1] for i in heads], [c["version"] for c in carts])
        for i in heads:
            self.assertEqual(lines[i - 1], "")
            self.assertEqual(lines[i + 1], "|---|")
            labels = re.findall(r"<code>(\S+) ", lines[i + 2])
            self.assertEqual(labels, ["code", "data", "functions", "blobs", "linking"])
        self.assertNotIn("n/a", block.lower())

        committed = (repo / "README.md").read_text()
        self.assertIn(block, committed)
        with tempfile.TemporaryDirectory(dir=repo) as scratch:
            (Path(scratch) / "README.md").write_text(committed)
            self.assertEqual(readme_guard.check(Path(scratch)), [])


class ObjdiffReport(unittest.TestCase):
    def test_units_sum_to_totals_and_progress_and_name_real_files(self):
        repo = Path(__file__).resolve().parents[1]
        with tempfile.TemporaryDirectory(dir=repo) as scratch:
            root = Path(scratch)
            v = root / "versions/eu"
            v.mkdir(parents=True)
            (root / "src/lib").mkdir(parents=True)
            write_program_project(root, repo)
            (root / "README.md").write_text("<!-- progress -->old<!-- /progress -->")
            (v / "units.tsv").write_text(
                UNITS_HEAD +
                "lib/multi.c\t0\tmulti\t.text\t100\t120\tcode\n"
                "lib/multi.c\t1\tmulti\t.text\t120\t140\tcode\n"
                "mixed.c\t0\tmixed\t.text\t140\t160\tcode\n"
                "hand.S\t0\thand\t.text\t160\t170\tcode\n"
                "mixed.c\t0\tmixed\t.data\t200\t210\tdata\n"
                "incl.c\t0\tincl\t.data\t210\t220\tdata\n"
                "clean.c\t0\tclean\t.data\t220\t240\tdata\n"
                "dump.c\t0\tdump\t.data\t240\t248\tdata\n"
            )
            (v / "symbols.tsv").write_text(
                SYMBOLS_HEAD +
                "a\t0x100\t32\tfunc\tlib/multi.c\tglobal\n"
                "b\t0x120\t32\tfunc\tlib/multi.c\tglobal\n"
                "c\t0x140\t16\tfunc\tmixed.c\tglobal\n"
                "d\t0x150\t8\tfunc\tmixed.c\tglobal\n"
                "e\t0x158\t8\tfunc\tmixed.c\tglobal\n"
                "h\t0x160\t16\tfunc\thand.S\tglobal\n"
            )
            (root / "src/lib/multi.c").write_text(
                '#ifdef OBJECT_0\nint a(void) { return 1; }\n'
                '#elif defined(OBJECT_1)\n__asm__(".include \\"asm/fn/b.s\\"");\n#endif\n'
            )
            (root / "src/mixed.c").write_text(
                'int c(void) { return 1; }\nvoid d(void) { __asm__(""); }\n__asm__(".include \\"asm/fn/e.s\\"");\n'
            )
            (root / "src/incl.c").write_text('#include "asm/data/incl.c.0/data.s"\n')
            (root / "src/clean.c").write_text("int value = 1;\n")
            (root / "src/hand.S").touch()
            sections = {name: SimpleNamespace(offset=0, size=0) for name in DATA}
            sections[".text"] = SimpleNamespace(addr=0x100, offset=0x80, size=0x80)
            sections[".data"] = SimpleNamespace(addr=0x200, offset=0x100, size=0x48)
            write_hardware_header(root)
            with (patch("report.dump", return_value=root / "src/clean.c"),
                  patch("report.Elf", reader(program(sections, 0x200))),
                  patch.object(sys, "argv", ["report", scratch, "eu"]),
                  patch("sys.stdout", new_callable=io.StringIO)):
                main()
            report = json.loads((root / "docs/Artifacts/report-eu.json").read_text())
            cart, = json.loads((root / "progress.json").read_text())["carts"]

            self.assertEqual(report["version"], 2)
            units = {u["name"]: u for u in report["units"]}
            self.assertEqual(list(units), ["lib/multi.c.0", "lib/multi.c.1", "mixed.c.0", "hand.S.0",
                                           "incl.c.0", "clean.c.0", "dump.c.0"])
            totals = report["measures"]
            for key in ("total_code", "matched_code", "total_data", "matched_data", "total_functions",
                        "matched_functions", "complete_code", "complete_data", "total_units", "complete_units"):
                self.assertEqual(int(totals[key]), sum(int(u["measures"][key]) for u in units.values()), key)
                for category in report["categories"]:
                    self.assertEqual(
                        int(category["measures"][key]),
                        sum(int(u["measures"][key]) for u in units.values()
                            if category["id"] in u["metadata"]["progress_categories"]), key)
            self.assertEqual(
                [totals[k] for k in ("total_code", "matched_code", "total_data", "matched_data")],
                [str(cart["code"]["total"]), str(cart["code"]["exact"]),
                 str(cart["data"]["total"]), str(cart["data"]["exact"])])
            self.assertEqual((totals["total_functions"], totals["matched_functions"]),
                             (cart["functions"]["total"], cart["functions"]["exact"]))
            self.assertEqual((totals["matched_code"], totals["matched_data"], totals["matched_functions"]),
                             ("64", "32", 3))
            self.assertEqual((totals["complete_units"], totals["complete_code"], totals["complete_data"]),
                             (3, "48", "32"))
            self.assertEqual(totals["fuzzy_match_percent"], round(100 * cart["code"]["matched"] / 112, 4))
            self.assertEqual([(f["name"], f["size"], f["fuzzy_match_percent"], f["metadata"]["virtual_address"])
                              for f in units["mixed.c.0"]["functions"]],
                             [("c", "16", 100.0, "320"), ("d", "8", 99.99, "336"), ("e", "8", 0.0, "344")])
            for name, unit in units.items():
                source = unit["metadata"].get("source_path")
                if name == "dump.c.0":
                    self.assertIsNone(source)
                else:
                    self.assertTrue((root / source).is_file(), name)
            self.assertEqual(units["lib/multi.c.1"]["metadata"]["progress_categories"], ["sdk"])


if __name__ == "__main__":
    unittest.main()
