"""Unit tests for tools/cc.py: python3 -I tools/test_cc.py"""
import os
import shutil
import subprocess
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from cc import div_nops, r5900_mult  # noqa: E402


class DivNopsDelaySlotTests(unittest.TestCase):
    def test_skips_instruction_whose_dst_is_read_by_intervening_load(self):
        body = [
            "\tmult\t$2,$20,$2",
            "\tlui\t$1,0x4334",
            "\tmtc1\t$1,$f0",
            "\tdaddu\t$4,$17,$0",
            "\taddu\t$2,$2,$3",
            "\tlwc1\t$f12,24($2)",
            "\tmul.s\t$f12,$f12,$f1",
            "\t.set\tnoreorder",
            "\t.set\tnomacro",
            "\tjal\tmatrixRotY",
            "\tdiv.s\t$f12,$f12,$f0",
        ]
        got = div_nops(body)
        self.assertEqual(
            got,
            [
                "\tmult\t$2,$20,$2",
                "\tlui\t$1,0x4334",
                "\tmtc1\t$1,$f0",
                "\taddu\t$2,$2,$3",
                "\tlwc1\t$f12,24($2)",
                "\tmul.s\t$f12,$f12,$f1",
                "\t.set\tnoreorder",
                "\t.set\tnomacro",
                "\tnop",
                "\tnop",
                "\tdiv.s\t$f12,$f12,$f0",
                "\tjal\tmatrixRotY",
                "\tdaddu\t$4,$17,$0",
            ],
        )

    def test_falls_back_to_nop_when_all_prior_insns_depend_on_tail(self):
        body = [
            "L1:",
            "\taddu\t$2,$2,$3",
            "\tlwc1\t$f12,24($2)",
            "\tjal\tfoo",
            "\tdiv.s\t$f12,$f12,$f0",
        ]
        got = div_nops(body)
        self.assertEqual(
            got,
            [
                "L1:",
                "\taddu\t$2,$2,$3",
                "\tlwc1\t$f12,24($2)",
                "\tnop",
                "\tnop",
                "\tdiv.s\t$f12,$f12,$f0",
                "\tjal\tfoo",
                "\tnop",
            ],
        )

    def test_does_not_hoist_instruction_reading_register_written_by_div(self):
        body = [
            "L1:",
            "\tmov.s\t$f2,$f12",
            "\tadd.s\t$f12,$f12,$f1",
            "\tjal\tfoo",
            "\tdiv.s\t$f12,$f12,$f0",
        ]
        got = div_nops(body)
        self.assertEqual(got[-1], "\tnop")

    def test_unconditional_branch_with_div_pulls_target_first_insn_and_retargets(self):
        body = [
            "\tbc1f\t$L67",
            "\tsub.s\t$f2,$f1,$f2",
            "\tsub.s\t$f0,$f4,$f3",
            "\t.set\tnoreorder",
            "\t.set\tnomacro",
            "\tb\t$L74",
            "\tdiv.s\t$f0,$f0,$f2",
            "\t.set\tmacro",
            "\t.set\treorder",
            "$L67:",
            "\tnop",
            "$L74:",
            "\ts.s\t$f0,lighthue",
            "\tl.s\t$f0,lighthue",
        ]
        got = div_nops(body)
        self.assertEqual(
            got,
            [
                "\tbc1f\t$L67",
                "\tsub.s\t$f2,$f1,$f2",
                "\tsub.s\t$f0,$f4,$f3",
                "\t.set\tnoreorder",
                "\t.set\tnomacro",
                "\tnop",
                "\tnop",
                "\tdiv.s\t$f0,$f0,$f2",
                "\tb\t$L_divb_5",
                "\ts.s\t$f0,lighthue",
                "\t.set\tmacro",
                "\t.set\treorder",
                "$L67:",
                "\tnop",
                "$L74:",
                "\ts.s\t$f0,lighthue",
                "$L_divb_5:",
                "\tl.s\t$f0,lighthue",
            ],
        )

    def test_never_hoists_preceding_branch_delay_slot(self):
        body = [
            "\tbc1f\t$L1",
            "\tdaddu\t$4,$17,$0",
            "\tsub.s\t$f0,$f4,$f3",
            "\t.set\tnoreorder",
            "\t.set\tnomacro",
            "\tjal\tfoo",
            "\tdiv.s\t$f0,$f0,$f2",
        ]
        got = div_nops(body)
        self.assertEqual(got[1], "\tdaddu\t$4,$17,$0")
        self.assertEqual(got[-1], "\tnop")

    def test_unconditional_branch_with_stolen_target_div_retargets_before_nops(self):
        body = [
            "\tjal\tStatsSet",
            "\tdaddu\t$5,$17,$0",
            "\t.set\tnoreorder",
            "\t.set\tnomacro",
            "\tb\t$L131",
            "\tdiv.s\t$f12,$f21,$f22",
            "\t.set\tmacro",
            "\t.set\treorder",
            "$L130:",
            "\tli\t$4,45",
            "\tjal\tStatsSet",
            "\tdaddu\t$5,$17,$0",
            "\tdiv.s\t$f12,$f21,$f22",
            "$L131:",
            "\tdaddu\t$5,$17,$0",
        ]
        got = div_nops(body)
        self.assertEqual(
            got,
            [
                "\tjal\tStatsSet",
                "\tdaddu\t$5,$17,$0",
                "\t.set\tnoreorder",
                "\t.set\tnomacro",
                "\tb\t$L_divb_pre_4",
                "\tnop",
                "\t.set\tmacro",
                "\t.set\treorder",
                "$L130:",
                "\tli\t$4,45",
                "\tjal\tStatsSet",
                "\tdaddu\t$5,$17,$0",
                "$L_divb_pre_4:",
                "\tnop",
                "\tnop",
                "\tdiv.s\t$f12,$f21,$f22",
                "$L131:",
                "\tdaddu\t$5,$17,$0",
            ],
        )

    def test_branch_likely_with_stolen_target_div_becomes_plain_branch_before_nops(self):
        body = [
            "\tc.eq.s\t$f0,$f0",
            "\tnop",
            "\t.set\tnoreorder",
            "\t.set\tnomacro",
            "\tbc1tl\t$L109",
            "\tdiv.s\t$f3,$f2,$f0",
            "\t.set\tmacro",
            "\t.set\treorder",
            "\tjal\tsqrtf",
            "\tnop",
            "\tl.s\t$f2,0($sp)",
            "\tdiv.s\t$f3,$f2,$f0",
            "$L109:",
            "\tmtc1\t$0,$f0",
        ]
        got = div_nops(body)
        self.assertEqual(
            got,
            [
                "\tc.eq.s\t$f0,$f0",
                "\t.set\tnoreorder",
                "\t.set\tnomacro",
                "\tbc1t\t$L_divb_pre_4",
                "\tnop",
                "\t.set\tmacro",
                "\t.set\treorder",
                "\tjal\tsqrtf",
                "\tnop",
                "\tl.s\t$f2,0($sp)",
                "$L_divb_pre_4:",
                "\tnop",
                "\tnop",
                "\tdiv.s\t$f3,$f2,$f0",
                "$L109:",
                "\tmtc1\t$0,$f0",
            ],
        )

    def test_branch_likely_with_target_only_div_pulls_first_insn_into_slot(self):
        body = [
            "\tc.lt.s\t$f12,$f1",
            "\tnop",
            "\t.set\tnoreorder",
            "\t.set\tnomacro",
            "\tbc1fl\t$L237",
            "\tdiv.s\t$f1,$f1,$f12",
            "\t.set\tmacro",
            "\t.set\treorder",
            "\tsub.s\t$f1,$f1,$f12",
            "\tj\tmatrixRotZ",
            "\taddu\t$sp,$sp,32",
            "$L237:",
            "\tlw\t$3,32($16)",
            "\tli.s\t$f12,-2.96705961227416992188e-1",
        ]
        got = div_nops(body)
        self.assertEqual(
            got,
            [
                "\tc.lt.s\t$f12,$f1",
                "\tnop",
                "\t.set\tnoreorder",
                "\t.set\tnomacro",
                "\tbc1fl\t$L237",
                "\tlw\t$3,32($16)",
                "\t.set\tmacro",
                "\t.set\treorder",
                "\tsub.s\t$f1,$f1,$f12",
                "\tj\tmatrixRotZ",
                "\taddu\t$sp,$sp,32",
                "$L237:",
                "\tnop",
                "\tnop",
                "\tdiv.s\t$f1,$f1,$f12",
                "\tli.s\t$f12,-2.96705961227416992188e-1",
            ],
        )


class R5900MultTests(unittest.TestCase):
    def test_wraps_madd_and_assembles_without_hazard_nop(self):
        wrapped = r5900_mult("\tmadd\t$3,$3,$4")
        self.assertIn(".set\tarch=r5900", wrapped)
        self.assertIn("\tmadd\t$3,$3,$4", wrapped)
        self.assertIn(".set\tarch=r5900", r5900_mult("\tmaddu\t$3,$3,$4"))
        self.assertIn(".set\tarch=r5900", r5900_mult("\tmadd1\t$3,$3,$4"))
        if shutil.which("mips-linux-gnu-as") and shutil.which("mips-linux-gnu-objdump"):
            with tempfile.TemporaryDirectory() as td:
                s_path = os.path.join(td, "m.s")
                o_path = os.path.join(td, "m.o")
                with open(s_path, "w") as f:
                    f.write(".text\n\tmtlo\t$2\n" + wrapped + "\n")
                subprocess.run(
                    ["mips-linux-gnu-as", "-EL", "-march=mips4", "-mabi=eabi", "-mgp64", "-mno-pdr", "-G8", s_path, "-o", o_path],
                    check=True,
                )
                dis = subprocess.check_output(["mips-linux-gnu-objdump", "-m", "mips:5900", "-d", o_path], text=True)
                self.assertIn("mtlo", dis)
                self.assertIn("70641800", dis)
                self.assertIn("madd", dis)
                self.assertNotIn("\tnop", dis)


if __name__ == "__main__":
    unittest.main()
