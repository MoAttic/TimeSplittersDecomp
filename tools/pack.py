"""Write the program from the linked objects and the dump's own container.

    python3 -I tools/pack.py DUMP_ELF LINKED_ELF OUTPUT

No linker writes the headers, .reginfo, .mdebug, .stab, .symtab, .strtab, .shstrtab or the 20 .DVP overlay
sections of the original again. They are the dump's bytes. The loaded sections the units hold (.text, .vutext,
.data, .rodata, .lit4, .sdata) are the linked objects' bytes, put at the dump's file offsets, and the two zeroed
sections (.sbss, .bss) must stand at the dump's address and size. The output equals the dump's program when
every unit rebuilds its bytes, and `cakeunbake verify` checks it against the SHA-256 of record.
"""
import os
import sys

from cakeunbake.binary.elf import Elf

BUILT = [".text", ".vutext", ".data", ".rodata", ".lit4", ".sdata"]
ZEROED = [".sbss", ".bss"]


def main():
    if len(sys.argv) != 4:
        raise SystemExit(__doc__)
    dump_path, linked_path, out_path = sys.argv[1:4]
    dump = Elf.read(dump_path)
    linked = Elf.read(linked_path)
    out = bytearray(dump.data)
    for name in BUILT + ZEROED:
        d, s = dump.section(name), linked.section(name)
        if (d.addr, d.size) != (s.addr, s.size):
            raise SystemExit("%s: built at 0x%x size 0x%x, the dump has 0x%x size 0x%x" % (name, s.addr, s.size, d.addr, d.size))
        if name in BUILT:
            out[d.offset:d.offset + d.size] = linked.section_bytes(s)
    # @PersistentWrite: the output directory must exist for the packed image that tools and the next run read
    os.makedirs(os.path.dirname(os.path.abspath(out_path)), exist_ok=True)
    # @PersistentWrite: the packed image is read by cakeunbake verify and the emulator after a restart
    with open(out_path, "wb") as f:
        f.write(out)


if __name__ == "__main__":
    main()
