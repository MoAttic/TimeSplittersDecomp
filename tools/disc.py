"""Split the packs and music of a disc and write the tracked `versions/<v>/disc.tsv`.

    python3 -I tools/disc.py ROOT [VERSION ...]

CakeUnbake names every byte of the disc that the game does not: the volume, the programs, filler, slack and the tail.
This names the bytes of each P4CK pack in `build/<v>/disc-splits.json`: each stored file is a blob of its kind, and
the header, the directory and the zero gaps are the pack format itself. src/file/file.c holds the layout of a pack.
Each music stream is a blob of its own.
`versions/<v>/modules.tsv` holds the functions of each IOP module, which the functions bar counts as unmatched.
A module has no symbol for most of its functions, so a function is one `jr $ra` of its code that is not the stub of
an import table. A machine without the disc reads the tracked `disc.tsv` and `modules.tsv`.
"""
import json
import struct
import sys
from pathlib import Path

from cakeunbake import tsv
from cakeunbake.binary.iso9660 import FILE, Iso9660
from cakeunbake.phase1 import disc, disccart, discpart
from cakeunbake.phase1.report import Measured
from cakeunbake.project import load as load_project
from cakeunbake_ps2 import plugin as ps2

MAGIC = b"P4CK"
HEADER = struct.Struct("<4sII")
ENTRY = struct.Struct("<48sIII")
ARCHIVE = discpart.ARCHIVE
# The kind of the files of each folder of the packs. A folder that is not here stops the run.
KINDS = {
    "textures": "textures",
    "ob": "models",
    "front": "models",
    "bg": "levels",
    "anim": "animations",
    "sfx": "sounds",
    "game": "records",
    "pad": "records",
    "mcard": "records",
    "mapmaker": "records",
    "propsetup": "records",
}
MODULES = "modules.tsv"
MODULE_COLUMNS = ("path", "sha256", "functions")
IOP = "r3000"
JR_RA = 0x03E00008
# An import table is this word, a link, a version and a name of 8 bytes, then one stub of `jr $ra` and
# `li $zero, number` for each function, and two zero words.
IMPORT_MAGIC = 0x41E00000
IMPORT_HEAD = 5
LOAD_ZERO = 0x2400


def stored_files(data, where):
    """The kind of each stored file of a pack by its (start, size). Two names of one file share its bytes."""
    _magic, directory, length = HEADER.unpack_from(data)
    if directory + length > len(data) or length % ENTRY.size:
        raise SystemExit("disc: %s: the directory does not fit the pack" % where)
    files = {}
    for raw_name, start, size, packed in ENTRY.iter_unpack(data[directory:directory + length]):
        name = raw_name.split(b"\0")[0].decode("latin-1").lower()
        stored = packed or size
        if not stored:
            continue
        kind = KINDS.get(name.split("/")[0])
        if kind is None:
            raise SystemExit("disc: %s: %s is in a folder of no kind" % (where, name))
        if files.setdefault((start, stored), kind) != kind:
            raise SystemExit("disc: %s: %s shares its bytes with a file of another kind" % (where, name))
    return files


def pack_parts(data, where):
    """The parts that tile one pack, as disc-splits.json lists them."""
    _magic, directory, length = HEADER.unpack_from(data)
    files = stored_files(data, where)
    spans = sorted([(0, HEADER.size, ARCHIVE), (directory, length, ARCHIVE),
                    *((start, size, kind) for (start, size), kind in files.items())])
    parts = []
    at = 0
    for start, size, kind in [*spans, (len(data), 0, ARCHIVE)]:
        if start < at:
            raise SystemExit("disc: %s: two parts of the pack overlap at byte %d" % (where, start))
        if start > at:
            if any(data[at:start]):
                raise SystemExit("disc: %s: the gap at byte %d is not zero" % (where, at))
            parts.append({"start": at, "size": start - at, "kind": ARCHIVE})
        if size:
            parts.append({"start": start, "size": size, "kind": kind})
        at = start + size
    if at != len(data):
        raise SystemExit("disc: %s: a part leaves the pack" % where)
    return parts


def file_parts(path, data):
    """The parts of one file of the disc, or None for a file that is neither a pack nor a music stream."""
    if data.startswith(MAGIC):
        return pack_parts(data, path)
    if path.startswith("MUSIC/") and path.endswith(".MSC"):
        return [{"start": 0, "size": len(data), "kind": "music"}]
    return None


def splits(volume):
    """The parts of every pack and music stream of a volume, by the path CakeUnbake gives the file."""
    out = {}
    for span in Iso9660(volume).spans():
        if span.kind != FILE:
            continue
        parts = file_parts(span.path, volume[span.start:span.start + span.size])
        if parts is not None:
            out[span.path] = parts
    return out


def function_count(code, where):
    """The functions of one code region of an IOP module: its `jr $ra` words less its import stubs."""
    if len(code) % 4:
        raise SystemExit("disc: %s: the code is not made of words" % where)
    words = struct.unpack("<%dI" % (len(code) // 4), code)
    stubs = 0
    for start, word in enumerate(words):
        if word != IMPORT_MAGIC:
            continue
        at = start + IMPORT_HEAD
        while at + 1 < len(words) and words[at] == JR_RA and words[at + 1] >> 16 == LOAD_ZERO:
            stubs += 1
            at += 2
        if words[at:at + 2] != (0, 0):
            raise SystemExit("disc: %s: the import table at byte %d has no end" % (where, start * 4))
    return words.count(JR_RA) - stubs


def module_rows(programs):
    """The row of modules.tsv of each program after the boot program. Each one is an IOP module."""
    rows = []
    for program in programs[1:]:
        if program.processor != IOP:
            raise SystemExit("disc: %s is no IOP module, so its functions have no count" % program.name)
        count = sum(function_count(program.data[r.offset:r.offset + r.size], program.name)
                    for r in program.code_regions())
        rows.append((program.name, disc.digest(program.data), count))
    return rows


def write_modules(project, name, programs):
    """Write the tracked modules.tsv of one version from the programs of its disc."""
    # @PersistentWrite: modules.tsv is committed and read by the report on a machine with no disc
    tsv.write(project.version_dir(name) / MODULES, MODULE_COLUMNS, module_rows(programs))


def count_modules(project, name, cart):
    """The cart with the functions of its IOP modules in the functions total. modules.tsv names exactly the
    programs of the disc after the boot program."""
    path = project.version_dir(name) / MODULES
    if tsv.columns(path) != list(MODULE_COLUMNS):
        raise SystemExit("disc: %s is not a table of %s" % (path, ", ".join(MODULE_COLUMNS)))
    rows = tsv.read(path)
    held = sorted((row["path"], row["sha256"]) for row in rows)
    if held != sorted((p["path"], p["sha256"]) for p in cart["programs"][1:]):
        raise SystemExit("disc: %s does not list the modules of disc.tsv" % path)
    functions = cart["functions"]
    total = functions["total"] + sum(int(row["functions"]) for row in rows)
    return {**cart, "functions": {**functions, "total": total}}


def version_of(project, name):
    found = next((v for v in project.versions if v.name == name), None)
    if found is None:
        raise SystemExit("disc: unknown version %s in cakeunbake.toml" % name)
    return found


def image_of(project, version):
    return project.root / version.fact(disc.DISC)


def write_splits(project, version, volume):
    """Write build/<v>/disc-splits.json, which the partition of the disc reads."""
    packs = splits(volume)
    path = project.build / version.name / "disc-splits.json"
    # @PersistentWrite: the build folder holds the pack splits that the partition reads
    path.parent.mkdir(parents=True, exist_ok=True)
    # @PersistentWrite: disc-splits.json is read by the report after this run
    path.write_text(json.dumps(packs, indent=1) + "\n", encoding="utf-8")
    return packs


def emit(project, name):
    """The pack splits and the tracked disc.tsv and modules.tsv of one version, from its disc image."""
    version = version_of(project, name)
    image = image_of(project, version)
    if not image.is_file():
        raise SystemExit("disc: %s is not there: run tools/setup.py %s on your own disc" % (image, name))
    raw = disc.read_raw(image)
    volume = disc.volume_of(raw)
    packs = write_splits(project, version, volume)
    programs = ps2.programs(volume, version)
    write_modules(project, name, programs)
    rows =discpart.partition(raw, discpart.Inputs(project.disc, programs, packs, []))
    disc.check(rows, version.fact("disc_hash"))
    disc.write(project.version_dir(name) / disccart.TABLE, rows)
    print("disc (%s): %d rows, %d bytes" % (name, len(rows), rows[0].size))


def whole_disc(project, name, boot, cart):
    """The cart of the whole disc from the cart of the boot program, whose bytes are boot. A machine with the disc
    writes disc.tsv and modules.tsv again, and one without reads the tracked files. A project with no [disc] table
    tracks no disc."""
    if project.disc is None:
        return cart
    version = version_of(project, name)
    image = image_of(project, version)
    if image.is_file():
        volume = disc.volume_of(disc.read_raw(image))
        write_splits(project, version, volume)
        write_modules(project, name, ps2.programs(volume, version))
    program = ps2.unpack(boot, version)
    measured = Measured(cart=cart, functions=[], blobs=[], spans={}, data_spans=[], unit_functions=[],
                        unit_paths=[], image_size=len(boot))
    return count_modules(project, name, disccart.track(project, ps2, version, program, measured).cart)


def main():
    project = load_project(Path(sys.argv[1]).resolve())
    for name in sys.argv[2:] or [v.name for v in project.versions]:
        emit(project, name)


if __name__ == "__main__":
    main()
