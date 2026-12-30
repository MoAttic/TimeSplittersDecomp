"""Compile one C unit: the EE compiler writes assembly and an assembler makes the object.

    python3 -I tools/cc.py OUT.o SRC.c {ee-as,gnu} CC words -- AS words

With ee-as the assembler is one of Sony. It takes the text of the compiler as it stands.
With gnu it is the GNU assembler, and the passes of this file change the text so that it gives what Sony's assembler makes of it. The
compiler lists each extern size after its first use. The GNU assembler needs it before, to address a small variable from the global
pointer, so the .extern lines move to the top.
"""
import os
import re
import shlex
import struct
import subprocess
import sys


BRANCH = re.compile(r"^(b\w*|j|jr|jal|jalr)$")
UNCONDITIONAL = re.compile(r"^(b|j|jr)$")
STORE = re.compile(r"^(s[bhwdq]|sw[cl]\d|sd[cl]\d|s\.s|s\.d|mtc[012]|dmtc[012]|c\.\w+\.\w|mult\w*|div\w*)$")
LOADS = re.compile(r"^(mfc1)$")


def insn(line):
    """Mnemonic and operand words of an instruction line, or None."""
    t = line.split("#")[0].strip()
    if not t or t.endswith(":") or t.startswith("."):
        return None
    m = t.split(None, 1)
    ops = [o.strip() for o in m[1].split(",")] if len(m) > 1 else []
    return m[0], ops


def reads(i, reg):
    op, ops = i
    src = ops if (BRANCH.match(op) or STORE.match(op)) else ops[1:]
    return any(reg in re.split(r"[(),\s]+", o) for o in src)


def hazards(body):
    """The Sony assembler puts a nop between mfc1 and a branch or jump that reads the moved register at once. Any
    other instruction reads it with no nop between. Loads with lwc1, li.s and l.s get none. The GNU assembler for
    mips4 puts none. When the delay slot of j or jr reads the loaded register, the Sony assembler moves it ahead of
    the jump and leaves a nop in the slot."""
    out = list(body)
    n = len(out) - 1
    while n >= 0:
        i = insn(out[n])
        if i and LOADS.match(i[0]):
            reg = i[1][0]
            want = 1 if i[0] == "mfc1" else 2
            idx = []
            j = n + 1
            while j < len(out) and len(idx) < 2:
                if insn(out[j]):
                    idx.append(j)
                elif out[j].strip().endswith(":"):
                    break
                j += 1
            if idx:
                k1 = insn(out[idx[0]])
                k2 = insn(out[idx[1]]) if len(idx) > 1 else None
                if BRANCH.match(k1[0]) and reads(k1, reg):
                    out[idx[0]:idx[0]] = ["\tnop"] * want
                elif k2 and BRANCH.match(k1[0]) and k1[0] in ("j", "jr") and reads(k2, reg):
                    d, br = out[idx[1]], out[idx[0]]
                    out[idx[0]:idx[1] + 1] = ["\tnop"] * want + [d, br, "\tnop"]
        n -= 1
    return out


def label_nops(body):
    """Pad a fallthrough lw before a label whose branch reads the loaded register.
    Stack reloads, loads that replace their own base and immediate reloads
    of the word just stored need no extra word.
    An aligned loop comparing a loaded pointer for equality with its base
    uses the alignment alone. A nonnegative test also needs no pad.
    After a branch the assembler fills its slot and aligns the next loop itself."""
    out = list(body)
    n = 0
    while n < len(out):
        i = insn(out[n])
        if i and i[0] == "lw" and len(i[1]) == 2:
            reg, address = i[1]
            prev = insn(out[n - 1]) if n else None
            if prev and prev[0] == "sw" and prev[1][1:] == [address]:
                n += 1
                continue
            if address.endswith(("($sp)", "($29)", f"({reg})")):
                n += 1
                continue
            k = n + 1
            aligned = False
            while k < len(out) and not insn(out[k]) and not out[k].strip().endswith(":"):
                if out[k].lstrip().startswith(".p2align"):
                    aligned = True
                k += 1
            if k < len(out) and out[k].strip().endswith(":"):
                m = k + 1
                while m < len(out) and (not insn(out[m])):
                    m += 1
                j = insn(out[m]) if m < len(out) else None
                compares_base = (aligned and j and j[0] == "beq"
                                 and any(address.endswith(f"({op})") for op in j[1][:2]))
                if (j and BRANCH.match(j[0]) and j[0] not in ("bgez", "bgezl")
                        and reads(j, reg) and not compares_base
                        and not is_branch_delay_slot(out, n, BRANCH if aligned else UNCONDITIONAL)):
                    out.insert(n + 1, "\tnop")
        n += 1
    return out


def compare_nops(body):
    """The compiler marks the delay after a float compare with a #nop comment. The Sony assembler makes it a nop.
    When a float compare sits just before a label followed by bc1t/bc1f/bc1tl/bc1fl with no #nop, the Sony assembler
    also puts a nop ahead of the label."""
    out = list(body)
    n = 0
    while n < len(out):
        i = insn(out[n])
        if i and re.match(r"^c\.\w+\.s$", i[0]):
            if n + 1 < len(out) and out[n + 1].strip() == "#nop":
                out[n + 1] = "\tnop"
            else:
                k = n + 1
                while k < len(out) and not insn(out[k]) and not out[k].strip().endswith(":"):
                    k += 1
                if k < len(out) and out[k].strip().endswith(":"):
                    m = k + 1
                    while m < len(out) and not insn(out[m]):
                        m += 1
                    j = insn(out[m]) if m < len(out) else None
                    if j and re.match(r"^bc1[tf]l?$", j[0]):
                        out.insert(k, "\tnop")
                        n += 1
        n += 1
    return out


def is_branch_delay_slot(out, k, branches=BRANCH):
    j = k - 1
    while j >= 0:
        s = out[j].strip()
        if not s or s.startswith("#") or s.startswith("."):
            j -= 1
            continue
        if s.endswith(":"):
            return False
        prev = insn(out[j])
        return bool(prev and branches.match(prev[0]))
    return False


def float_bits(text):
    try:
        return struct.unpack("<I", struct.pack("<f", float(text)))[0]
    except (ValueError, OverflowError):
        return None


def lui_constant(text):
    """GNU as already uses lui and mtc1 for nonzero floats with a zero low half."""
    bits = float_bits(text)
    return bool(bits) and bits & 0xFFFF == 0


def shifted_double(text):
    """A nonzero double with a zero low word is built in registers, not loaded from a pool."""
    try:
        low, high = struct.unpack("<II", struct.pack("<d", float(text)))
    except (ValueError, OverflowError):
        return False
    return low == 0 and high != 0


def lis_slots(body):
    """The GNU assembler moves the mtc1 of li.s or a float compare c.<cond>.s into the empty delay slot of the jump or
    branch that follows it. The Sony assembler never does: in all three programs no mtc1 from $1 is in a delay slot,
    and c.<cond>.s stays ahead of an unordered branch with a nop in the slot. So when the compiler leaves the slot of a
    branch or jump to the assembler and li.s or c.<cond>.s comes just before it, the slot gets a nop. Constants that
    li.s loads from .lit4 are left alone. Keep the final shift of a li.d
    expansion ahead of a transfer with an empty delay slot as well."""
    out = []
    reorder = True
    n = 0
    while n < len(body):
        s = body[n].strip()
        m = re.match(r"^\.set\s+(no)?reorder$", s)
        if m:
            reorder = not m.group(1)
        i = insn(body[n])
        if reorder and i and ((i[0] == "li.d" and len(i[1]) == 2 and shifted_double(i[1][1])) or
                              (i[0] == "li.s" and len(i[1]) == 2 and lui_constant(i[1][1])) or
                              re.match(r"^c\.\w+\.s$", i[0])):
            k = n + 1
            while k < len(body) and (not body[k].strip() or body[k].strip().startswith("#")):
                k += 1
            j = insn(body[k]) if k < len(body) else None
            if j and j[0] != "break" and BRANCH.match(j[0]):
                out += body[n:k] + ["\t.set\tnoreorder", body[k], "\tnop", "\t.set\treorder"]
                n = k + 1
                continue
        out.append(body[n])
        n += 1
    return out


DELAY_BRANCH = re.compile(r"^(?!break$)(b\w*|j|jr|jal|jalr)$")


def ee_la(lines):
    """GNU as with -mgp64 ends `la $r, sym` with `daddiu`. EE addresses are 32 bits and Sony ee-as emits `addiu`: from
    the global pointer for a small symbol, and after `lui` for any other one. Two words cannot stand in the delay
    slot of a .set noreorder branch, so that is an error."""
    small = set()
    sec = ""
    sec_stack = []
    for line in lines:
        s = line.strip()
        m = re.match(r"^\.(?:extern|comm|lcomm)\s+([^\s,]+),\s*([1-8])\b", s)
        if m:
            small.add(m.group(1))
            continue
        m_push = re.match(r"^\.pushsection\s+(\S+)", s)
        if m_push:
            sec_stack.append(sec)
            sec = m_push.group(1).split(",")[0].strip('"')
            continue
        if s.startswith(".popsection") and sec_stack:
            sec = sec_stack.pop()
            continue
        m_sec = re.match(r"^\.(?:section\s+(\S+)|(text|data|rdata|rodata|bss|sdata|sbss|lit4|lit8)\b)", s)
        if m_sec:
            sec = (m_sec.group(1) or ("." + m_sec.group(2))).split(",")[0].strip('"')
            continue
        if sec.startswith(".sdata") or sec.startswith(".sbss"):
            m_lbl = re.match(r"^([A-Za-z_.$][\w.$]*):", s)
            if m_lbl:
                small.add(m_lbl.group(1))
    out = []
    reorder = True
    for n, line in enumerate(lines):
        mode = re.match(r"^\.set\s+(no)?reorder$", line.strip())
        if mode:
            reorder = not mode.group(1)
        m = re.match(r"^(\s*)la\t(\$\w+),(([A-Za-z_.$][\w.$]*)(?:[+-]\d+)?)$", line)
        if not m:
            out.append(line)
            continue
        indent, reg, address, name = m.groups()
        if name in small:
            out.append("%saddiu\t%s,$28,%%gp_rel(%s)" % (indent, reg, address))
        elif not reorder and is_branch_delay_slot(lines, n, DELAY_BRANCH):
            raise ValueError("la of %s does not fit a branch delay slot" % address)
        else:
            out += ["%slui\t%s,%%hi(%s)" % (indent, reg, address), "%saddiu\t%s,%s,%%lo(%s)" % (indent, reg, reg, address)]
    return out


def r5900_hilo_div(body):
    """Under -march=mips4, GNU as inserts two hazard nops when div or divu follows mflo or mfhi within two
    instructions. On the R5900 HI/LO is interlocked, so assemble that div or divu under r5900."""
    out = []
    for line in body:
        i = insn(line)
        if i and i[0] in ("div", "divu") and len(i[1]) == 3 and i[1][0] == "$0":
            seen = 0
            needs_r5900 = False
            k = len(out) - 1
            while k >= 0 and seen < 2:
                prev = insn(out[k])
                if out[k].strip().endswith(":"):
                    break
                if prev:
                    seen += 1
                    if prev[0] in ("mflo", "mfhi"):
                        needs_r5900 = True
                        break
                    if BRANCH.match(prev[0]):
                        break
                k -= 1
            if needs_r5900:
                out.append("\t.set\tpush\n\t.set\tarch=r5900\n%s\n\t.set\tpop" % line)
                continue
        out.append(line)
    return out


def r5900_sqrt(body):
    """The R5900 encodes sqrt.s with its source register in ft (bits 20:16), whereas GNU as places it in fs (bits 15:11).
    Leave sqrt.s untouched while an inline .macro sqrt.s is active."""
    out = []
    macro_active = False
    for line in body:
        if re.search(r"(^|\s)\.macro\s+sqrt\.s\b", line):
            macro_active = True
        elif re.search(r"(^|\s)\.purgem\s+sqrt\.s\b", line):
            macro_active = False
        elif not macro_active:
            m = re.match(r"^(\s*)sqrt\.s\s+\$f(\d+),\s*\$f(\d+)(?:\s*(#.*))?$", line)
            if m:
                fd, ft = int(m.group(2)), int(m.group(3))
                if 0 <= fd <= 31 and 0 <= ft <= 31:
                    out.append("%s.word\t0x%08x" % (m.group(1), 0x46000004 | (ft << 16) | (fd << 6)))
                    continue
        out.append(line)
    return out


GPR = {
    "zero": 0, "at": 1, "v0": 2, "v1": 3,
    "a0": 4, "a1": 5, "a2": 6, "a3": 7,
    "t0": 8, "t1": 9, "t2": 10, "t3": 11, "t4": 12, "t5": 13, "t6": 14, "t7": 15,
    "s0": 16, "s1": 17, "s2": 18, "s3": 19, "s4": 20, "s5": 21, "s6": 22, "s7": 23,
    "t8": 24, "t9": 25, "k0": 26, "k1": 27, "gp": 28, "sp": 29, "fp": 30, "s8": 30, "ra": 31,
}


def gpr_num(reg):
    if not reg.startswith("$"):
        return None
    name = reg[1:]
    if name.isdigit():
        val = int(name)
        return val if 0 <= val <= 31 else None
    return GPR.get(name)


R5900_CCOND = {"f": 0x30, "eq": 0x32, "lt": 0x34, "olt": 0x34, "le": 0x36, "ole": 0x36}


def r5900_mfc1_mult(body):
    """When three-operand mult/multu follows mfc1, or c.<cond>.s follows mtc1/li.s, switching to .set arch=r5900
    makes GNU as insert a hazard nop that Sony ee-as omits. Encode those directly as .word so GNU as stays on mips4."""
    out = []
    for idx, line in enumerate(body):
        m = re.match(r"^(\s*)(mult|multu)(1?)\t(\$\w+),(\$\w+),(\$\w+)$", line)
        mc = re.match(r"^(\s*)c\.(\w+)\.s\t\$f(\d+),\$f(\d+)$", line) if not m else None
        if m or (mc and mc.group(2) in R5900_CCOND):
            k = idx - 1
            while k >= 0 and not insn(body[k]) and (mc or not body[k].strip().endswith(":")):
                k -= 1
            prev = insn(body[k]) if k >= 0 else None
            if m and prev and prev[0] == "mfc1":
                rd, rs, rt = gpr_num(m.group(4)), gpr_num(m.group(5)), gpr_num(m.group(6))
                if rd is not None and rs is not None and rt is not None:
                    base = 0x70000000 if m.group(3) == "1" else 0
                    fn = 0x18 if m.group(2) == "mult" else 0x19
                    out.append("%s.word\t0x%08x" % (m.group(1), base | (rs << 21) | (rt << 16) | (rd << 11) | fn))
                    continue
            if mc and prev and prev[0] in ("mtc1", "li.s"):
                fs, ft = int(mc.group(3)), int(mc.group(4))
                if 0 <= fs <= 31 and 0 <= ft <= 31:
                    out.append("%s.word\t0x%08x" % (mc.group(1), 0x46000000 | (ft << 16) | (fs << 11) | R5900_CCOND[mc.group(2)]))
                    continue
        out.append(line)
    return out


def r5900_mult(line):
    """The three operand mult and multu, madd and maddu, sq, lq, por, and all pipe 1 mult1, multu1, madd1, maddu1, div1, divu1, mflo1, mfhi1, mtlo1 and mthi1, and di, ei, sync.l, sync.p, cache and cfc2 of the R5900 need its architecture in the GNU assembler.
    Only that line is assembled for it, so no nop follows mtc1 and mflo. The Sony assembler writes break N in
    the second code field."""
    if re.match(r"^\s*(mult|multu)1?\t\$\w+,\$\w+,\$\w+$", line) or re.match(
            r"^\s*(mult|multu)1\s+|^\s*(madd|maddu)1?\s+|^\s*(div|divu)1\t|^\s*(mflo|mfhi|mtlo|mthi)1\t|^\s*([sl]q|por)\s+|^\s*c\.\w+\.s\t|^\s*(di|ei|sync\.[lp])$|^\s*(cache|cfc2)\s", line):
        return "\t.set\tpush\n\t.set\tarch=r5900\n%s\n\t.set\tpop" % line
    return line


def vu_registers(line):
    """Sony's assembler names the accumulator and the quotient of VU0 ACC and Q. The GNU assembler takes $ACC and $Q."""
    if re.match(r"^\s*v\w+(\.\w+)?\s", line):
        return re.sub(r"(?<![\w$])(ACC|Q)(?!\w)", r"$\1", line)
    return line


def vu_control(line):
    """The GNU assembler puts a nop between ctc2 and a vector instruction. The Sony assembler puts none, so ctc2 becomes
    its word, which the GNU assembler does not check."""
    m = re.match(r"^\s*ctc2\s+\$(\d+),\s*\$vi(\d+)$", line)
    if m:
        return "\t.word\t0x%08x" % (0x48c00000 | int(m[1]) << 16 | int(m[2]) << 11)
    return line


def gnu_text(lines, src):
    """The text of the compiler, changed so that the GNU assembler gives what the Sony assembler makes of it."""
    ext = [l for l in lines if l.lstrip().startswith(".extern")]
    body = [l for l in lines if not l.lstrip().startswith(".extern")]
    # The Sony assembler makes move as daddu rd,rs,zero. The GNU assembler makes or.
    body = [re.sub(r"^(\s*)move\t(\$\w+),(\$\w+)", r"\1daddu\t\2,\3,$0", l) for l in body]
    body = compare_nops(body)
    if "/lib/newlib/" in src:
        body = label_nops(body)
    body = lis_slots(hazards(body))
    body = ee_la(ext + body)[len(ext):]
    body = r5900_hilo_div(body)
    body = r5900_sqrt(body)
    body = r5900_mfc1_mult(body)
    body = [r5900_mult(re.sub(r"^(\s*)break\t(\d+)$", r"\1break\t0,\2", vu_control(vu_registers(l)))) for l in body]
    return "\n".join(ext + body)


def order_symbols(data):
    """The object with its local symbols ahead of the global ones and their count in the header of the symbol table. The
    assembler of the compiler release puts a static that is used ahead of its definition behind the global symbols and leaves
    the two marks of the compiler out of the count. The linker of today refuses both."""
    data = bytearray(data)
    table, = struct.unpack_from("<I", data, 32)
    size, count = struct.unpack_from("<HH", data, 46)
    heads = [(at, *struct.unpack_from("<5I", data, at + 4)) for at in range(table, table + size * count, size)]
    for index, (at, kind, _flags, _address, start, length) in enumerate(heads):
        if kind != 2:  # SHT_SYMTAB
            continue
        symbols = [bytes(data[k:k + 16]) for k in range(start, start + length, 16)]
        order = sorted(range(len(symbols)), key=lambda k: symbols[k][12] >> 4 != 0)
        data[start:start + length] = b"".join(symbols[k] for k in order)
        struct.pack_into("<I", data, at + 28, sum(s[12] >> 4 == 0 for s in symbols))
        place = {old: new for new, old in enumerate(order)}
        for user, kind_of_user, _f, _a, first, bytes_of_user in heads:
            if kind_of_user != 9 or struct.unpack_from("<I", data, user + 24)[0] != index:  # SHT_REL of this table
                continue
            for k in range(first + 4, first + bytes_of_user, 8):
                info, = struct.unpack_from("<I", data, k)
                struct.pack_into("<I", data, k, place[info >> 8] << 8 | info & 255)
    return bytes(data)


def main():
    out, src = sys.argv[1], sys.argv[2]
    rest = sys.argv[3:]
    i = rest.index("--", 1)
    cc, asm = shlex.split(" ".join(rest[1:i])), shlex.split(" ".join(rest[i + 1:]))
    s = out + ".s"
    subprocess.run(cc + ["-S", src, "-o", s], check=True)
    lines = open(s).read().split("\n")
    text = "\n".join(lines) if rest[0] == "ee-as" else gnu_text(lines, src)
    # @PersistentWrite: the assembled source is read by the assembler and kept for the build to rebuild from
    open(s, "w").write(text)
    subprocess.run(asm + [s, "-o", out], check=True)
    # The assembler is run for mips4, which leaves out the nop after mtc1 that the Sony assembler also leaves out.
    # The object then carries the flags of the other objects, so the linker accepts it.
    # @PersistentWrite: the object patched in place is linked and read by every later build step
    with open(out, "r+b") as f:
        f.seek(36)
        f.write(struct.pack("<I", 0x20924001))
        if rest[0] == "ee-as":
            f.seek(0)
            data = order_symbols(f.read())
            f.seek(0)
            f.write(data)


if __name__ == "__main__":
    main()
