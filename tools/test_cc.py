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


if __name__ == "__main__":
    unittest.main()
