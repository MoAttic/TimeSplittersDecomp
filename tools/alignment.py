"""Prove which holes between the functions of .text are alignment fill, from the committed maps alone.

    python3 -I tools/alignment.py ROOT [VERSION ...]

A hole runs from the end of one function to the start of the next. It is proven fill when it is shorter than the
alignment of that next start: 8 inside one object, and the alignment of the address where another object begins.
The bytes after the last function have no next start, so they are never proven. This reads versions/<v>/units.tsv
and versions/<v>/symbols.tsv only. That the bytes are zero is for code that has the dump to check.
"""
import bisect
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from project import load, unit_rows, versions  # noqa: E402
from symbols import read_symbols  # noqa: E402

FUNCTION_ALIGNMENT = 8


def proven_fill(units, functions):
    """(start, end) of every proven hole. units holds (path, object, region, start, end) and functions holds
    (name, address, size, label)."""
    text = sorted((start, end) for _path, _object, region, start, end in units if region == ".text")
    starts = [start for start, _end in text]
    out = []
    covered, owner = None, None
    for _name, address, size, _label in sorted(functions, key=lambda fn: fn[1]):
        unit = bisect.bisect_right(starts, address) - 1
        if unit < 0 or address >= text[unit][1]:
            raise SystemExit("alignment: the function at 0x%08x lies in no .text unit" % address)
        if covered is None:
            covered, owner = text[0][0], unit
        hole = address - covered
        # The lowest set bit of an address is its alignment.
        alignment = FUNCTION_ALIGNMENT if unit == owner else address & -address
        if 0 < hole < alignment:
            out.append((covered, address))
        covered, owner = max(covered, address + size), unit
    return out


def version_fill(root, version):
    folder = os.path.join(root, "versions", version)
    _labels, functions = read_symbols(os.path.join(folder, "symbols.tsv"))
    return proven_fill(unit_rows(os.path.join(folder, "units.tsv")), functions)


def main():
    root = os.path.abspath(sys.argv[1])
    for version in sys.argv[2:] or versions(load(root)):
        holes = version_fill(root, version)
        print("alignment (%s): %d bytes of proven fill in %d holes"
              % (version, sum(end - start for start, end in holes), len(holes)))


if __name__ == "__main__":
    main()
