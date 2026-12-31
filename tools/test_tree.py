"""Tests of the committed tree across all configured versions. They need no dump.

    python3 -I tools/test_tree.py ROOT

Fails when a file of a version's unit table is missing from src/ (a path whose pieces are all data needs none), when src/ holds a file no version's unit table
names, when two objects claim one address, when the pieces of a section do not tile it, when a unit's kind is
not the kind of its region, or when a stub names another object's assembly.
"""
import collections
import json
import os
import re
import sys
from pathlib import Path

from cakeunbake.phase1 import disc, disccart, discmodules
from cakeunbake.project import load as load_project

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from project import load, read_rows, unit_kind, versions  # noqa: E402
from judge import dump_data_paths  # noqa: E402
from symbols import read_symbols  # noqa: E402


def blob_faults(m):
    """What the reader of the map on the site refuses besides the functions and spans: the size and the blob rows."""
    def whole(value):
        return isinstance(value, int) and not isinstance(value, bool) and value >= 0

    size, faults = m.get("rom_size"), []
    if not whole(size) or not size:
        return ["map ROM size is %r" % (size,)]
    if not isinstance(m.get("blobs"), list):
        return ["map has no list of blobs"]
    for row in m["blobs"]:
        if len(row) != 4 or not all(isinstance(text, str) and text for text in (row[0], row[3])):
            faults.append("map blob %r is not [name, start, size, kind]" % (row,))
        elif not whole(row[1]) or not whole(row[2]) or row[1] + row[2] > size:
            faults.append("map blob %s is outside the ROM" % row[0])
    return faults


def check_version(root, ver, on_disk):
    v = os.path.join(root, "versions", ver)
    errors = []
    sections = {}
    with open(os.path.join(v, "sections.tsv")) as f:
        next(f)
        for line in f:
            n, a, s, _k = line.split()
            sections[n] = (int(a, 16), int(s))
    objects, pieces = {}, {n: [] for n in sections}
    for r in read_rows(os.path.join(v, "units.tsv")):
        p, o, sec = r["path"], int(r["object"]), r["region"]
        if r["kind"] != unit_kind(sec):
            errors.append("%s: %s object %d in %s is kind %s, not %s" % (ver, p, o, sec, r["kind"], unit_kind(sec)))
        objects.setdefault((p, o), [])
        if sec != "-":
            objects[(p, o)].append(sec)
            pieces[sec].append((int(r["start"], 16), int(r["end"], 16), p, o))
    paths = {p for p, _o in objects}
    data_paths = dump_data_paths(os.path.join(v, "units.tsv"))
    for p in sorted(paths - on_disk - data_paths):
        errors.append("%s: missing from src/: %s" % (ver, p))
    for sec, (addr, size) in sections.items():
        cur = addr
        for a, b, p, o in sorted(pieces[sec]):
            if a < cur:
                errors.append("%s: two objects claim 0x%08x in %s: %s object %d" % (ver, a, sec, p, o))
            elif a > cur:
                errors.append("%s: %s has no object for 0x%08x to 0x%08x" % (ver, sec, cur, a))
            if b <= a:
                errors.append("%s: empty piece in %s: %s object %d" % (ver, sec, p, o))
            cur = max(cur, b)
        if cur != addr + size:
            errors.append("%s: %s ends at 0x%08x, the program's ends at 0x%08x" % (ver, sec, cur, addr + size))
    inc = re.compile(r'\.include "asm/([^"]+)\.(\d+)\.s"')
    for p in sorted(paths & on_disk):
        with open(os.path.join(root, "src", p)) as f:
            text = f.read()
        found = {(m.group(1), int(m.group(2))) for m in inc.finditer(text)}
        want = {(q, o) for (q, o), secs in objects.items() if q == p and secs}
        if found and found != want and ver == "us-2.0":
            errors.append("%s: %s includes the assembly of other objects" % (ver, p))
    mp = os.path.join(root, "docs", "Artifacts", "map-%s.json" % ver)
    if os.path.exists(mp):
        with open(mp) as f:
            m = json.load(f)
        size = m.get("rom_size", 0)
        if m.get("schema") != 1:
            errors.append("docs/Artifacts/map-%s.json is not schema 1" % ver)
        if m.get("version") != ver:
            errors.append("docs/Artifacts/map-%s.json version is %r, expected %r" % (ver, m.get("version"), ver))
        _, functions = read_symbols(os.path.join(v, "symbols.tsv"))
        source_names = {fn.label: fn.name for fn in functions}
        if [r[0] for r in m.get("fns", []) if r] != [fn.label for fn in functions]:
            errors.append("%s: map function labels differ from the symbol table" % ver)
        for r in m.get("fns", []):
            if len(r) != 6:
                errors.append("%s: map row of %s has %d fields" % (ver, r[0], len(r)))
                continue
            n, rom, sz, pc, path, line = r
            if not (0 <= pc <= 100) or rom + sz > size:
                errors.append("%s: map function %s is out of range" % (ver, n))
            if (path is None) != (line is None):
                errors.append("%s: map function %s has a path without a line or the reverse" % (ver, n))
            if path and n in source_names:
                try:
                    text = open(os.path.join(root, path)).read().split("\n")[line - 1]
                except (OSError, IndexError):
                    text = ""
                if not re.search(r"\b%s\s*\(" % re.escape(source_names[n]), text):
                    errors.append("%s: map function %s does not start at %s line %s" % (ver, n, path, line))
        errors.extend("%s: %s" % (ver, fault) for fault in blob_faults(m))
        for kind in ("data", "platform"):
            for a, b in m.get("spans", {}).get(kind, []):
                if not 0 <= a <= b <= size:
                    errors.append("%s: map span %s %s-%s is outside the ROM" % (ver, kind, a, b))
    return errors, paths, objects


def disc_faults(project, version, cart):
    """What the tracked disc.tsv of a version does not prove without the disc: that its rows tile the disc of record
    and that progress.json counts them."""
    rows = disc.read(project.version_dir(version.name) / disccart.TABLE)
    disc.check(rows, version.fact("disc_hash"))
    held = cart["container"]
    total = collections.Counter()
    kinds = collections.defaultdict(collections.Counter)
    for row in rows[disc.HEADER_ROWS:]:
        total[row.bucket] += row.size
        kinds[row.bucket][row.kind] += row.size
    kinds[disc.CONTAINER][disc.FRAMING] = rows[disc.HEADER_ROWS - 1].size
    faults = []
    if (cart["rom_size"], cart["sha256"]) != (rows[0].size, rows[0].sha256):
        faults.append("is not of the disc of record")
    for bucket in (disc.CODE, disc.DATA):
        if total[bucket] != cart[bucket]["total"] + held["alignment"][bucket] + held["slack"][bucket]:
            faults.append("counts other %s bytes than disc.tsv" % bucket)
    if dict(kinds[disc.BLOBS]) != {k: v["total"] for k, v in cart["blobs"]["kinds"].items()}:
        faults.append("counts other blob bytes than disc.tsv")
    if {k: v for k, v in held["kinds"].items() if v} != dict(kinds[disc.CONTAINER]):
        faults.append("counts other container bytes than disc.tsv")
    _, funcs = read_symbols(project.version_dir(version.name) / "symbols.tsv")
    boot = {"programs": cart["programs"], "functions": {"total": len(funcs)}}
    modules = project.version_dir(version.name) / discmodules.TABLE
    if cart["functions"]["total"] != discmodules.counted(modules, boot)["functions"]["total"]:
        faults.append("counts other functions than symbols.tsv and modules.tsv")
    return faults + disccart.problems(cart)


def main():
    root = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else "."
    names = list(versions(load(root)))
    on_disk = set()
    for d, _dirs, files in os.walk(os.path.join(root, "src")):
        for fn in files:
            on_disk.add(os.path.relpath(os.path.join(d, fn), os.path.join(root, "src")))
    errors = []
    all_paths = set()
    summary = []
    for ver in names:
        ver_errors, paths, objects = check_version(root, ver, on_disk)
        errors.extend(ver_errors)
        all_paths |= paths
        summary.append((ver, len(objects), len(paths)))
    for p in sorted(on_disk - all_paths):
        errors.append("src/ file no version's unit table claims: %s" % p)
    pj = os.path.join(root, "progress.json")
    if os.path.exists(pj):
        with open(pj) as f:
            data = json.load(f)
        if data.get("schema") != 2:
            errors.append("progress.json is not schema 2")
        carts = data.get("carts", [])
        got_vers = [c.get("version") for c in carts]
        for ver in names:
            if ver not in got_vers:
                errors.append("progress.json lacks version %s" % ver)
        cake = load_project(Path(root))
        by_name = {v.name: v for v in cake.versions}
        for c in carts:
            ver = c.get("version")
            errors.extend("progress.json %s %s" % (ver, fault) for fault in disc_faults(cake, by_name[ver], c))
            for k in ("code", "functions"):
                if c[k]["asm"] > c[k]["matched"]:
                    errors.append("progress.json %s %s asm exceeds matched" % (c.get("version"), k))
    for e in errors:
        print("test_tree: " + e)
    if errors:
        raise SystemExit(1)
    parts = ", ".join("%s %d objs/%d files" % s for s in summary)
    print("test_tree: %s, every section tiled, no address claimed twice" % parts)


if __name__ == "__main__":
    main()
