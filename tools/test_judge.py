"""Tests of tools/judge.py. Every tree is made in a scratch folder, so no dump is needed."""
import io
import json
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
import judge  # noqa: E402

UNITS_HEAD = "path\tobject\tbinary_name\tregion\tstart\tend\tkind\n"
SYMBOLS_HEAD = "name\taddress\tsize\tkind\tunit\tbinding\n"


class Tree(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = Path(folder.name)
        (self.root / "versions/eu").mkdir(parents=True)
        (self.root / "src").mkdir()

    def write(self, units, symbols, sources):
        (self.root / "versions/eu/units.tsv").write_text(UNITS_HEAD + units)
        (self.root / "versions/eu/symbols.tsv").write_text(SYMBOLS_HEAD + symbols)
        for name, text in sources.items():
            (self.root / "src" / name).write_text(text)

    def states(self):
        rows, data = judge.states(str(self.root), "eu")
        return {row[0]: (row[4], row[6]) for row in rows}, data


class Functions(Tree):
    def test_written_c_and_hand_assembly_stand_and_a_stub_does_not(self):
        self.write(
            "a.c\t0\ta\t.text\t100\t120\tcode\nhand.S\t0\thand\t.text\t120\t130\tcode\n",
            "written\t0x100\t16\tfunc\ta.c\tglobal\nstub\t0x110\t16\tfunc\ta.c\tglobal\n"
            "original\t0x120\t16\tfunc\thand.S\tglobal\n",
            {"a.c": 'int written(void) { return stub(); }\n__asm__(".include \\"asm/fn/stub.s\\"");\n',
             "hand.S": ""})
        states, _data = self.states()
        self.assertEqual(states, {"written": ("exact", "src/a.c"), "stub": ("unmatched", ""),
                                  "original": ("exact", "")})

    def test_each_object_reads_its_own_body(self):
        self.write(
            "a.c\t0\ta\t.text\t100\t110\tcode\na.c\t1\ta\t.text\t110\t120\tcode\n",
            "helper\t0x100\t16\tfunc\ta.c\tlocal\nhelper\t0x110\t16\tfunc\ta.c\tlocal\n",
            {"a.c": '#ifdef OBJECT_0\nint helper(void) { return 0; }\n'
                    '#else\n__asm__(".include \\"asm/fn/helper.s\\"");\n#endif\n'})
        rows, _data = judge.states(str(self.root), "eu")
        self.assertEqual([row[4] for row in rows], ["exact", "unmatched"])

    def test_a_declared_fakematch_stands_as_fuzzy(self):
        self.write("a.c\t0\ta\t.text\t100\t110\tcode\n", "padded\t0x100\t16\tfunc\ta.c\tglobal\n",
                   {"a.c": "void padded(void) {\n}\n"})
        with patch("judge.FAKEMATCHES", frozenset({("a.c", "padded")})):
            states, _data = self.states()
        self.assertEqual(states, {"padded": ("fuzzy", "src/a.c")})

    def test_a_fakematch_that_names_no_function_stops_the_judge(self):
        self.write("a.c\t0\ta\t.text\t100\t110\tcode\n", "clean\t0x100\t16\tfunc\ta.c\tglobal\n",
                   {"a.c": "void clean(void) {\n}\n"})
        with patch("judge.FAKEMATCHES", frozenset({("a.c", "gone")})), self.assertRaisesRegex(SystemExit, "gone"):
            self.states()


class Data(Tree):
    def test_data_stands_unless_a_function_is_open_or_it_is_dump_data(self):
        self.write(
            "open.c\t0\topen\t.text\t100\t110\tcode\ndone.c\t0\tdone\t.text\t110\t120\tcode\n"
            "open.c\t0\topen\t.data\t200\t210\tdata\ndone.c\t0\tdone\t.data\t210\t220\tdata\n"
            "incl.c\t0\tincl\t.data\t220\t230\tdata\nraw.c\t0\traw\t.data\t230\t240\tdata\n"
            "held.c\t0\theld\t.data\t240\t250\tdata\n",
            "stub\t0x100\t16\tfunc\topen.c\tglobal\nwritten\t0x110\t16\tfunc\tdone.c\tglobal\n",
            {"open.c": '__asm__(".include \\"asm/fn/stub.s\\"");\n', "done.c": "void written(void) {\n}\n",
             "incl.c": '#include "asm/data/incl.c.0/data.s"\n', "held.c": "int held = 1;\n"})
        (self.root / "versions/eu/asm_fallback.txt").write_text("held.c\n")
        _states, data = self.states()
        self.assertEqual(data, [[0x210, 0x220]])

    def test_the_judge_writes_the_tables_the_report_reads(self):
        self.write("a.c\t0\ta\t.text\t100\t110\tcode\na.c\t0\ta\t.data\t200\t210\tdata\n",
                   "clean\t0x100\t16\tfunc\ta.c\tglobal\n", {"a.c": "void clean(void) {\n}\n"})
        with patch("sys.stdout", io.StringIO()):
            judge.judge(str(self.root), "eu")
        build = self.root / "build/eu"
        self.assertEqual((build / "functions.tsv").read_text(),
                         "name\taddress\tsize\tunit\tstate\tscore\tsource\n"
                         "clean\t0x00000100\t16\ta.c\texact\t1.0\tsrc/a.c\n")
        self.assertEqual(json.loads((build / "data-exact.json").read_text()), [[0x200, 0x210]])


if __name__ == "__main__":
    unittest.main()
