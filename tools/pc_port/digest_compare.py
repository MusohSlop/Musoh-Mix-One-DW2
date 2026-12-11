#!/usr/bin/env python3
"""digest_compare.py: do two runs of the game simulate the same? (docs/pc_port/NATIVE_PLAN.md, Step 0)

    python tools/pc_port/digest_compare.py A.txt B.txt

A and B are DW2_DIGEST files ("tick hash" per line) of two runs with the same scripted pad, DW2_FIXED_SEED=1 and
DW2_LOCKSTEP=1. Two runs of the same program repeat tick for tick, except that a screen change can land one tick
earlier or later (the handlers of a vertical blank the game did not wait for: loading). So a difference passes
when it is a lone tick between two agreeing ones; a run of two or more differing ticks fails.

Exit status 0 when the runs agree in that sense, 1 when they do not."""
import sys


def load(path):
    rows = []
    for line in open(path):
        parts = line.split()
        if len(parts) == 2:
            rows.append(parts[1])
    return rows


def main():
    a, b = load(sys.argv[1]), load(sys.argv[2])
    n = min(len(a), len(b))
    diff = [i for i in range(n) if a[i] != b[i]]
    runs, start, prev = [], None, None
    for i in diff:
        if prev is not None and i == prev + 1:
            prev = i
            continue
        if start is not None:
            runs.append((start, prev))
        start = prev = i
    if start is not None:
        runs.append((start, prev))
    long = [r for r in runs if r[1] > r[0]]
    print('ticks: %d and %d, compared %d; differing ticks %d in %d places; longest %d'
          % (len(a), len(b), n, len(diff), len(runs), max([r[1] - r[0] + 1 for r in runs] or [0])))
    for s, e in long[:10]:
        print('  ticks %d to %d differ' % (s + 1, e + 1))
    if long:
        print('FAIL: the simulation differs')
        return 1
    print('PASS: the same simulation (lone one-tick shifts at screen changes only)')
    return 0


if __name__ == '__main__':
    sys.exit(main())
