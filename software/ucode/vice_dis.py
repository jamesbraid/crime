#!/usr/bin/env python3
# SPDX-License-Identifier: BSD-3-Clause
"""Check the VICE JPEG encode table against the decode table.

Usage: vice_dis.py --tables cjpeg.btbl djpeg.btbl

Programs are disassembled by retools/tools/ucode/ucodedis.py --isa vice.
"""
import struct
import sys
from pathlib import Path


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
    if argv[:1] != ["--tables"] or len(argv) != 3:
        sys.exit(__doc__)
    return check_tables(*argv[1:])


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
