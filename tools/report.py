"""Write progress.json, report.<v>.json, the progress svg and map json under docs/Artifacts and the README block.

    python3 -I tools/report.py ROOT [VERSION ...]

Every figure is measured from each dump's program and unit table. A unit counts as matched when its source
stands as hand-written assembly in the original (.s, .S, .vsm, .dsm); a unit whose C has been written counts
when the build gives its bytes back for that version. Nothing here is guessed.

It also writes build/<v>/functions.tsv, each function as exact, fuzzy or unmatched in the columns cakeunbake
reads, so `cakeunbake phase` measures Phase 1 and Phase 4 from this build.

report.<v>.json is the objdiff report.proto report of the same walk, one unit per source object. Its matched
figures count exact bytes and functions, and fuzzy_match_percent counts exact and fuzzy code together.
"""
import collections
import json
import os
import re
import sys

from cakeunbake.binary.elf import Elf

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from blobs import decode as decode_blobs  # noqa: E402
from project import dump, load, read_rows, unit_kind, unit_rows, versions  # noqa: E402
from symbols import read_symbols  # noqa: E402

HAND = (".s", ".S", ".vsm", ".dsm")
CODE = {".text"}
DATA = {".vutext", ".data", ".rodata", ".lit4", ".sdata"}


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


def require_blob_total(version, spans, total):
    """The decoded blob bytes, which must be every blob byte of the image."""
    done = sum(s.end - s.start for s in spans)
    if done != total:
        raise SystemExit("report (%s): the blob decoders cover %d of %d blob bytes" % (version, done, total))
    return done


def pct(n, total):
    """The percent cut at two decimals, never rounded up, as every decomp README prints it."""
    return (10000 * n // total) / 100 if total else 0.0


def bar(exact, reach, total, width=20):
    ep = pct(exact, total)
    rp = pct(reach, total)
    solid = int(ep // (100.0 / width))
    partial = max(0, min(width - solid, int(rp // (100.0 / width)) - solid))
    return "█" * solid + "▒" * partial + "░" * (width - solid - partial)


def row(label, width, exact, total, tail="", reach=None):
    reach = exact if reach is None else reach
    ep = pct(exact, total)
    rp = pct(reach, total)
    suffix = " (~%.2f%%)" % rp if rp != ep else ""
    return "%s[%s]  %5.2f%%%s  %s of %s%s" % (
        label.ljust(width), bar(exact, reach, total), ep, suffix,
        format(exact, ","), format(total, ","), tail,
    )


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


def objdiff_unit(root, key, pieces, functions, done, fuzzy_data):
    """The report.proto ReportUnit of one source object and its counts. functions holds (label, address, size,
    state), where state is exact, fuzzy or unmatched."""
    path = key[0]
    code = sum(size for sec, size in pieces if sec in CODE)
    data = sum(size for sec, size in pieces if sec in DATA)
    fuzzy = sum(size for _label, _address, size, state in functions if state == "fuzzy")
    matched_code = code if done else sum(size for _l, _a, size, state in functions if state == "exact")
    n = collections.Counter(
        total_code=code, reach_code=matched_code + fuzzy, matched_code=matched_code, total_data=data,
        matched_data=data if done and not fuzzy_data else 0, total_functions=len(functions),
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


def objdiff_report(root, units, functions, done_objs, fuzzy_data_objs, cart):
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
        unit, n = objdiff_unit(root, key, pieces, owned[key], key in done_objs, key in fuzzy_data_objs)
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
BODY_TOKEN = re.compile(r"[{}]|\b(?:__asm__|asm)\b")
DATA_INCLUDE = re.compile(r'^\s*#\s*include\s*["<]asm/data/', re.M)


def fuzzy_body(source, start):
    """Scan from just after the opening brace in C stripped of comments and literals."""
    depth = 1
    for token in BODY_TOKEN.finditer(source, start):
        if token[0] == "{":
            depth += 1
        elif token[0] == "}":
            depth -= 1
            if not depth:
                return False
        else:
            return True
    raise ValueError("Unclosed C function body at offset %d" % start)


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

    def is_fb(p, o):
        return p in fallback or ("%s.%d" % (p, o)) in fallback

    def whole(p, o):
        if p.endswith(HAND):
            return True
        if dump_data_unit(root, p, data_paths) or is_fb(p, o):
            return False
        return "__asm__" not in stub(p, o)

    done_objs = {(p, o) for p, o, *_ in units if whole(p, o)}
    part = {}
    for p, o, sec, a, b in units:
        if (p, o) not in done_objs and not is_fb(p, o) and sec in CODE and "asm/%s.%d.s" % (p, o) not in stub(p, o):
            part[p, o] = NON_CODE.sub(" ", stub(p, o))
    fn_c = set()
    fuzzy = set()
    for n, a, _s, label in funcs:
        # Start at the declaration so a call inside a condition cannot match.
        definition = r"^[ \t]*(?!(?:else|return)\b)[A-Za-z_][\w\s*]*[\s*]%s\s*\([^;{]*\)\s*{" % re.escape(n)
        for p, o, sec, x, y in units:
            if (p, o) in part and sec in CODE and x <= a < y:
                source = part[p, o]
                match = re.search(definition, source, re.MULTILINE)
                if match:
                    fn_c.add(label)
                    if fuzzy_body(source, match.end()):
                        fuzzy.add(label)
    hand_ranges = [(a, b) for p, o, sec, a, b in units if (p, o) in done_objs]
    hand_ranges += [(a, a + s) for _, a, s, label in funcs if label in fn_c]
    hand_code = sum(b - a for p, o, s, a, b in units if (p, o) in done_objs and s in CODE) + sum(
        s for _, a, s, label in funcs if label in fn_c)
    code_total = sum(b - a for _p, _o, s, a, b in units if s in CODE)
    data_total = sum(b - a for _p, _o, s, a, b in units if s in DATA)
    data_hand = sum(b - a for p, o, s, a, b in units if (p, o) in done_objs and s in DATA)
    # Partial and fallback data remain unmatched. Only split the existing whole-unit credit.
    fuzzy_data_objs = {(p, o) for p, o, s, _a, _b in units
                       if s in DATA and (p, o) in done_objs and not p.endswith(HAND)
                       and DATA_INCLUDE.search(stub(p, o))}
    fuzzy_data = sum(b - a for p, o, s, a, b in units if s in DATA and (p, o) in fuzzy_data_objs)
    fuzzy_code = sum(s for _, _, s, label in funcs if label in fuzzy)
    hand_only = [(a, b) for p, _o, sec, a, b in units if p.endswith(HAND) and sec in CODE]
    asm_code = sum(b - a for a, b in hand_only)
    asm_fn = sum(1 for _n, a, _s, _label in funcs if any(x <= a < y for x, y in hand_only))
    assert asm_code <= hand_code and asm_fn <= len(funcs)
    header = 52 + 32 * len(elf.segments)
    blobs_total = rom_size - header - code_total - data_total
    blob_spans = decode_blobs(elf.data)
    blobs_done = require_blob_total(version, blob_spans, blobs_total)
    # @PersistentWrite: build/<v>/blobs-decoded.json is the span list cakeunbake report reads
    os.makedirs(os.path.join(root, "build", version), exist_ok=True)
    with open(os.path.join(root, "build", version, "blobs-decoded.json"), "w") as f:
        json.dump([s.as_json() for s in blob_spans], f, indent=1)
        f.write("\n")
    in_hand = lambda addr: any(a <= addr < b for a, b in hand_ranges)  # noqa: E731
    fn_hand = sum(1 for _n, a, _s, _label in funcs if in_hand(a))
    disc = v["program"].replace("_", "-").replace(".", "")
    release = v.get("release", "2.00")
    cart = {
        "id": disc, "version": version, "kind": "disc", "rom_size": rom_size,
        "code": progress(hand_code, code_total, fuzzy_code, asm=asm_code),
        "data": progress(data_hand, data_total, fuzzy_data),
        "functions": progress(fn_hand, len(funcs), len(fuzzy), asm=asm_fn),
        "blobs": {"decoded": blobs_done, "total": blobs_total},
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
        json.dump({"schema": 1, "version": version, "rom_size": rom_size, "fns": fns,
                   "blobs": [[s.name, s.start, s.end - s.start, "decoded", s.kind] for s in blob_spans],
                   "spans": {"data": merged, "platform": [[0, header]]}}, f)
        f.write("\n")

    rows, cells = 12, 180
    per = rom_size / (rows * cells)
    cover = [0.0] * (rows * cells)
    spans = [(a - text.addr + text.offset, b - text.addr + text.offset) for a, b in hand_ranges
             if text.addr <= a < text.addr + text.size]
    for sec in DATA:
        s = elf.section(sec)
        for p, o, us, a, b in units:
            if us == sec and (p, o) in done_objs:
                spans.append((a - s.addr + s.offset, b - s.addr + s.offset))
    spans += [(s.start, s.end) for s in blob_spans]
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
    # @PersistentWrite: the progress svg is committed and read by the readme after a restart
    with open(os.path.join(root, "docs", "Artifacts", "progress-%s.svg" % version), "w") as f:
        f.write("\n".join(out) + "\n")

    # @PersistentWrite: the report json is committed and read by the progress trackers
    with open(os.path.join(root, "report.%s.json" % version), "w") as f:
        json.dump(objdiff_report(root, units, functions, done_objs, fuzzy_data_objs, cart), f, indent=2)
        f.write("\n")

    summary = ", ".join((key + " {matched} of {total} (exact {exact}, fuzzy {fuzzy})").format(**cart[key])
                        for key in ("code", "data", "functions"))
    print("report (%s): %s, blobs %d of %d, rom %d" % (version, summary, blobs_done, blobs_total, rom_size))
    return cart


def rom_bytes(cart):
    """The done and reached bytes of one image: header, exact code and data and decoded blobs are done."""
    done = cart["header"]["bytes"] + cart["code"]["exact"] + cart["data"]["exact"] + cart["blobs"]["decoded"]
    return done, done + cart["code"]["fuzzy"] + cart["data"]["fuzzy"]


def readme_block(project, known, carts):
    """The README progress block, every figure from the carts of progress.json."""
    width = max(len("all"), *(len(c["version"]) for c in carts)) + 2
    done, reach = map(sum, zip(*(rom_bytes(c) for c in carts)))
    top = [row("all", width, done, sum(c["rom_size"] for c in carts), " bytes", reach=reach)]
    for c in carts:
        done, reach = rom_bytes(c)
        top.append(row(c["version"], width, done, c["rom_size"], " bytes", reach=reach))
    readme_ver = project.get("report", {}).get("map_version", carts[0]["version"])
    block = ["<!-- progress -->",
             "<pre>" + "<br>".join("<code>%s</code>" % t for t in top) + "</pre>",
             "",
             '<a href="https://itsmo.me/attic/cake-unbake/slus-20090/"><img src="docs/Artifacts/progress-%s.svg" width="720"></a>' % readme_ver]
    for c in carts:
        ver = c["version"]
        v = known[ver]
        lines = [
            row(key, 10, c[key]["exact"], c[key]["total"], reach=c[key]["matched"])
            for key in ("code", "data", "functions")
        ]
        lines.append(row("blobs", 10, c["blobs"]["decoded"], c["blobs"]["total"]))
        block.extend([
            "",
            "| %s (%s, %s). %s SHA256 `%s` |" % (ver, c["id"], v["country"], v["description"], v["hash"]),
            "|---|",
            "| <pre><code>%s</code></pre> |" % "</code><br><code>".join(lines),
        ])
    block.append("<!-- /progress -->")
    return "\n".join(block)


def write_readme(root, block):
    path = os.path.join(root, "README.md")
    with open(path) as f:
        readme = f.read()
    new = re.sub(r"<!-- progress -->.*<!-- /progress -->", lambda m: block, readme, flags=re.S)
    # @PersistentWrite: the readme is committed and read by every visitor after a restart
    with open(path, "w") as f:
        f.write(new)


def write_progress(root, carts):
    """progress.json names the folder of the map files, so readers find docs/Artifacts/map-<v>.json."""
    # @PersistentWrite: progress.json is committed and read by the next report run and the readme
    with open(os.path.join(root, "progress.json"), "w") as f:
        json.dump({"schema": 2, "docs": "docs/Artifacts", "carts": carts}, f, sort_keys=True)
        f.write("\n")


def main():
    root = os.path.abspath(sys.argv[1])
    project = load(root)
    known = versions(project)
    chosen = sys.argv[2:] if len(sys.argv) > 2 else list(known)
    carts = [report_version(root, project, ver) for ver in chosen]
    write_progress(root, carts)
    write_readme(root, readme_block(project, known, carts))


if __name__ == "__main__":
    main()
