"""Download the EE compilers and wibo into ROOT/toolchain, each checked against its pinned SHA256.

    python3 -I tools/toolchain.py ROOT

ee-gcc         ee-gcc2.9-991111-01 builds the game, newlib, libgcc and most library units. The binary names the compiler's
               build tree (/usr/local/sce/ee/gcc, gcc2_compiled) and no version. The program saves registers with sd in
               every frame, as this release of the decomp.me compiler set does and 2.95.2-273a does not (it writes sq).
               crcCalc and crcCheck of util/crc.c come out byte for byte. floatMul of mapmaker/mm_draw.c and glassSetQuad
               of fx/particle.c come out of plain C with this release and not with 2.9-991111.
ee-gcc-990721  ee-gcc2.9-990721 builds the Sony library units that toolchain.sdk of cakeunbake.toml names, and no other.
               VSync, VSync2 and the pad requests of the library come out byte for byte from plain C with this release
               alone.

Both archives hold 32 bit Linux programs, which need the i386 C library and no runner.

ee-gcc-991111  ee-gcc2.9-991111 builds only the units that toolchain.previous of cakeunbake.toml still names. The archive
               holds Windows programs, which wibo runs on x86_64 Linux. Both go with the last of those units.
"""
import hashlib
import io
import os
import shutil
import sys
import tarfile
import urllib.request

RELEASES = "https://github.com/decompme/compilers/releases/download/compilers/"
COMPILERS = (
    ("ee-gcc", RELEASES + "ee-gcc2.9-991111-01.tar.xz",
     "ed684fd98f89d36b0121caab311052089103e3b36241fcef4338cc9ea41c75b8"),
    ("ee-gcc-990721", RELEASES + "ee-gcc2.9-990721.tar.xz",
     "ad2ea68afff2be25d21a1d51a75e8a0eea8f259018e6580622355cd01b95676b"),
    ("ee-gcc-991111", RELEASES + "ee-gcc2.9-991111.tar.gz",
     "9ebbb042eb1e5d33d772293c5e9286a54dbec29865a3d7fbb398c97436f33583"),
)
WIBO_URL = "https://github.com/decompals/wibo/releases/download/1.3.0/wibo-x86_64"
WIBO_SHA256 = "450e321223362a4c09ddc8606f9d6a5722965c290661be20012a4933740dd3c3"


def fetch(url, sha256):
    data = urllib.request.urlopen(url, timeout=120).read()
    if hashlib.sha256(data).hexdigest() != sha256:
        raise SystemExit("the download of %s does not match its pinned sha256" % url)
    return data


def main():
    root = os.path.abspath(sys.argv[1])
    archives = [(name, fetch(url, sha256)) for name, url, sha256 in COMPILERS]
    runner = fetch(WIBO_URL, WIBO_SHA256)
    for name, archive in archives:
        dest = os.path.join(root, "toolchain", name)
        # A folder of another release goes, so that no file of it stays beside the pinned one.
        shutil.rmtree(dest, ignore_errors=True)
        # @PersistentWrite: the unpacked toolchain folder is read by every later build after a restart
        os.makedirs(dest, exist_ok=True)
        with tarfile.open(fileobj=io.BytesIO(archive)) as t:
            t.extractall(dest, filter="data")
        print("toolchain: %s" % dest)
    wibo = os.path.join(root, "toolchain", "wibo")
    # @PersistentWrite: the units of toolchain.previous are compiled through this program
    with open(wibo, "wb") as f:
        f.write(runner)
    os.chmod(wibo, 0o755)
    print("toolchain: %s" % wibo)


if __name__ == "__main__":
    main()
