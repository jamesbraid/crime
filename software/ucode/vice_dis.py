#!/usr/bin/env python3
# SPDX-License-Identifier: BSD-3-Clause
"""Disassemble VICE programs: .mex (signal processor) and .bex (bitstream processor).

Usage: vice_dis.py [--check] FILE...
       vice_dis.py --tables cjpeg.btbl djpeg.btbl
"""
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


def dis_bsp(w, pc):
    """Return the text of one bitstream processor word, or None if it does not decode."""
    isa = ISA["bsp"]
    fmt, rd, rs, rt, imm = w >> 14, w >> 8 & 7, w >> 3 & 7, w & 7, w & 255
    if fmt == 2:
        op = w >> 11 & 7
        return f"{isa['a'][op]} r{rd},{imm:#x}"
    if fmt == 0:
        name, cond = isa["b"][w >> 11 & 7], isa["condition"][rd]
        if name == "NOP":
            return "NOP" if w == 0 else None
        if name == "B":
            return f"B.{cond} {pc + 2 + 2 * (imm - 256 if imm & 128 else imm):x}"
        if name in ("BREAK", "RESUME"):
            return name if not w & 0x7ff else None
        if name == "JR":
            return f"JR.{cond} r{rt}" if not w & 0xf8 else None
        return f"{name} r{rd},{imm:#x}"
    x, rd = w >> 9 & 1, w >> 6 & 7
    op = w >> 10 & 15
    if fmt == 1:
        name = isa["c"][op]
        if name == "COPYTO":
            return None if rt else f"COPYTO {isa['alternate'][w >> 6 & 15]},r{rs}"
        if name == "COPYFROM":
            return None if rt else f"COPYFROM r{rd},{isa['alternate'][x << 3 | rs]}"
        if x:
            if name != "ADD":
                return None
            name = "ADDC"
        if name == "LLOADH":
            return None if rs else f"LLOADH r{rd},[r{rt}]"
        if name == "LSTOREH":
            return None if rd else f"LSTOREH [r{rt}],r{rs}"
        if name == "ARSHIFT":
            return None if rt else f"ARSHIFT r{rd},r{rs}"
        return f"{name} r{rd},r{rs},r{rt}"
    name = isa["d"].get(str(op))
    if not name:
        return None
    p = w >> 8 & 1
    if name in ("getBits", "probeBits"):
        return f"{name} q{x} r{rd},{(w & 15) + 1}"
    if name == "ShiftStream":
        return f"{name} q{x} {(w & 15) + 1}"
    if name == "getBitsR":
        return f"getBits q{x} r{rd},r{rt}"
    if name == "pack_bitstream":
        return f"{name} q{x} {(w >> 4 & 15) + 1},r{rt}"
    if name == "load_code_pack":
        return f"{name} q{x} p{p} {imm:#x}"
    if name == "generic_lookup_pack":
        return f"{name} q{x} r{rt}"
    return f"{name} q{x} p{p}"


def load(path):
    """Return (load address, instruction words) of a .mex file."""
    data = Path(path).read_bytes()
    addr, _entry, count, quads = struct.unpack_from(">4I", data)
    return addr, struct.unpack_from(f">{count}I", data, 16 + 16 * quads)


def lookup(table, root, code, size):
    """Return (bits used, entry) of a left-to-right code in a decode table of 16-entry nodes."""
    node, used, bits = root, 0, format(code, f"0{size}b") + "0" * 16
    while used < 16:
        entry = table[16 * node + int(bits[used:used + 4], 2)]
        if entry & 0x8000:
            return used + (entry >> 11 & 3) + 1, entry
        node, used = entry & 0x7ff, used + 4
    return 0, 0


def check_tables(encode_path, decode_path):
    """Check that each JPEG encode code walks the decode table to a leaf of the same length."""
    enc, dec = ([w for (w,) in struct.iter_unpack(">I", Path(p).read_bytes())]
                for p in (encode_path, decode_path))
    bad = 0
    # name, index of the first encode entry, decode root for DC and for AC
    for name, base, dc_root, ac_root in (("luma", 0, 0, 6), ("chroma", 272, 3, 23)):
        codes = [(dc_root, size, enc[base + 15 - size]) for size in range(12)]
        codes += [(ac_root, i & 15, enc[base + 16 + i]) for i in range(1, 256)
                  if enc[base + 16 + i] >> 21 & 1]
        wrong = 0
        for root, size, word in codes:
            length = word >> 16 & 31
            used, leaf = lookup(dec, root, word & 0xffff, length)
            wrong += used != length or leaf >> 5 & 31 != size
        print(f"{name}: {len(codes)} codes, {wrong} mismatched")
        bad += wrong
    return 1 if bad else 0


def main(argv):
    if argv[:1] == ["--tables"]:
        return check_tables(*argv[1:])
    check = "--check" in argv
    bad = 0
    for path in (a for a in argv if a != "--check"):
        if path.endswith(".bex"):
            data = Path(path).read_bytes()
            addr, size, decode = 0, 2, dis_bsp
            words = struct.unpack(f">{len(data) // 2}H", data)
        else:
            addr, words = load(path)
            size, decode = 4, dis
        unknown = 0
        for i, w in enumerate(words):
            text = decode(w, addr + size * i)
            unknown += text is None
            if not check:
                print(f"{addr + size * i:04x}: {w:0{size * 2}x}  {text or '.word'}")
        if check:
            print(f"{path}: {len(words)} words, {unknown} undecoded")
        bad += unknown
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
