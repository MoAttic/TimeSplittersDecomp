"""Unit tests for tools/check_tree.py: python3 -I tools/test_check_tree.py"""
import os
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from check_tree import data_only_paths, refuse, refuse_data_stub  # noqa: E402
from project import load, sdk_units  # noqa: E402
from test_tree import blob_faults  # noqa: E402


class CheckTreeHexArrays(unittest.TestCase):
    def test_allows_clean_c_with_asm_includes(self):
        src = (
            b'__asm__(".include \\"asm/fn/foo.s\\"");\n'
            b'__asm__(".include \\"asm/data/bar.c.0/data.s\\"");\n'
            b'int foo(int x) { return x + 1; }\n'
        )
        self.assertIsNone(refuse("src/bar/bar.c", src))

    def test_refuses_flat_hex_word_array_dump_in_c(self):
        rows = b"\t0x00000001, 0x00000002, 0x00000003, 0x00000004, 0x00000005, 0x00000006, 0x00000007, 0x00000008,\n" * 4
        src = b"unsigned int setup_table[32] = {\n" + rows + b"};\n"
        self.assertIsNotNone(refuse("src/lv/setup_ron.c", src))

    def test_refuses_section_pinned_hex_word_array_dump_in_c(self):
        rows = b"\t0x14000000, 0x00000000, 0x00000000, 0x00000000,\n" * 4
        src = b'unsigned int ucode[16] __attribute__((section(".data"))) = {\n' + rows + b"};\n"
        self.assertIsNotNone(refuse("src/em/dl.c", src))

    def test_refuses_inline_asm_hex_word_dump_in_c(self):
        rows = b'\t"\\t.word\\t0x3f800000, 0x00000000, 0x3f000000, 0x00000000\\n"\n' * 16
        src = b'__asm__(\n\t".pushsection .data,\\"aw\\",@progbits\\n"\n' + rows + b'\t".popsection\\n"\n);\n'
        self.assertIsNotNone(refuse("src/front/frontfx.c", src))

    def test_refuses_local_mount_path(self):
        self.assertIsNotNone(refuse("README.md", b"build under /" + b"mnt/work/repo\n"))

    def test_refuses_private_internal_host(self):
        self.assertIsNotNone(refuse("tools/setup.py", b"URL = 'https://git.co" + b"rp.inter" + b"nal/org/repo'\n"))

    def test_allows_public_progress_link(self):
        self.assertIsNone(refuse("README.md", b'<a href="https://itsmo.me/attic/cake-unbake/slus-20090/">map</a>\n'))

    def test_allows_docs_png_banner(self):
        self.assertIsNone(refuse("docs/banner.png", b"\x89PNG\r\n\x1a\n\x00\x00\x00\rIHDR"))

    def test_refuses_the_cakeunbake_dig(self):
        self.assertIsNotNone(refuse(".cakeunbake/dig/us-2.0/strings.tsv", b"address\ttext\n"))

    def test_refuses_binary_outside_docs_png(self):
        self.assertIsNotNone(refuse("src/banner.png", b"\x89PNG\r\n\x1a\n\x00\x00\x00\rIHDR"))
        self.assertIsNotNone(refuse("docs/fake.png", b"NOTAPNG\x00\x01"))


class DataOnlyStubs(unittest.TestCase):
    STUB = (b'/* a stub */\n#include "../../include/x.h"\n'
            b'__asm__(".include \\"asm/lv/setup_bank.c.0.s\\"");\n')

    def test_refuses_a_stub_of_a_data_only_unit(self):
        self.assertIsNotNone(refuse_data_stub("src/lv/setup_bank.c", self.STUB, {"lv/setup_bank.c"}))

    def test_allows_the_same_stub_of_a_unit_with_code(self):
        self.assertIsNone(refuse_data_stub("src/lv/setup_bank.c", self.STUB, set()))

    def test_allows_a_data_only_file_with_c_content(self):
        src = self.STUB + b"int table[2] = {1, 2};\n"
        self.assertIsNone(refuse_data_stub("src/lv/setup_bank.c", src, {"lv/setup_bank.c"}))

    def test_allows_a_stub_that_includes_another_object(self):
        src = b'__asm__(".include \\"asm/lv/other.c.0.s\\"");\n'
        self.assertIsNone(refuse_data_stub("src/lv/setup_bank.c", src, {"lv/setup_bank.c"}))

    def test_data_only_paths_need_data_in_every_version(self):
        with tempfile.TemporaryDirectory() as tmp:
            head = "path\tobject\tbinary_name\tregion\tstart\tend\tkind\n"
            for ver, rows in (("a", "d.c\t0\td.c\t.data\t0x1\t0x2\tdata\nm.c\t0\tm.c\t.data\t0x2\t0x3\tdata\n"),
                              ("b", "d.c\t0\td.c\t.rodata\t0x1\t0x2\tdata\nm.c\t0\tm.c\t.text\t0x2\t0x3\tcode\n")):
                os.makedirs(os.path.join(tmp, "versions", ver))
                with open(os.path.join(tmp, "versions", ver, "units.tsv"), "w") as f:
                    f.write(head + rows)
            self.assertEqual(data_only_paths(tmp), {"d.c"})


class MapBlobTests(unittest.TestCase):
    def test_a_map_the_site_reads_has_no_fault(self):
        self.assertEqual(blob_faults({"rom_size": 16, "blobs": [["a", 0, 8, "code"], ["b", 8, 8, "text"]]}), [])

    def test_each_map_the_site_refuses_is_a_fault(self):
        for said, m in {
            "ROM size": {"blobs": []},
            "ROM size is 0": {"rom_size": 0, "blobs": []},
            "ROM size is 1.5": {"rom_size": 1.5, "blobs": []},
            "no list of blobs": {"rom_size": 16},
            "['a', 0, 8] is not": {"rom_size": 16, "blobs": [["a", 0, 8]]},
            "['', 0, 8, 'x'] is not": {"rom_size": 16, "blobs": [["", 0, 8, "x"]]},
            "None] is not": {"rom_size": 16, "blobs": [["a", 0, 8, None]]},
            "blob a is outside": {"rom_size": 16, "blobs": [["a", 9, 8, "x"]]},
            "blob b is outside": {"rom_size": 16, "blobs": [["b", -1, 8, "x"]]},
        }.items():
            with self.subTest(m=m):
                (fault,) = blob_faults(m)
                self.assertIn(said, fault)


class SdkUnits(unittest.TestCase):
    """The list of units that the earlier SDK compiler builds."""

    @staticmethod
    def project(*units):
        return {"toolchain": {"sdk": {"units": list(units)}}}

    def test_library_units_stand(self):
        self.assertEqual(sdk_units(self.project("lib/sce/glue.c")), ["lib/sce/glue.c"])

    def test_other_units_are_refused(self):
        for units in (("em/em.c",), ("lib/newlib/libc/stdlib/strtod.c",), ("lib/gcc/libgcc2.c",), ("lib/sce/libscf.c",),
                      ("lib/sce/glue.c", "lib/sce/glue.c")):
            with self.assertRaises(SystemExit):
                sdk_units(self.project(*units))

    def test_the_tree_names_units_that_exist(self):
        root = Path(__file__).resolve().parents[1]
        for unit in sdk_units(load(str(root))):
            self.assertTrue((root / "src" / unit).is_file(), unit)


if __name__ == "__main__":
    unittest.main()
