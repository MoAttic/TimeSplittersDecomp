"""Make the disc image and the program from the owner's own dump.

    python3 -I tools/setup.py ROOT [VERSION]

Looks in ROOT/roms/<version>/ and then ROOT/roms/ (the folder named by the TS_DUMP variable replaces ROOT/roms) for:
  *.chd, *.bin, *.iso       a disc image, read by cakeunbake. It is written as raw sectors to the disc path
                            cakeunbake.toml names, checked against disc_hash, and its program is extracted
  <program>                 the program itself, when no disc image holds it
The program path cakeunbake.toml names is checked against its SHA-256 of record. Nothing here is tracked.
"""
import glob
import hashlib
import os
import sys
from pathlib import Path

from cakeunbake.phase1 import disc
from cakeunbake.project import load as load_project
from cakeunbake_ps2 import plugin as ps2

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from project import dump, load, versions  # noqa: E402

PATTERNS = ("*.chd", "*.bin", "*.iso")


def write(path, data):
    # @PersistentWrite: the output directory must exist for the extracted file that later builds read
    os.makedirs(os.path.dirname(path), exist_ok=True)
    # @PersistentWrite: the extracted input file is read by every later build, split and report run
    with open(path, "wb") as f:
        f.write(data)
    print("setup: %s, %d bytes, sha256 %s" % (path, len(data), hashlib.sha256(data).hexdigest()))


def program_of(volume, version):
    """The program the volume of a disc holds under the version's name, or None when it lacks it."""
    try:
        return ps2.unpack(volume, version).data
    except FileNotFoundError:
        return None


def from_images(folders, version, want, disc_path, out):
    """True when a disc image of the folders gave the disc and the program."""
    for folder in folders:
        for pattern in PATTERNS:
            for image in sorted(glob.glob(os.path.join(folder, pattern))):
                raw = disc.read_raw(Path(image))
                data = program_of(disc.volume_of(raw), version)
                if data is None or hashlib.sha256(data).hexdigest() != want:
                    continue
                if disc.digest(raw) != version.fact("disc_hash"):
                    raise SystemExit("setup: %s holds the program of %s and hashes to %s, not to disc_hash %s" % (
                        image, version.name, disc.digest(raw), version.fact("disc_hash")))
                if os.path.abspath(image) != disc_path:
                    write(disc_path, raw)
                write(out, data)
                return True
    return False


def main():
    root = os.path.abspath(sys.argv[1])
    name = sys.argv[2] if len(sys.argv) > 2 else "us-2.0"
    project = load(root)
    known = versions(project)
    if name not in known:
        raise SystemExit("unknown version %s in cakeunbake.toml" % name)
    program = known[name]["program"]
    want = known[name]["hash"]
    base = os.environ.get("TS_DUMP") or os.path.join(root, "roms")
    folders = (os.path.join(base, name), base)
    out = dump(root, project, name)
    version = next(v for v in load_project(Path(root)).versions if v.name == name)

    if from_images(folders, version, want, os.path.join(root, version.fact("disc")), out):
        return

    for folder in folders:
        candidate = os.path.join(folder, program)
        if os.path.isfile(candidate):
            with open(candidate, "rb") as f:
                data = f.read()
            if hashlib.sha256(data).hexdigest() != want:
                raise SystemExit("setup: %s does not hash to %s, the program of %s" % (candidate, want, name))
            write(out, data)
            return

    raise SystemExit("no dump found in %s for %s: put a disc image (CHD, BIN or ISO) or %s there" % (
        base, name, program))


if __name__ == "__main__":
    main()
