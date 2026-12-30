"""Unit tests for tools/cc.py: python3 -I tools/test_cc.py"""
import os
import struct
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from cc import order_symbols, ee_la, label_nops, lis_slots, r5900_mfc1_mult, r5900_mult, vu_control, vu_registers  # noqa: E402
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


class VuRegisterTests(unittest.TestCase):
    def test_the_accumulator_and_the_quotient_get_their_gnu_names(self):
        for sony, gnu in (("\tvmulax.xyzw ACC,$vf4,$vf8x", "\tvmulax.xyzw $ACC,$vf4,$vf8x"),
                          ("\tvdiv Q,$vf0w,$vf5x", "\tvdiv $Q,$vf0w,$vf5x"),
                          ("\tvmulq.xyz $vf6,$vf4,Q", "\tvmulq.xyz $vf6,$vf4,$Q")):
            with self.subTest(sony=sony):
                self.assertEqual(vu_registers(sony), gnu)
                self.assertEqual(vu_registers(gnu), gnu)

    def test_other_lines_are_left_alone(self):
        for line in ("\tvwaitq", "\tvmulax.xyz $ACCxyz,$vf6xyz,$vf5x", "\tlw\t$4,Q", "\tjal\tACC", "Q:"):
            with self.subTest(line=line):
                self.assertEqual(vu_registers(line), line)


class VuControlTests(unittest.TestCase):
    def test_a_control_write_becomes_its_word(self):
        # The assembler of Sony's kit makes these words and sets no nop before a vector instruction.
        for line, word in (("\tctc2 $0,$vi16", "\t.word\t0x48c08000"), ("\tctc2 $2,$vi28", "\t.word\t0x48c2e000")):
            with self.subTest(line=line):
                self.assertEqual(vu_control(line), word)

    def test_other_lines_are_left_alone(self):
        for line in ("\tcfc2 $2,$vi16", "\tqmtc2 $2,$vf6", "\tctc1\t$2,$31", "\tvnop"):
            with self.subTest(line=line):
                self.assertEqual(vu_control(line), line)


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
