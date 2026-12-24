"""Split the program of the owner's dump into one assembly file for each object of versions/<v>/units.tsv.

    python3 -I tools/split.py ROOT VERSION

Reads   the dump cakeunbake.toml names for VERSION, ROOT/versions/VERSION/units.tsv, symbols.tsv and the
        source files under src/. A path whose pieces are all data has no source file: its object is linked as
        written here.
Writes  ROOT/asm/VERSION/<path>.<object>.s    the assembly of each object (generated, untracked)
        ROOT/build/VERSION/link.ld            the linker script that pins every piece at its address
        ROOT/build/VERSION/units.mk           the object lists the Makefile reads

Every instruction is written as a mnemonic and checked: the file is assembled again and compared with the
program's bytes. A word the assembler does not reproduce (a VU0 or MMI form it does not know, a branch that
leaves its object, data that looks like code) is written as `.word`, so a rebuild always matches.
"""
import collections
import os
import re
import struct
import subprocess
import sys
import tempfile

from cakeunbake.binary.elf import Elf

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from project import dump, load, read_rows  # noqa: E402
from report import active_source, dump_data_paths, dump_data_unit  # noqa: E402
from symbols import read_symbols, source_names  # noqa: E402

OBJDUMP = os.environ.get("OBJDUMP", "mips-linux-gnu-objdump")
AS = os.environ.get("AS", "mips-linux-gnu-as")
ASFLAGS = ["-EL", "-march=r5900", "-mabi=eabi", "-mno-pdr", "-G0", "--no-pad-sections"]
SECTIONS = [".text", ".vutext", ".data", ".rodata", ".lit4", ".sdata", ".sbss", ".bss"]
NOBITS = {".sbss", ".bss"}
BRANCH = set("""b bal beq bne beqz bnez bgez bgtz blez bltz bgezal bltzal beql bnel beqzl bnezl bgezl bgtzl blezl
bltzl bgezall bltzall bc0f bc0t bc0fl bc0tl bc1f bc1t bc1fl bc1tl bc2f bc2t bc2fl bc2tl""".split())
JUMP = {"j", "jal"}


def read_units(path):
    units = collections.OrderedDict()
    for r in read_rows(path):
        pieces = units.setdefault((r["path"], int(r["object"])), [])
        if r["region"] != "-":
            pieces.append((r["region"], int(r["start"], 16), int(r["end"], 16)))
    return units


def disassemble(elf_path):
    out = subprocess.run([OBJDUMP, "-d", "-z", "-m", "mips:5900", "-EL", "-M", "reg-names=numeric",
                          "--no-show-raw-insn", "--section=.text", elf_path],
                         check=True, capture_output=True, text=True).stdout
    insn = {}
    for line in out.splitlines():
        m = re.match(r"^\s*([0-9a-f]+):\t(.*)$", line)
        if not m:
            continue
        text = re.sub(r"\s*<[^>]*>\s*$", "", m.group(2))
        parts = text.split("\t", 1)
        insn[int(m.group(1), 16)] = (parts[0].strip(), parts[1].strip() if len(parts) > 1 else "")
    return insn


def code_words(lines, linemap):
    """The code words written as .word in one object's assembly, by section. linemap maps a 1-based line number to
    the (section, address) of the code word that line holds, so data lines are never counted."""
    count = collections.Counter()
    for ln, (sec, _addr) in linemap.items():
        if lines[ln - 1].lstrip().startswith(".word"):
            count[sec] += 1
    return count


def vu_words(pieces):
    """The VU microcode words of one object's pieces (name, section, start, end). The assembler has no VU
    instruction set, so every word of .vutext is written as .word."""
    return sum((b - a) // 4 for _name, sec, a, b in pieces if sec == ".vutext")


def write_if_changed(path, text):
    try:
        with open(path) as f:
            if f.read() == text:
                return
    except FileNotFoundError:
        pass
    # @PersistentWrite: the generated source file is read by the assembler and compared on the next run
    with open(path, "w") as f:
        f.write(text)


def section_directive(op, name, sec):
    if sec in NOBITS:
        return '\t%s %s,"aw",@nobits' % (op, name)
    if sec == ".text" or sec == ".vutext":
        return '\t%s %s,"ax",@progbits' % (op, name)
    if sec == ".rodata":
        return '\t%s %s,"a",@progbits' % (op, name)
    return '\t%s %s,"aw",@progbits' % (op, name)


def data_asm(splitter, name, sec, a, b, lo=None, hi=None):
    """Render a non-code piece or slice [lo, hi) for inclusion in a C unit."""
    lo = a if lo is None else lo
    hi = b if hi is None else hi
    lines = ["\t.set push", "\t.set noreorder", "\t.set noat",
             section_directive(".pushsection", name, sec), "\t.align 0"]
    if sec in NOBITS:
        splitter.emit_zero(lines, lo, hi)
    else:
        splitter.emit_data(lines, sec, lo, hi)
    lines.extend(["\t.popsection", "\t.set pop"])
    return lines


def function_asm(name, start, end, insn, symbols, auto, word):
    """Render a function body for inclusion in a C translation unit."""
    prefix = re.sub(r"[^A-Za-z0-9_]", "_", name)
    targets = set()
    for addr in range(start, end, 4):
        mn, ops = insn.get(addr, ("", ""))
        if mn in BRANCH:
            target = Splitter.target(ops)
            if target is not None and start <= target < end:
                targets.add(target)
    lines = ["\t.set noreorder", "\t.set noat", "\t.set push", "\t.set arch=r5900",
             "\t.pushsection .text,\"ax\",@progbits", "\t.p2align 3", "\t.globl " + name, name + ":"]
    for addr in range(start, end, 4):
        if addr in targets:
            lines.append(".L%s_%08x:" % (prefix, addr))
        mn, ops = insn.get(addr, ("", ""))
        text = mn
        if mn in BRANCH:
            target = Splitter.target(ops)
            if target not in targets:
                text = ".word\t0x%08x" % word(addr)
            else:
                text = (mn + "\t" + (ops[:ops.rindex(",") + 1] if "," in ops else "") +
                        ".L%s_%08x" % (prefix, target))
        elif mn in JUMP:
            target = Splitter.target(ops)
            text = mn + "\t" + (symbols.get(target, [auto.get(target, "0x%x" % target)])[0])
        elif mn == "move":
            text = "daddu\t" + ops + ",$0"
        elif ops:
            text += "\t" + ops
        if text.startswith(".word") or not mn or mn in (".word", "(bad)") or mn.startswith("."):
            text = ".word\t0x%08x" % word(addr)
        lines.append("\t" + text)
    lines.extend(["\t.popsection", "\t.set pop", "\t.set reorder", "\t.set at"])
    return lines


class Splitter:
    def __init__(self, root, version):
        self.root = root
        self.version = version
        self.elf_path = dump(root, load(root), version)
        self.elf = Elf.read(self.elf_path)
        self.units = read_units(os.path.join(root, "versions", version, "units.tsv"))
        self.data_paths = dump_data_paths(os.path.join(root, "versions", version, "units.tsv"))
        self.symbols, self.functions = read_symbols(os.path.join(root, "versions", version, "symbols.tsv"))
        self.source_names = source_names(os.path.join(root, "versions", version, "symbols.tsv"), self.units)
        self.names = {}  # label to source name of the object whose data includes are being written
        self.insn = disassemble(self.elf_path)
        self.text = self.elf.section(".text")
        self.sec_bytes = {n: self.elf.section_bytes(self.elf.section(n)) for n in SECTIONS}
        self.sec_addr = {n: self.elf.section(n).addr for n in SECTIONS}
        # code pieces: where a jump target gets a label
        self.code = sorted((a, b) for pcs in self.units.values() for s, a, b in pcs if s == ".text")
        self.auto = {}
        for a in sorted(self.insn):
            mn, ops = self.insn[a]
            if mn in JUMP:
                t = self.target(ops)
                if t is not None and self.in_code(t) and t not in self.symbols:
                    self.auto[t] = "func_%08x" % t
        self.fallback = set()
        fb_path = os.path.join(root, "versions", version, "asm_fallback.txt")
        if os.path.isfile(fb_path):
            with open(fb_path) as f:
                for line in f:
                    s = line.split("#", 1)[0].strip()
                    if s:
                        self.fallback.add(s)

    def is_fallback(self, path, ob):
        return path in self.fallback or ("%s.%d" % (path, ob)) in self.fallback

    @staticmethod
    def target(ops):
        m = re.match(r"^(?:.*,)?([0-9a-f]+)$", ops)
        return int(m.group(1), 16) if m else None

    def in_code(self, t):
        return any(a <= t < b for a, b in self.code)

    def word(self, sec, addr):
        o = addr - self.sec_addr[sec]
        return int.from_bytes(self.sec_bytes[sec][o:o + 4], "little")

    def piece_names(self, pcs):
        seen = collections.Counter()
        out = []
        for sec, a, b in pcs:
            k = seen[sec]
            seen[sec] += 1
            out.append((sec if k == 0 else "%s.p%d" % (sec, k), sec, a, b))
        return out

    def labels_at(self, addr):
        names = list(self.symbols.get(addr, []))
        if addr in self.auto:
            names.append(self.auto[addr])
        return names

    def emit(self, pcs, bad):
        """The lines of one object. bad holds (section, address) words written as .word."""
        lines = ["# TimeSplitters (%s). Generated from the owner's " "dump by tools/split.py. Not tracked." % self.version,
                 "\t.set noreorder", "\t.set noat", "\t.set nomacro"]
        linemap = {}
        for name, sec, a, b in self.piece_names(pcs):
            lines.append(section_directive(".section", name, sec))
            lines.append("\t.align 0")
            if sec == ".text":
                self.emit_code(lines, linemap, sec, a, b, bad)
            elif sec in NOBITS:
                self.emit_zero(lines, a, b)
            else:
                self.emit_data(lines, sec, a, b)
        return lines, linemap

    def emit_labels(self, lines, addr):
        for n in self.labels_at(addr):
            name, binding = self.names.get(n, (n, "global"))
            # A .extern size line exports its name, so a static says that it stays in its object.
            lines.append("\t.%s %s" % ("globl" if binding == "global" else "local", name))
            lines.append("%s:" % name)

    def emit_code(self, lines, linemap, sec, a, b, bad):
        targets = set()
        for addr in range(a, b, 4):
            mn, ops = self.insn.get(addr, ("", ""))
            if mn in BRANCH:
                t = self.target(ops)
                if t is not None and a <= t < b and (sec, addr) not in bad:
                    targets.add(t)
        for addr in range(a, b, 4):
            self.emit_labels(lines, addr)
            if addr in targets:
                lines.append(".L%08x:" % addr)
            mn, ops = self.insn.get(addr, ("", ""))
            w = self.word(sec, addr)
            text = None
            if (sec, addr) not in bad and mn and mn not in (".word", "(bad)") and not mn.startswith("."):
                text = mn
                if mn in BRANCH:
                    t = self.target(ops)
                    if t in targets:
                        text += "\t" + ops[:ops.rindex(",") + 1] + ".L%08x" % t if "," in ops else "\t.L%08x" % t
                    else:
                        text = None
                elif mn in JUMP:
                    t = self.target(ops)
                    names = self.labels_at(t)
                    text += "\t" + (names[0] if names else "0x%x" % t)
                elif mn == "move":
                    text = "daddu\t" + ops + ",$0"
                elif ops:
                    text += "\t" + ops
            if text is None:
                text = ".word\t0x%08x" % w
            lines.append("\t" + text)
            linemap[len(lines)] = (sec, addr)

    def label_cuts(self, a, b):
        cuts = sorted(x for x in self.symbols if a < x < b)
        return cuts

    def emit_data(self, lines, sec, a, b):
        cuts = [a] + self.label_cuts(a, b) + [b]
        for lo, hi in zip(cuts, cuts[1:]):
            self.emit_labels(lines, lo)
            addr = lo
            while addr < hi and addr % 4:
                lines.append("\t.byte\t0x%02x" % self.sec_bytes[sec][addr - self.sec_addr[sec]])
                addr += 1
            while addr + 4 <= hi:
                n = min(4, (hi - addr) // 4)
                words = [self.word(sec, addr + 4 * i) for i in range(n)]
                lines.append("\t.word\t" + ", ".join("0x%08x" % w for w in words))
                addr += 4 * n
            while addr < hi:
                lines.append("\t.byte\t0x%02x" % self.sec_bytes[sec][addr - self.sec_addr[sec]])
                addr += 1

    def emit_zero(self, lines, a, b):
        cuts = [a] + self.label_cuts(a, b) + [b]
        for lo, hi in zip(cuts, cuts[1:]):
            self.emit_labels(lines, lo)
            lines.append("\t.space\t%d" % (hi - lo))

    def assemble(self, asm_path, obj_path):
        r = subprocess.run([AS] + ASFLAGS + [asm_path, "-o", obj_path], capture_output=True, text=True)
        return r.returncode, r.stderr

    def verify(self, obj_path, pcs):
        obj = Elf.read(obj_path)
        wrong = set()
        for name, sec, a, b in self.piece_names(pcs):
            s = obj.section(name)
            if s is None or s.size != b - a:
                return None
            if sec in NOBITS:
                continue
            want = self.sec_bytes[sec][a - self.sec_addr[sec]:b - self.sec_addr[sec]]
            have = obj.section_bytes(s)
            if have != want:
                for i in range(0, b - a, 4):
                    h, w = have[i:i + 4], want[i:i + 4]
                    if h != w:
                        if sec == ".text" and (int.from_bytes(w, "little") >> 26) in (2, 3) and \
                                int.from_bytes(h, "little") >> 26 == int.from_bytes(w, "little") >> 26:
                            continue  # a jump to a symbol: the linker fills the target
                        wrong.add((sec, a + i))
        return wrong

    def write_function_includes(self, asm_root):
        fn_root = os.path.join(asm_root, "fn")
        # @PersistentWrite: the function include folder is read by the assembler on every later build
        os.makedirs(fn_root, exist_ok=True)
        for _, start, size, label in self.functions:
            body = function_asm(label, start, start + size, self.insn, self.symbols, self.auto,
                                lambda addr: self.word(".text", addr))
            write_if_changed(os.path.join(fn_root, label + ".s"), "\n".join(body) + "\n")
        # An incremental split can still have the ambiguous include from a previous build.
        retired = {fn.name + ".s" for fn in self.functions if fn.name != fn.label}
        for filename in retired.intersection(os.listdir(fn_root)):
            os.remove(os.path.join(fn_root, filename))

    def run(self):
        asm_root = os.path.join(self.root, "asm", self.version)
        self.write_function_includes(asm_root)
        bdir = os.path.join(self.root, "build", self.version)
        # @PersistentWrite: the build folder holds the objects and link script that the next build reads
        os.makedirs(bdir, exist_ok=True)
        stats = collections.Counter()
        with tempfile.TemporaryDirectory() as tmp:
            for (path, ob), pcs in self.units.items():
                if not pcs:
                    continue
                asm_path = os.path.join(asm_root, "%s.%d.s" % (path, ob))
                # @PersistentWrite: the unit source folder is read by the assembler on every later build
                os.makedirs(os.path.dirname(asm_path), exist_ok=True)
                bad = set()
                for _round in range(12):
                    lines, linemap = self.emit(pcs, bad)
                    # @PersistentWrite: the unit assembly source is read by the assembler and kept for rebuilds
                    with open(asm_path, "w") as f:
                        f.write("\n".join(lines) + "\n")
                    obj = os.path.join(tmp, "x.o")
                    rc, err = self.assemble(asm_path, obj)
                    if rc:
                        added = False
                        for m in re.finditer(r":(\d+): Error", err):
                            k = linemap.get(int(m.group(1)))
                            if k and k not in bad:
                                bad.add(k)
                                added = True
                        if not added:
                            raise SystemExit("assembler failed on %s:\n%s" % (asm_path, err[:2000]))
                        continue
                    wrong = self.verify(obj, pcs)
                    if wrong is None:
                        raise SystemExit("section sizes differ in %s" % asm_path)
                    if not wrong - bad and not wrong:
                        break
                    if not (wrong - bad):
                        raise SystemExit("cannot reproduce %s" % asm_path)
                    bad |= wrong
                else:
                    raise SystemExit("no fixed point for %s" % asm_path)
                for sec, n in code_words(lines, linemap).items():
                    stats["words as .word"] += n
                    stats["words as .word in " + sec] += n
                vu = vu_words(self.piece_names(pcs))
                if vu:
                    stats["words as .word"] += vu
                    stats["words as .word in .vutext"] += vu
                stats["objects"] += 1
                self.names = self.source_names.get((path, ob), {})
                self.write_data_includes(asm_root, path, ob, pcs)
                self.names = {}
        self.write_build(bdir)
        return stats

    def write_data_includes(self, asm_root, path, ob, pcs):
        if dump_data_unit(self.root, path, self.data_paths):
            return  # linked as the whole object: no source file includes a piece of it
        data_dir = os.path.join(asm_root, "data", "%s.%d" % (path, ob))
        by_tag = {}
        for name, sec, a, b in self.piece_names(pcs):
            if sec == ".text":
                continue
            tag = name.lstrip(".")
            by_tag[tag] = (name, sec, a, b)
            # @PersistentWrite: the data source folder is read by the assembler on every later build
            os.makedirs(data_dir, exist_ok=True)
            body = data_asm(self, name, sec, a, b)
            write_if_changed(os.path.join(data_dir, "%s.s" % tag), "\n".join(body) + "\n")
        src_path = os.path.join(self.root, "src", path)
        if not by_tag or not os.path.exists(src_path) or self.is_fallback(path, ob):
            return
        with open(src_path) as f:
            stub = active_source(f.read(), self.version, ob)
        prefix = "asm/data/%s.%d/" % (path, ob)
        pat = re.compile(r'\.include\s+\\?"' + re.escape(prefix) + r'([A-Za-z0-9_.]+)\.([0-9a-fA-F]+)_([0-9a-fA-F]+)\.s\\?"')
        for m in pat.finditer(stub):
            tag, lo_s, hi_s = m.group(1), m.group(2), m.group(3)
            if tag not in by_tag:
                continue
            name, sec, a, b = by_tag[tag]
            lo, hi = a + int(lo_s, 16), a + int(hi_s, 16)
            if lo < a or hi > b or lo > hi:
                raise SystemExit("data slice %s out of bounds for %s piece %s (0x%x..0x%x)" % (m.group(0), path, name, a, b))
            body = data_asm(self, name, sec, a, b, lo, hi)
            write_if_changed(os.path.join(data_dir, "%s.%s_%s.s" % (tag, lo_s, hi_s)), "\n".join(body) + "\n")

    def write_build(self, bdir):
        asm_objs, c_objs = [], []
        order = collections.defaultdict(list)
        for (path, ob), pcs in self.units.items():
            for name, sec, a, b in self.piece_names(pcs):
                order[sec].append((a, path, ob, name))
            if not pcs:
                continue
            if dump_data_unit(self.root, path, self.data_paths):
                asm_objs.append("%s.%d" % (path, ob))
                continue
            with open(os.path.join(self.root, "src", path)) as f:
                stub = active_source(f.read(), self.version, ob)
            use_asm = "asm/%s.%d.s" % (path, ob) in stub or self.is_fallback(path, ob)
            (asm_objs if use_asm else c_objs).append("%s.%d" % (path, ob))
        script = ["/* Generated by tools/split.py from versions/%s/units.tsv. Pins every piece at its address. */" % self.version,
                  "_gp = 0x%08x;" % struct.unpack_from("<I", self.elf.section_bytes(self.elf.section(".reginfo")), 20)[0],
                  "SECTIONS", "{"]
        for sec in SECTIONS:
            items = sorted(order[sec])
            first = items[0][0]
            flag = " (NOLOAD)" if sec in NOBITS else ""
            script.append("  %s 0x%08x%s : SUBALIGN(1)" % (sec, first, flag))
            script.append("  {")
            for a, path, ob, name in items:
                script.append("    . = 0x%x;" % (a - first))
                script.append("    build/%s/obj/%s.%d.o(%s)" % (self.version, path, ob, name))
            script.append("    . = 0x%x;" % self.elf.section(sec).size)
            script.append("  }")
        script.append("  /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.gnu.attributes) *(.mdebug*) *(.pdr) *(.comment) *(.note*) }")
        script.append("}")
        # @PersistentWrite: the link script is read by the linker on every later build
        with open(os.path.join(bdir, "link.ld"), "w") as f:
            f.write("\n".join(script) + "\n")
        # @PersistentWrite: units.mk is read by make on every later build
        with open(os.path.join(bdir, "units.mk"), "w") as f:
            f.write("# Generated by tools/split.py.\n")
            f.write("ASM_OBJS := %s\n" % " ".join("build/%s/obj/%s.o" % (self.version, o) for o in asm_objs))
            f.write("C_OBJS := %s\n" % " ".join("build/%s/obj/%s.o" % (self.version, o) for o in c_objs))
            f.write("UNITS := $(ASM_OBJS) $(C_OBJS)\n")


def main():
    if len(sys.argv) != 3:
        raise SystemExit("usage: split.py ROOT VERSION")
    stats = Splitter(os.path.abspath(sys.argv[1]), sys.argv[2]).run()
    by_sec = ", ".join("%s %d" % (k[len("words as .word in "):], v) for k, v in sorted(stats.items())
                       if k.startswith("words as .word in "))
    print("split: %d objects, %d code words written as .word%s" % (stats["objects"], stats["words as .word"],
                                                                   " (%s)" % by_sec if by_sec else ""))


if __name__ == "__main__":
    main()
