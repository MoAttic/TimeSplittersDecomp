"""Write progress.json, the README block and, under docs/Artifacts, report-<v>.json, the overview svg and map json.

    python3 -I tools/report.py ROOT [VERSION ...]

Every figure is measured from each dump's program and unit table. A unit counts as matched when its source
stands as hand-written assembly in the original (.s, .S, .vsm, .dsm); a unit whose C has been written counts
when the build gives its bytes back for that version. Nothing here is guessed.

C that holds inline assembly counts as fuzzy, not exact: asm or __asm__, register pins included, or a macro
or inline function that reaches either. The hardware macros of include/eesync.h are one exception. The other is a
routine of HAND_WRITTEN, which counts as exact while its body holds a comment that starts "Hand-written assembly:"
and says why.

Data counts as exact by object: the data of a C file counts once no function of it is unmatched, even when one is
fuzzy, unless an object of it includes dump data or stands on the fallback list. The data of an object that holds no
inline assembly and includes dump data counts as fuzzy data.

It also writes build/<v>/functions.tsv, each function as exact, fuzzy or unmatched in the columns cakeunbake
reads, so `cakeunbake phase` measures Phase 1 and Phase 4 from this build.

Every byte of the program is code, data, blobs or container. The VU microcode of .vutext is code. The container holds the
ELF and program headers, every byte outside code and data (section table, symbol, string, debug and overlay tables and the
zero fill between sections, each read by a decoder of cakeunbake) and the proven alignment fill between the functions of
.text (tools/alignment.py, zero in the dump), which leaves the code. No byte of the program is a blob.

progress.json and the README then count the whole disc: tools/disc.py grows the cart of the program with the other
programs, the blobs and the container of versions/<v>/disc.tsv. The map, the overview and report-<v>.json stay those of
the program.

report-<v>.json is the objdiff report.proto report of the same walk, one unit per source object. Its matched
figures count exact bytes and functions, and fuzzy_match_percent counts exact and fuzzy code together.
"""
import collections
import json
import os
import re
import sys
from pathlib import Path

from cakeunbake.binary.elf import Elf
from cakeunbake.guard.hardware import hardware_defines
from cakeunbake.guard.lint import hardware_asm
from cakeunbake.phase1.padding import ImagePadding, Padding, container_bucket
from cakeunbake.phase1.report import readme_block_from_carts, update_readme
from cakeunbake.project import load as load_project
from cakeunbake_ps2.blobs import decode as decode_blobs

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from alignment import version_fill  # noqa: E402
from disc import whole_disc  # noqa: E402
from project import dump, load, read_rows, unit_kind, unit_rows, versions  # noqa: E402
from symbols import read_symbols  # noqa: E402

HAND = (".s", ".S", ".vsm", ".dsm")
CODE = {".text", ".vutext"}
DATA = {".data", ".rodata", ".lit4", ".sdata"}
# A function that uses a macro of this header counts as C. Each holds one instruction of `guard.hardware_asm`, read by
# the rule of cakeunbake.
HARDWARE_HEADER = os.path.join("include", "eesync.h")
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
# Routines proven to be hand-written assembly, by unit and name. Each counts as exact, and only while its body holds
# the evidence comment: a fixed register ABI, a trapping addi loop or an instruction only the hardware has.
HAND_WRITTEN = frozenset({
    ("lib/sce/libvu0.c", "sceVu0MulMatrix"),
    ("lib/sce/libvu0.c", "sceVu0TransposeMatrix"),
    ("lib/sce/libvu0.c", "sceVu0InversMatrix"),
    ("lib/sce/libvu0.c", "sceVu0DivVector"),
    ("lib/sce/libvu0.c", "sceVu0DivVectorXYZ"),
    ("lib/sce/libvu0.c", "sceVu0InterVector"),
    ("lib/sce/libvu0.c", "sceVu0ScaleVector"),
    ("lib/sce/libvu0.c", "sceVu0TransMatrix"),
    ("lib/sce/libvu0.c", "sceVu0CopyVector"),
    ("lib/sce/libvu0.c", "sceVu0CopyMatrix"),
    ("lib/sce/libvu0.c", "_sceVu0ecossin"),
    ("lib/sce/libvu0.c", "sceVu0RotMatrixZ"),
    ("lib/sce/libvu0.c", "sceVu0RotMatrixX"),
    ("lib/sce/libvu0.c", "sceVu0RotMatrixY"),
    ("lib/sce/libvu0.c", "sceVu0ClampVector"),
    ("lib/sce/libvu0.c", "sceVu0RotTransPersN"),
    ("lib/sce/libvu0.c", "sceVu0InterVectorXYZ"),
    ("lib/sce/libvu0.c", "sceVu0ScaleVectorXYZ"),
    ("lib/sce/libvu0.c", "sceVu0ClipAll"),
    ("lib/sce/libvu0.c", "sceVpu0Reset"),
    ("fx/roomlight.c", "vtxlistcolour"),
    ("lib/sce/graphdev.c", "sceGsResetPath"),
    ("lib/sce/sifcmd.c", "sceSifWriteBackDCache"),
    ("lib/sce/thread.c", "iWakeupThread"),
    ("util/rnd.c", "newrnd2"),
    ("util/rtc.c", "getOsdConfigParam2"),
})
EVIDENCE = re.compile(r"(?://|/\*)\s*Hand-written assembly:\s*(?!\*/)\S")
COMMENT = re.compile(r"//[^\n]*|/\*.*?\*/", re.S)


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


def require_container(version, spans, outside):
    """The decoded bytes outside code and data, which must be every such byte of the image past the headers."""
    done = sum(s.end - s.start for s in spans)
    if done != outside:
        raise SystemExit("report (%s): the decoders cover %d of %d bytes outside code and data" % (version, done, outside))
    return done


def text_fill(version, holes, units, elf):
    """The proven fill holes of .text as the bytes each object loses, and their spans by file offset. Every hole must
    lie in .text units and be zero in the dump."""
    text = elf.section(".text")
    by_object = collections.Counter()
    spans = []
    for start, end in holes:
        inside = 0
        for p, o, sec, a, b in units:
            if sec == ".text" and max(a, start) < min(b, end):
                by_object[p, o] += min(b, end) - max(a, start)
                inside += min(b, end) - max(a, start)
        offset = start - text.addr + text.offset
        if inside != end - start or any(elf.data[offset:offset + end - start]):
            raise SystemExit("report (%s): the fill at 0x%08x is not zero bytes of .text units" % (version, start))
        spans.append((offset, offset + end - start))
    return by_object, spans


OBJDIFF_PERCENT = {"exact": 100.0, "fuzzy": 99.99, "unmatched": 0.0}


def objdiff_percent(part, total):
    """objdiff reads an empty measure as complete."""
    return round(100.0 * part / total, 4) if total else 100.0


def objdiff_measures(n):
    """The counts as report.proto Measures. proto JSON writes its 64 bit integers as strings."""
    out = {"fuzzy_match_percent": objdiff_percent(n["reach_code"], n["total_code"])}
    for kind in ("code", "data"):
        total = n["total_" + kind]
        for key in ("total", "matched", "complete"):
            out["%s_%s" % (key, kind)] = str(n["%s_%s" % (key, kind)])
        for key in ("matched", "complete"):
            out["%s_%s_percent" % (key, kind)] = objdiff_percent(n["%s_%s" % (key, kind)], total)
    out["total_functions"] = n["total_functions"]
    out["matched_functions"] = n["matched_functions"]
    out["matched_functions_percent"] = objdiff_percent(n["matched_functions"], n["total_functions"])
    out["total_units"] = n["total_units"]
    out["complete_units"] = n["complete_units"]
    return out


def objdiff_unit(root, key, pieces, functions, done, exact_data, fill):
    """The report.proto ReportUnit of one source object and its counts. functions holds (label, address, size,
    state), where state is exact, fuzzy or unmatched.
    fill is the proven alignment fill of the object, which is container and no code."""
    path = key[0]
    code = sum(size for sec, size in pieces if sec in CODE) - fill
    data = sum(size for sec, size in pieces if sec in DATA)
    fuzzy = sum(size for _label, _address, size, state in functions if state == "fuzzy")
    matched_code = code if done else sum(size for _l, _a, size, state in functions if state == "exact")
    n = collections.Counter(
        total_code=code, reach_code=matched_code + fuzzy, matched_code=matched_code, total_data=data,
        matched_data=data if exact_data else 0, total_functions=len(functions),
        matched_functions=sum(1 for *_, state in functions if state == "exact"), total_units=1)
    source = "src/" + path if os.path.exists(os.path.join(root, "src", path)) else None
    complete = source is not None and all(n["matched_" + k] == n["total_" + k]
                                          for k in ("code", "data", "functions"))
    if complete:
        n.update(complete_code=code, complete_data=data, complete_units=1)
    metadata = {"complete": complete,
                "progress_categories": ["sdk" if path.startswith(("lib/", "sdk/")) else "game"]}
    if source:
        metadata["source_path"] = source
    items = [{"name": label, "size": str(size), "fuzzy_match_percent": OBJDIFF_PERCENT[state],
              "metadata": {"virtual_address": str(address)}} for label, address, size, state in functions]
    return {"name": "%s.%d" % key, "measures": objdiff_measures(n), "functions": items, "metadata": metadata}, n


def require_unit_sums(cart, n):
    """The sums over the units, which must be the figures progress.json holds for the version."""
    code, data, functions = cart["code"], cart["data"], cart["functions"]
    summed = (n["total_code"], n["reach_code"], n["matched_code"], n["total_data"], n["matched_data"],
              n["total_functions"], n["matched_functions"])
    held = (code["total"], code["matched"], code["exact"], data["total"], data["exact"],
            functions["total"], functions["exact"])
    if summed != held:
        raise SystemExit("report (%s): the units sum to %s and progress.json holds %s" % (cart["version"], summed, held))


def objdiff_report(root, units, functions, done_objs, data_objs, fill, cart):
    """The report.proto Report of one version. functions holds (owner, label, address, size, state)."""
    spans = collections.OrderedDict()
    for p, o, sec, a, b in units:
        spans.setdefault((p, o), []).append((sec, b - a))
    owned = collections.defaultdict(list)
    for owner, *function in functions:
        owned[owner].append(function)
    total = collections.Counter()
    categories = {"game": collections.Counter(), "sdk": collections.Counter()}
    out = []
    for key, pieces in spans.items():
        unit, n = objdiff_unit(root, key, pieces, owned[key], key in done_objs, key in data_objs, fill[key])
        out.append(unit)
        total.update(n)
        categories[unit["metadata"]["progress_categories"][0]].update(n)
    require_unit_sums(cart, total)
    names = {"game": "Game", "sdk": "SDK"}
    return {"version": 2, "measures": objdiff_measures(total), "units": out,
            "categories": [{"id": i, "name": names[i], "measures": objdiff_measures(n)}
                           for i, n in categories.items() if n["total_units"]]}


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
INCLUDE_LINE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*["<]([^">\n]+)[">]', re.M)
DEFINE = re.compile(r"^[ \t]*#[ \t]*define[ \t]+(\w+)((?:\\\n|[^\n])*)", re.M)
INLINE = re.compile(r"\b(?:inline|__inline__|__inline)\b[^;{}()=]*?\b(\w+)\s*\([^;{}]*\)\s*{")
WORD = re.compile(r"\w+")
BRACE = re.compile(r"[{}]")


def body_end(source, start):
    """Where the body that opens just before start closes, in C stripped of comments and literals."""
    depth = 1
    for brace in BRACE.finditer(source, start):
        depth += 1 if brace[0] == "{" else -1
        if not depth:
            return brace.start()
    raise ValueError("Unclosed C function body at offset %d" % start)


def body_words(source, start):
    """The words of the body that opens just before start, in C stripped of comments and literals."""
    return set(WORD.findall(source, start, body_end(source, start)))


def blank_non_code(text):
    """text with each comment and literal turned to spaces, so every offset and line stays where it was."""
    return NON_CODE.sub(lambda m: re.sub(r"[^\n]", " ", m[0]), text)


def definition_of(name):
    """The pattern of the definition of name. It starts at the declaration so a call inside a condition cannot
    match."""
    return re.compile(r"^[ \t]*(?!(?:else|return)\b)[A-Za-z_][\w\s*]*[\s*]%s\s*\([^;{]*\)\s*{" % re.escape(name),
                      re.M)


def require_evidence(path, name, body):
    """A listed routine counts only while its own body says why it is assembly."""
    if not any(EVIDENCE.match(found[0]) for found in NON_CODE.finditer(body)):
        raise SystemExit("report: %s lists %s as hand-written and its body holds no 'Hand-written assembly:' comment"
                         % (path, name))


def asm_names(root, path, text, version, ordinal):
    """The words that put inline assembly into the source at path: asm, __asm__ and each macro or inline
    function, of the source or of a header it includes, that reaches one of them. The hardware header's macros
    count as C."""
    hardware_header = os.path.normpath(os.path.join(root, HARDWARE_HEADER))
    expansions = {}
    seen = {hardware_header}
    pending = [(os.path.join(root, "src", path), text)]
    while pending:
        here, text = pending.pop()
        code = NON_CODE.sub(" ", text)
        for name, body in DEFINE.findall(code):
            expansions.setdefault(name, set()).update(WORD.findall(body))
        for match in INLINE.finditer(DEFINE.sub(" ", code)):
            expansions.setdefault(match[1], set()).update(body_words(match.string, match.end()))
        for name in INCLUDE_LINE.findall(COMMENT.sub(" ", text)):
            if name.startswith("asm/"):
                continue  # split.py writes these from the dump
            places = [os.path.normpath(os.path.join(folder, name))
                      for folder in (os.path.dirname(here), os.path.join(root, "include"))]
            header = next((place for place in places if os.path.isfile(place)), None)
            if header is None:
                raise SystemExit("report: %s includes %s, which is no file" % (here, name))
            if header not in seen:
                seen.add(header)
                with open(header) as f:
                    pending.append((header, active_source(f.read(), version, ordinal)))
    names = {"asm", "__asm__"}
    while True:
        more = {name for name, words in expansions.items() if name not in names and words & names}
        if not more:
            return names
        names |= more


def progress(matched, total, fuzzy, **extra):
    return dict(matched=matched, total=total, exact=matched - fuzzy, fuzzy=fuzzy, **extra)


def report_version(root, project, version):
    v = versions(project)[version]
    elf = Elf.read(dump(root, project, version))
    rom_size = len(elf.data)
    fallback = load_fallback(root, version)
    units = unit_rows(os.path.join(root, "versions", version, "units.tsv"))
    _, funcs = read_symbols(os.path.join(root, "versions", version, "symbols.tsv"))

    data_paths = dump_data_paths(os.path.join(root, "versions", version, "units.tsv"))
    stub_cache = {}

    def stub(p, o):
        if (p, o) not in stub_cache:
            with open(os.path.join(root, "src", p)) as f:
                stub_cache[p, o] = active_source(f.read(), version, o)
        return stub_cache[p, o]

    names_cache = {}

    def names(p, o):
        if (p, o) not in names_cache:
            names_cache[p, o] = asm_names(root, p, stub(p, o), version, o)
        return names_cache[p, o]

    def is_fb(p, o):
        return p in fallback or ("%s.%d" % (p, o)) in fallback

    def whole(p, o):
        if p.endswith(HAND):
            return True
        if dump_data_unit(root, p, data_paths) or is_fb(p, o) or any(p == unit for unit, _ in FAKEMATCHES):
            return False
        return names(p, o).isdisjoint(WORD.findall(NON_CODE.sub(" ", stub(p, o))))

    done_objs = {(p, o) for p, o, *_ in units if whole(p, o)}
    part = {}
    for p, o, sec, a, b in units:
        if (p, o) not in done_objs and not is_fb(p, o) and sec in CODE and "asm/%s.%d.s" % (p, o) not in stub(p, o):
            part[p, o] = blank_non_code(stub(p, o))
    fn_c = set()
    fuzzy = set()
    declared = set()
    proven = set()
    held = set()
    for n, a, _s, label in funcs:
        definition = definition_of(n)
        for p, o, sec, x, y in units:
            if sec in CODE and x <= a < y:
                held.add((p, n))
            if (p, o) in part and sec in CODE and x <= a < y:
                source = part[p, o]
                match = definition.search(source)
                if match:
                    fn_c.add(label)
                    if (p, n) in FAKEMATCHES:
                        declared.add((p, n))
                        fuzzy.add(label)
                    elif (p, n) in HAND_WRITTEN:
                        require_evidence(p, n, stub(p, o)[match.end():body_end(source, match.end())])
                        proven.add((p, n))
                    elif not names(p, o).isdisjoint(body_words(source, match.end())):
                        fuzzy.add(label)
    stale = {(p, n) for p, n in FAKEMATCHES if any(p == unit for unit, *_ in units)} - declared
    if stale:
        raise SystemExit("report: a declared fakematch names no function: %s" % sorted(stale))

    def defined(p, n):
        with open(os.path.join(root, "src", p)) as f:
            return definition_of(n).search(blank_non_code(f.read()))

    # A version may leave a listed routine out of its source, so only one it holds or one no source defines is stale.
    stale = {(p, n) for p, n in HAND_WRITTEN - proven
             if any(p == unit for unit, *_ in units) and ((p, n) in held or not defined(p, n))}
    if stale:
        raise SystemExit("report: a listed hand-written routine names no function: %s" % sorted(stale))
    hand_ranges = [(a, b) for p, o, sec, a, b in units if (p, o) in done_objs]
    hand_ranges += [(a, a + s) for _, a, s, label in funcs if label in fn_c]
    fill, fill_spans = text_fill(version, version_fill(root, version), units, elf)
    fill_total = sum(fill.values())
    hand_code = sum(b - a for p, o, s, a, b in units if (p, o) in done_objs and s in CODE) + sum(
        s for _, a, s, label in funcs if label in fn_c) - sum(n for key, n in fill.items() if key in done_objs)
    code_bytes = sum(b - a for _p, _o, s, a, b in units if s in CODE)
    code_total = code_bytes - fill_total
    data_total = sum(b - a for _p, _o, s, a, b in units if s in DATA)
    data_hand = sum(b - a for p, o, s, a, b in units if (p, o) in done_objs and s in DATA)
    # The data of a whole object that includes dump data is fuzzy, never exact.
    fuzzy_data_objs = {(p, o) for p, o, s, _a, _b in units
                       if s in DATA and (p, o) in done_objs and not p.endswith(HAND)
                       and DATA_INCLUDE.search(stub(p, o))}
    fuzzy_data = sum(b - a for p, o, s, a, b in units if s in DATA and (p, o) in fuzzy_data_objs)
    in_hand = lambda addr: any(a <= addr < b for a, b in hand_ranges)  # noqa: E731

    # A C source that the whole-file rule refuses still has exact data, which the build gives back byte for byte,
    # when every function of it is matched, no object of it includes dump data and none stands on the fallback list.
    def has_c(p):
        return p.endswith(".c") and not dump_data_unit(root, p, data_paths)

    blocked = {p for p, o, *_ in units if has_c(p) and (is_fb(p, o) or DATA_INCLUDE.search(stub(p, o)))}
    blocked |= {p for _n, a, _s, _label in funcs if not in_hand(a)
                for p, _o, sec, x, y in units if sec in CODE and x <= a < y}
    by_object = {(p, o) for p, o, s, _a, _b in units
                 if s in DATA and (p, o) not in done_objs and has_c(p) and p not in blocked}
    object_data = sum(b - a for p, o, s, a, b in units if s in DATA and (p, o) in by_object)
    data_objs = (done_objs - fuzzy_data_objs) | by_object
    fuzzy_code = sum(s for _, _, s, label in funcs if label in fuzzy)
    hand_only = [(a, b) for p, _o, sec, a, b in units if p.endswith(HAND) and sec in CODE]
    asm_code = sum(b - a for a, b in hand_only) - sum(n for (p, _o), n in fill.items() if p.endswith(HAND))
    asm_fn = sum(1 for _n, a, _s, _label in funcs if any(x <= a < y for x, y in hand_only))
    assert asm_code <= hand_code and asm_fn <= len(funcs)
    header = 52 + 32 * len(elf.segments)
    format_spans = decode_blobs(elf.data)
    outside = require_container(version, format_spans, rom_size - header - code_bytes - data_total)
    container = container_bucket(header + outside, ImagePadding(code=Padding(alignment=fill_spans)))
    parts = code_total + data_total + container["total"]
    if parts != rom_size:
        raise SystemExit("report (%s): code, data and container take %d of %d image bytes" % (version, parts, rom_size))
    fn_hand = sum(1 for _n, a, _s, _label in funcs if in_hand(a))
    disc = v["program"].replace("_", "-").replace(".", "")
    release = v.get("release", "2.00")
    cart = {
        "id": disc, "version": version, "kind": "disc", "rom_size": rom_size,
        "code": progress(hand_code, code_total, fuzzy_code, asm=asm_code,
                         packed={"exact": 0, "fuzzy": 0, "total": 0}),
        "data": progress(data_hand + object_data, data_total, fuzzy_data,
                         packed={"exact": 0, "total": 0}),
        "packed_rom": {"exact": 0, "fuzzy": 0, "total": 0},
        "functions": progress(fn_hand, len(funcs), len(fuzzy), asm=asm_fn),
        "blobs": {"decoded": 0, "estimate": 0, "total": 0},
        "container": container,
        "sha256": v["hash"], "region": v["country"], "description": v["description"],
        "header": {"kind": "elf", "bytes": header, "entry_point": elf.entry, "name": "TIMESPLITTERS",
                   "game_id": disc, "country": v["country"], "release": release, "sections": len(elf.sections),
                   "segments": len(elf.segments)},
    }

    text = elf.section(".text")
    fns = []
    states = []
    functions = []
    for n, a, s, label in funcs:
        path, line = None, None
        for p, o, sec, x, y in units:
            if sec in CODE and x <= a < y and not p.endswith(HAND) and ((p, o) in done_objs or label in fn_c):
                pat = re.compile(r"^[A-Za-z_][\w\s\*]*\b%s\s*\(" % re.escape(n))
                for i, text_line in enumerate(stub(p, o).splitlines(), 1):
                    if pat.match(text_line) and not text_line.rstrip().endswith(";"):
                        path, line = "src/" + p, i
                        break
        fns.append([label, a - text.addr + text.offset, s, 100.0 if in_hand(a) else 0.0, path, line])
        state = "fuzzy" if label in fuzzy else "exact" if in_hand(a) else "unmatched"
        owner = next(((p, o) for p, o, sec, x, y in units if sec in CODE and x <= a < y), None)
        if owner is None:
            raise SystemExit("report (%s): %s lies in no code unit" % (version, label))
        functions.append((owner, label, a, s, state))
        states.append((label, "0x%08x" % a, str(s), owner[0], state, "%.1f" % fns[-1][3], path or ""))
    # @PersistentWrite: the build folder holds the measured functions that cakeunbake phase reads
    os.makedirs(os.path.join(root, "build", version), exist_ok=True)
    # @PersistentWrite: functions.tsv is read by cakeunbake phase after this run
    with open(os.path.join(root, "build", version, "functions.tsv"), "w") as f:
        f.write("name\taddress\tsize\tunit\tstate\tscore\tsource\n")
        f.writelines("\t".join(row) + "\n" for row in states)
    data_spans = sorted((elf.section(sec).offset, elf.section(sec).offset + elf.section(sec).size) for sec in DATA)
    merged = []
    for a, b in data_spans:
        if merged and a <= merged[-1][1]:
            merged[-1][1] = max(merged[-1][1], b)
        else:
            merged.append([a, b])
    # @PersistentWrite: the docs folder holds the committed map files that readers open after a restart
    os.makedirs(os.path.join(root, "docs", "Artifacts"), exist_ok=True)
    # @PersistentWrite: the map json is committed and read by the site and the next report run
    with open(os.path.join(root, "docs", "Artifacts", "map-%s.json" % version), "w") as f:
        json.dump({"schema": 1, "version": version, "rom_size": rom_size, "fns": fns, "blobs": [],
                   "spans": {"data": merged, "platform": [[0, header]]}}, f)
        f.write("\n")

    rows, cells = 12, 180
    per = rom_size / (rows * cells)
    cover = [0.0] * (rows * cells)
    spans = [(a - text.addr + text.offset, b - text.addr + text.offset) for a, b in hand_ranges
             if text.addr <= a < text.addr + text.size]
    for p, o, us, a, b in units:
        if us == ".vutext" and (p, o) in done_objs:
            s = elf.section(us)
            spans.append((a - s.addr + s.offset, b - s.addr + s.offset))
    for sec in DATA:
        s = elf.section(sec)
        for p, o, us, a, b in units:
            if us == sec and (p, o) in done_objs | by_object:
                spans.append((a - s.addr + s.offset, b - s.addr + s.offset))
    spans += [(s.start, s.end) for s in format_spans] + fill_spans
    for a, b in spans:
        c = int(a // per)
        while c * per < b and c < len(cover):
            lo, hi = max(a, c * per), min(b, (c + 1) * per)
            cover[c] += max(0, hi - lo) / per
            c += 1
    out = ['<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 720 %d" width="720" height="%d"><style>text{font:10px monospace;fill:#6b675c}.q0{fill:#d9d4c7}.q10{fill:#1b1a17}@media (prefers-color-scheme:dark){text{fill:#a8a293}.q0{fill:#4a463d}.q10{fill:#d6d0bd}}</style>'
           % (rows * 17 + 10, rows * 17 + 10)]
    for r in range(rows):
        out.append('<text x="0" y="%d">0x%06X</text>' % (10 + 17 * r, int(r * cells * per)))
    path0, path10 = [], []
    for i, c in enumerate(cover):
        r, k = divmod(i, cells)
        rect = "M%g %dh4v13h-4z" % (k * 4 + 0, r * 17)
        (path10 if c > 0.5 else path0).append(rect)
    out.append('<path class="q0" d="%s"/>' % "".join(path0))
    out.append('<path class="q10" d="%s"/>' % "".join(path10))
    out.append("</svg>")
    # @PersistentWrite: the overview svg is committed and read by the readme after a restart
    with open(os.path.join(root, "docs", "Artifacts", "overview-%s.svg" % version), "w") as f:
        f.write("\n".join(out) + "\n")

    # @PersistentWrite: the report json is committed and read by the progress trackers
    with open(os.path.join(root, "docs", "Artifacts", "report-%s.json" % version), "w") as f:
        json.dump(objdiff_report(root, units, functions, done_objs, data_objs, fill, cart), f, indent=2)
        f.write("\n")

    summary = ", ".join((key + " {matched} of {total} (exact {exact}, fuzzy {fuzzy})").format(**cart[key])
                        for key in ("code", "data", "functions"))
    print("report (%s): %s, container %d, rom %d" % (version, summary, container["total"], rom_size))
    return cart


def require_hardware_macros(root, hardware):
    """The shared header may hold inline assembly only as a macro of one listed instruction."""
    with open(os.path.join(root, HARDWARE_HEADER)) as f:
        text = f.read()
    for start, end in hardware_defines(text, hardware):
        text = text[:start] + " " * (end - start) + text[end:]
    for line in COMMENT.sub(" ", text).splitlines():
        if re.search(r"\b(?:__asm__|__asm|asm)\b", line):
            raise SystemExit("report: %s holds inline assembly that is not a listed hardware macro: %s"
                             % (HARDWARE_HEADER, line.strip()))


def write_progress(root, carts):
    """progress.json names the folder of the map files, so readers find docs/Artifacts/map-<v>.json."""
    # @PersistentWrite: progress.json is committed and read by the next report run and the readme
    with open(os.path.join(root, "progress.json"), "w") as f:
        json.dump({"schema": 2, "docs": "docs/Artifacts", "carts": carts}, f, sort_keys=True)
        f.write("\n")


def main():
    root = os.path.abspath(sys.argv[1])
    require_hardware_macros(root, hardware_asm(load_project(Path(root))))
    project = load(root)
    known = versions(project)
    chosen = sys.argv[2:] if len(sys.argv) > 2 else list(known)
    cake = load_project(Path(root))
    carts = []
    for ver in chosen:
        boot = Elf.read(dump(root, project, ver)).data
        cart = whole_disc(cake, ver, boot, report_version(root, project, ver))
        print("report (%s): measured %d, blobs %d, container %d" % (
            ver, cart["rom_size"], cart["blobs"]["total"], cart["container"]["total"]))
        carts.append(cart)
    write_progress(root, carts)
    readme = Path(root) / "README.md"
    if not update_readme(readme, readme_block_from_carts(cake, carts)):
        raise SystemExit("report: %s holds no progress markers" % readme)


if __name__ == "__main__":
    main()
