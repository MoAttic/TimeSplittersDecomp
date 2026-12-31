"""Judge what the build gives back and write it for `cakeunbake report`.

    python3 -I tools/judge.py ROOT [VERSION ...]

It writes build/<v>/functions.tsv and build/<v>/data-exact.json from the unit table, the symbol table and the
sources. It reads no dump: `make report` runs it after `make check-all`, which proves the bytes of each program.

A function stands when its unit is hand-written assembly in the original (.s, .S, .vsm, .dsm), when its C is
written, or when its object holds no assembly stub and no fallback. A function of FAKEMATCHES stands as fuzzy. The
framework grades the rest of the source: it turns a function that is not clean fuzzy, and `[guard] hand_written`
names the hand-written routines that keep their inline assembly.

The data of an object stands when its file is hand-written assembly, or when it is C with every function standing,
no object of it includes dump data and none is on the fallback list.
"""
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from project import load, read_rows, unit_kind, unit_rows, versions  # noqa: E402
from symbols import read_symbols  # noqa: E402

HAND = (".s", ".S", ".vsm", ".dsm")
CODE = {".text", ".vutext"}
DATA = {".data", ".rodata", ".lit4", ".sdata"}
# Functions that give the bytes of the program only through a construct nobody would write, by unit and name. Each
# counts as fuzzy. The comment in the source names the construct. An entry goes when a natural form is found.
FAKEMATCHES = frozenset({
    ("bg/bg.c", "bgTileLoadLevel"),  # a last value of a counter nobody reads again
    ("boss/boss.c", "bossMainLoop"),  # a test of a local that is never set, around the tick
    ("boss/boss.c", "gsMain"),  # a frame length nobody reads
    ("enemy/enemy.c", "enemyPatrol"),  # a last test that sets a local nobody reads again
    ("fx/decal.c", "decalClipToPoly"),  # a test that sets a local nobody reads again
    ("joy/joy.c", "joySetCentreZone"),  # a last test that sets a parameter nobody reads again
    ("lib/sce/sdr_main.c", "sceSdRemote"),  # an unused local that only sets the size of the frame
    ("pad/pad.c", "padSetRoomNums"),  # a test that sets a local nobody reads again
    ("sound/sound.c", "soundCalcVol"),  # a clamp of a local nobody reads again
})


def dump_data_paths(units_path):
    """The paths of a unit table whose every piece is data. Such a path needs no source file: its object is the
    assembly split.py writes from the dump, linked as it is."""
    kinds = {}
    for r in read_rows(units_path):
        kinds.setdefault(r["path"], set()).add(unit_kind(r["region"]))
    return {p for p, k in kinds.items() if k == {"data"}}


def dump_data_unit(root, path, data_paths):
    """True when path has no source file and is a dump data unit. A path without a file that holds code is an
    error, never a unit to skip."""
    if os.path.exists(os.path.join(root, "src", path)):
        return False
    if path not in data_paths:
        raise SystemExit("src/%s is missing and the unit table gives the path code or no bytes" % path)
    return True


def load_fallback(root, version):
    path = os.path.join(root, "versions", version, "asm_fallback.txt")
    out = set()
    if os.path.isfile(path):
        with open(path) as f:
            for line in f:
                s = line.split("#", 1)[0].strip()
                if s:
                    out.add(s)
    return out


SELECTOR = r"(?:VERSION_\w+|OBJECT_\d+)"


def _eval_source_expr(expr, macros):
    """Evaluate version and object conditions. Leave unrelated directives to the compiler."""
    cleaned = re.sub(r"/\*.*?\*/|//.*$", "", expr).strip()
    if not cleaned:
        return None
    toks = []
    pos = 0
    while pos < len(cleaned):
        if cleaned[pos].isspace():
            pos += 1
            continue
        if cleaned.startswith("&&", pos) or cleaned.startswith("||", pos):
            toks.append(cleaned[pos:pos + 2])
            pos += 2
            continue
        if cleaned[pos] in "!()":
            toks.append(cleaned[pos])
            pos += 1
            continue
        m = re.match(rf"defined\s*\(\s*({SELECTOR})\s*\)|defined\s+({SELECTOR})\b|({SELECTOR})\b", cleaned[pos:])
        if m:
            name = m.group(1) or m.group(2) or m.group(3)
            toks.append(name in macros)
            pos += m.end()
            continue
        return None
    if not toks:
        return None
    idx = [0]

    def parse_or():
        val = parse_and()
        while idx[0] < len(toks) and toks[idx[0]] == "||":
            idx[0] += 1
            rhs = parse_and()
            val = val or rhs
        return val

    def parse_and():
        val = parse_unary()
        while idx[0] < len(toks) and toks[idx[0]] == "&&":
            idx[0] += 1
            rhs = parse_unary()
            val = val and rhs
        return val

    def parse_unary():
        if idx[0] >= len(toks):
            raise ValueError("unexpected end")
        t = toks[idx[0]]
        if t == "!":
            idx[0] += 1
            return not parse_unary()
        if t == "(":
            idx[0] += 1
            val = parse_or()
            if idx[0] >= len(toks) or toks[idx[0]] != ")":
                raise ValueError("missing )")
            idx[0] += 1
            return val
        if isinstance(t, bool):
            idx[0] += 1
            return t
        raise ValueError("unexpected token")

    try:
        res = parse_or()
    except ValueError:
        return None
    return res if idx[0] == len(toks) else None


def active_source(text, version, ordinal):
    """Keep active VERSION_* and OBJECT_N lines at their original source positions."""
    macro = "VERSION_" + re.sub(r"[^A-Z0-9]", "_", version.upper())
    macros = {macro, "OBJECT_%d" % ordinal}
    out = text.split("\n")
    stack = []  # list of [is_selector, parent_active, branch_active, seen_true]
    for i, line in enumerate(out):
        out[i] = ""
        s = line.strip()
        m_ifdef = re.match(rf"^#\s*if(n)?def\s+({SELECTOR})\b", s)
        m_if = re.match(r"^#\s*if\b(.*)$", s)
        m_elif = re.match(r"^#\s*elif\b(.*)$", s)
        if m_ifdef:
            cond = m_ifdef.group(2) in macros
            if m_ifdef.group(1):
                cond = not cond
            parent = stack[-1][2] if stack else True
            stack.append([True, parent, parent and cond, cond])
            continue
        if m_if:
            cond = _eval_source_expr(m_if.group(1), macros)
            parent = stack[-1][2] if stack else True
            if cond is not None:
                stack.append([True, parent, parent and cond, cond])
                continue
            stack.append([False, parent, parent, True])
            if parent:
                out[i] = line
            continue
        if re.match(r"^#\s*if(n?def)?\b", s):
            parent = stack[-1][2] if stack else True
            stack.append([False, parent, parent, True])
            if parent:
                out[i] = line
            continue
        if re.match(r"^#\s*else\b", s) and stack:
            if stack[-1][0]:
                _, parent, _cur, seen = stack[-1]
                stack[-1][2] = parent and (not seen)
                stack[-1][3] = True
                continue
            if stack[-1][2]:
                out[i] = line
            continue
        if m_elif and stack and stack[-1][0]:
            raw = _eval_source_expr(m_elif.group(1), macros)
            if raw is not None:
                _, parent, _cur, seen = stack[-1]
                cond = raw and (not seen)
                stack[-1][2] = parent and cond
                stack[-1][3] = seen or raw
                continue
        if re.match(r"^#\s*endif\b", s) and stack:
            is_ver, _parent, cur, _seen = stack.pop()
            if is_ver:
                continue
            if cur:
                out[i] = line
            continue
        if not stack or stack[-1][2]:
            out[i] = line
    return "\n".join(out)


NON_CODE = re.compile(r"""//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'""", re.S)


DATA_INCLUDE = re.compile(r'^\s*#\s*include\s*["<]asm/data/', re.M)


def blank_non_code(text):
    """text with each comment and literal turned to spaces, so every offset and line stays where it was."""
    return NON_CODE.sub(lambda m: re.sub(r"[^\n]", " ", m[0]), text)


def definition_of(name):
    """The pattern of the definition of name. It starts at the declaration so a call inside a condition cannot
    match."""
    return re.compile(r"^[ \t]*(?!(?:else|return)\b)[A-Za-z_][\w\s*]*[\s*]%s\s*\([^;{]*\)\s*{" % re.escape(name),
                      re.M)


def states(root, version):
    """The rows of functions.tsv of one version and the address spans of its exact data."""
    units = unit_rows(os.path.join(root, "versions", version, "units.tsv"))
    _, funcs = read_symbols(os.path.join(root, "versions", version, "symbols.tsv"))
    fallback = load_fallback(root, version)
    data_paths = dump_data_paths(os.path.join(root, "versions", version, "units.tsv"))
    cache = {}

    def stub(p, o):
        if (p, o) not in cache:
            with open(os.path.join(root, "src", p)) as f:
                cache[p, o] = active_source(f.read(), version, o)
        return cache[p, o]

    def is_fb(p, o):
        return p in fallback or ("%s.%d" % (p, o)) in fallback

    def source_of(p, o):
        """The stripped source of a C object, or None for hand-written assembly, dump data and fallback."""
        if p.endswith(HAND) or is_fb(p, o) or dump_data_unit(root, p, data_paths):
            return None
        return blank_non_code(stub(p, o))

    rows, declared, open_paths = [], set(), set()
    for name, address, size, label in funcs:
        owner = next(((p, o) for p, o, sec, a, b in units if sec in CODE and a <= address < b), None)
        if owner is None:
            raise SystemExit("judge (%s): %s lies in no code unit" % (version, label))
        p, o = owner
        source = source_of(p, o)
        written = source is not None and definition_of(name).search(source) is not None
        whole = source is not None and ".include" not in stub(p, o)
        state = "exact" if p.endswith(HAND) or written or whole else "unmatched"
        if state == "exact" and (p, name) in FAKEMATCHES:
            declared.add((p, name))
            state = "fuzzy"
        if state == "unmatched":
            open_paths.add(p)
        path = "src/" + p if written or whole else ""
        score = "0.0" if state == "unmatched" else "1.0"
        rows.append((name, "0x%08x" % address, str(size), p, state, score, path))
    stale = {(p, n) for p, n in FAKEMATCHES if any(p == unit for unit, *_ in units)} - declared
    if stale:
        raise SystemExit("judge: a declared fakematch names no function: %s" % sorted(stale))
    blocked = set(open_paths)
    for p, o, *_ in units:
        if p.endswith(".c") and not dump_data_unit(root, p, data_paths):
            if is_fb(p, o) or DATA_INCLUDE.search(stub(p, o)):
                blocked.add(p)
    data = sorted([a, b] for p, o, sec, a, b in units
                  if sec in DATA and (p.endswith(HAND) or (p.endswith(".c") and p not in blocked
                                                           and not dump_data_unit(root, p, data_paths))))
    return rows, data


def judge(root, version):
    rows, data = states(root, version)
    build = os.path.join(root, "build", version)
    # @PersistentWrite: the build folder holds what cakeunbake report and phase read
    os.makedirs(build, exist_ok=True)
    # @PersistentWrite: functions.tsv is read by cakeunbake after this run
    with open(os.path.join(build, "functions.tsv"), "w") as f:
        f.write("name\taddress\tsize\tunit\tstate\tscore\tsource\n")
        f.writelines("\t".join(row) + "\n" for row in rows)
    # @PersistentWrite: data-exact.json is read by cakeunbake report after this run
    with open(os.path.join(build, "data-exact.json"), "w") as f:
        json.dump(data, f)
        f.write("\n")
    count = {state: sum(1 for row in rows if row[4] == state) for state in ("exact", "fuzzy", "unmatched")}
    print("judge (%s): %d functions, %s, %d exact data spans" % (
        version, len(rows), ", ".join("%s %d" % item for item in count.items()), len(data)))


def main():
    root = os.path.abspath(sys.argv[1])
    for version in sys.argv[2:] or list(versions(load(root))):
        judge(root, version)


if __name__ == "__main__":
    main()
