"""The project file and the maps of the tree, in the columns cakeunbake reads.

cakeunbake.toml names every version: its dump, its program inside the disc and its SHA-256 of record. The tools
here read the facts cakeunbake does not keep (the size, country, release and description of each version) from
the same file. versions/<v>/units.tsv and versions/<v>/symbols.tsv are the framework's map with the columns this
tree adds: the object ordinal and binary name of each unit, and the binding of each symbol.
"""
import collections
import os
import tomllib

FILE_NAME = "cakeunbake.toml"
CODE_REGIONS = (".text", ".vutext")


def load(root):
    with open(os.path.join(root, FILE_NAME), "rb") as f:
        return tomllib.load(f)


def versions(project):
    """Every version of the project by name, in the order of the file."""
    return collections.OrderedDict((v["name"], v) for v in project["version"])


def sdk_units(project):
    """The units the earlier SDK compiler builds. Only a Sony library unit may stand in the list, and libscf.c may not:
    its plain functions match the compiler of the game alone."""
    units = project["toolchain"]["sdk"]["units"]
    for unit in units:
        if not unit.startswith("lib/sce/") or unit == "lib/sce/libscf.c":
            raise SystemExit("%s: toolchain.sdk.units may not name %s" % (FILE_NAME, unit))
    if len(set(units)) != len(units):
        raise SystemExit("%s: toolchain.sdk.units names a unit twice" % FILE_NAME)
    return units


def assembler_units(project):
    """The units the assembler of the compiler release builds. The earlier SDK compiler has an assembler of its own, so
    none of its units may stand in the list."""
    units = project["toolchain"]["assembler"]["units"]
    for unit in units:
        if unit in project["toolchain"]["sdk"]["units"]:
            raise SystemExit("%s: toolchain.assembler.units may not name %s" % (FILE_NAME, unit))
    if len(set(units)) != len(units):
        raise SystemExit("%s: toolchain.assembler.units names a unit twice" % FILE_NAME)
    return units


def dump(root, project, version):
    return os.path.join(root, versions(project)[version]["dump"])


def read_rows(path):
    with open(path) as f:
        head = f.readline().rstrip("\n").split("\t")
        return [dict(zip(head, line.rstrip("\n").split("\t"))) for line in f if line.strip()]


def unit_rows(path):
    """(path, object, region, start, end) for every unit that holds bytes, in the order of the table."""
    return [
        (r["path"], int(r["object"]), r["region"], int(r["start"], 16), int(r["end"], 16))
        for r in read_rows(path)
        if r["region"] != "-"
    ]


def unit_kind(region):
    if region == "-":
        return "none"
    return "code" if region in CODE_REGIONS else "data"
