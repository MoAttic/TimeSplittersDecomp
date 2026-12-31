"""Tests of the pack splits and module counts of tools/disc.py. Every pack and module is made in memory."""
import os
import struct
import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from disc import (ENTRY, HEADER, MAGIC, count_modules, file_parts, function_count, module_rows,  # noqa: E402
                  pack_parts, write_modules)


def pack(files, gap=b"\0\0\0\0"):
    """A pack of (name, bytes) files with a gap after each, and its directory last."""
    body, entries = b"", []
    for name, data in files:
        entries.append(ENTRY.pack(name.encode("latin-1"), HEADER.size + len(body), len(data), 0))
        body += data + gap
    directory = b"".join(entries)
    return HEADER.pack(MAGIC, HEADER.size + len(body), len(directory)) + body + directory


class PackParts(unittest.TestCase):
    def test_files_take_the_kind_of_their_folder_and_the_rest_is_archive(self):
        data = pack([("textures/a.qpm", b"abcdef"), ("front/b.raw", b"xy")])
        parts = pack_parts(data, "p")
        self.assertEqual([p["kind"] for p in parts],
                         ["archive", "textures", "archive", "models", "archive", "archive"])
        self.assertEqual(sum(p["size"] for p in parts), len(data))
        self.assertEqual([p["start"] for p in parts], sorted(p["start"] for p in parts))

    def test_a_gap_that_is_not_zero_is_refused(self):
        with self.assertRaisesRegex(SystemExit, "is not zero"):
            pack_parts(pack([("sfx/a.vag", b"abc")], gap=b"\1"), "p")

    def test_a_folder_of_no_kind_is_refused(self):
        with self.assertRaisesRegex(SystemExit, "folder of no kind"):
            pack_parts(pack([("movie/a.pss", b"abc")]), "p")


class FileParts(unittest.TestCase):
    def test_a_music_stream_is_one_blob_of_music_and_another_file_has_no_parts(self):
        self.assertEqual(file_parts("MUSIC/1001.MSC", b"abcd"), [{"start": 0, "size": 4, "kind": "music"}])
        self.assertIsNone(file_parts("SYSTEM.CNF", b"abcd"))


JR_RA, NOP = 0x03E00008, 0
IMPORTS = (0x41E00000, 0, 0x0101, 0x64616F6C, 0x65726F63, JR_RA, 0x24000004, JR_RA, 0x24000005, 0, 0)


def words(*values):
    return struct.pack("<%dI" % len(values), *values)


def module(name, code, processor="r3000"):
    region = SimpleNamespace(offset=4, size=len(code))
    return SimpleNamespace(name=name, processor=processor, data=b"head" + code, code_regions=lambda: [region])


class ModuleFunctions(unittest.TestCase):
    def test_a_return_is_a_function_and_an_import_stub_is_not(self):
        self.assertEqual(function_count(words(JR_RA, NOP, JR_RA, NOP, *IMPORTS), "m"), 2)

    def test_an_import_table_with_no_end_is_refused(self):
        with self.assertRaisesRegex(SystemExit, "has no end"):
            function_count(words(*IMPORTS[:-2]), "m")

    def test_code_that_is_not_made_of_words_is_refused(self):
        with self.assertRaisesRegex(SystemExit, "not made of words"):
            function_count(b"\0\0\0", "m")

    def test_a_program_after_the_boot_program_that_is_no_iop_module_is_refused(self):
        with self.assertRaisesRegex(SystemExit, "is no IOP module"):
            module_rows([None, module("OTHER.ELF", words(JR_RA), "r5900")])


class ModuleTable(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.folder = Path(folder.name)
        self.project = SimpleNamespace(version_dir=lambda name: self.folder / name)
        programs = [None, module("A.IRX", words(JR_RA, NOP, JR_RA, NOP))]
        write_modules(self.project, "eu", programs)
        self.sha256 = module_rows(programs)[0][1]

    def cart(self, sha256):
        return {"programs": [{"path": "BOOT", "sha256": "b"}, {"path": "A.IRX", "sha256": sha256}],
                "functions": {"matched": 1, "total": 3}}

    def test_the_total_takes_the_module_functions_and_matched_stays(self):
        cart = count_modules(self.project, "eu", self.cart(self.sha256))
        self.assertEqual(cart["functions"], {"matched": 1, "total": 5})

    def test_a_table_of_other_modules_is_refused(self):
        with self.assertRaisesRegex(SystemExit, "does not list the modules"):
            count_modules(self.project, "eu", self.cart("0" * 64))

    def test_a_missing_table_is_refused(self):
        with self.assertRaisesRegex(SystemExit, "is not a table"):
            count_modules(self.project, "us-2.0", self.cart(self.sha256))


if __name__ == "__main__":
    unittest.main()
