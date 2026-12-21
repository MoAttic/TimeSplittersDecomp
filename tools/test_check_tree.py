"""Unit tests for tools/check_tree.py: python3 -I tools/test_check_tree.py"""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from check_tree import refuse  # noqa: E402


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


if __name__ == "__main__":
    unittest.main()
