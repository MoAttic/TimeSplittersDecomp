"""Unit tests for tools/cc.py: python3 -I tools/test_cc.py"""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from cc import div_nops  # noqa: E402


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


if __name__ == "__main__":
    unittest.main()
