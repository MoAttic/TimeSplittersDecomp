"""Unit test of the code word count and multi-version helpers: python3 -I tools/test_split.py"""
import os
import struct
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from cc import compare_nops, div_nops, ee_la, hazards, lis_slots, lui_constant, pool_labels, pool_loads, r5900_hilo_div, r5900_mfc1_mult, r5900_mult, r5900_sqrt  # noqa: E402
from project import dump, load, versions  # noqa: E402
from report import active_source, dump_data_paths, dump_data_unit  # noqa: E402
from setup import program_of  # noqa: E402
from symbols import read_symbols, source_names  # noqa: E402
from split import Splitter, code_words, data_asm, function_asm, vu_words  # noqa: E402


class LocalIncludes(unittest.TestCase):
    def test_duplicate_helpers_keep_their_own_body_and_jump_target(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            table = root / "symbols.tsv"
            table.write_text(
                "name\taddress\tsize\tkind\tunit\tbinding\n"
                "_fpadd_parts\t0x002e3c08\t4\tfunc\tlib/gcc/fp-bit.c\tlocal\n"
                "_fpadd_parts\t0x002e2f40\t4\tfunc\tlib/gcc/dp-bit.c\tlocal\n"
                "caller\t0x002e4000\t8\tfunc\tlib/gcc/dp-bit.c\tglobal\n"
            )
            split = Splitter.__new__(Splitter)
            split.symbols, split.functions = read_symbols(table)
            split.auto = {}
            split.insn = {0x2e2f40: ("nop", ""), 0x2e3c08: ("jr", "$31"),
                          0x2e4000: ("jal", "2e2f40"), 0x2e4004: ("jal", "2e3c08")}
            (root / "fn").mkdir()
            (root / "fn" / "_fpadd_parts.s").touch()
            split.write_function_includes(root)
            files = {p.stem: p.read_text() for p in (root / "fn").glob("*.s")}
            dp, fp = "_fpadd_parts__002e2f40", "_fpadd_parts__002e3c08"
            self.assertEqual(set(files), {dp, fp, "caller"})
            self.assertIn(dp + ":\n\tnop\n", files[dp])
            self.assertIn(fp + ":\n\tjr\t$31\n", files[fp])
            self.assertIn("jal\t" + dp + "\n\tjal\t" + fp, files["caller"])


class SourceNames(unittest.TestCase):
    ROWS = (("state", 0x100, "local"), ("state", 0x200, "global"), ("near.105", 0x104, "local"), ("rot.1", 0x108, "local"),
            ("rot.2", 0x10c, "local"), ("gp.6", 0x118, "local"),
            ("count.9", 0x110, "local"), ("count", 0x204, "global"), ("plain", 0x114, "global"))
    UNITS = {("a.c", 0): [(".sdata", 0x100, 0x200)], ("b.c", 0): [(".sdata", 0x200, 0x300)]}

    def names(self):
        with tempfile.TemporaryDirectory() as tmp:
            table = Path(tmp) / "symbols.tsv"
            table.write_text("name\taddress\tsize\tkind\tunit\tbinding\n" + "".join(
                "%s\t0x%08x\t4\tdata\tx.c\t%s\n" % row for row in self.ROWS))
            return source_names(table, self.UNITS)

    def test_a_static_reads_its_plain_name_in_its_own_object(self):
        names = self.names()
        self.assertEqual(names["a.c", 0]["state__00000100"], ("state", "local"))
        self.assertEqual(names["b.c", 0]["state__00000200"], ("state", "global"))
        self.assertEqual(names["a.c", 0]["near.105"], ("near", "local"))

    def test_a_shared_plain_name_keeps_its_label(self):
        names = self.names()["a.c", 0]
        for label in ("rot.1", "rot.2", "count.9", "plain", "gp.6"):
            self.assertNotIn(label, names)

    def test_only_a_global_label_leaves_its_object(self):
        split = Splitter.__new__(Splitter)
        split.symbols, split.auto = {0x100: ["state__00000100"], 0x104: ["shared"]}, {}
        split.names = {"state__00000100": ("state", "local")}
        lines = []
        split.emit_labels(lines, 0x100)
        split.emit_labels(lines, 0x104)
        self.assertEqual(lines, ["\t.local state", "state:", "\t.globl shared", "shared:"])


class PoolLoads(unittest.TestCase):
    def test_a_named_pool_load_goes_through_the_global_pointer(self):
        with tempfile.TemporaryDirectory() as tmp:
            (Path(tmp) / "pool.s").write_text(
                '\t.pushsection .lit4,"aw",@progbits\n\t.globl rate\nrate:\n\t.word\t0x3f800000\n\t.popsection\n'
                '\t.pushsection .sdata,"aw",@progbits\n\t.globl other\nother:\n\t.word\t0\n\t.popsection\n')
            body = ['\t.include "pool.s"', "\tl.s\t$f0,rate", "\tl.s\t$f1,other", "\tl.s\t$f2,8($sp)"]
            names = pool_labels(body, [tmp])
        self.assertEqual(names, {"rate"})
        self.assertEqual(pool_loads(body, names),
                         [body[0], "\tlwc1\t$f0,%gp_rel(rate)($28)", body[2], body[3]])


class CodeWords(unittest.TestCase):
    def test_counts_code_words_by_section(self):
        lines = ["glabel:", "\taddiu\t$sp,$sp,-16", "\t.word\t0x4a0003bc", "\t.word\t0x000002ff", "\tjr\t$ra"]
        linemap = {2: (".text", 0x100), 3: (".text", 0x104), 4: (".vutext", 0x0), 5: (".text", 0x108)}
        self.assertEqual(code_words(lines, linemap), {".text": 1, ".vutext": 1})

    def test_data_words_are_not_counted(self):
        lines = ["\t.word\t0x00000001, 0x00000002", "\tnop"]
        linemap = {2: (".text", 0x0)}
        self.assertEqual(code_words(lines, linemap), {})

    def test_no_word_gives_zero(self):
        self.assertEqual(sum(code_words(["\tnop"], {1: (".text", 0)}).values()), 0)


class VuWords(unittest.TestCase):
    def test_counts_every_word_of_vutext_alone(self):
        pieces = [(".text", ".text", 0x0, 0x40), (".vutext", ".vutext", 0x0, 0x20),
                  (".vutext.p1", ".vutext", 0x0, 0x8), (".data", ".data", 0x0, 0x10)]
        self.assertEqual(vu_words(pieces), 10)


class FunctionAssembly(unittest.TestCase):
    def test_function_body_has_scoped_labels_and_restores_assembler_state(self):
        insn = {0x100: ("beq", "$2,$3,108"), 0x104: ("nop", ""),
                0x108: ("jr", "$ra"), 0x10c: ("nop", "")}
        lines = function_asm("sample", 0x100, 0x110, insn, {}, {}, lambda _addr: 0)
        self.assertIn("\t.set arch=r5900", lines)
        self.assertIn("\t.pushsection .text,\"ax\",@progbits", lines)
        self.assertIn("\t.p2align 3", lines)
        self.assertIn(".Lsample_00000108:", lines)
        self.assertIn("\t.set noreorder", lines)
        self.assertEqual(lines[-4:], ["\t.popsection", "\t.set pop", "\t.set reorder", "\t.set at"])

    def test_unrecognized_instruction_keeps_its_word(self):
        lines = function_asm("odd", 0x200, 0x204, {0x200: ("(bad)", "")}, {}, {},
                             lambda _addr: 0x12345678)
        self.assertIn("\t.word\t0x12345678", lines)

    def test_r5900_instruction_uses_r5900_architecture(self):
        lines = function_asm("pipe", 0x300, 0x304, {0x300: ("mult", "$4,$4,$3")}, {}, {},
                             lambda _addr: 0)
        self.assertIn("\t.set arch=r5900", lines)
        self.assertIn("\tmult\t$4,$4,$3", lines)
        self.assertEqual(lines[-4:], ["\t.popsection", "\t.set pop", "\t.set reorder", "\t.set at"])


class DataAssembly(unittest.TestCase):
    def test_data_asm_wraps_slice_in_pushsection(self):
        class Stub:
            def __init__(self):
                self.sec_addr = {".data": 0x1000}
                self.sec_bytes = {".data": b"\x01\x00\x00\x00\x02\x00\x00\x00"}
                self.symbols = {0x1000: ["tbl"]}
                self.auto = {}

            def label_cuts(self, a, b):
                return []

            def labels_at(self, addr):
                return self.symbols.get(addr, [])

            def emit_labels(self, lines, addr):
                for n in self.labels_at(addr):
                    lines.extend(["\t.globl " + n, n + ":"])

            def word(self, sec, addr):
                o = addr - self.sec_addr[sec]
                return int.from_bytes(self.sec_bytes[sec][o:o + 4], "little")

            def emit_data(self, lines, sec, a, b):
                lines.append("\t.word\t0x%08x" % self.word(sec, a))

        lines = data_asm(Stub(), ".data", ".data", 0x1000, 0x1008, 0x1000, 0x1004)
        self.assertIn('\t.pushsection .data,"aw",@progbits', lines)
        self.assertEqual(lines[-2:], ["\t.popsection", "\t.set pop"])


class DumpDataUnits(unittest.TestCase):
    def test_a_path_of_only_data_pieces_is_a_dump_data_path(self):
        with tempfile.TemporaryDirectory() as tmp:
            table = Path(tmp) / "units.tsv"
            table.write_text(
                "path\tobject\tbinary_name\tregion\tstart\tend\tkind\n"
                "d.c\t0\td.c\t.data\t0x10\t0x20\tdata\n"
                "d.c\t0\td.c\t.rodata\t0x30\t0x40\tdata\n"
                "m.c\t0\tm.c\t.text\t0x50\t0x60\tcode\n"
                "m.c\t0\tm.c\t.data\t0x60\t0x70\tdata\n"
                "e.c\t0\te.c\t-\t-\t-\tnone\n")
            self.assertEqual(dump_data_paths(table), {"d.c"})

    def test_a_missing_source_of_a_data_path_links_from_the_dump(self):
        with tempfile.TemporaryDirectory() as tmp:
            self.assertTrue(dump_data_unit(tmp, "d.c", {"d.c"}))

    def test_an_existing_source_file_is_never_a_dump_unit(self):
        with tempfile.TemporaryDirectory() as tmp:
            (Path(tmp) / "src").mkdir()
            (Path(tmp) / "src" / "d.c").write_text("int x;\n")
            self.assertFalse(dump_data_unit(tmp, "d.c", {"d.c"}))

    def test_a_missing_source_of_a_code_path_fails(self):
        with tempfile.TemporaryDirectory() as tmp:
            with self.assertRaises(SystemExit):
                dump_data_unit(tmp, "m.c", {"d.c"})


class MultiVersionHelpers(unittest.TestCase):
    def test_project_file_names_each_dump_under_its_version(self):
        root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
        project = load(root)
        self.assertEqual(list(versions(project)), ["us-2.0", "us-1.1", "eu"])
        for name, program in (("us-2.0", "SLUS_200.90"), ("us-1.1", "SLUS_200.90"), ("eu", "SLES_500.78")):
            self.assertEqual(versions(project)[name]["program"], program)
            self.assertEqual(dump(root, project, name), os.path.join(root, "roms", name, program))

    def test_setup_reads_the_program_out_of_a_disc_image(self):
        program = bytearray(52)
        program[:6] = b"\x7fELF\x01\x01"
        struct.pack_into("<HH", program, 16, 2, 8)
        record = bytearray(33) + b"SLUS_200.90;1"
        record[0], record[32] = len(record), len(b"SLUS_200.90;1")
        struct.pack_into("<I", record, 2, 19)
        struct.pack_into("<I", record, 10, len(program))
        root = bytearray(34)
        root[0] = 34
        root[25] = 2
        struct.pack_into("<I", root, 2, 18)
        struct.pack_into("<I", root, 10, 2048)
        disc = bytearray(2048 * 20)
        disc[2048 * 16:2048 * 16 + 6] = b"\x01CD001"
        disc[2048 * 16 + 156:2048 * 16 + 190] = root
        disc[2048 * 18:2048 * 18 + len(record)] = record
        disc[2048 * 19:2048 * 19 + len(program)] = program
        with tempfile.TemporaryDirectory() as tmp:
            image = os.path.join(tmp, "disc.iso")
            with open(image, "wb") as f:
                f.write(disc)
            self.assertEqual(program_of(image, "us-2.0", "SLUS_200.90"), bytes(program))
            self.assertIsNone(program_of(image, "eu", "SLES_500.78"))
            with open(image, "wb") as f:
                f.write(bytes(2048 * 20))
            self.assertIsNone(program_of(image, "us-2.0", "SLUS_200.90"))

    def test_active_source_filters_version_ifdefs(self):
        src = (
            "#ifdef VERSION_US_1_1\n"
            ".include \"asm/data/lv/lv.c.0/rodata.01a8_0400.s\"\n"
            "#elif !defined(VERSION_EU)\n"
            "int x = 60;\n"
            "#else\n"
            "int x = 50;\n"
            "#endif\n"
        )
        self.assertIn("rodata.01a8_0400.s", active_source(src, "us-1.1", 0))
        self.assertNotIn("rodata.01a8_0400.s", active_source(src, "us-2.0", 0))
        self.assertNotIn("rodata.01a8_0400.s", active_source(src, "eu", 0))
        self.assertIn("int x = 60;", active_source(src, "us-2.0", 0))
        self.assertNotIn("int x = 50;", active_source(src, "us-2.0", 0))
        self.assertIn("int x = 50;", active_source(src, "eu", 0))
        self.assertNotIn("int x = 60;", active_source(src, "eu", 0))

    def test_active_source_compound_boolean_expressions(self):
        src = (
            "#if defined(VERSION_US_1_1) || defined(VERSION_EU)\n"
            "int shared = 1;\n"
            "#else\n"
            "int us_only = 2;\n"
            "#endif\n"
        )
        self.assertIn("shared", active_source(src, "us-1.1", 0))
        self.assertIn("shared", active_source(src, "eu", 0))
        self.assertNotIn("shared", active_source(src, "us-2.0", 0))
        self.assertIn("us_only", active_source(src, "us-2.0", 0))

    def test_r5900_mult_handles_named_registers(self):
        self.assertIn(".set\tarch=r5900", r5900_mult("\tmult\t$7,$19,$fp"))
        self.assertIn(".set\tarch=r5900", r5900_mult("\tmultu1\t$sp,$4,$ra"))
        self.assertIn(".set\tarch=r5900", r5900_mult("\tmult1\t$4,$5"))
        self.assertIn(".set\tarch=r5900", r5900_mult("\tmultu1\t$4,$5"))
        self.assertIn(".set\tarch=r5900", r5900_mult("\tsq\t$10,64($29)"))
        self.assertIn(".set\tarch=r5900", r5900_mult("\tlq\t$15,1536($sp)"))
        self.assertEqual(r5900_mult("\tmult\t$4,$3"), "\tmult\t$4,$3")

    def test_r5900_mfc1_mult_encodes_mult_after_mfc1_as_word(self):
        lines = [
            "\tmfc1\t$2,$f1",
            "\tmult\t$3,$2,$3",
            "\tmult\t$4,$5,$6",
            "\tmfc1\t$4,$f2",
            "\tmultu1\t$5,$4,$sp",
            "\tmtc1\t$0,$f2",
            "\tc.lt.s\t$f2,$f12",
            "\tc.eq.s\t$f2,$f12",
            "\tli.s\t$f2,0.00000000000000000000e0",
            "\tc.le.s\t$f2,$f12",
        ]
        self.assertEqual(
            r5900_mfc1_mult(lines),
            [
                "\tmfc1\t$2,$f1",
                "\t.word\t0x00431818",
                "\tmult\t$4,$5,$6",
                "\tmfc1\t$4,$f2",
                "\t.word\t0x709d2819",
                "\tmtc1\t$0,$f2",
                "\t.word\t0x460c1034",
                "\tc.eq.s\t$f2,$f12",
                "\tli.s\t$f2,0.00000000000000000000e0",
                "\t.word\t0x460c1036",
            ],
        )

    def test_lis_slots_keeps_float_compare_out_of_reorder_branch_slot(self):
        lines = [
            "\tc.lt.s\t$f0,$f1",
            "\tb\t$L120",
            "\t.set\tnoreorder",
            "\tc.lt.s\t$f0,$f1",
            "\tb\t$L368",
            "\tli\t$2,1",
            "\t.set\treorder",
        ]
        self.assertEqual(
            lis_slots(lines),
            [
                "\tc.lt.s\t$f0,$f1",
                "\t.set\tnoreorder",
                "\tb\t$L120",
                "\tnop",
                "\t.set\treorder",
                "\t.set\tnoreorder",
                "\tc.lt.s\t$f0,$f1",
                "\tb\t$L368",
                "\tli\t$2,1",
                "\t.set\treorder",
            ],
        )

    def test_compare_nops_inserts_nop_before_label_and_bc1(self):
        lines = [
            "\tc.lt.s\t$f0,$f3",
            "$L120:",
            "\t.set\tnoreorder",
            "\tbc1tl\t$L100",
            "\tsw\t$4,0($6)",
            "\t.set\treorder",
        ]
        self.assertEqual(
            compare_nops(lines),
            [
                "\tc.lt.s\t$f0,$f3",
                "\tnop",
                "$L120:",
                "\t.set\tnoreorder",
                "\tbc1tl\t$L100",
                "\tsw\t$4,0($6)",
                "\t.set\treorder",
            ],
        )

    def test_r5900_sqrt_encodes_ft_field_and_respects_inline_macro(self):
        lines = [
            "\tsqrt.s\t$f0,$f12",
            "\t.macro sqrt.s destination, source",
            "\tsqrt.s\t$f7,$f12",
            "\t.purgem sqrt.s",
            "\tsqrt.s\t$f20,$f12",
            "\tsqrt.s\t$f4,$f12",
        ]
        self.assertEqual(
            r5900_sqrt(lines),
            [
                "\t.word\t0x460c0004",
                "\t.macro sqrt.s destination, source",
                "\tsqrt.s\t$f7,$f12",
                "\t.purgem sqrt.s",
                "\t.word\t0x460c0504",
                "\t.word\t0x460c0104",
            ],
        )

    def test_r5900_hilo_div_wraps_div_after_mflo_or_mfhi_only(self):
        lines = [
            "\tdiv\t$0,$4,$3",
            "\tmflo\t$6",
            "\tmfhi\t$8",
            "\t#comment",
            "\tdiv\t$0,$6,$3",
            "\taddiu\t$2,$2,1",
            "\taddiu\t$3,$3,1",
            "\tdivu\t$0,$8,$2",
        ]
        got = r5900_hilo_div(lines)
        self.assertEqual(got[0], "\tdiv\t$0,$4,$3")
        self.assertIn(".set\tarch=r5900", got[4])
        self.assertEqual(got[7], "\tdivu\t$0,$8,$2")

    def test_ee_la_adds_32_bit_addresses(self):
        lines = ["\t.extern foo, 4", "\t.section .sdata", "bar:", "\t.text", "\tla\t$4,foo", "\tla\t$6,bar", "\tla\t$5,big"]
        self.assertEqual(
            ee_la(lines),
            ["\t.extern foo, 4", "\t.section .sdata", "bar:", "\t.text",
             "\taddiu\t$4,$28,%gp_rel(foo)", "\taddiu\t$6,$28,%gp_rel(bar)",
             "\tlui\t$5,%hi(big)", "\taddiu\t$5,$5,%lo(big)"],
        )
        self.assertEqual(ee_la(["\tla\t$2,table+8"]), ["\tlui\t$2,%hi(table+8)", "\taddiu\t$2,$2,%lo(table+8)"])
        for kept in ("\tla\t$2,table($3)", "\tla\t$2,4096", "\tdla\t$2,table"):
            with self.subTest(kept=kept):
                self.assertEqual(ee_la([kept]), [kept])

    def test_div_nops_keeps_mfc1_out_of_jal_delay_slot(self):
        lines = ["\tmfc1\t$4,$f0", "\tjal\tfoo"]
        self.assertEqual(div_nops(lines), ["\tmfc1\t$4,$f0", "\t.set\tnoreorder", "\tjal\tfoo", "\tnop", "\t.set\treorder"])

    def test_div_nops_moves_mtc1_out_of_a_noreorder_branch_slot(self):
        lines = ["\t.set\tnoreorder", "\tbeq\t$3,$0,$L9", "\tmtc1\t$2,$f0", "\t.set\treorder"]
        self.assertEqual(div_nops(lines), ["\t.set\tnoreorder", "\tmtc1\t$2,$f0", "\tbeq\t$3,$0,$L9", "\tnop",
                                           "\t.set\treorder"])

    def test_div_nops_leaves_mtc1_after_a_reorder_branch(self):
        lines = ["\t.set\treorder", "\tbeq\t$3,$0,$L9", "\tmtc1\t$2,$f0", "\tcvt.s.w\t$f0,$f0"]
        self.assertEqual(div_nops(lines), lines)

    def test_div_nops_pads_sqrt_s_with_two_nops(self):
        lines = ["\tadd.s\t$f0,$f1,$f2", "\tsqrt.s\t$f0,$f0"]
        self.assertEqual(div_nops(lines), ["\tadd.s\t$f0,$f1,$f2", "\tnop", "\tnop", "\tsqrt.s\t$f0,$f0"])


class Hazards(unittest.TestCase):
    def test_puts_nop_between_mfc1_and_branch_that_reads_it(self):
        lines = ["\tmfc1\t$2,$f0", "\tbne\t$18,$2,$L5"]
        self.assertEqual(hazards(lines), ["\tmfc1\t$2,$f0", "\tnop", "\tbne\t$18,$2,$L5"])

    def test_leaves_mfc1_before_other_readers_alone(self):
        for reader in ("\tandi\t$2,$2,0x7ff", "\tsw\t$2,252($16)", "\tmult\t$2,$2,$20"):
            lines = ["\tmfc1\t$2,$f0", reader]
            self.assertEqual(hazards(lines), lines)

    def test_leaves_mfc1_before_branch_that_does_not_read_it_alone(self):
        lines = ["\tmfc1\t$2,$f0", "\tbne\t$3,$0,$L5"]
        self.assertEqual(hazards(lines), lines)


class LiSSlots(unittest.TestCase):
    SIX = "\tli.s\t$f0,6.00000000000000000000e0"

    def test_keeps_li_s_out_of_return_delay_slot(self):
        lines = [self.SIX, "\tj\t$31"]
        self.assertEqual(lis_slots(lines), [self.SIX, "\t.set\tnoreorder", "\tj\t$31", "\tnop", "\t.set\treorder"])

    def test_keeps_li_s_out_of_branch_delay_slot(self):
        lines = [self.SIX, "", "\tbne\t$3,$2,$L3"]
        self.assertEqual(lis_slots(lines),
                         [self.SIX, "", "\t.set\tnoreorder", "\tbne\t$3,$2,$L3", "\tnop", "\t.set\treorder"])

    def test_leaves_lit4_constants_alone(self):
        lines = ["\tli.s\t$f0,1.10000002384185791016e0", "\tj\t$31"]
        self.assertEqual(lis_slots(lines), lines)

    def test_leaves_slots_the_compiler_filled_alone(self):
        lines = [self.SIX, "\t.set\tnoreorder", "\tj\t$31", "\tadd.s\t$f0,$f13,$f0", "\t.set\treorder"]
        self.assertEqual(lis_slots(lines), lines)

    def test_leaves_li_s_before_other_instructions_alone(self):
        lines = [self.SIX, "\tadd.s\t$f0,$f12,$f0", "\tj\t$31"]
        self.assertEqual(lis_slots(lines), lines)

    def test_only_round_nonzero_constants_use_lui(self):
        self.assertTrue(lui_constant("6.00000000000000000000e0"))
        self.assertTrue(lui_constant("-1.00000000000000000000e0"))
        self.assertFalse(lui_constant("1.10000002384185791016e0"))
        self.assertFalse(lui_constant("0.00000000000000000000e0"))


if __name__ == "__main__":
    unittest.main()
