"""Share linker labels between object assembly, function includes and the progress map.

The labels come from versions/<v>/symbols.tsv: name, address, size, kind and unit as cakeunbake keeps them, and
the binding (global or local) this tree adds.
"""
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
