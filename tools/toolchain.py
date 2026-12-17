"""Download the EE compiler into ROOT/toolchain/ee-gcc and check it against its pinned SHA256.

    python3 -I tools/toolchain.py ROOT

The binary names the compiler's build tree (/usr/local/sce/ee/gcc, gcc2_compiled) and no version. The program saves
registers with sd in every frame, as ee-gcc2.9-991111 of the decomp.me compiler set does and 2.95.2-273a does not
(it writes sq). crcCalc and crcCheck of util/crc.c come out byte for byte. The archive holds Windows programs: run
them with wine (CC in local.mk).
"""
import hashlib
import io
import os
import sys
import tarfile
import urllib.request

URL = "https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.9-991111.tar.gz"
SHA256 = "9ebbb042eb1e5d33d772293c5e9286a54dbec29865a3d7fbb398c97436f33583"


def main():
    root = os.path.abspath(sys.argv[1])
    dest = os.path.join(root, "toolchain", "ee-gcc")
    data = urllib.request.urlopen(URL, timeout=120).read()
    if hashlib.sha256(data).hexdigest() != SHA256:
        raise SystemExit("the download does not match its pinned sha256")
    # @PersistentWrite: the unpacked toolchain folder is read by every later build after a restart
    os.makedirs(dest, exist_ok=True)
    with tarfile.open(fileobj=io.BytesIO(data)) as t:
        t.extractall(dest, filter="data")
    print("toolchain: %s" % dest)


if __name__ == "__main__":
    main()
