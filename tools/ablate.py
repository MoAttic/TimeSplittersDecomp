"""Drop register pins and empty asm barriers one at a time and keep each removal that leaves every object the same.

    python3 -I tools/ablate.py src/fx/specialfx.c [--function NAME] [--version V]... [--ref DIR] [--out FILE]

The unit must first compile to the reference (see tools/unit_diff.py). The source is never written: --out takes the
reduced text, and the removals are printed. Removals that only work together are not searched for.
"""
import argparse
import difflib
import os
import re
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from unit_diff import ROOT, CompileError, compare  # noqa: E402

PIN = re.compile(r'[ \t]*\b(?:__asm__|asm)[ \t]*\([ \t]*"\$\w+"[ \t]*\)')
BARRIER = re.compile(r'^[ \t]*(?:__asm__|asm)(?:[ \t]+(?:__volatile__|volatile))?[ \t]*\([ \t]*""', re.M)


def closing(text, start, opening, shut):
    """The index after the bracket that closes the first one at or after `start`, skipping string literals."""
    depth, quoted, k = 0, False, start
    while k < len(text):
        c = text[k]
        if quoted:
            if c == "\\":
                k += 1
            elif c == '"':
                quoted = False
        elif c == '"':
            quoted = True
        elif c == opening:
            depth += 1
        elif c == shut:
            depth -= 1
            if not depth:
                return k + 1
        k += 1
    return None


def function_span(text, name):
    """The start and end of the definition of a function, or None."""
    head = re.search(r"^[A-Za-z_][^;{}()=\n]*\b%s\s*\([^;{}]*\)\s*\{" % re.escape(name), text, re.M)
    if not head:
        return None
    end = closing(text, head.end() - 1, "{", "}")
    return (head.start(), end) if end else None


def candidates(text, span=None):
    """(start, end, replacement) of each removal to try, the last in the text first."""
    low, high = span or (0, len(text))
    out = []
    for pin in PIN.finditer(text, low, high):
        line = text.rfind("\n", 0, pin.start()) + 1
        if text[line:pin.start()].lstrip().startswith("#"):
            continue
        word = re.search(r"\bregister[ \t]+", text[line:pin.start()])
        if word:
            start = line + word.start()
            out.append((start, pin.end(), text[line + word.end():pin.start()]))
        out.append((pin.start(), pin.end(), ""))
    for barrier in BARRIER.finditer(text, low, high):
        end = closing(text, barrier.start(), "(", ")")
        if end and text[end:end + 1] == ";":
            end += 1
            if text[end:end + 1] == "\n":
                out.append((barrier.start(), end + 1, ""))
    return sorted(out, key=lambda c: (-c[1], c[0]))


def reduce(text, same, function=None):
    """Remove candidates while `same(text)` holds, until a whole pass removes none."""
    tried = set()
    while True:
        span = function_span(text, function) if function else None
        if function and not span:
            raise CompileError("No definition of %s" % function)
        for start, end, new in candidates(text, span):
            trial = text[:start] + new + text[end:]
            if trial not in tried:
                tried.add(trial)
                if same(trial):
                    text = trial
                    break
        else:
            return text


def main():
    p = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    p.add_argument("source", help="unit, as src/<path>.c")
    p.add_argument("--function", help="only remove inside this function")
    p.add_argument("--version", action="append", help="version that must stay the same, repeatable (default: all)")
    p.add_argument("--ref", default="build", help="reference build folder (default: build)")
    p.add_argument("--out", help="file for the reduced source")
    a = p.parse_args()
    source = os.path.join(ROOT, a.source)
    with open(source) as f:
        original = f.read()
    with tempfile.TemporaryDirectory() as tmp:
        trial = os.path.join(tmp, os.path.basename(source))

        def same(text):
            with open(trial, "w") as out:
                out.write(text)
            try:
                return not any(compare(ROOT, a.source, trial, a.version, a.ref).values())
            except CompileError:
                return False

        try:
            if any(compare(ROOT, a.source, None, a.version, a.ref).values()):
                raise CompileError("%s does not compile to the reference" % a.source)
            reduced = reduce(original, same, a.function)
        except CompileError as e:
            print(e, file=sys.stderr)
            return 2
    sys.stdout.writelines(difflib.unified_diff(original.splitlines(True), reduced.splitlines(True),
                                               a.source, a.source + " (reduced)", n=1))
    if a.out:
        with open(a.out, "w") as out:
            out.write(reduced)
    return 0


if __name__ == "__main__":
    sys.exit(main())
