"""Compile one unit, or a candidate replacing it, and compare each object with a reference in every version.

    python3 -I tools/unit_diff.py src/fx/specialfx.c [--candidate FILE] [--version V]... [--function NAME] [--ref DIR]

Build the versions first. The compile command of each object is read from make, so it carries the flags of the
Makefile. A candidate is compiled in a temporary mirror of the tree under the path of the unit; src/ is not written.
The reference is build/, or a copy of it (--ref) kept from before an edit: DIR/<version>/obj/<path>.<n>.o.
Exits 0 when every object is the same, 1 when one differs and 2 when one cannot be compiled.
"""
import argparse
import difflib
import glob
import os
import re
import shlex
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from project import load, versions  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DATA_SECTIONS = (".rodata", ".data", ".sdata", ".lit4")
ZERO_SECTIONS = (".sbss", ".bss")


class CompileError(Exception):
    pass


def environment(root):
    env = dict(os.environ)
    env.setdefault("WINEDEBUG", "-all")
    if os.path.isdir(os.path.join(root, ".wine")):
        env.setdefault("WINEPREFIX", os.path.join(root, ".wine"))
    return env


def built_objects(root, ref, version, source):
    """The paths, relative to a version's obj folder, of the objects the reference holds for a unit."""
    base = os.path.join(root, ref, version, "obj")
    pattern = os.path.join(glob.escape(base), glob.escape(os.path.relpath(source, "src")) + ".[0-9]*.o")
    return sorted(os.path.relpath(p, base) for p in glob.glob(pattern))


def compile_arguments(root, version, source, name):
    """The arguments the Makefile passes to tools/cc.py for one object, the output first."""
    target = "build/%s/obj/%s" % (version, name)
    run = subprocess.run(["make", "--no-print-directory", "-n", "VERSION=" + version, "PYTHON=python3 -I",
                          "-W", source, target], cwd=root, env=environment(root), capture_output=True, text=True)
    for line in run.stdout.splitlines():
        words = shlex.split(line) if "tools/cc.py" in line else []
        if "tools/cc.py" in words:
            return words[words.index("tools/cc.py") + 1:]
    raise CompileError("make gives no compile command for %s\n%s" % (target, run.stderr[-2000:]))


def mirror(root, source, candidate, folder):
    """Links to the tree in which `source` holds the text of the candidate, so that relative includes resolve."""
    here, there = root, folder
    for part in source.split(os.sep):
        for name in os.listdir(here):
            if name != part:
                os.symlink(os.path.join(here, name), os.path.join(there, name))
        here, there = os.path.join(here, part), os.path.join(there, part)
        if os.path.isdir(here):
            os.mkdir(there)
    with open(candidate) as f, open(there, "w") as out:
        out.write(f.read())


def compile_object(root, tree, arguments, out):
    run = subprocess.run([sys.executable, "-I", "tools/cc.py", out] + arguments[1:], cwd=tree,
                         env=environment(root), capture_output=True, text=True)
    if run.returncode:
        raise CompileError((run.stdout + run.stderr)[-3000:])


def functions(disassembly):
    """The instructions and relocations of each function of `objdump -dr`, without addresses or trailing padding."""
    out, current = {}, None
    for line in disassembly.splitlines():
        head = re.match(r"^[0-9a-f]+ <(.*)>:$", line)
        if head:
            current = out.setdefault(head.group(1), [])
            continue
        text = re.match(r"^\s*[0-9a-f]+:\s*(.*)$", line)
        if current is not None and text and text.group(1):
            current.append(re.sub(r"\b[0-9a-f]+ <", "<", " ".join(text.group(1).split())))
    for body in out.values():
        while body and body[-1] == "nop":
            body.pop()
    return out


def objdump(obj, *options):
    return subprocess.run(["mips-linux-gnu-objdump", *options, obj], capture_output=True, text=True, check=True).stdout


def contents(obj):
    """The functions of an object, its data bytes and relocations, and the size of each section without bytes."""
    present = {}
    for line in objdump(obj, "-h").splitlines():
        words = line.split()
        if len(words) > 2 and words[0].isdigit():
            present[words[1]] = int(words[2], 16)
    data = {}
    for section in DATA_SECTIONS:
        if present.get(section):
            dump = objdump(obj, "-s", "-r", "-j", section)
            data[section] = dump[dump.index("Contents of") if "Contents of" in dump else 0:]
    for section in ZERO_SECTIONS:
        data[section] = present.get(section, 0)
    return functions(objdump(obj, "-dr", "-z", "--no-show-raw-insn")), data


def differences(reference, built, function=None):
    """The names of the functions and sections that differ, or only of one function."""
    (old_code, old_data), (new_code, new_data) = reference, built
    if function:
        if function not in old_code:
            return []
        return [function] if old_code[function] != new_code.get(function) else []
    names = [n for n in {**old_code, **new_code} if old_code.get(n) != new_code.get(n)]
    return names + [s for s in {**old_data, **new_data} if old_data.get(s) != new_data.get(s)]


def compare(root, source, candidate=None, wanted=None, ref="build", function=None, show=False):
    """Compile every object of a unit and return {(version, object): names that differ}."""
    source = os.path.relpath(os.path.join(root, source), root)
    result = {}
    with tempfile.TemporaryDirectory() as tmp:
        tree = root
        if candidate:
            tree = os.path.join(tmp, "tree")
            os.mkdir(tree)
            mirror(root, source, candidate, tree)
        for version in wanted or versions(load(root)):
            for name in built_objects(root, ref, version, source):
                out = os.path.join(tmp, version, name)
                os.makedirs(os.path.dirname(out), exist_ok=True)
                compile_object(root, tree, compile_arguments(root, version, source, name), out)
                old = contents(os.path.join(root, ref, version, "obj", name))
                new = contents(out)
                if function and function not in old[0]:
                    continue
                result[version, name] = differences(old, new, function)
                if show:
                    for n in result[version, name]:
                        if n in old[0] or n in new[0]:
                            print("\n".join(difflib.unified_diff(old[0].get(n, []), new[0].get(n, []),
                                                                 version + " reference", version + " built",
                                                                 lineterm="")))
    if not result:
        raise CompileError("No object of %s%s under %s; build the version first"
                           % (source, " holds " + function if function else "", ref))
    return result


def main():
    p = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    p.add_argument("source", help="unit, as src/<path>.c")
    p.add_argument("--candidate", help="file compiled in place of the unit")
    p.add_argument("--version", action="append", help="version to compare, repeatable (default: all)")
    p.add_argument("--function", help="compare and show only this function")
    p.add_argument("--ref", default="build", help="reference build folder (default: build)")
    a = p.parse_args()
    try:
        result = compare(ROOT, a.source, a.candidate and os.path.abspath(a.candidate), a.version, a.ref,
                         a.function, show=bool(a.function))
    except CompileError as e:
        print(e, file=sys.stderr)
        return 2
    for (version, name), names in result.items():
        print("%s %s %s" % (version, name, "DIFF " + " ".join(names) if names else "SAME"))
    return 1 if any(result.values()) else 0


if __name__ == "__main__":
    sys.exit(main())
