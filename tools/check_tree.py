"""Refuse a tree that holds game bytes.

    python3 -I tools/check_tree.py ROOT

Reads every tracked file of the repository (the index, through git; every file of the folder when there is no
git) and refuses the program, a disc image, an extracted asset, generated assembly and any file with binary
content. It also refuses a source file that only includes the assembly of a data only unit. The CI entry
runs it, and so does the gate before a head is sent.
"""
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from project import read_rows  # noqa: E402
from report import dump_data_paths  # noqa: E402

BAD_SUFFIX = (".iso", ".bin", ".cue", ".chd", ".elf", ".o", ".a", ".irx", ".img", ".pak", ".msc", ".vag", ".adp",
              ".pss", ".ico", ".tm2", ".tim", ".dat", ".z64", ".n64", ".v64", ".gz", ".xz", ".zip", ".7z", ".tar")
BAD_NAME = re.compile(r"^(SL[EU]S_\d+\.\d+|SC[EU]S_\d+\.\d+|SLPM_\d+\.\d+|SYSTEM\.CNF|ZDATA\d*\.?|IOP\.IMG)$", re.I)
BAD_DIR = ("asm/", "roms/", "build/", "assets/", "toolchain/", "extracted/", ".cakeunbake/")
MAX_BYTES = 2 * 1024 * 1024
MARKER = b"Generated from the owner's " b"dump by tools/split.py"
DATA_LINE = re.compile(rb"^\s*\.(word|byte|4byte|half|2byte|quad|long)\b")
RUN = 64
ASM_HEX_LINE = re.compile(
    rb'^\s*"(?:\\t|\s)*\.(?:word|byte|4byte|half|2byte|quad|long)(?:\\t|\s)+(?:0x[0-9a-fA-F]+(?:,|\\t|\\n|"|\s)*)+$')
ASM_HEX_RUN = 16
HEX_WORD_LINE = re.compile(rb"^\s*(?:0x[0-9a-fA-F]{4,8}\s*,\s*){5,}")
HEX_LINE_RUN = 4
SECTION_HEX_ARRAY = re.compile(
    rb"__attribute__\s*\(\s*\(\s*section\s*\([^)]+\)\s*\)\s*\)\s*=\s*\{([^{}]*)\}", re.S)
LOCAL_SETUP_PATTERNS = (
    ("local mount path", re.compile(rb"(?:^|[\s\"'=(:,])/(?:mnt|opt|home|Users)/")),
    ("Windows user path", re.compile(rb"[A-Za-z]:\\Users\\")),
    ("private internal hostname", re.compile(rb"\b[a-z0-9.-]+\.inter[n]al\b", re.I)),
    ("private RFC1918 address", re.compile(rb"\b(?:10\.\d{1,3}|192\.168|172\.(?:1[6-9]|2\d|3[01]))\.\d{1,3}\.\d{1,3}\b")),
)
LOCAL_SETUP_EXEMPT = {"tools/check_tree.py", "tools/test_check_tree.py"}


def tracked(root):
    try:
        out = subprocess.run(["git", "-C", root, "ls-files", "-s", "-z"], check=True, capture_output=True).stdout
    except (OSError, subprocess.CalledProcessError):
        out = None
    if out is None:
        for d, _dirs, files in os.walk(root):
            if ".git" in d.split(os.sep):
                continue
            for f in files:
                p = os.path.join(d, f)
                with open(p, "rb") as fh:
                    yield os.path.relpath(p, root), fh.read()
        return
    entries = [e for e in out.split(b"\0") if e]
    paths = [e.split(b"\t", 1)[1].decode() for e in entries]
    shas = [e.split(b" ")[1].decode() for e in entries]
    proc = subprocess.Popen(["git", "-C", root, "cat-file", "--batch"], stdin=subprocess.PIPE, stdout=subprocess.PIPE)
    for path, sha in zip(paths, shas):
        proc.stdin.write(sha.encode() + b"\n")
        proc.stdin.flush()
        head = proc.stdout.readline().split()
        size = int(head[2])
        data = proc.stdout.read(size)
        proc.stdout.read(1)
        yield path, data
    proc.stdin.close()
    proc.wait()


def refuse(path, data):
    low = path.lower()
    base = os.path.basename(path)
    if low.endswith(BAD_SUFFIX):
        return "a game or build file by its suffix"
    if BAD_NAME.match(base):
        return "a disc file by its name"
    if any(path.startswith(d) for d in BAD_DIR):
        return "a generated or game folder"
    if len(data) > MAX_BYTES:
        return "larger than %d bytes" % MAX_BYTES
    if data[:4] == b"\x7fELF" or data[0x8001:0x8006] == b"CD001" or data[:12] == b"\x00" + b"\xff" * 10 + b"\x00":
        return "an ELF file or a disc image"
    if path.startswith("docs/") and low.endswith(".png") and data[:8] == b"\x89PNG\r\n\x1a\n":
        return None
    if b"\0" in data:
        return "binary content"
    if MARKER in data:
        return "generated assembly"
    run = 0
    asm_hex_run = 0
    hex_line_run = 0
    is_c = low.endswith((".c", ".h"))
    for line in data.split(b"\n"):
        run = run + 1 if DATA_LINE.match(line) else 0
        if run >= RUN:
            return "a run of %d data lines, which is assembly of game data" % RUN
        if is_c:
            asm_hex_run = asm_hex_run + 1 if ASM_HEX_LINE.match(line) else 0
            if asm_hex_run >= ASM_HEX_RUN:
                return "a run of %d inline asm hex data lines in C source" % ASM_HEX_RUN
            hex_line_run = hex_line_run + 1 if HEX_WORD_LINE.match(line) else 0
            if hex_line_run >= HEX_LINE_RUN:
                return "raw hex word array dump in C source"
    if is_c:
        for m in SECTION_HEX_ARRAY.finditer(data):
            if len(re.findall(rb"\b0x[0-9a-fA-F]{8}\b", m.group(1))) >= 12:
                return "raw hex word array dump in C source"
    if path not in LOCAL_SETUP_EXEMPT:
        for label, pattern in LOCAL_SETUP_PATTERNS:
            m = pattern.search(data)
            if m:
                return "%s (%s)" % (label, m.group(0).decode("utf-8", "replace").strip())
    return None


def data_only_paths(root):
    """The paths whose every piece is data in every version that lists them."""
    data, other = set(), set()
    vdir = os.path.join(root, "versions")
    for ver in sorted(os.listdir(vdir)) if os.path.isdir(vdir) else []:
        units = os.path.join(vdir, ver, "units.tsv")
        if not os.path.isfile(units):
            continue
        listed = {r["path"] for r in read_rows(units)}
        found = dump_data_paths(units)
        data |= found
        other |= listed - found
    return data - other


def refuse_data_stub(path, data, data_paths):
    """A source file that only includes the dump assembly of a data only unit. split.py links such a unit from
    the dump, so the file stands for nothing."""
    if not path.startswith("src/") or path[4:] not in data_paths:
        return None
    body = re.sub(rb"/\*.*?\*/|//[^\n]*", b"", data, flags=re.S)
    body = re.sub(rb'^\s*#\s*include\s*[<"][^\n]*$', b"", body, flags=re.M)
    own = rb'__asm__\s*\(\s*"\.include\s+\\"asm/' + re.escape(path[4:].encode()) + rb'\.\d+\.s\\""\s*\)\s*;'
    if re.fullmatch(rb"\s*" + own + rb"\s*", body):
        return "a stub of a data only unit, which links from the dump with no source file"
    return None


def main():
    root = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else "."
    bad, count = [], 0
    data_paths = data_only_paths(root)
    for path, data in tracked(root):
        count += 1
        why = refuse(path, data) or refuse_data_stub(path, data, data_paths)
        if why:
            bad.append((path, why))
    for path, why in bad:
        print("refused: %s: %s" % (path, why))
    if bad:
        raise SystemExit(1)
    print("check_tree: %d tracked files, no game bytes" % count)


if __name__ == "__main__":
    main()
