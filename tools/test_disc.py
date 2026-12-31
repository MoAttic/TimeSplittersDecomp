"""Tests of the pack splits of tools/disc.py. Every pack is made in memory."""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from disc import ENTRY, HEADER, MAGIC, file_parts, pack_parts  # noqa: E402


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


if __name__ == "__main__":
    unittest.main()
