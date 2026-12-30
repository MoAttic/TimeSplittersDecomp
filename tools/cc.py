"""Compile one C unit: the EE compiler writes assembly, the .extern size lines move to the top, the GNU assembler makes the object.
move is written as daddu, as the Sony assembler does.

    python3 -I tools/cc.py OUT.o SRC.c {lit4,immediate,ee-as} CC words -- AS words

The compiler lists each extern size after its first use. The GNU assembler needs it before, to address a small
variable from the global pointer.

With ee-as the assembler is the one of the compiler release. It takes the text of the compiler as it stands.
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


MEM_LOAD = re.compile(r"^(l[bhwdq]u?|lw[cl]\d|ld[cl]\d|l\.s|l\.d)$")
MEM_STORE = re.compile(r"^(s[bhwdq]|sw[cl]\d|sd[cl]\d|s\.s|s\.d)$")
NO_DELAY = re.compile(r"^(nop|break|d?mtc[012]|d?mfc[012]|div\.\w+|sqrt\.\w+|c\.\w+\.\w)$")


def extract_regs(tokens):
    return {tok for o in tokens for tok in re.split(r"[(),\s]+", o) if tok.startswith("$") and tok != "$0"}


def writes_reg(i):
    op, ops = i
    if not ops or BRANCH.match(op):
        return None
    if re.match(r"^d?mtc[012]$", op):
        return ops[1] if len(ops) > 1 and ops[1] != "$0" else None
    if re.match(r"^(mult|multu)1?$", op):
        return ops[0] if len(ops) == 3 and ops[0] != "$0" else None
    if re.match(r"^(div|sqrt)\.\w+$", op):
        return ops[0] if ops[0] != "$0" else None
    if STORE.match(op):
        return None
    return ops[0] if ops[0] != "$0" else None


def reads_regs(i):
    op, ops = i
    if not ops:
        return set()
    if re.match(r"^d?mtc[012]$", op):
        return extract_regs(ops[:1])
    if re.match(r"^(mult|multu)1?$", op):
        return extract_regs(ops[1:] if len(ops) == 3 else ops)
    if re.match(r"^(div|sqrt)\.\w+$", op):
        return extract_regs(ops[1:])
    if BRANCH.match(op) or STORE.match(op):
        return extract_regs(ops)
    return extract_regs(ops[1:])


def can_hoist_to_delay(c, tail, call_insn):
    op, ops = c
    if BRANCH.match(op) or NO_DELAY.match(op):
        return False
    if op == "li.s" and len(ops) == 2 and lui_constant(ops[1]):
        return False
    dst = writes_reg(c)
    srcs = reads_regs(c)
    c_load = bool(MEM_LOAD.match(op))
    c_store = bool(MEM_STORE.match(op))
    if dst and dst in reads_regs(call_insn):
        return False
    for t in tail:
        tdst = writes_reg(t)
        tsrcs = reads_regs(t)
        if dst and (dst in tsrcs or dst == tdst):
            return False
        if tdst and tdst in srcs:
            return False
        if c_store and (MEM_LOAD.match(t[0]) or MEM_STORE.match(t[0])):
            return False
        if c_load and MEM_STORE.match(t[0]):
            return False
    return True


def is_delay_safe_target(c):
    op, ops = c
    if BRANCH.match(op) or NO_DELAY.match(op):
        return False
    if op == "li.s" and len(ops) == 2 and lui_constant(ops[1]):
        return False
    return True


def find_target_first_insn(lines, start, lbl):
    for pos in range(start, len(lines)):
        if lines[pos].strip() == lbl + ":":
            for t in range(pos + 1, len(lines)):
                s = lines[t].strip()
                if not s or s.startswith("#"):
                    continue
                if s.endswith(":") or s.startswith(".include"):
                    return None
                c = insn(lines[t])
                if c:
                    return t if is_delay_safe_target(c) else None
            return None
    return None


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


INVERSE_LIKELY = {
    "bc1fl": "bc1t", "bc1tl": "bc1f", "beql": "bne", "bnel": "beq",
    "beqzl": "bnez", "bnezl": "beqz", "bltzl": "bgez", "bgezl": "bltz",
    "blezl": "bgtz", "bgtzl": "blez",
}


def find_label_pos(lines, start, lbl):
    for pos in range(start, len(lines)):
        if lines[pos].strip() == lbl + ":":
            return pos
    return None


def retarget_branch(line, old_lbl, new_lbl):
    return new_lbl.join(line.rsplit(old_lbl, 1))


def unliken_branch(line, op):
    return re.sub(r"^(\s*)" + re.escape(op) + r"(\s)", r"\1" + op[:-1] + r"\2", line, count=1)


def drop_compare_nop(out):
    k = len(out) - 1
    while k >= 0:
        s = out[k].strip()
        if not s or s.startswith("#") or s.startswith("."):
            k -= 1
            continue
        if s != "nop":
            return
        j = k - 1
        while j >= 0:
            sj = out[j].strip()
            if not sj or sj.startswith("#") or sj.startswith("."):
                j -= 1
                continue
            prev = insn(out[j])
            if prev and re.match(r"^c\.\w+\.s$", prev[0]):
                del out[k]
            return
        return


def follows_reordered_call(lines, pos):
    """In reorder mode the assembler supplies the call slot, so the next instruction sees the result."""
    call = insn(lines[pos - 1]) if pos else None
    if not call or call[0] not in ("jal", "jalr"):
        return False
    for j in range(pos - 2, -1, -1):
        mode = lines[j].split()
        if mode in ([".set", "reorder"], [".set", "noreorder"]):
            return mode[1] == "reorder"
    return False


def find_stolen_target_div(lines, start, lbl, d):
    for pos in range(start, len(lines)):
        if lines[pos].strip() == lbl + ":":
            for p in range(pos - 1, start - 1, -1):
                s = lines[p].strip()
                if not s or s.startswith("#"):
                    continue
                if s.endswith(":") or s.startswith(".include"):
                    return None
                c = insn(lines[p])
                if c:
                    if c == d and (not is_branch_delay_slot(lines, p) or follows_reordered_call(lines, p)):
                        return p
                    return None
            return None
    return None


def shared_div_targets(body):
    """Find conflicting slots before any branch can claim the target instruction."""
    first = {}
    shared = {}
    for n, line in enumerate(body[:-1]):
        branch = insn(line)
        if branch and branch[0] in INVERSE_LIKELY and branch[1]:
            slot = insn(body[n + 1])
            if slot and slot[0] in ("div.s", "sqrt.s"):
                lbl = branch[1][-1]
                if first.setdefault(lbl, slot) != slot:
                    shared[lbl] = first[lbl]
    return shared


def shared_div_path(body, n, branch, pos, first, out, after_labels, replace_lines):
    """Invert the condition so only the taken path runs its own padded division."""
    op, args = branch
    lbl = args[-1]
    inverse = re.sub(r"^(\s*)\w+", r"\1" + INVERSE_LIKELY[op], body[n])
    padded = ["\tnop", "\tnop", body[n + 1]]
    skip = "$L_div_skip_%d" % n
    bypass = retarget_branch(inverse, lbl, skip)
    t = find_target_first_insn(body, pos, lbl)
    load = insn(body[t]) if t is not None else None
    # Both arms can share a load when the other arm falls through or jumps
    # past an identical load. Keep the original load for other entries.
    if load and MEM_LOAD.match(load[0]) and writes_reg(load) not in reads_regs(load):
        independent = can_hoist_to_delay(load, [insn(body[n + 1])], ("b", []))
        j = n + 2
        while j < pos and (not body[j].strip() or body[j].strip().startswith(("#", ".set"))):
            j += 1
        if j == pos and independent:
            # Remove the load only when no other edge needs it.
            if not any(lbl in line for line in out) and not any(lbl in line for line in body[pos + 1:]):
                replace_lines[t] = []
                return [inverse, body[t]] + padded, n + 2
            after_labels.setdefault(t, []).append(skip + ":")
            return [bypass, body[t]] + padded, n + 2
        jump = insn(body[j])
        if (jump and jump[0] == "b" and j + 1 < pos and insn(body[j + 1]) == load
                and t + 1 < len(body) and body[t + 1].strip() == jump[1][0] + ":"):
            dest = jump[1][0]
            if not independent:
                likely = re.sub(r"^(\s*)\w+", r"\1" + INVERSE_LIKELY[op] + "l", body[n])
                return [retarget_branch(likely, lbl, dest), body[t]] + padded, n + 2
            target = find_target_first_insn(body, t + 1, dest)
            if target is not None:
                if not can_hoist_to_delay(load, [first], ("b", [])):
                    inverse = retarget_branch(inverse, lbl, dest)
                after_labels.setdefault(target, []).append(skip + ":")
                tail = [retarget_branch(body[j], dest, skip), body[target]]
                return [inverse, body[t]] + padded + body[n + 2:j] + tail, j + 2

    # An unrelated fallthrough must not execute any instruction from the target.
    return [bypass, "\tnop"] + padded + ["\tb\t" + lbl, "\tnop", skip + ":"], n + 2


def stack_restore(line):
    i = insn(line)
    if i and i[0] in ("ld", "l.s") and len(i[1]) == 2 and re.fullmatch(r"\d+\(\$sp\)", i[1][1]):
        return i[1][0]
    return None


def div_return_slot(out, branch, body, n, target):
    """Reconsider the open conditional slot once div.s leaves b's slot.

    Only the saved return address can be restored on both paths. Other
    saved registers may still be live on the path that skips the return.
    """
    if branch is None or stack_restore(body[target]) != "$31":
        return target, body[target]

    # One float operand setup between the branches. A label here would
    # let another path reach the division without executing the reload.
    setup = [s for s in out[branch + 1:] if s.strip() and not s.lstrip().startswith("#")
             and s.split() not in ([".set", "noreorder"], [".set", "nomacro"])]
    if len(setup) != 1:
        return target, body[target]
    operand = insn(setup[0])
    cond = insn(out[branch])
    if (not operand or writes_reg(operand) not in reads_regs(insn(body[n + 1]))
            or not can_hoist_to_delay(insn(body[target]), [operand], cond)):
        return target, body[target]
    skip = find_label_pos(body, n + 2, cond[1][-1])
    if skip is None or any(insn(s) or s.strip().endswith(":") for s in body[n + 2:skip]):
        return target, body[target]

    out[branch:branch + 1] = ["\t.set\tnoreorder", out[branch], body[target], "\t.set\treorder"]
    # Fill b with the next stack restore, keeping any intervening labels
    # intact for other entries to the epilogue.
    for pos in range(target + 1, len(body)):
        line = body[pos].strip()
        if line and not line.startswith("#") and not line.endswith(":"):
            if stack_restore(line):
                return pos, body[pos]
            break
    return target, "\tnop"


def div_result_branch(body, start, label, result):
    """Follow a forward branch that returns the quotient in its delay slot."""
    pos = find_label_pos(body, start, label)
    if pos is None:
        return None
    fixed = False
    for k in range(pos + 1, len(body) - 1):
        line = body[k].strip()
        if not line or line.startswith("#") or line.split() == [".set", "nomacro"]:
            continue
        if line.split() == [".set", "noreorder"]:
            fixed = True
            continue
        jump = insn(line)
        if (fixed and jump and jump[0] == "b" and len(jump[1]) == 1
                and insn(body[k + 1]) == ("mov.s", ["$f0", result])):
            return body[k], body[k + 1]
        break
    return None


def div_result_move(out, label, division):
    """A conditional return move can run on both paths if li.s overwrites it."""
    if division[1][:2] != ["$f0", "$f0"]:
        return
    # Look back over the operand setup without crossing another entry point.
    positions = []
    for k in range(len(out) - 1, -1, -1):
        line = out[k].strip()
        if not line or line.startswith(("#", ".set")):
            continue
        positions.append(k)
        if len(positions) == 3:
            load, move, cond = (insn(out[p]) for p in positions)
            if (load and load[0] == "li.s" and load[1][0] == "$f0"
                    and move == ("mov.s", ["$f0", division[1][2]])
                    and cond and cond[0] in INVERSE_LIKELY and cond[1][-1] == label):
                out[k] = unliken_branch(out[k], cond[0])
            return


def div_nops(body):
    """A move to or from the coprocessor in a delay slot goes ahead of the jump with a nop in the slot. That holds
    only in .set noreorder, where the compiler fills the slot itself. After a branch in .set reorder the move is the
    next instruction, not the slot, and the Sony assembler leaves it after the branch with a nop in the slot.
    The Sony assembler puts two nops before every div.s and sqrt.s. When one fills the delay slot of a call or
    unconditional branch, it moves it ahead of the call/branch behind the two nops and fills the slot with the
    latest independent instruction before it (or, for unconditional b when the compiler stole an identical
    div.s/sqrt.s from just before the target label, leaves nop in the slot and retargets b before the target's
    nop nop div.s; otherwise for unconditional b pulls the target's first instruction and retargets b past it).
    When div.s or sqrt.s fills a branch-likely delay slot, if an identical instruction sits just before the target
    label, it converts the branch to non-likely with a nop slot aimed before the target's nop nop div.s; otherwise
    it places nop nop div.s at the target and moves the target's first independent instruction into the slot."""
    out = []
    before_labels = {}
    after_labels = {}
    shared = shared_div_targets(body)
    replace_lines = {}
    open_branch = None
    reorder = True
    n = 0
    while n < len(body):
        if n in before_labels:
            out.extend(before_labels[n])
        if n in replace_lines:
            out.extend(replace_lines[n])
            if n in after_labels:
                out.extend(after_labels[n])
            n += 1
            continue
        m = re.match(r"^\.set\s+(no)?reorder$", body[n].strip())
        if m:
            reorder = not m.group(1)
        i = insn(body[n])
        # A shared division after a reordered call already has a branch target
        # before its padding. Keep it there so both paths use the result.
        if i and i[0] in ("jal", "jalr", "j", "jr", "b") and n + 1 < len(body) and n + 1 not in before_labels:
            d = insn(body[n + 1])
            if d and d[0] in ("div.s", "sqrt.s"):
                if i[0] == "b" and len(i[1]) == 1:
                    lbl = i[1][0]
                    new_lbl = "$L_divb_pre_%d" % n
                    p_fwd = find_stolen_target_div(body, n + 2, lbl, d)
                    if p_fwd is not None:
                        before_labels.setdefault(p_fwd, []).append(new_lbl + ":")
                        out += [body[n].replace(lbl, new_lbl, 1), "\tnop"]
                        n += 2
                        continue
                    p_back = find_stolen_target_div(out, 0, lbl, d)
                    if p_back is not None:
                        p_ins = p_back
                        nops = 0
                        while p_ins > 0 and nops < 2 and out[p_ins - 1].strip() == "nop":
                            p_ins -= 1
                            nops += 1
                        out.insert(p_ins, new_lbl + ":")
                        out += [body[n].replace(lbl, new_lbl, 1), "\tnop"]
                        n += 2
                        continue
                tail = [d]
                k = len(out) - 1
                while k >= 0:
                    s = out[k].strip()
                    c = insn(out[k])
                    if s.endswith(":") or s.startswith(".include") or (c and BRANCH.match(c[0])):
                        k = -1
                    elif c:
                        if is_branch_delay_slot(out, k):
                            k = -1
                        elif can_hoist_to_delay(c, tail, i):
                            break
                        else:
                            tail.append(c)
                            k -= 1
                    else:
                        k -= 1
                br_line = body[n]
                prev = out[k] if k >= 0 else "\tnop"
                if prev != "\tnop":
                    del out[k]
                elif i[0] == "b" and len(i[1]) == 1:
                    lbl = i[1][0]
                    new_lbl = "$L_divb_%d" % n
                    if d[0] == "div.s" and not reorder:
                        div_result_move(out, lbl, d)
                        result_branch = div_result_branch(body, n + 2, lbl, d[1][0])
                        if result_branch:
                            out += ["\tnop", "\tnop", body[n + 1], *result_branch]
                            n += 2
                            continue
                    t_fwd = find_target_first_insn(body, n + 2, lbl)
                    if t_fwd is not None:
                        prev = body[t_fwd]
                        if d[0] == "div.s" and not reorder:
                            t_fwd, prev = div_return_slot(out, open_branch, body, n, t_fwd)
                        br_line = br_line.replace(lbl, new_lbl, 1)
                        after_labels.setdefault(t_fwd, []).append(new_lbl + ":")
                    else:
                        t_back = find_target_first_insn(out, 0, lbl)
                        if t_back is not None:
                            prev = out[t_back]
                            br_line = br_line.replace(lbl, new_lbl, 1)
                            out.insert(t_back + 1, new_lbl + ":")
                out += ["\tnop", "\tnop", body[n + 1], br_line, prev]
                n += 2
                continue
        if i and i[0] + "l" in INVERSE_LIKELY and i[1] and n + 1 < len(body):
            # The Sony assembler never leaves div.s in a conditional slot: it goes ahead of the branch,
            # which turns likely and takes the target's first instruction.
            d = insn(body[n + 1])
            # A unit that redefines these mnemonics in assembler macros already places the division itself.
            macro = re.compile(r"\.macro\s+(%s|div\.s|sqrt\.s)\b" % re.escape(i[0]))
            if d and d[0] in ("div.s", "sqrt.s") and not any(macro.search(x) for x in body):
                lbl = i[1][-1]
                t_fwd = find_target_first_insn(body, n + 2, lbl)
                if t_fwd is not None:
                    new_lbl = "$L_divc_%d" % n
                    likely = re.sub(r"^(\s*)\w+", r"\g<1>" + i[0] + "l", body[n])
                    after_labels.setdefault(t_fwd, []).append(new_lbl + ":")
                    # When only this branch enters the target, the instruction moves; otherwise it is copied.
                    pos = find_label_pos(body, n + 2, lbl)
                    before = [x for x in map(insn, body[n + 2:pos]) if x]
                    word = re.compile(re.escape(lbl) + r"(?![\w$])")
                    if (sum(1 for x in body if insn(x) and word.search(x)) == 1
                            and len(before) >= 2 and before[-2][0] in ("b", "j")):
                        replace_lines[t_fwd] = []
                    out += ["\tnop", "\tnop", body[n + 1], retarget_branch(likely, lbl, new_lbl), body[t_fwd]]
                    n += 2
                    continue
        if i and i[0] in INVERSE_LIKELY and i[1] and n + 1 < len(body):
            d = insn(body[n + 1])
            if d and d[0] in ("div.s", "sqrt.s"):
                lbl = i[1][-1]
                plain_br = unliken_branch(body[n], i[0])
                new_lbl = "$L_divb_pre_%d" % n
                p_fwd = find_stolen_target_div(body, n + 2, lbl, d)
                if p_fwd is not None:
                    before_labels.setdefault(p_fwd, []).append(new_lbl + ":")
                    if i[0] in ("bc1tl", "bc1fl"):
                        drop_compare_nop(out)
                    out += [retarget_branch(plain_br, lbl, new_lbl), "\tnop"]
                    n += 2
                    continue
                p_back = find_stolen_target_div(out, 0, lbl, d)
                if p_back is not None:
                    p_ins = p_back
                    nops = 0
                    while p_ins > 0 and nops < 2 and out[p_ins - 1].strip() == "nop":
                        p_ins -= 1
                        nops += 1
                    out.insert(p_ins, new_lbl + ":")
                    if i[0] in ("bc1tl", "bc1fl"):
                        drop_compare_nop(out)
                    out += [retarget_branch(plain_br, lbl, new_lbl), "\tnop"]
                    n += 2
                    continue
                pos_fwd = find_label_pos(body, n + 2, lbl)
                if pos_fwd is not None:
                    if lbl in shared:
                        path, n = shared_div_path(body, n, i, pos_fwd, shared[lbl], out, after_labels, replace_lines)
                        out.extend(path)
                        continue
                    t_fwd = find_target_first_insn(body, n + 2, lbl)
                    if t_fwd is not None and can_hoist_to_delay(insn(body[t_fwd]), [d], ("b", [])):
                        replace_lines[t_fwd] = ["\tnop", "\tnop", body[n + 1]]
                        out += [body[n], body[t_fwd]]
                    else:
                        after_labels.setdefault(pos_fwd, []).extend(["\tnop", "\tnop", body[n + 1]])
                        if i[0] in ("bc1tl", "bc1fl"):
                            drop_compare_nop(out)
                        out += [plain_br, "\tnop"]
                    n += 2
                    continue
                pos_back = find_label_pos(out, 0, lbl)
                if pos_back is not None:
                    t_back = find_target_first_insn(out, 0, lbl)
                    if t_back is not None and can_hoist_to_delay(insn(out[t_back]), [d], ("b", [])):
                        slot_line = out[t_back]
                        out[t_back:t_back + 1] = ["\tnop", "\tnop", body[n + 1]]
                        out += [body[n], slot_line]
                    else:
                        out[pos_back + 1:pos_back + 1] = ["\tnop", "\tnop", body[n + 1]]
                        if i[0] in ("bc1tl", "bc1fl"):
                            drop_compare_nop(out)
                        out += [plain_br, "\tnop"]
                    n += 2
                    continue
        if not reorder and i and BRANCH.match(i[0]) and n + 1 < len(body):
            d = insn(body[n + 1])
            if d and d[0] in ("mtc1", "mfc1"):
                out += [body[n + 1], body[n], "\tnop"]
                n += 2
                continue
        if i and i[0] in ("mtc1", "mfc1") and n + 1 < len(body):
            nx = insn(body[n + 1])
            # In the three programs no mfc1 or mtc1 stands in a delay slot, and 26 stand ahead of a b with a nop in it.
            if nx and (nx[0] in ("jal", "j", "jr") or (reorder and nx[0] == "b")):
                out += [body[n], "\t.set\tnoreorder", body[n + 1], "\tnop", "\t.set\treorder"]
                n += 2
                continue
        if i and i[0] in ("div.s", "sqrt.s"):
            have = 0
            k = len(out) - 1
            while k >= 0 and have < 2 and out[k].strip() == "nop":
                have += 1
                k -= 1
            out += ["\tnop"] * (2 - have)
        if i and BRANCH.match(i[0]):
            open_branch = len(out) if reorder and i[0] in INVERSE_LIKELY.values() else None
        out.append(body[n])
        if n in after_labels:
            out.extend(after_labels[n])
        n += 1
    return out


def float_bits(text):
    try:
        return struct.unpack("<I", struct.pack("<f", float(text)))[0]
    except (ValueError, OverflowError):
        return None


def lui_constant(text):
    """GNU as already uses lui and mtc1 for nonzero floats with a zero low half."""
    bits = float_bits(text)
    return bool(bits) and bits & 0xFFFF == 0


def float_loads(body, mode):
    """Keep -G8 for small data. Only units without a pool need long li.s expanded. A float that lives in a general
    register takes no mtc1, and the GNU assembler already loads it with lui and ori."""
    if mode == "lit4":
        return body
    if mode != "immediate":
        raise ValueError("Expected lit4 or immediate")
    out = []
    for line in body:
        i = insn(line)
        if i and i[0] == "li.s" and len(i[1]) == 2 and i[1][0].startswith("$f"):
            dest, text = i[1]
            bits = float_bits(text)
            if bits is not None and bits & 0xffff:
                # Scope noreorder to the expansion so mtc1 cannot move into a delay slot.
                out.extend(["\t.set\tpush\n\t.set\tnoreorder\n\t.set\tnoat", f"\tlui\t$1,0x{bits >> 16:04x}",
                            f"\tori\t$1,$1,0x{bits & 0xffff:04x}", f"\tmtc1\t$1,{dest}", "\t.set\tpop"])
                continue
        out.append(line)
    return out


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


LOOP_PAD = ["\t.set\tnoreorder", "\tnop", "\t.set\treorder"]


def sdk_short_loops(body):
    """The compiler pads a loop of fewer than six instructions itself and leaves the branch slot empty. The compiler
    that built the SDK units under lib/sce did not. It filled the slot, and r5900_short_loops adds the padding of the assembler.
    The slot takes the last instruction of the loop, or the only one, which then also stands ahead of the loop.
    A loop that reads a volatile keeps its slot empty."""
    out = list(body)
    n = 0
    while n < len(out):
        start = n
        while out[n:n + 3] == LOOP_PAD:
            n += 3
        branch = insn(out[n]) if n < len(out) else None
        if n == start or not branch or not re.match(r"^b(?!reak)", branch[0]):
            n = max(n, start + 1)
            continue
        label = branch[1][-1] + ":"
        top = start - 1
        while top >= 0 and out[top].strip() != label and not BRANCH.match((insn(out[top]) or ("", []))[0]):
            top -= 1
        words = [k for k in range(max(top, 0), start) if insn(out[k])]
        if (top < 0 or out[top].strip() != label or not words
                or any(s.strip().endswith(":") or "volatile" in s for s in out[top + 1:start])):
            continue
        last = out[words[-1]]
        filled = ["\t.set\tnoreorder", "\t.set\tnomacro", out[n], last, "\t.set\tmacro", "\t.set\treorder"]
        if writes_reg(insn(last)) not in extract_regs(branch[1]):
            out[words[-1]:n + 1] = out[words[-1] + 1:start] + filled
        elif len(words) == 1 and sum(label[:-1] in re.split(r"[\s,:]+", s) for s in out) == 2:
            head = top - 1 if top and out[top - 1].lstrip().startswith(".p2align") else top
            out[head:n + 1] = [last] + out[head:top + 1] + filled
        n = top + 1
        while out[n - 1] != "\t.set\treorder" and n < len(out):
            n += 1
    return out


def is_one_word(i):
    """A constant that needs more than one instruction is not one word."""
    op, ops = i
    if op in ("li.d", "li.s", "dli", "la", "dla"):
        return False
    if op == "li":
        try:
            value = int(ops[1], 0)
            return -32768 <= value <= 65535 or value & 0xFFFF == 0  # one addiu, ori or lui
        except (ValueError, IndexError):
            return False
    return True


def kept_slots(body):
    """The Sony assembler fills the empty slot of a jump or branch with the instruction before it, unless the
    instruction before that one stood in a .set noreorder block. The compiler writes such a block, with .set nomacro,
    for each slot it fills itself, so one instruction between the block and the next jump stays where it is and the
    slot gets a nop.
    The GNU assembler does the same after a branch, but forgets the block after a call or an aligned label."""
    out = []
    reorder = True
    filled = False
    older = newer = None
    entered = False
    for line in body:
        s = line.strip()
        m = re.match(r"^\.set\s+(no)?reorder$", s)
        if m:
            reorder = not m.group(1)
            filled = False
        elif re.match(r"^\.set\s+nomacro$", s):
            filled = not reorder
        elif s.startswith(("#APP", ".ent", ".include", ".macro")):
            older = newer = None
        elif s.endswith(":"):
            entered = True
        i = insn(line)
        if i:
            if BRANCH.match(i[0]) and i[0] != "break" and reorder and not entered and newer == "free" and older == "fixed":
                out += ["\t.set\tnoreorder", line, "\tnop", "\t.set\treorder"]
                older = newer = None
                continue
            older, newer = newer, "fixed" if filled else "free" if reorder and is_one_word(i) else None
            entered = False
        out.append(line)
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


def pool_labels(body, folders):
    """The names that the data includes of a unit define in .lit4."""
    names = set()
    for line in body:
        m = re.match(r'^\s*\.include\s+"([^"]+)"', line)
        path = next((p for p in (os.path.join(d, m.group(1)) for d in folders) if os.path.isfile(p)), None) if m else None
        if path is None:
            continue
        section = ""
        with open(path) as f:
            for text in f:
                push = re.match(r"^\s*\.pushsection\s+([^,\s]+)", text)
                if push:
                    section = push.group(1)
                elif section.startswith(".lit4") and re.match(r"^[A-Za-z_][\w.]*:", text):
                    names.add(text.split(":")[0])
    return names


def pool_loads(body, names):
    """The GNU assembler refuses a load by name from .lit4. Address it from the global pointer, as the Sony assembler does."""
    out = []
    for line in body:
        i = insn(line)
        if i and i[0] == "l.s" and len(i[1]) == 2 and i[1][1] in names:
            line = "\tlwc1\t%s,%%gp_rel(%s)($28)" % (i[1][0], i[1][1])
        out.append(line)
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


def r5900_short_loops(body):
    """The R5900 has a hardware erratum on backward-branch loops with no inner branch/jump and fewer than 6
    instructions through the branch (5 before the branch). Sony ee-as pads with nops before the backward branch
    to reach 5 instructions before the branch (6 including the branch, 7 including the delay slot)."""
    out = []
    reorder = True
    lbl_idx = {}
    for line in body:
        s = line.strip()
        m_set = re.match(r"^\.set\s+(no)?reorder$", s)
        if m_set:
            reorder = not m_set.group(1)
        if s.startswith((".ent", ".end", ".include")):
            lbl_idx.clear()
        if s.endswith(":"):
            lbl_idx[s[:-1]] = len(out)
        i = insn(line)
        if i and i[0].startswith("b") and i[0] != "break" and i[1]:
            lbl = i[1][-1]
            if lbl in lbl_idx:
                start = lbl_idx[lbl]
                words = 0
                aborted = False
                for prev_line in out[start + 1:]:
                    ps = prev_line.strip()
                    if ps.startswith(".include"):
                        aborted = True
                        break
                    if ps.startswith(".word"):
                        words += ps.count(",") + 1
                        continue
                    c = insn(prev_line)
                    if not c:
                        continue
                    if BRANCH.match(c[0]):
                        aborted = True
                        break
                    w = 1
                    if c[0] == "li" and len(c[1]) == 2:
                        try:
                            val = int(c[1][1], 0)
                            if val < -32768 or val > 65535:
                                w = 2
                        except ValueError:
                            w = 2
                    elif c[0] == "la":
                        w = 2
                    elif c[0] == "li.s" and len(c[1]) == 2:
                        # lui and mtc1 in an FP register; lui, plus ori for a nonzero low half, in a general one.
                        if c[1][0].startswith("$f"):
                            w = 2 if lui_constant(c[1][1]) else 1
                        else:
                            w = 1 if lui_constant(c[1][1]) else 2
                    words += w
                if not aborted and words < 5:
                    pad = ["\tnop"] * (5 - words)
                    if reorder:
                        out += ["\t.set\tnoreorder"] + pad + [line, "\tnop", "\t.set\treorder"]
                    else:
                        out += pad + [line]
                    continue
        out.append(line)
    return out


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


def pads_labels(src, compiler):
    """Library units take label_nops, but not those of ee-gcc 2.9-990721, whose output needs no pad in any version."""
    return ("/lib/" in src or src.startswith("lib/")) and "990721" not in compiler


def gnu_text(lines, src, compiler, mode, includes):
    """The text of the compiler, changed so that the GNU assembler gives what the Sony assembler makes of it."""
    ext = [l for l in lines if l.lstrip().startswith(".extern")]
    body = [l for l in lines if not l.lstrip().startswith(".extern")]
    # When assembling with -Iasm/<version>, rewrite .include "asm/..." to .include "..." so per-version asm resolves.
    if includes:
        body = [re.sub(r'(\.include\s+\\?")asm/', r"\1", l) for l in body]
    # The Sony assembler makes move as daddu rd,rs,zero. The GNU assembler makes or.
    body = [re.sub(r"^(\s*)move\t(\$\w+),(\$\w+)", r"\1daddu\t\2,\3,$0", l) for l in body]
    if "/lib/sce/" in src:
        body = sdk_short_loops(body)
    body = float_loads(body, mode)
    body = compare_nops(body)
    if pads_labels(src, compiler):
        body = label_nops(body)
    body = lis_slots(div_nops(hazards(body)))
    body = kept_slots(body)
    body = ee_la(ext + body)[len(ext):]
    body = pool_loads(body, pool_labels(body, includes))
    body = r5900_hilo_div(body)
    body = r5900_sqrt(body)
    body = r5900_mfc1_mult(body)
    body = r5900_short_loops(body)
    body = [r5900_mult(re.sub(r"^(\s*)break\t(\d+)$", r"\1break\t0,\2", l)) for l in body]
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
    text = "\n".join(lines) if rest[0] == "ee-as" else gnu_text(lines, src, cc[0], rest[0], [a[2:] for a in asm if a.startswith("-I")])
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
