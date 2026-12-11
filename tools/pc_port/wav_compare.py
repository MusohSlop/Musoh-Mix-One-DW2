#!/usr/bin/env python3
"""wav_compare.py: is the sound of two runs the same? (docs/pc_port/NATIVE_PLAN.md, Step 8 and section 15)

    python3 tools/pc_port/wav_compare.py A.wav B.wav [--tolerance N] [--window SAMPLES]

A and B are DW2_WAV captures (48 kHz stereo 16-bit, written in step with the vertical blank) of two lockstep runs
with the same scripted pad and DW2_FIXED_SEED=1. Step 8's exit test asks for the same events at the same sample
positions and a residual small enough to be rounding. The report gives the lengths, the frames that differ, the
largest difference of a sample, where the first difference is, and the windows (of --window frames, default 4800:
a tenth of a second) whose largest difference exceeds --tolerance (default 4, of 32768), with the levels of both
runs there, so that a sound that starts or ends at another place shows as a window where one run is silent.

Exit status 0 when the lengths are equal and no window exceeds the tolerance, 1 otherwise."""
import argparse, struct, sys


def read_wav(path):
    b = open(path, 'rb').read()
    if b[:4] != b'RIFF' or b[8:12] != b'WAVE':
        raise SystemExit('%s: not a WAV file' % path)
    i, fmt, data = 12, None, None
    while i + 8 <= len(b):
        tag, n = b[i:i + 4], struct.unpack('<I', b[i + 4:i + 8])[0]
        body = b[i + 8:i + 8 + n]
        if tag == b'fmt ':
            fmt = struct.unpack('<HHIIHH', body[:16])
        elif tag == b'data':
            data = body
        i += 8 + n + (n & 1)
    if not fmt or data is None or fmt[0] != 1 or fmt[5] != 16:
        raise SystemExit('%s: not 16-bit PCM' % path)
    return fmt[1], fmt[2], data


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('a')
    ap.add_argument('b')
    ap.add_argument('--tolerance', type=int, default=4)
    ap.add_argument('--window', type=int, default=4800)
    a = ap.parse_args()
    ca, ra, da = read_wav(a.a)
    cb, rb, db = read_wav(a.b)
    if (ca, ra) != (cb, rb):
        print('FAIL: formats differ (%d channels %d Hz, %d channels %d Hz)' % (ca, ra, cb, rb))
        return 1
    na, nb = len(da) // 2, len(db) // 2
    n = min(na, nb)
    sa = struct.unpack('<%dh' % n, da[:2 * n])
    sb = struct.unpack('<%dh' % n, db[:2 * n])
    first, worst, differ = None, 0, 0
    bad = []
    w = a.window * ca
    for start in range(0, n, w):
        if da[2 * start:2 * (start + w)] == db[2 * start:2 * (start + w)]:
            continue
        top, la, lb = 0, 0, 0
        for k in range(start, min(n, start + w)):
            x, y = sa[k], sb[k]
            if x != y:
                d = abs(x - y)
                differ += 1
                if first is None:
                    first = k
                if d > top:
                    top = d
            if abs(x) > la:
                la = abs(x)
            if abs(y) > lb:
                lb = abs(y)
        worst = max(worst, top)
        if top > a.tolerance:
            bad.append((start // ca, top, la, lb))
    print('frames: %d and %d (%d Hz, %d channels); compared %d; samples that differ %d (%.4f %%), largest %d'
          % (na // ca, nb // ca, ra, ca, n // ca, differ, 100.0 * differ / max(n, 1), worst))
    if first is not None:
        print('first difference at frame %d (%.3f s)' % (first // ca, first / ca / ra))
    for f, top, la, lb in bad[:20]:
        print('  %.3f s: largest difference %d; levels %d and %d' % (f / ra, top, la, lb))
    if len(bad) > 20:
        print('  ... %d windows in all' % len(bad))
    if na != nb or bad:
        print('FAIL: %s' % ('the lengths differ' if na != nb else '%d windows past the tolerance' % len(bad)))
        return 1
    print('PASS: the same sound (differences of %d at most)' % worst)
    return 0


if __name__ == '__main__':
    sys.exit(main())
