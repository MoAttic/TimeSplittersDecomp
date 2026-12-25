"""Clean room decoders for the blob bytes of a PS2 ELF, written from the public ELF and ECOFF layouts.

A blob is a byte of the program image that is neither code nor data: the ELF section table, the register info,
the symbolic debug tables, the symbol and string tables, the stab tables, the overlay tables and the padding that
aligns them. Each decoder reads its bytes into fields, checks every cross reference of the fields, writes the
fields back and requires the same bytes. A span counts as decoded only after that round trip, so a decoder that
cannot account for a byte raises instead of claiming it.

    python3 -I tools/blobs.py [--version <name>]    writes build/<v>/blobs-decoded.json for cakeunbake report
"""
import json
import os
import struct
import sys

HEADER_SIZE = 84
SHT_PROGBITS, SHT_SYMTAB, SHT_STRTAB, SHT_NOBITS = 1, 2, 3, 8
SHT_MIPS_REGINFO, SHT_MIPS_DEBUG = 0x70000006, 0x70000005
SHT_OVERLAY_TABLE, SHT_OVERLAY = 0x7FFFF420, 0x7FFFF421
SHF_ALLOC = 2

ELF_HEADER = struct.Struct("<16sHHIIIIIHHHHHH")
PROGRAM_HEADER = struct.Struct("<8I")
SECTION_HEADER = struct.Struct("<10I")
SYMBOL = struct.Struct("<IIIBBH")
STAB = struct.Struct("<IBBHI")
REGINFO = struct.Struct("<6I")
OVERLAY_ENTRY = struct.Struct("<3I")
VU_WORD = struct.Struct("<II")
HDRR = struct.Struct("<HH23I")
DENSE = struct.Struct("<II")
PDR = struct.Struct("<7IIIHHIII")
LOCAL_SYMBOL = struct.Struct("<III")
EXTERNAL_SYMBOL = struct.Struct("<HHIII")
FILE_DESCRIPTOR = struct.Struct("<10I2H4I3I")
RELATIVE_FILE = struct.Struct("<I")
AUX = struct.Struct("<I")
OPTIONAL = struct.Struct("<II")
HDRR_MAGIC = 0x7009


class BlobError(Exception):
    """A byte range that a decoder could not account for."""


class Span:
    """One verified range of file offsets, with the decoder that read it."""

    def __init__(self, name, start, end, kind):
        self.name, self.start, self.end, self.kind = name, start, end, kind

    def as_json(self):
        return {"start": self.start, "end": self.end, "name": self.name, "kind": self.kind, "exact": True}


def need(cond, message):
    if not cond:
        raise BlobError(message)


def roundtrip(name, raw, fields, encode):
    """Require that the fields write back to exactly the bytes they were read from."""
    need(encode(fields) == raw, f"{name}: the decoded fields do not write back to the bytes")
    return fields


def records(name, raw, struct_):
    """The fields of every fixed size record of a table, the table size a whole count of records."""
    need(len(raw) % struct_.size == 0, f"{name}: {len(raw)} bytes is not a whole count of {struct_.size} byte records")
    rows = list(struct_.iter_unpack(raw))
    return roundtrip(name, raw, rows, lambda r: b"".join(struct_.pack(*x) for x in r))


def strings(name, raw):
    """A string table: a leading NUL, then NUL terminated strings, with no byte past the last NUL."""
    need(raw == b"" or raw[-1] == 0, f"{name}: the last string is not terminated")
    parts = raw.split(b"\0")[:-1] if raw else []
    return roundtrip(name, raw, parts, lambda p: b"".join(x + b"\0" for x in p))


def string_starts(parts):
    """Every offset at which a string of a table starts, including the offset of a tail of a longer string."""
    starts, at = set(), 0
    for p in parts:
        starts.update(range(at, at + len(p) + 1))
        at += len(p) + 1
    return starts


def decode_elf_header(raw):
    f = ELF_HEADER.unpack_from(raw)
    need(f[0][:4] == b"\x7fELF" and f[0][4] == 1 and f[0][5] == 1, "elf header: not a 32 bit little endian ELF")
    need(f[8] == ELF_HEADER.size and f[9] == PROGRAM_HEADER.size and f[11] == SECTION_HEADER.size, "elf header: sizes")
    roundtrip("elf header", raw[: ELF_HEADER.size], f, lambda x: ELF_HEADER.pack(*x))
    return f


def section_table(raw, header):
    """The section headers as tuples (name, type, flags, addr, offset, size, link, info, align, entsize)."""
    shoff, shnum = header[6], header[12]
    need(shoff + shnum * SECTION_HEADER.size <= len(raw), "section table: runs past the image")
    table = raw[shoff : shoff + shnum * SECTION_HEADER.size]
    return records("section table", table, SECTION_HEADER)


def decode_symtab(name, raw, strtab):
    parts = strings(name + " names", strtab)
    starts = string_starts(parts)
    rows = records(name, raw, SYMBOL)
    for i, (n, *_rest) in enumerate(rows):
        need(n in starts or (not parts and n == 0), f"{name}: symbol {i} names offset {n} outside a string")
    return rows


def decode_stab(name, raw, strtab, linked):
    parts = strings(name + " names", strtab)
    starts = string_starts(parts)
    rows = records(name, raw, STAB)
    for i, (n, *_rest) in enumerate(rows):
        need(n == 0 or n in starts or not linked, f"{name}: entry {i} names offset {n} outside a string")
    return rows


def decode_vu(name, raw):
    """Overlay bytes as 64 bit VU instruction words, each an upper and a lower half."""
    need(len(raw) % VU_WORD.size == 0, f"{name}: not a whole count of 8 byte instruction words")
    rows = list(VU_WORD.iter_unpack(raw))
    roundtrip(name, raw, rows, lambda r: b"".join(VU_WORD.pack(*x) for x in r))
    return [(lower, upper) for lower, upper in rows]


def decode_lines(name, raw):
    """The line number stream: a signed delta nibble and a count nibble, or an escape and a 16 bit delta."""
    tokens, at = [], 0
    while at < len(raw):
        b = raw[at]
        delta, count = b >> 4, (b & 15) + 1
        if delta == 8:
            need(at + 3 <= len(raw), f"{name}: an escaped delta runs past the stream")
            tokens.append((count, struct.unpack_from(">h", raw, at + 1)[0], True))
            at += 3
        else:
            tokens.append((count, delta - 16 if delta > 8 else delta, False))
            at += 1

    def encode(ts):
        out = bytearray()
        for count, delta, escaped in ts:
            if escaped:
                out += bytes([0x80 | (count - 1)]) + struct.pack(">h", delta)
            else:
                out.append(((delta & 15) << 4) | (count - 1))
        return bytes(out)

    return roundtrip(name, raw, tokens, encode)


def decode_mdebug(raw, base):
    """The ECOFF symbolic header and every table it points at. Returns the spans, as file offsets."""
    need(len(raw) >= HDRR.size, "mdebug: shorter than its header")
    h = HDRR.unpack_from(raw)
    roundtrip("mdebug header", raw[: HDRR.size], h, lambda x: HDRR.pack(*x))
    need(h[0] == HDRR_MAGIC, "mdebug: bad magic")
    (_, _, iline, cbline, lineoff, idn, dnoff, ipd, pdoff, isym, symoff, iopt, optoff, iaux, auxoff, iss, ssoff,
     issext, ssextoff, ifd, fdoff, crfd, rfdoff, iext, extoff) = h
    tables = [
        ("lines", lineoff, cbline, None),
        ("dense numbers", dnoff, idn * DENSE.size, DENSE),
        ("procedures", pdoff, ipd * PDR.size, PDR),
        ("local symbols", symoff, isym * LOCAL_SYMBOL.size, LOCAL_SYMBOL),
        ("optimization", optoff, iopt * OPTIONAL.size, OPTIONAL),
        ("auxiliary", auxoff, iaux * AUX.size, AUX),
        ("local strings", ssoff, iss, None),
        ("external strings", ssextoff, issext, None),
        ("files", fdoff, ifd * FILE_DESCRIPTOR.size, FILE_DESCRIPTOR),
        ("relative files", rfdoff, crfd * RELATIVE_FILE.size, RELATIVE_FILE),
        ("external symbols", extoff, iext * EXTERNAL_SYMBOL.size, EXTERNAL_SYMBOL),
    ]
    spans = [Span("mdebug header", base, base + HDRR.size, "ecoff-header")]
    decoded = {}
    for name, off, size, rec in tables:
        if size == 0:
            continue
        lo = off - base
        need(lo >= HDRR.size and lo + size <= len(raw), f"mdebug {name}: outside the section")
        chunk = raw[lo : lo + size]
        if rec is not None:
            decoded[name] = records("mdebug " + name, chunk, rec)
        elif name == "lines":
            decoded[name] = decode_lines("mdebug lines", chunk)
        else:
            decoded[name] = strings("mdebug " + name, chunk)
        spans.append(Span("mdebug " + name, off, off + size, "ecoff-" + name.replace(" ", "-")))
    check_mdebug(h, decoded)
    return pad_check(raw, base, spans, "mdebug")


def check_mdebug(h, t):
    """Every cross reference of the ECOFF tables: counts, string offsets and index ranges."""
    cbline = h[3]
    local_ss = string_starts(t.get("local strings", []))
    ext_ss = string_starts(t.get("external strings", []))
    fds = t.get("files", [])
    need(sum(fd[11] for fd in fds) == h[7], "mdebug: file procedure counts do not add up to the procedure count")
    need(sum(fd[5] for fd in fds) == h[9], "mdebug: file symbol counts do not add up to the symbol count")
    need(sum(fd[13] for fd in fds) == h[13], "mdebug: file auxiliary counts do not add up to the auxiliary count")
    syms = t.get("local symbols", [])
    pdrs = t.get("procedures", [])
    for i, fd in enumerate(fds):
        need(fd[14] + fd[15] <= h[21] or fd[15] == 0, f"mdebug: file {i} relative files outside the table")
        need(fd[1] == 0xFFFFFFFF or fd[2] + fd[1] in local_ss, f"mdebug: file {i} name outside the strings")
        need(fd[4] + fd[5] <= len(syms), f"mdebug: file {i} symbols outside the symbol table")
        need(fd[10] + fd[11] <= len(pdrs), f"mdebug: file {i} procedures outside the procedure table")
        for sym in syms[fd[4] : fd[4] + fd[5]]:
            need(fd[2] + sym[0] in local_ss, f"mdebug: file {i} symbol names offset {sym[0]} outside the strings")
        for pd in pdrs[fd[10] : fd[10] + fd[11]]:
            need(pd[1] < max(fd[5], 1), f"mdebug: file {i} procedure symbol outside its symbols")
            need(pd[13] <= cbline, f"mdebug: file {i} procedure line offset past the line stream")
    for i, (_, _, iss, _, _) in enumerate(t.get("external symbols", [])):
        need(iss in ext_ss, f"mdebug: external symbol {i} names offset {iss} outside the strings")


def pad_check(raw, base, spans, name):
    """Require every byte between the spans to be zero alignment padding, and cover it with a span."""
    spans = sorted(spans, key=lambda s: (s.start, s.end))
    out, at = [], base
    for s in spans:
        need(s.start >= at, f"{name}: {s.name} overlaps the span before it")
        if s.start > at:
            gap = raw[at - base : s.start - base]
            need(not any(gap), f"{name}: bytes before {s.name} are not zero padding")
            out.append(Span(name + " padding", at, s.start, "padding"))
        out.append(s)
        at = s.end
    end = base + len(raw)
    if at < end:
        need(not any(raw[at - base :]), f"{name}: the bytes after the last table are not zero padding")
        out.append(Span(name + " padding", at, end, "padding"))
    return out


def decode(raw):
    """Every verified blob span of the image, as Span records over file offsets, sorted."""
    header = decode_elf_header(raw)
    phoff, phnum, shnum = header[5], header[10], header[12]
    sections = section_table(raw, header)
    need(phoff == ELF_HEADER.size, "program header: not right after the ELF header")
    records("program headers", raw[phoff : phoff + phnum * PROGRAM_HEADER.size], PROGRAM_HEADER)
    shstr = sections[header[13]]
    names = raw[shstr[4] : shstr[4] + shstr[5]]
    spans = [Span("section table", header[6], header[6] + shnum * SECTION_HEADER.size, "elf-section-table")]
    claimed = [(0, HEADER_SIZE)]
    for index, (n, typ, flags, _addr, off, size, link, _info, _al, _es) in enumerate(sections):
        end = names.index(b"\0", n)
        label = names[n:end].decode("ascii")
        if typ == 0 or typ == SHT_NOBITS:
            continue
        if flags & SHF_ALLOC and typ == SHT_PROGBITS:
            claimed.append((off, off + size))
            continue
        chunk = raw[off : off + size]
        kind = None
        if typ == SHT_MIPS_REGINFO:
            records(label, chunk, REGINFO)
            kind = "mips-reginfo"
        elif typ == SHT_MIPS_DEBUG:
            spans.extend(decode_mdebug(chunk, off))
            continue
        elif typ == SHT_SYMTAB:
            decode_symtab(label, chunk, section_bytes(raw, sections, link))
            kind = "elf-symbols"
        elif typ == SHT_STRTAB:
            strings(label, chunk)
            kind = "elf-strings"
        elif typ == SHT_PROGBITS and label == ".stab":
            decode_stab(label, chunk, section_bytes(raw, sections, link), link != 0)
            kind = "stab"
        elif typ == SHT_OVERLAY_TABLE:
            decode_overlay_table(chunk, sections, raw, index)
            kind = "overlay-table"
        elif typ == SHT_OVERLAY:
            decode_vu(label, chunk)
            kind = "overlay-vu"
        else:
            raise BlobError(f"section {label}: no decoder for type {typ:#x}")
        spans.append(Span(label, off, off + size, kind))
    return fill_padding(raw, spans, claimed)


def section_bytes(raw, sections, index):
    need(0 < index < len(sections), f"section link {index} outside the table")
    s = sections[index]
    return raw[s[4] : s[4] + s[5]]


def decode_overlay_table(raw, sections, image, own):
    """Entries of a name address, a vma and a size, each name address inside the overlay string table."""
    rows = records("overlay table", raw, OVERLAY_ENTRY)
    strtab = [s for s in sections if s[1] == SHT_STRTAB and s[3] == sections[own][3]]
    need(len(strtab) >= 1, "overlay table: no overlay string table at its address")
    for s in strtab:
        parts = strings("overlay names", image[s[4] : s[4] + s[5]])
        starts = string_starts(parts)
        if all(name - s[3] in starts for name, _, _ in rows):
            return rows
    raise BlobError("overlay table: a name address is outside the overlay string table")


def fill_padding(raw, spans, claimed):
    """Add the zero padding between the decoded spans and the loaded sections, and require no byte unaccounted."""
    covered = sorted([(s.start, s.end) for s in spans] + claimed)
    out, at = list(spans), 0
    for a, b in covered:
        need(a >= at, f"blobs: two ranges overlap at {a:#x}")
        if a > at:
            need(not any(raw[at:a]), f"blobs: bytes {at:#x} to {a:#x} are neither decoded nor zero padding")
            out.append(Span("padding", at, a, "padding"))
        at = b
    if at < len(raw):
        need(not any(raw[at:]), f"blobs: bytes {at:#x} to the end are neither decoded nor zero padding")
        out.append(Span("padding", at, len(raw), "padding"))
    return sorted(out, key=lambda s: (s.start, s.end))


def main(argv):
    import tomllib

    root = os.getcwd()
    with open(os.path.join(root, "cakeunbake.toml"), "rb") as f:
        project = tomllib.load(f)
    only = argv[argv.index("--version") + 1] if "--version" in argv else None
    for v in project["version"]:
        if only and v["name"] != only:
            continue
        with open(os.path.join(root, v["dump"]), "rb") as f:
            raw = f.read()
        spans = decode(raw)
        out = os.path.join(root, project["project"].get("build", "build"), v["name"], "blobs-decoded.json")
        os.makedirs(os.path.dirname(out), exist_ok=True)
        with open(out, "w") as f:
            json.dump([s.as_json() for s in spans], f, indent=1)
            f.write("\n")
        print(f"blobs {v['name']}: {len(spans)} spans, {sum(s.end - s.start for s in spans)} bytes")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
