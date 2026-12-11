#!/usr/bin/env python3
"""dump_compare.py A.bin B.bin [--a RANGE ...] [--b RANGE ...]: two DW2_DIGESTDUMP dumps of one tick (platform.c:
maindata, group_info, gPlayerData, unit_group, the random seed) compared word by word, for builds whose memory lies
in different places (native plan Step 9). A RANGE is NAME:LO-HI (hex), a region of memory as it lies in that run
(the heap arena: the run's log says "heap: the arena at LO-HI"; the window build's heap starts at _end rounded to
64 KB). A word that differs is a pointer move when A's value lies in a region of A's and B's value in the region of
B's of the same name, at the same offset. Every other differing word is reported: the two runs differ in the
game's state, not only in where its memory lies.

    python3 tools/pc_port/dump_compare.py base/digest-3000.bin new/digest-3000.bin \\
        --a heap:004d0000-01f58000 --b heap:90000000-91b20000
"""
import argparse
import struct
import sys

OBJECTS = [('maindata', 0x3e00), ('group_info', 0x9f60), ('gPlayerData', 0x30), ('unit_group', 145 * 5344),
           ('rand', 4)]


def ranges(specs):
    out = {}
    for s in specs or []:
        name, span = s.split(':')
        lo, hi = (int(x, 16) for x in span.split('-'))
        out[name] = (lo, hi)
    return out


def region(v, rs):
    for name, (lo, hi) in rs.items():
        if lo <= v < hi:
            return name, v - lo
    return None, None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('a')
    ap.add_argument('b')
    ap.add_argument('--a', dest='ra', action='append', help='NAME:LO-HI, a region of run A')
    ap.add_argument('--b', dest='rb', action='append', help='NAME:LO-HI, a region of run B')
    ap.add_argument('--show', type=int, default=20, help='other differences to list (default 20)')
    a = ap.parse_args()
    da, db = open(a.a, 'rb').read(), open(a.b, 'rb').read()
    ra, rb = ranges(a.ra), ranges(a.rb)
    if len(da) != len(db):
        print('the dumps differ in size (%d, %d): unit_group present in one only?' % (len(da), len(db)))
        return 1
    at, moved, other, shown = 0, {}, 0, 0
    for obj, size in OBJECTS:
        if at >= len(da):
            break
        n = min(size, len(da) - at)
        for k in range(0, n - n % 4, 4):
            x, = struct.unpack_from('<I', da, at + k)
            y, = struct.unpack_from('<I', db, at + k)
            if x == y:
                continue
            nx, ox = region(x, ra)
            ny, oy = region(y, rb)
            if nx and nx == ny and ox == oy:
                moved[(obj, nx)] = moved.get((obj, nx), 0) + 1
                continue
            other += 1
            if shown < a.show:
                print('  differs: %s+0x%x: %08x / %08x' % (obj, k, x, y))
                shown += 1
        at += size
    for (obj, name), c in sorted(moved.items()):
        print('  %-12s %6d words: %s pointers, the same offset in both runs' % (obj, c, name))
    if other:
        print('FAIL: %d words differ that are not pointer moves' % other)
        return 1
    print('PASS: every differing word is a pointer into a region that moved, at the same offset')
    return 0


if __name__ == '__main__':
    sys.exit(main())
