"""Download the EE compiler into ROOT/toolchain/ee-gcc and its runner to ROOT/toolchain/wibo, each checked against
its pinned SHA256.

    python3 -I tools/toolchain.py ROOT

The binary names the compiler's build tree (/usr/local/sce/ee/gcc, gcc2_compiled) and no version. The program saves
registers with sd in every frame, as ee-gcc2.9-991111 of the decomp.me compiler set does and 2.95.2-273a does not
(it writes sq). crcCalc and crcCheck of util/crc.c come out byte for byte. The archive holds Windows programs: wibo
runs them on x86_64 Linux (CC in the Makefile).
"""
import hashlib
import io
import os
import sys
import tarfile
import urllib.request

URL = "https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.9-991111.tar.gz"
SHA256 = "9ebbb042eb1e5d33d772293c5e9286a54dbec29865a3d7fbb398c97436f33583"
WIBO_URL = "https://github.com/decompals/wibo/releases/download/1.3.0/wibo-x86_64"
WIBO_SHA256 = "450e321223362a4c09ddc8606f9d6a5722965c290661be20012a4933740dd3c3"


def fetch(url, sha256):
    data = urllib.request.urlopen(url, timeout=120).read()
    if hashlib.sha256(data).hexdigest() != sha256:
        raise SystemExit("the download of %s does not match its pinned sha256" % url)
    return data


def main():
    root = os.path.abspath(sys.argv[1])
    dest = os.path.join(root, "toolchain", "ee-gcc")
    wibo = os.path.join(root, "toolchain", "wibo")
    archive = fetch(URL, SHA256)
    runner = fetch(WIBO_URL, WIBO_SHA256)
    # @PersistentWrite: the unpacked toolchain folder is read by every later build after a restart
    os.makedirs(dest, exist_ok=True)
    with tarfile.open(fileobj=io.BytesIO(archive)) as t:
        t.extractall(dest, filter="data")
    # @PersistentWrite: every later compile starts through this program
    with open(wibo, "wb") as f:
        f.write(runner)
    os.chmod(wibo, 0o755)
    print("toolchain: %s with %s" % (dest, wibo))


if __name__ == "__main__":
    main()
