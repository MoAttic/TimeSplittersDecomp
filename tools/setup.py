"""Make the program from the owner's own dump.

    python3 -I tools/setup.py ROOT [VERSION]

Looks in ROOT/roms/ (or the folder named by the TS_DUMP variable) for, in this order:
  <version>/<program> or <program>   the program itself
  *.cue, *.bin, *.iso                a disc image (raw 2352 byte sectors or plain 2048 byte sectors)
  *.chd                              a CHD, read with `chdman extractcd` (the CHDMAN variable names it)
The PlayStation 2 plugin of cakeunbake reads the program out of a disc image. This writes the dump path
cakeunbake.toml names for the version, checked against its SHA-256 of record. Nothing here is tracked.
"""
import glob
import hashlib
import os
import shutil
import subprocess
import sys
from pathlib import Path

from cakeunbake.plugin import PluginError
from cakeunbake.plugins.ps2 import plugin as ps2
from cakeunbake.project import Version

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from project import dump, load, versions  # noqa: E402


def program_of(image, version, name):
    """The program a disc image holds under name, or None when the image is no disc or lacks it."""
    with open(image, "rb") as f:
        data = f.read()
    try:
        return ps2.unpack(data, Version(name=version, dump=Path(image), program=name)).data
    except (PluginError, FileNotFoundError):
        return None


def main():
    root = os.path.abspath(sys.argv[1])
    version = sys.argv[2] if len(sys.argv) > 2 else "us-2.0"
    project = load(root)
    known = versions(project)
    if version not in known:
        raise SystemExit("unknown version %s in cakeunbake.toml" % version)
    name = known[version]["program"]
    want = known[version]["hash"]
    folder = os.environ.get("TS_DUMP") or os.path.join(root, "roms")
    out = dump(root, project, version)

    def done(data):
        digest = hashlib.sha256(data).hexdigest()
        if digest != want:
            return False, digest
        # @PersistentWrite: the output directory must exist for the extracted file that later builds read
        os.makedirs(os.path.dirname(out), exist_ok=True)
        # @PersistentWrite: the extracted input file is read by every later build and split run
        with open(out, "wb") as f:
            f.write(data)
        print("setup: %s (%s), %d bytes, sha256 %s" % (out, version, len(data), digest))
        return True, digest

    seen_digests = []
    for cand in (os.path.join(folder, version, name), os.path.join(folder, name)):
        if os.path.isfile(cand):
            with open(cand, "rb") as f:
                ok, digest = done(f.read())
            if ok:
                return
            seen_digests.append((cand, digest))

    for pattern in ("*.cue", "*.bin", "*.iso"):
        for image in sorted(glob.glob(os.path.join(folder, pattern))):
            if image.endswith(".cue"):
                image = image[:-4] + ".bin"
                if not os.path.isfile(image):
                    continue
            data = program_of(image, version, name)
            if data is None:
                continue
            ok, digest = done(data)
            if ok:
                return
            seen_digests.append((image, digest))

    for chd in sorted(glob.glob(os.path.join(folder, "*.chd"))):
        chdman = os.environ.get("CHDMAN") or shutil.which("chdman")
        if not chdman:
            raise SystemExit("a CHD needs chdman (the mame-tools package); set CHDMAN or put it on PATH")
        work = os.path.join(root, "build", "disc")
        # @PersistentWrite: the disc work folder holds the cue and bin files that chdman reads on the next run
        os.makedirs(work, exist_ok=True)
        cue, binary = os.path.join(work, "disc.cue"), os.path.join(work, "disc.bin")
        subprocess.run([chdman, "extractcd", "-f", "-i", chd, "-o", cue, "-ob", binary], check=True)
        try:
            data = program_of(binary, version, name)
            if data is not None:
                ok, digest = done(data)
                if ok:
                    return
                seen_digests.append((chd, digest))
        finally:
            for p in (cue, binary):
                if os.path.exists(p):
                    os.remove(p)

    if seen_digests:
        raise SystemExit("the program of %s has sha256 %s, cakeunbake.toml names %s for %s" % (
            seen_digests[-1][0], seen_digests[-1][1], want, version))
    raise SystemExit("no dump found in %s for %s: put %s, a disc image or a CHD there" % (folder, version, name))


if __name__ == "__main__":
    main()
