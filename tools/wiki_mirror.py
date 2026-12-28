#!/usr/bin/env python3
"""Mirror docs/ into a GitHub Wiki checkout.

The wiki serves every page from one flat namespace. A page under src/ or include/ takes its path joined by `--`
as its name, and every other page takes its stem. Relative links are rewritten to those names. A link that
resolves to nothing, or two pages that take one name, stop the mirror.

Usage: wiki_mirror.py DOCS WIKI
"""
import os
import re
import shutil
import sys
from pathlib import Path

CODE_ROOTS = {"src", "Source", "include", "Include"}
EXTERNAL = ("http://", "https://", "#", "mailto:")
# Fenced blocks and code spans are matched first so that code which looks like a link stays as it is.
TOKEN = re.compile(r"(?P<code>^```.*?^```|`[^`\n]*`)|(?P<pre>\]\()(?P<target>[^)\s]+)\)", re.M | re.S)


def page_names(docs):
    names, taken = {}, {}
    for page in sorted(docs.rglob("*.md")):
        rel = page.relative_to(docs)
        name = "--".join(rel.with_suffix("").parts) if rel.parts[0] in CODE_ROOTS else page.stem
        other = taken.setdefault(name.lower(), rel.as_posix())
        if other != rel.as_posix():
            raise ValueError("wiki page %r is both %s and %s" % (name, other, rel.as_posix()))
        names[rel.as_posix()] = name
    return names


def resolve(docs, names, rel, target):
    base, mark, fragment = target.partition("#")
    path = os.path.normpath(os.path.join(rel.parent.as_posix(), base))
    for key in (path, path + ".md"):
        if key in names:
            return names[key] + mark + fragment
    if base in names.values():
        return target
    if not path.startswith("..") and (docs / path).is_file():
        return path + mark + fragment
    raise ValueError("broken link %r in %s" % (target, rel.as_posix()))


def mirror(docs, wiki):
    names = page_names(docs)
    for source in sorted(p for p in docs.rglob("*") if p.is_file()):
        rel = source.relative_to(docs)
        if source.suffix != ".md":
            (wiki / rel).parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(source, wiki / rel)
            continue

        def rewrite(match):
            target = match.group("target")
            if match.group("code") or target.startswith(EXTERNAL):
                return match.group(0)
            return "](%s)" % resolve(docs, names, rel, target)

        text = TOKEN.sub(rewrite, source.read_text(encoding="utf-8"))
        (wiki / (names[rel.as_posix()] + ".md")).write_text(text, encoding="utf-8")


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit("usage: wiki_mirror.py DOCS WIKI")
    try:
        mirror(Path(sys.argv[1]), Path(sys.argv[2]))
    except ValueError as error:
        sys.exit("wiki_mirror: %s" % error)
