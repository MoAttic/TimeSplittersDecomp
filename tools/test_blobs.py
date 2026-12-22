"""Regression checks for the blob decoders. Every fixture is built in memory, so no dump is needed."""
import json
import os
import struct
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import blobs  # noqa: E402

SECTION_NAMES = [".text", ".reginfo", ".mdebug", ".strtab", ".symtab", ".stab", ".stabstr", ".shstrtab"]


def strtab(names):
    out, offsets = b"\0", {}
    for n in names:
        offsets[n] = len(out)
        out += n.encode() + b"\0"
    return out, offsets


def build_image(corrupt=None):
    """A small ELF whose sections cover every kind of blob, plus the span names it must decode."""
    text = struct.pack("<4I", 1, 2, 3, 4)
    reginfo = blobs.REGINFO.pack(1, 0, 0, 0, 0, 0x2000)
    names, noff = strtab(SECTION_NAMES)
    strs, soff = strtab(["alpha", "beta"])
    symtab = blobs.SYMBOL.pack(0, 0, 0, 0, 0, 0) + blobs.SYMBOL.pack(soff["alpha"], 0x100, 8, 0x12, 0, 1)
    symtab += blobs.SYMBOL.pack(soff["beta"] + 1, 0x108, 4, 0x11, 0, 1)
    stabstr, toff = strtab(["main.c"])
    stab = blobs.STAB.pack(toff["main.c"], 0x64, 0, 0, 0x100) + blobs.STAB.pack(0, 0x80, 0, 3, 0)
    ss, ssoff = strtab(["file.c", "fn"])
    ss = ss[1:]  # a local string area starts with the first string, so offsets shift by one
    lines = bytes([0x01, 0x10 | 1, 0x80, 0xFF, 0xFE])
    sym = blobs.LOCAL_SYMBOL.pack(0, 0x100, 0x11) + blobs.LOCAL_SYMBOL.pack(7, 0x100, 0x21)
    pdr = blobs.PDR.pack(0x100, 1, 0, 0, 0, 0xFFFFFFFF, 0, 0, 0, 29, 31, 1, 2, 0)
    fd = blobs.FILE_DESCRIPTOR.pack(0x100, 0, 0, len(ss), 0, 2, 0, 3, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, len(lines))
    ext_ss = b"ext\0"
    ext = blobs.EXTERNAL_SYMBOL.pack(0, 0, 0, 0x100, 0x21)
    aux = b""
    body = b""
    layout = {}
    at = blobs.HEADER_SIZE
    # file layout: header, padding, text, then each blob
    at = 0x100
    layout["text"] = at
    at += len(text)
    layout[".reginfo"] = at
    at += len(reginfo)
    hdr_at = at
    hdr_len = blobs.HDRR.size
    parts = [("lines", lines), ("procedures", pdr), ("local symbols", sym), ("local strings", ss),
             ("external strings", ext_ss), ("files", fd), ("external symbols", ext)]
    cursor = hdr_at + hdr_len
    offs = {}
    for name, data in parts:
        offs[name] = cursor
        cursor += len(data)
    hdrr = blobs.HDRR.pack(
        blobs.HDRR_MAGIC, 0, 3, len(lines), offs["lines"], 0, 0, 1, offs["procedures"], 2, offs["local symbols"], 0, 0,
        0, 0, len(ss), offs["local strings"], len(ext_ss), offs["external strings"], 1, offs["files"], 0, 0, 1,
        offs["external symbols"])
    mdebug = hdrr + b"".join(d for _, d in parts)
    blobs_in_order = [
        (".reginfo", blobs.SHT_MIPS_REGINFO, 0, reginfo),
        (".mdebug", blobs.SHT_MIPS_DEBUG, 0, mdebug),
        (".strtab", blobs.SHT_STRTAB, 0, strs),
        (".symtab", blobs.SHT_SYMTAB, 0, symtab),
        (".stab", blobs.SHT_PROGBITS, 0, stab),
        (".stabstr", blobs.SHT_STRTAB, 0, stabstr),
        (".shstrtab", blobs.SHT_STRTAB, 0, names),
    ]
    image = bytearray(0x100) + text
    sections = [(0,) * 10, (noff[".text"], blobs.SHT_PROGBITS, 6, 0x200000, 0x100, len(text), 0, 0, 16, 0)]
    for label, typ, flags, data in blobs_in_order:
        link = 0
        if label == ".symtab":
            link = 3
        if label == ".stab":
            link = 6
        sections.append((noff[label], typ, flags, 0, len(image), len(data), link, 0, 4, 0))
        image += data
        image += b"\0" * (-len(image) % 4)
    shoff = len(image)
    for s in sections:
        image += blobs.SECTION_HEADER.pack(*s)
    ident = b"\x7fELF\x01\x01\x01" + b"\0" * 9
    image[: blobs.ELF_HEADER.size] = blobs.ELF_HEADER.pack(
        ident, 2, 8, 1, 0x200000, 52, shoff, 0, 52, 32, 1, 40, len(sections), len(sections) - 1)
    image[52:84] = blobs.PROGRAM_HEADER.pack(1, 0x100, 0x200000, 0x200000, len(text), len(text), 5, 0x1000)
    if corrupt == "stray-byte":
        image[blobs.HEADER_SIZE + 3] = 7
    return bytes(image)


class Decoders(unittest.TestCase):
    def test_image_is_fully_accounted(self):
        raw = build_image()
        spans = blobs.decode(raw)
        covered = sum(s.end - s.start for s in spans)
        text_size = 16
        self.assertEqual(covered, len(raw) - blobs.HEADER_SIZE - text_size)
        kinds = {s.kind for s in spans}
        self.assertTrue({"mips-reginfo", "elf-section-table", "elf-symbols", "stab", "ecoff-lines"} <= kinds)

    def test_spans_are_sorted_and_disjoint(self):
        spans = blobs.decode(build_image())
        for a, b in zip(spans, spans[1:]):
            self.assertLessEqual(a.end, b.start)

    def test_stray_padding_byte_is_refused(self):
        with self.assertRaises(blobs.BlobError):
            blobs.decode(build_image("stray-byte"))

    def test_symbol_with_bad_name_offset_is_refused(self):
        names = b"\0abc\0"
        bad = blobs.SYMBOL.pack(99, 0, 0, 0, 0, 0)
        with self.assertRaises(blobs.BlobError):
            blobs.decode_symtab(".symtab", bad, names)

    def test_string_table_needs_terminator(self):
        with self.assertRaises(blobs.BlobError):
            blobs.strings("t", b"\0abc")

    def test_record_table_needs_whole_records(self):
        with self.assertRaises(blobs.BlobError):
            blobs.records("t", b"\0" * 13, blobs.SYMBOL)

    def test_line_stream_round_trips_with_escape(self):
        raw = bytes([0x02, 0x80 | 3, 0x01, 0x02, 0xF0])
        tokens = blobs.decode_lines("l", raw)
        self.assertEqual(tokens[1], (4, 0x0102, True))
        self.assertEqual(tokens[2], (1, -1, False))

    def test_line_stream_truncated_escape_is_refused(self):
        with self.assertRaises(blobs.BlobError):
            blobs.decode_lines("l", bytes([0x80, 0x01]))

    def test_vu_words_split_upper_and_lower(self):
        raw = struct.pack("<II", 1, 2) + struct.pack("<II", 3, 4)
        self.assertEqual(blobs.decode_vu("o", raw), [(1, 2), (3, 4)])

    def test_vu_words_need_whole_words(self):
        with self.assertRaises(blobs.BlobError):
            blobs.decode_vu("o", b"\0" * 12)

    def test_overlay_table_names_must_point_into_strings(self):
        strs = b"\0.one\0"
        sections = [(0,) * 10, (0, blobs.SHT_OVERLAY_TABLE, 1, 0x500, 0, 12, 0, 0, 0, 0),
                    (0, blobs.SHT_STRTAB, 1, 0x500, 0, len(strs), 0, 0, 0, 0)]
        image = strs
        good = blobs.OVERLAY_ENTRY.pack(0x501, 0x1000, 8)
        bad = blobs.OVERLAY_ENTRY.pack(0x5FF, 0x1000, 8)
        self.assertEqual(len(blobs.decode_overlay_table(good, sections, image, 1)), 1)
        with self.assertRaises(blobs.BlobError):
            blobs.decode_overlay_table(bad, sections, image, 1)

    def test_main_writes_blobs_decoded_json(self):
        with tempfile.TemporaryDirectory() as tmp:
            Path(tmp, "roms").mkdir()
            Path(tmp, "roms", "dump").write_bytes(build_image())
            Path(tmp, "cakeunbake.toml").write_text(
                '[project]\nbuild = "build"\n[[version]]\nname = "t"\ndump = "roms/dump"\n')
            old = os.getcwd()
            os.chdir(tmp)
            try:
                self.assertEqual(blobs.main(["--version", "t"]), 0)
            finally:
                os.chdir(old)
            out = json.loads(Path(tmp, "build", "t", "blobs-decoded.json").read_text())
            self.assertTrue(all({"start", "end", "name", "kind"} <= set(e) for e in out))


class RealDumps(unittest.TestCase):
    """The decoders against each dump of the tree, skipped where a dump is absent."""

    TOTALS = {"us-2.0": 838273, "us-1.1": 816934, "eu": 838367}

    def test_each_dump_is_decoded_to_its_blob_total(self):
        root = Path(__file__).resolve().parent.parent
        names = {"us-2.0": "roms/us-2.0/SLUS_200.90", "us-1.1": "roms/us-1.1/SLUS_200.90", "eu": "roms/eu/SLES_500.78"}
        for version, rel in names.items():
            path = root / rel
            if not path.is_file():
                continue
            raw = path.read_bytes()
            spans = blobs.decode(raw)
            self.assertEqual(sum(s.end - s.start for s in spans), self.TOTALS[version])


if __name__ == "__main__":
    unittest.main()
