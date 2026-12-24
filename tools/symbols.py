"""Share linker labels between object assembly, function includes and the progress map.

The labels come from versions/<v>/symbols.tsv: name, address, size, kind and unit as cakeunbake keeps them, and
the binding (global or local) this tree adds.
"""
import bisect
import collections
import os
import re
import sys
from typing import NamedTuple

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from project import read_rows  # noqa: E402


class Function(NamedTuple):
    name: str
    address: int
    size: int
    label: str


FUNCTION_STATIC = re.compile(r"\.\d+$")
REGISTER = re.compile(r"(?:zero|at|gp|sp|fp|ra|v[01]|a[0-3]|t\d|s[0-8]|k[01]|f\d+)$")


def source_names(path, units):
    """The name the C of each object gives a symbol whose linker label differs from it.

    A static name used by two units gets an address in its label, and the compiler numbers a function static. Neither
    exists in the source, so an object that includes its own data reads the plain name. The table is keyed by the
    object, then by the label, and holds the plain name and its binding. A plain name that two symbols of one object
    share, that a function static would take from another unit, or that the compiler reads as a register, keeps its
    label.
    """
    rows = [(r["name"], int(r["address"], 16), r["binding"]) for r in read_rows(path)]
    count = collections.Counter(name for name, _addr, _binding in rows)
    pieces = sorted((a, b, key) for key, pcs in units.items() for _sec, a, b in pcs)
    starts = [a for a, _b, _key in pieces]
    owned = collections.defaultdict(list)
    for name, addr, binding in rows:
        i = bisect.bisect_right(starts, addr) - 1
        if i >= 0 and addr < pieces[i][1]:
            owned[pieces[i][2]].append((name, addr, binding))
    out = {}
    for key, symbols in owned.items():
        plain = collections.Counter(FUNCTION_STATIC.sub("", name) for name, _addr, _binding in symbols)
        names = {}
        for name, addr, binding in symbols:
            source = FUNCTION_STATIC.sub("", name)
            if REGISTER.match(source) or plain[source] > 1 or (source != name and (binding != "local" or count[source])):
                continue
            if count[name] > 1:
                names["%s__%08x" % (name, addr)] = (source, binding)
            elif source != name:
                names[name] = (source, binding)
        out[key] = names
    return out


def read_symbols(path):
    ident = re.compile(r"^[A-Za-z_][A-Za-z0-9_.$]*$")
    syms = [(r["name"], int(r["address"], 16), r["kind"], int(r["size"]), r["binding"]) for r in read_rows(path)]
    count = collections.Counter(sym[0] for sym in syms)
    out = collections.defaultdict(list)
    functions = []
    for name, addr, kind, size, binding in syms:
        label = name
        if not ident.match(name):
            label = "sym__%08x" % addr
        elif count[name] > 1:
            label = "%s__%08x" % (name, addr)
        if kind == "func":
            functions.append(Function(name, addr, size, label))
            priority = 0 if binding == "global" else 1
        else:
            priority = 2
        out[addr].append((priority, label))
    labels = {a: [n for _k, n in sorted(v)] for a, v in out.items()}
    return labels, sorted(functions, key=lambda fn: fn.address)
