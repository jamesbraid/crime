#!/usr/bin/env python3
# SPDX-License-Identifier: BSD-3-Clause
"""Disassemble a VICE .mex program (MSP instruction set). Usage: vice_dis.py [--check] FILE..."""
import struct
import sys
import tomllib
from pathlib import Path

ISA = tomllib.loads((Path(__file__).parent / "vice_isa.toml").read_text())
REG = ("zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 "
       "s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp s8 ra").split()
SPECIAL = {0: "sll", 2: "srl", 3: "sra", 4: "sllv", 6: "srlv", 7: "srav", 8: "jr", 9: "jalr",
           13: "break", 32: "add", 33: "addu", 34: "sub", 35: "subu", 36: "and", 37: "or",
           38: "xor", 39: "nor", 42: "slt", 43: "sltu"}
IMM = {8: "addi", 9: "addiu", 10: "slti", 11: "sltiu", 12: "andi", 13: "ori", 14: "xori",
       15: "lui", 32: "lb", 33: "lh", 35: "lw", 36: "lbu", 37: "lhu", 40: "sb", 41: "sh", 43: "sw"}


def dis(w, pc):
    """Return the text of one instruction word, or None if it does not decode."""
    op, rs, rt, rd = w >> 26, w >> 21 & 31, w >> 16 & 31, w >> 11 & 31
    sa, fn, imm = w >> 6 & 31, w & 63, w & 0xffff
    simm = imm - 0x10000 if imm & 0x8000 else imm
    target = (pc + 4 + 4 * simm) & 0xffffffff
    if w == 0:
        return "nop"
    if op == 0 and fn in SPECIAL:
        n = SPECIAL[fn]
        if fn < 4:
            return f"{n} {REG[rd]},{REG[rt]},{sa}"
        if fn < 8:
            return f"{n} {REG[rd]},{REG[rt]},{REG[rs]}"
        if fn == 8:
            return f"jr {REG[rs]}"
        if fn == 9:
            return f"jalr {REG[rd]},{REG[rs]}"
        if fn == 13:
            return "break"
        return f"{n} {REG[rd]},{REG[rs]},{REG[rt]}"
    if op == 1 and rt in (0, 1, 16, 17):
        n = {0: "bltz", 1: "bgez", 16: "bltzal", 17: "bgezal"}[rt]
        return f"{n} {REG[rs]},{target:x}"
    if op in (2, 3):
        return f"{'j' if op == 2 else 'jal'} {(w & 0x3ffffff) * 4:x}"
    if op in (4, 5):
        return f"{'beq' if op == 4 else 'bne'} {REG[rs]},{REG[rt]},{target:x}"
    if op in (6, 7) and rt == 0:
        return f"{'blez' if op == 6 else 'bgtz'} {REG[rs]},{target:x}"
    if op in IMM:
        if op >= 32:
            return f"{IMM[op]} {REG[rt]},{simm}({REG[rs]})"
        if op == 15:
            return f"lui {REG[rt]},{imm:#x}"
        return f"{IMM[op]} {REG[rt]},{REG[rs]},{imm:#x}"
    move = {0: "mfc", 2: "cfc", 4: "mtc", 6: "ctc"}
    if op in (0x11, 0x13) and rs in move and not w & 0x7ff:
        return f"{move[rs]}{op - 0x10} {REG[rt]},${rd}"
    if op == 0x12 and w >> 25 & 1:
        entry = ISA["compute"].get(str(fn))
        return entry and f"{entry[0]} $v{sa},$v{rd},$v{rt}[{rs & 15}]"
    if op == 0x12 and rs in move and not w & 0x7f:
        if rs in (0, 4):
            return f"{move[rs]}2 {REG[rt]},$v{rd}[{w >> 7 & 15}]"
        ctl = ISA["vector_control"].get(str(rd))
        return ctl and f"{move[rs]}2 {REG[rt]},{ctl[0]}"
    if op in (0x32, 0x3a):
        entry = ISA["load_store"].get(str(rd))
        if not entry:
            return None
        off = (w & 127) - (128 if w & 64 else 0)
        return f"{entry[op == 0x3a]} $v{rt}[{w >> 7 & 15}],{off * entry[2]}({REG[rs]})"
    return None


def load(path):
    """Return (load address, instruction words) of a .mex file."""
    data = Path(path).read_bytes()
    addr, _entry, count, quads = struct.unpack_from(">4I", data)
    return addr, struct.unpack_from(f">{count}I", data, 16 + 16 * quads)


def main(argv):
    check = "--check" in argv
    bad = 0
    for path in (a for a in argv if a != "--check"):
        addr, words = load(path)
        unknown = 0
        for i, w in enumerate(words):
            text = dis(w, addr + 4 * i)
            unknown += text is None
            if not check:
                print(f"{addr + 4 * i:04x}: {w:08x}  {text or '.word'}")
        if check:
            print(f"{path}: {len(words)} words, {unknown} undecoded")
        bad += unknown
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
