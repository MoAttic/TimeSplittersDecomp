"""Unit tests for tools/cc.py: python3 -I tools/test_cc.py"""
import os
import struct
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from cc import order_symbols, div_nops, ee_la, float_loads, kept_slots,label_nops, lis_slots, pads_labels,r5900_mfc1_mult, r5900_mult, r5900_short_loops, sdk_short_loops  # noqa: E402
from ablate import candidates, function_span, reduce  # noqa: E402
from unit_diff import differences, functions, mirror  # noqa: E402


class FloatLoadTests(unittest.TestCase):
    def test_double_constant_before_transfer(self):
        load = "\tli.d\t$4,1.00000000000000000000e1"
        for transfer in ("\tjal\tdpmul", "\tb\t$L171"):
            with self.subTest(transfer=transfer):
                self.assertEqual(lis_slots([load, transfer]), [
                    load, "\t.set\tnoreorder", transfer, "\tnop", "\t.set\treorder",
                ])
                filled = ["\t.set\tnoreorder", load, transfer, "\tdaddu\t$5,$18,$0"]
                self.assertEqual(lis_slots(filled), filled)
        self.assertEqual(lis_slots([load, "\tbreak\t7"]), [load, "\tbreak\t7"])

    def test_double_pool_load_keeps_branch_slot(self):
        for value in ("2.99999999999999988898e-1", "0.0", "symbol"):
            with self.subTest(value=value):
                body = [f"\tli.d\t$5,{value}", "\tb\t$L939"]
                self.assertEqual(lis_slots(body), body)

    def test_nonzero_low_half(self):
        self.assertEqual(float_loads(["\tli.s\t$f12,1.0e30 # huge"], "immediate"), [
            "\t.set\tpush\n\t.set\tnoreorder\n\t.set\tnoat", "\tlui\t$1,0x7149", "\tori\t$1,$1,0xf2ca",
            "\tmtc1\t$1,$f12", "\t.set\tpop",
        ])

    def test_general_register_load_is_left_to_the_assembler(self):
        body = ["\tli.s\t$3,1.57079637050628662109e0", "\tli.s\t$4,1.5"]
        self.assertEqual(float_loads(body, "immediate"), body)

    def test_zero_low_half_keeps_short_load(self):
        body = ["\tli.s\t$f0,-1.0", "\tli.s\t$f1,0.0"]
        self.assertEqual(float_loads(body, "immediate"), body)

    def test_preserve_genuine_lit4(self):
        body = ["\tli.s\t$f2,1.0e30", ".section .lit4", ".float 2.5"]
        self.assertEqual(float_loads(body, "lit4"), body)

    def test_only_a_pool_object_leaves_the_load_to_the_assembler(self):
        # GNU as makes lui 3c01bf80 and mtc1 44810000 of the first load, and of the lines written for the second one
        # 3c017149, 3421f2ca and 44810800. A li.s of 1.0e30 it puts into .lit4 behind an R_MIPS_LITERAL.
        body = ["\tli.s\t$f0,-1.0", "\tli.s\t$f1,1.0e30", "\tjr\t$31"]
        self.assertEqual(lis_slots(float_loads(body, "immediate")), [
            "\tli.s\t$f0,-1.0", "\t.set\tpush\n\t.set\tnoreorder\n\t.set\tnoat", "\tlui\t$1,0x7149",
            "\tori\t$1,$1,0xf2ca", "\tmtc1\t$1,$f1", "\t.set\tpop", "\tjr\t$31",
        ])
        self.assertEqual(lis_slots(float_loads(body, "lit4")), body)


class EeLaTests(unittest.TestCase):
    @staticmethod
    def pair(reg, address):
        return [f"\tlui\t{reg},%hi({address})", f"\taddiu\t{reg},{reg},%lo({address})"]

    def test_small_symbols_use_the_global_pointer(self):
        for head in (["\t.extern\tsym, 1"], ["\t.extern\tsym, 8"], ["\t.comm\tsym,4"], ["\t.lcomm\tsym,8"],
                     ["\t.sdata", "sym:"], ["\t.section\t.sbss", "sym:"],
                     ["\t.pushsection .sdata", "sym:", "\t.popsection"]):
            for address in ("sym", "sym+4"):
                with self.subTest(head=head, address=address):
                    self.assertEqual(ee_la(head + [f"\tla\t$4,{address}"]),
                                     head + [f"\taddiu\t$4,$28,%gp_rel({address})"])
        self.assertEqual(ee_la(["\t.sdata", "$LC0:", "\tla\t$4,$LC0"])[-1], "\taddiu\t$4,$28,%gp_rel($LC0)")

    def test_other_symbols_take_hi_and_lo(self):
        head = ["\t.extern\tbig, 64", "\t.extern\tnine, 9", "\t.extern\tnone, 0",
                "\t.sdata", "tiny:", "\t.rdata", "$LC0:", "text:", "\t.text"]
        for address in ("big", "big+12", "big-4", "nine", "none", "unknown", "$LC0", "text", "sym.0"):
            with self.subTest(address=address):
                self.assertEqual(ee_la(head + [f"\tla\t$5,{address}"]), head + self.pair("$5", address))

    def test_other_forms_are_left_alone(self):
        body = ["\tla\t$4,4096", "\tla\t$4,-8", "\tla\t$4,0x1000", "\tla\t$4,16($5)", "\tla\t$4,big($5)",
                "\tla\t$4,%lo(big)($5)", "\tdla\t$4,big", "\tlw\t$4,big"]
        self.assertEqual(ee_la(body), body)

    def test_two_words_do_not_fit_a_fixed_delay_slot(self):
        slot = ["\t.set\tnoreorder", "\t.set\tnomacro", "\tjal\tf", "\tla\t$4,big"]
        with self.assertRaisesRegex(ValueError, "delay slot"):
            ee_la(slot)
        self.assertEqual(ee_la(["\t.extern\tbig, 4"] + slot)[-1], "\taddiu\t$4,$28,%gp_rel(big)")
        for head in (["\tjal\tf"], ["\t.set\tnoreorder", "\tbreak\t7"], ["\t.set\tnoreorder", "\tjal\tf", "$L1:"],
                     ["\t.set\tnoreorder", "\tjal\tf", "\tnop"],
                     ["\t.set\tnoreorder", "\t.set\treorder", "\tb\t$L1"]):
            with self.subTest(head=head):
                self.assertEqual(ee_la(head + ["\tla\t$4,big"]), head + self.pair("$4", "big"))

    def test_no_address_is_left_to_the_assembler_which_would_add_64_bits(self):
        # Of a la GNU as makes daddiu 64840000 under -mgp64. Of these lines it makes addiu 24840000 with an R_MIPS_LO16,
        # and it moves that one into the slot of the call.
        data = ["\t.extern\tbig, 64", "\t.extern\ttiny, 4", "\t.rdata", "$LC0:", "\t.word\t0", "\t.text"]
        body = [*data, "\tla\t$4,big", "\tjal\tf", "\tla\t$5,$LC0", "\tla\t$6,tiny", "\tjr\t$31"]
        self.assertEqual(ee_la(body), [
            *data, *self.pair("$4", "big"), "\tjal\tf", *self.pair("$5", "$LC0"), "\taddiu\t$6,$28,%gp_rel(tiny)", "\tjr\t$31",
        ])


class KeptSlotTests(unittest.TestCase):
    FILLED = ["\t.set\tnoreorder", "\t.set\tnomacro", "\tjal\tinit", "\tlui\t$16,%hi(sema) # high",
              "\t.set\tmacro", "\t.set\treorder"]
    LOAD = "\tlw\t$4,%lo(sema)($16)"
    CALL = "\tjal\tPollSema"

    def test_load_after_filled_block_stays_ahead_of_the_call(self):
        kept = [self.LOAD, "\t.set\tnoreorder", self.CALL, "\tnop", "\t.set\treorder"]
        self.assertEqual(kept_slots(self.FILLED + [self.LOAD, self.CALL]), self.FILLED + kept)
        labels = ["\t.p2align 2", "$L197:"]
        self.assertEqual(kept_slots(self.FILLED + labels + [self.LOAD, self.CALL]), self.FILLED + labels + kept)

    def test_constant_of_one_lui_stays_ahead_of_the_call(self):
        for value, kept in (("-2147483648", True), ("65536", True), ("-2147483646", False), ("65537", False)):
            load = f"\tli\t$4,{value}"
            wanted = ["\t.set\tnoreorder", self.CALL, "\tnop", "\t.set\treorder"] if kept else [self.CALL]
            with self.subTest(value=value):
                self.assertEqual(kept_slots(self.FILLED + [load, self.CALL]), self.FILLED + [load] + wanted)

    def test_assembler_still_fills_every_other_slot(self):
        page = "\tlui\t$16,%hi(sema)"
        padded = ["\t.set\tnoreorder", "\tjal\tinit", "\tnop", "\t.set\treorder"]
        for body in (self.FILLED + [page, self.LOAD, self.CALL],
                     padded + [self.LOAD, self.CALL],
                     self.FILLED + [self.LOAD, "$L4:", self.CALL],
                     self.FILLED + ["\tdli\t$4,0x100000000", self.CALL],
                     self.FILLED + [" #APP", "\taddiu $4,$4,8", " #NO_APP", self.CALL]):
            with self.subTest(body=body[-3:]):
                self.assertEqual(kept_slots(body), body)


class SdkLoopTests(unittest.TestCase):
    PAD = ["\t.set\tnoreorder", "\tnop", "\t.set\treorder"]

    @staticmethod
    def filled(branch, slot):
        return ["\t.set\tnoreorder", "\t.set\tnomacro", branch, slot, "\t.set\tmacro", "\t.set\treorder"]

    def test_last_instruction_fills_the_slot(self):
        store, count, step = "\tsb\t$0,0($4)", "\taddu\t$2,$2,-1", "\taddu\t$4,$4,1"
        head, branch = ["\t.p2align 3", "$L18:"], "\tbne\t$2,$3,$L18"
        self.assertEqual(sdk_short_loops(head + [store, count, step] + self.PAD * 2 + [branch]),
                         head + [store, count] + self.filled(branch, step))

    def test_only_instruction_also_stands_ahead_of_the_loop(self):
        count, branch = "\taddu\t$2,$2,-1", "\tbne\t$2,$3,$L23"
        head = ["\t.p2align 3", "$L23:"]
        self.assertEqual(sdk_short_loops(["\tli\t$3,-1"] + head + [count] + self.PAD * 4 + [branch]),
                         ["\tli\t$3,-1", count] + head + self.filled(branch, count))

    def test_other_loops_keep_their_slot(self):
        volatile = ["$L5:", "\t#.set\tvolatile", "\tlw\t$2,0($16)", "\t#.set\tnovolatile"] + self.PAD * 4 + ["\tbne\t$2,$0,$L5"]
        self.assertEqual(sdk_short_loops(volatile), volatile)
        unpadded = ["$L6:", "\taddu\t$2,$2,-1", "\tbne\t$2,$3,$L6"]
        self.assertEqual(sdk_short_loops(unpadded), unpadded)
        shared = ["\tb\t$L7", "$L7:", "\taddu\t$2,$2,-1"] + self.PAD + ["\tbne\t$2,$3,$L7"]
        self.assertEqual(sdk_short_loops(shared), shared)


class OrderSymbolsTests(unittest.TestCase):
    @staticmethod
    def elf(symbols, count, used):
        """A little endian object that holds one symbol table of (value, bind) and one relocation for each index of used."""
        table = b"".join(struct.pack("<IIIBBH", 0, value, 0, bind << 4, 0, 1) for value, bind in symbols)
        relocations = b"".join(struct.pack("<II", 4 * k, index << 8 | 4) for k, index in enumerate(used))
        head = bytearray(52)
        struct.pack_into("<I", head, 32, 52)
        struct.pack_into("<HH", head, 46, 40, 2)
        return (bytes(head) + struct.pack("<10I", 0, 2, 0, 0, 132, len(table), 0, count, 4, 16)
                + struct.pack("<10I", 0, 9, 0, 0, 132 + len(table), len(relocations), 0, 1, 4, 8) + table + relocations)

    def test_every_local_symbol_counts(self):
        symbols = [(0, 0), (1, 0), (2, 0), (3, 1)]
        self.assertEqual(order_symbols(self.elf(symbols, 1, [3, 1])), self.elf(symbols, 3, [3, 1]))
        self.assertEqual(order_symbols(self.elf(symbols[:3], 1, [])), self.elf(symbols[:3], 3, []))

    def test_a_local_symbol_behind_a_global_one_moves_with_its_relocations(self):
        late = self.elf([(0, 0), (1, 1), (2, 0), (3, 2)], 1, [1, 2, 3])
        self.assertEqual(order_symbols(late), self.elf([(0, 0), (2, 0), (1, 1), (3, 2)], 2, [2, 1, 3]))


class LabelNopsTests(unittest.TestCase):
    def test_only_library_units_of_the_game_compiler_are_padded(self):
        game, sdk = "toolchain/ee-gcc/bin/ee-gcc", "toolchain/ee-gcc-990721/bin/ee-gcc"
        self.assertTrue(pads_labels("src/lib/newlib/libc/stdlib/strtod.c", game))
        self.assertFalse(pads_labels("src/lib/sce/libmc.c", sdk))
        self.assertFalse(pads_labels("src/prop/prop.c", game))

    def test_aligned_loop_compares_link_with_its_base(self):
        body = ["\tlw\t$16,12($5)", "\t.p2align 3", "$L140:", "\t.set\tnoreorder",
                "\t.set\tnomacro", "\tbeq\t$16,$5,$L138", "\tslt\t$2,$11,63"]
        for branch in ("beq\t$16,$5", "beq\t$5,$16", "beq\t$16,$6", "bne\t$16,$5"):
            with self.subTest(branch=branch):
                body[5] = f"\t{branch},$L138"
                expected = body if branch.startswith("beq") and "$5" in branch else [body[0], "\tnop", *body[1:]]
                self.assertEqual(label_nops(body), expected)

    def test_pad_precedes_loop_alignment(self):
        body = ["\tlw\t$2,4($3)", "\t.p2align 3", "$L24:", "\t.set\tnoreorder",
                "\t.set\tnomacro", "\tbnel\t$2,$0,$L16", "\taddu\t$3,$3,16"]
        self.assertEqual(label_nops(body), [body[0], "\tnop", *body[1:]])

    def test_reload_after_store_uses_the_same_word(self):
        body = ["\tsw\t$3,4($18)", "\tlw\t$2,4($18)", "$L8:", "\tbgtzl\t$2,$L12"]
        self.assertEqual(label_nops(body), body)
        for address in ("8($18)", "4($17)"):
            with self.subTest(address=address):
                body[0] = f"\tsw\t$3,{address}"
                self.assertEqual(label_nops(body), [*body[:2], "\tnop", *body[2:]])

    def test_signed_branch_after_label(self):
        for branch in ("bgez", "bgezl", "bgtz", "bgtzl", "blez", "bltz"):
            with self.subTest(branch=branch):
                body = ["\tlw\t$16,-8($20)", "$L61:", f"\t{branch}\t$16,$L219"]
                expected = body if branch in ("bgez", "bgezl") else [body[0], "\tnop", *body[1:]]
                self.assertEqual(label_nops(body), expected)

    def test_stack_reload_branches_without_padding(self):
        for base, branch in (("$sp", "beq"), ("$29", "beql")):
            with self.subTest(base=base, branch=branch):
                body = [f"\tlw\t$2,32({base})", "$L12:", f"\t{branch}\t$2,$0,$L8"]
                self.assertEqual(label_nops(body), body)

    def test_nested_loops_only_pad_inner_load(self):
        body = [
            "\tbeq\t$5,$0,$L48", "\tlw\t$3,8($5)", "\t.p2align 3", "$L53:",
            "\tbeql\t$3,$0,$L51", "\tlw\t$5,20($5)",
            "\tlw\t$2,0($3)", "\t.p2align 3", "$L52:", "\tbnel\t$2,$4,$L43",
            "\tlw\t$3,56($3)", "$L43:", "\tbnel\t$3,$0,$L52", "\tlw\t$2,0($3)",
            "\tlw\t$5,20($5)", "$L51:", "\tbnel\t$5,$0,$L53", "\tlw\t$3,8($5)",
        ]
        self.assertEqual(label_nops(body), [*body[:7], "\tnop", *body[7:]])

    def test_unconditional_delay_load_has_no_fallthrough(self):
        for transfer in ("\tb\t$L32", "\tj\t$L32", "\tjr\t$31"):
            with self.subTest(transfer=transfer):
                body = [
                    "\t.set\tnoreorder", "\t.set\tnomacro", transfer, "\tlw\t$3,0($2)",
                    "\t.set\tmacro", "\t.set\treorder", "", "\t.p2align 2",
                    "$L26:", "\t#nop", "\t.set\tnoreorder", "\t.set\tnomacro", "\tbeq\t$3,$2,$L20",
                ]
                self.assertEqual(label_nops(body), body)

    def test_fallthrough_load_pads_before_label(self):
        body = ["\tlw\t$3,0($2)", "$L42:", "\tbeq\t$3,$2,$L39"]
        self.assertEqual(label_nops(body), [body[0], "\tnop", *body[1:]])

    def test_conditional_delay_load_still_falls_through(self):
        body = ["\tbne\t$4,$0,$L48", "\tlw\t$3,0($2)", "$L42:", "\tbeq\t$3,$2,$L39"]
        self.assertEqual(label_nops(body), [*body[:2], "\tnop", *body[2:]])


class DivNopsDelaySlotTests(unittest.TestCase):
    def test_coprocessor_move_stays_ahead_of_an_open_branch(self):
        for move in ("\tmfc1\t$23,$f0", "\tmtc1\t$2,$f0"):
            with self.subTest(move=move):
                self.assertEqual(div_nops([move, "\tb\t$L18"]),
                                 [move, "\t.set\tnoreorder", "\tb\t$L18", "\tnop", "\t.set\treorder"])

    def test_division_follows_return_branch_with_quotient_move(self):
        body = [
            "\t.set\tnoreorder", "\tb\t$L5", "\tdiv.s\t$f3,$f2,$f2",
            "\t.set\treorder", "$L5:", "\t.set\tnoreorder",
            "\tb\t$L9", "\tmov.s\t$f0,$f3", "$L9:", "\tld\t$31,0($sp)",
        ]
        self.assertEqual(div_nops(body)[1:6], ["\tnop", "\tnop", body[2], body[6], body[7]])
        for index, change in [(5, "\t.set\treorder"), (7, "\tmov.s\t$f0,$f4")]:
            other = body.copy()
            other[index] = change
            self.assertEqual(div_nops(other)[4:6], [body[1], "\tnop"])

    def test_division_return_move_requires_overwrite_on_fallthrough(self):
        body = [
            "\t.set\tnoreorder", "\tbgezl\t$5,$L9", "\tmov.s\t$f0,$f12",
            "\t.set\treorder", "\tli.s\t$f0,1.0", "\t.set\tnoreorder",
            "\tb\t$L9", "\tdiv.s\t$f0,$f0,$f12", "$L9:", "\tld\t$31,0($sp)",
        ]
        self.assertEqual(div_nops(body)[1], "\tbgez\t$5,$L9")
        body[4] = "\tli.s\t$f1,1.0"
        self.assertEqual(div_nops(body)[1], body[1])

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

    def test_div_return_restores_address_in_open_conditional_slot(self):
        body = [
            "\tbeq\t$4,$2,$L5", "\tli.s\t$f0,-1.0",
            "\t.set\tnoreorder", "\t.set\tnomacro", "\tb\t$L10", "\tdiv.s\t$f0,$f0,$f12",
            "\t.set\tmacro", "\t.set\treorder", "\t.p2align 2",
            "$L5:", "\tmov.s\t$f0,$f12", "$L10:", "\tld\t$31,0($sp)", "\t#nop", "\tj\t$31",
        ]
        self.assertEqual(div_nops(body), [
            "\t.set\tnoreorder", body[0], body[12], "\t.set\treorder",
            *body[1:4], "\tnop", "\tnop", body[5], "\tb\t$L_divb_4", "\tnop",
            *body[6:13], "$L_divb_4:", *body[13:],
        ])

    def test_div_return_pulls_next_restore_past_shared_label(self):
        for restore in ("\tl.s\t$f22,32($sp)", "\tld\t$17,16($sp)"):
            body = [
                "\tslt\t$2,$5,$3", "\tbeq\t$2,$0,$L5", "\tsub.s\t$f0,$f11,$f11",
                "\t.set\tnoreorder", "\t.set\tnomacro", "\tb\t$L9", "\tdiv.s\t$f0,$f0,$f0",
                "\t.set\tmacro", "\t.set\treorder", "$L5:", "\tnop",
                "$L9:", "\tld\t$31,32($sp)", "$L10:", restore, "$L11:", "\tj\t$31",
            ]
            self.assertEqual(div_nops(body), [
                body[0], "\t.set\tnoreorder", body[1], body[12], "\t.set\treorder",
                *body[2:5], "\tnop", "\tnop", body[6], "\tb\t$L_divb_5", restore,
                *body[7:15], "$L_divb_5:", *body[15:],
            ])

    def test_div_return_respects_occupied_slots_and_other_entries(self):
        branch = "\tbeq\t$2,$0,$L4"
        load = "\tld\t$31,32($sp)"
        for prefix in (
            ["\t.set\tnoreorder", branch, "\tli\t$2,1056899072", "\t.set\treorder"],
            ["\t.set\tnoreorder", branch],
            [branch, "$Lother:"],
            ["\tjal\tcallee"],
            ["\tbeql\t$2,$0,$L4"],
        ):
            body = prefix + [
                "\tsub.s\t$f0,$f12,$f12", "\t.set\tnoreorder", "\t.set\tnomacro",
                "\tb\t$L10", "\tdiv.s\t$f0,$f0,$f0", "$L4:", "\tnop", "$L10:", load,
            ]
            got = div_nops(body)
            self.assertEqual(got[:len(prefix)], prefix)
            self.assertEqual(got[got.index("$L4:") - 1], load)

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

    def test_both_sqrt_paths_share_division_after_reordered_call(self):
        div = "\tdiv.s\t$f21,$f20,$f0"
        body = [
            "\t.set\tnoreorder", "\tbc1tl\t$L18", div,
            "\t.set\treorder", "\tjal\tsqrtf", div, "$L18:",
        ]
        self.assertEqual(div_nops(body), [
            body[0], "\tbc1t\t$L_divb_pre_1", "\tnop",
            body[3], body[4], "$L_divb_pre_1:", "\tnop", "\tnop", div, "$L18:",
        ])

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

    def test_shared_target_keeps_each_division_on_its_own_path(self):
        branch = "\tbc1tl\t$L222"
        load = "\tl.s\t$f0,16($sp)"
        next_load = "\tl.s\t$f1,1796($9)"
        first = "\tdiv.s\t$f4,$f1,$f3"
        second = "\tdiv.s\t$f4,$f2,$f1"
        last = "\tdiv.s\t$f4,$f1,$f2"
        body = [
            branch, first, "\tb\t$L238", load,
            "$L219:", branch, second, "\tb\t$L238", load,
            "$L223:", branch, last,
            "$L222:", load, "$L238:", next_load,
        ]
        self.assertEqual(div_nops(body), [
            "\tbc1f\t$L222", load, "\tnop", "\tnop", first,
            "\tb\t$L_div_skip_0", next_load,
            "$L219:", "\tbc1f\t$L222", load, "\tnop", "\tnop", second,
            "\tb\t$L_div_skip_5", next_load,
            "$L223:", "\tbc1f\t$L_div_skip_10", load, "\tnop", "\tnop", last,
            "$L222:", load, "$L_div_skip_10:", "$L238:", next_load,
            "$L_div_skip_0:", "$L_div_skip_5:",
        ])

    def test_shared_load_does_not_clobber_the_divisor(self):
        load = "\tl.s\t$f5,1808($9)"
        body = [
            "\tbc1tl\t$L222", "\tdiv.s\t$f6,$f1,$f5", "\tb\t$L234", load,
            "$L219:", "\tbc1tl\t$L222", "\tdiv.s\t$f6,$f2,$f1", "\tb\t$L234", load,
            "$L223:", "\tbc1tl\t$L222", "\tdiv.s\t$f6,$f1,$f2",
            "$L222:", load, "$L234:", "\taddu\t$17,$17,1",
        ]
        self.assertEqual(div_nops(body), [
            "\tbc1fl\t$L234", load, "\tnop", "\tnop", body[1], "\tb\t$L234", load,
            "$L219:", "\tbc1f\t$L234", load, "\tnop", "\tnop", body[6],
            "\tb\t$L_div_skip_5", body[-1],
            "$L223:", "\tbc1f\t$L222", load, "\tnop", "\tnop", body[11],
            "$L222:", "$L234:", body[-1], "$L_div_skip_5:",
        ])

    def test_shared_target_does_not_run_divisions_on_unrelated_fallthrough(self):
        body = [
            "\tbeql\t$2,$3,$L1", "\tdiv.s\t$f4,$f1,$f3",
            "\tbc1fl\t$L1", "\tsqrt.s\t$f4,$f2",
            "\tmove\t$2,$3", "$L1:", "\ts.s\t$f4,16($sp)",
        ]
        self.assertEqual(div_nops(body), [
            "\tbne\t$2,$3,$L_div_skip_0", "\tnop", "\tnop", "\tnop", body[1],
            "\tb\t$L1", "\tnop", "$L_div_skip_0:",
            "\tbc1t\t$L_div_skip_2", "\tnop", "\tnop", "\tnop", body[3],
            "\tb\t$L1", "\tnop", "$L_div_skip_2:",
            *body[4:],
        ])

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


class ConditionalSlotDivisionTests(unittest.TestCase):
    BRANCH = ["\t.set\tnoreorder", "\t.set\tnomacro", "\tbc1f\t$L5", "\tdiv.s\t$f2,$f3,$f4",
              "\t.set\tmacro", "\t.set\treorder"]
    TARGET = "\tlw\t$3,32($16)"
    MOVED = ["\tnop", "\tnop", "\tdiv.s\t$f2,$f3,$f4", "\tbc1fl\t$L_divc_2", TARGET]

    def test_division_leaves_the_slot_and_the_likely_branch_takes_the_only_entry(self):
        between = ["\tadd.s\t$f5,$f5,$f5", "\tj\tfoo", "\taddu\t$sp,$sp,32", "$L5:"]
        got = div_nops([*self.BRANCH, *between, self.TARGET, "\tj\t$31"])
        self.assertEqual(got, [
            *self.BRANCH[:2], *self.MOVED, *self.BRANCH[4:], *between, "$L_divc_2:", "\tj\t$31",
        ])

    def test_a_target_reached_by_fallthrough_keeps_its_first_instruction(self):
        between = ["\tadd.s\t$f5,$f5,$f5", "$L5:"]
        got = div_nops([*self.BRANCH, *between, self.TARGET, "\tj\t$31"])
        self.assertEqual(got, [
            *self.BRANCH[:2], *self.MOVED, *self.BRANCH[4:], *between, self.TARGET, "$L_divc_2:", "\tj\t$31",
        ])

    def test_a_unit_that_places_the_division_by_macro_is_left_alone(self):
        for name in ("bc1f", "div.s", "sqrt.s"):
            with self.subTest(name=name):
                got = div_nops([f"\t.macro {name} a:vararg", "\t.endm", *self.BRANCH,
                                "\tadd.s\t$f5,$f5,$f5", "$L5:", self.TARGET, "\tj\t$31"])
                self.assertIn("\tbc1f\t$L5", got)
                self.assertFalse([line for line in got if "$L_divc" in line])


class R5900MultTests(unittest.TestCase):
    def test_label_between_mtc1_and_compare_does_not_add_a_hazard_nop(self):
        body = ["\tmtc1\t$0,$f1", "$L238:", "\tc.eq.s\t$f0,$f1"]
        self.assertEqual(r5900_mfc1_mult(body), body[:2] + ["\t.word\t0x46010032"])

    def test_wraps_por_for_quadword_clear(self):
        line = "\tpor $5,$0,$0"
        wrapped = r5900_mult(line)
        self.assertEqual(wrapped, "\t.set\tpush\n\t.set\tarch=r5900\n" + line + "\n\t.set\tpop")

    def test_wraps_madd_because_mips4_has_none(self):
        # For mips4 GNU as refuses madd $3,$3,$4. For r5900 it makes 70641800 and sets no nop after mtlo.
        for line in ("\tmadd\t$3,$3,$4", "\tmaddu\t$3,$3,$4", "\tmadd1\t$3,$3,$4"):
            with self.subTest(line=line):
                self.assertEqual(r5900_mult(line), "\t.set\tpush\n\t.set\tarch=r5900\n" + line + "\n\t.set\tpop")

    def test_wraps_the_hardware_instructions_that_mips4_lacks(self):
        for line in ("\tdi", "\tei", "\tsync.p", "\tcache 16,0($6)", "\tcfc2 $6,$vi29"):
            with self.subTest(line=line):
                self.assertEqual(r5900_mult(line), "\t.set\tpush\n\t.set\tarch=r5900\n" + line + "\n\t.set\tpop")
        for line in ("\tsync", "\tmfc0 $2,$12", "\tdiv\t$0,$2,$3"):
            with self.subTest(line=line):
                self.assertEqual(r5900_mult(line), line)


class R5900ShortLoopTests(unittest.TestCase):
    def test_pads_reorder_short_loop_to_five_insns_before_branch(self):
        body = [
            "$L10:",
            "\tsw\t$4,0($3)",
            "\taddiu\t$3,$3,4",
            "\tsltu\t$2,$3,$5",
            "\tbnez\t$2,$L10",
        ]
        self.assertEqual(
            r5900_short_loops(body),
            [
                "$L10:",
                "\tsw\t$4,0($3)",
                "\taddiu\t$3,$3,4",
                "\tsltu\t$2,$3,$5",
                "\t.set\tnoreorder",
                "\tnop",
                "\tnop",
                "\tbnez\t$2,$L10",
                "\tnop",
                "\t.set\treorder",
            ],
        )

    def test_pads_noreorder_empty_short_loop_with_five_nops(self):
        body = [
            "$L20:",
            "\t.set\tnoreorder",
            "\t.set\tnomacro",
            "\tbne\t$2,$3,$L20",
            "\taddiu\t$2,$2,-1",
            "\t.set\tmacro",
            "\t.set\treorder",
        ]
        self.assertEqual(
            r5900_short_loops(body),
            [
                "$L20:",
                "\t.set\tnoreorder",
                "\t.set\tnomacro",
                "\tnop",
                "\tnop",
                "\tnop",
                "\tnop",
                "\tnop",
                "\tbne\t$2,$3,$L20",
                "\taddiu\t$2,$2,-1",
                "\t.set\tmacro",
                "\t.set\treorder",
            ],
        )

    def test_counts_general_register_float_load_as_lui_and_ori(self):
        loop = ["$L40:", "\tli.s\t$3,1.10000002384185791016e0", "\taddiu\t$2,$2,-1", "\taddu\t$4,$4,$3"]
        got = r5900_short_loops(loop + ["\tbnez\t$2,$L40"])
        self.assertEqual(got.count("\tnop"), 2)  # one pad and the branch slot

    def test_skips_short_loop_containing_inner_call(self):
        body = [
            "$L30:",
            "\t.set\tnoreorder",
            "\tjal\tsceGsSyncV",
            "\tdaddu\t$4,$0,$0",
            "\t.set\treorder",
            "\tbeqz\t$2,$L30",
        ]
        self.assertEqual(r5900_short_loops(body), body)

class UnitDiffTests(unittest.TestCase):
    def test_functions_drop_addresses_and_trailing_padding(self):
        dump = ("00000000 <f>:\n   0:\tjal\t40 <g>\n\t\t\t0: R_MIPS_26\tg\n   4:\tnop\n"
                "00000008 <g>:\n   8:\tjr\tra\n   c:\tnop\n")
        self.assertEqual(functions(dump), {"f": ["jal <g>", "R_MIPS_26 g"], "g": ["jr ra"]})

    def test_differences_name_functions_and_sections(self):
        old = ({"f": ["nop"], "g": ["jr ra"]}, {".sdata": "a", ".bss": 4})
        new = ({"f": ["nop"], "g": ["jr t0"]}, {".sdata": "b", ".bss": 4})
        self.assertEqual(differences(old, new), ["g", ".sdata"])
        self.assertEqual(differences(old, new, "f"), [])
        self.assertEqual(differences(old, new, "g"), ["g"])

    def test_mirror_replaces_only_the_unit(self):
        with tempfile.TemporaryDirectory() as td:
            root, tree = os.path.join(td, "root"), os.path.join(td, "tree")
            for path, text in (("src/fx/a.c", "old"), ("src/fx/b.c", "other"), ("include/a.h", "header")):
                os.makedirs(os.path.join(root, os.path.dirname(path)), exist_ok=True)
                with open(os.path.join(root, path), "w") as f:
                    f.write(text)
            candidate = os.path.join(td, "new.c")
            with open(candidate, "w") as f:
                f.write("new")
            os.mkdir(tree)
            mirror(root, "src/fx/a.c", candidate, tree)
            for path, text in (("src/fx/a.c", "new"), ("src/fx/b.c", "other"), ("src/fx/../../include/a.h", "header")):
                with open(os.path.join(tree, path)) as f:
                    self.assertEqual(f.read(), text)
            with open(os.path.join(root, "src/fx/a.c")) as f:
                self.assertEqual(f.read(), "old")


class AblateTests(unittest.TestCase):
    SOURCE = ('void f(void) {\n    register int a __asm__("$4") = 1;\n    __asm__("" : : "r"(a));\n'
              '    __asm__("nop");\n}\nvoid g(void) {\n    register float b __asm__("$f1");\n}\n')

    def test_candidates_stay_inside_the_function(self):
        span = function_span(self.SOURCE, "g")
        removed = [self.SOURCE[start:end] for start, end, _new in candidates(self.SOURCE, span)]
        self.assertEqual(removed, ['register float b __asm__("$f1")', ' __asm__("$f1")'])

    def test_reduce_keeps_what_changes_the_result(self):
        got = reduce(self.SOURCE, lambda text: '__asm__("$f1")' in text, "f")
        self.assertEqual(got, self.SOURCE.replace('register int a __asm__("$4")', "int a")
                         .replace('    __asm__("" : : "r"(a));\n', ""))


if __name__ == "__main__":
    unittest.main()
