#!/usr/bin/env python3
"""shot_compare.py: are two runs' pictures the same, pixel for pixel? (docs/pc_port/NATIVE_PLAN.md, Step 0)

    python tools/pc_port/shot_compare.py DIR_A DIR_B [--diff OUTDIR]

DIR_A and DIR_B hold frame-N.ppm captures (DW2_FRAMESHOTS, DW2_SHOTDIR) of two runs with the same scripted pad,
DW2_LOCKSTEP=1 and DW2_FIXED_SEED=1, for example the packet path and a family drawn natively. Daniel's rule
(2026-11-30) is pixel-identical: a pair passes only when every pixel is the same. For each frame the report gives
the pixels that differ, the largest difference of a channel and the box around them; --diff writes a picture of
each failing pair's differences (white where they differ, the picture dimmed elsewhere).

Exit status 0 when every frame present in both folders is identical, 1 otherwise."""
import argparse, os, re, sys


def read_ppm(path):
    b = open(path, 'rb').read()
    m = re.match(rb'P6\s+(\d+)\s+(\d+)\s+(\d+)\s', b)
    if not m:
        raise SystemExit('%s: not a binary PPM' % path)
    w, h = int(m.group(1)), int(m.group(2))
    return w, h, b[m.end():m.end() + w * h * 3]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('a')
    ap.add_argument('b')
    ap.add_argument('--diff')
    a = ap.parse_args()
    frames = lambda d: {int(m.group(1)): f for f in os.listdir(d) for m in [re.match(r'frame-(\d+)\.ppm$', f)] if m}
    fa, fb = frames(a.a), frames(a.b)
    both = sorted(set(fa) & set(fb))
    if not both:
        print('no frame in both folders')
        return 1
    bad = 0
    for n in both:
        wa, ha, pa = read_ppm(os.path.join(a.a, fa[n]))
        wb, hb, pb = read_ppm(os.path.join(a.b, fb[n]))
        if (wa, ha) != (wb, hb):
            print('frame %d: sizes differ, %dx%d and %dx%d' % (n, wa, ha, wb, hb))
            bad += 1
            continue
        if pa == pb:
            print('frame %d: identical (%dx%d)' % (n, wa, ha))
            continue
        diff, mx, box = 0, 0, [wa, ha, -1, -1]
        out = bytearray(len(pa)) if a.diff else None
        for i in range(0, len(pa), 3):
            d = max(abs(pa[i] - pb[i]), abs(pa[i + 1] - pb[i + 1]), abs(pa[i + 2] - pb[i + 2]))
            if d:
                diff += 1
                mx = max(mx, d)
                x, y = (i // 3) % wa, (i // 3) // wa
                box = [min(box[0], x), min(box[1], y), max(box[2], x), max(box[3], y)]
                if out is not None:
                    out[i:i + 3] = b'\xff\xff\xff'
            elif out is not None:
                out[i:i + 3] = bytes(c // 4 for c in pa[i:i + 3])
        print('frame %d: %d pixels differ (%.3f %%), largest %d, within x %d-%d y %d-%d'
              % (n, diff, 100.0 * diff / (wa * ha), mx, box[0], box[2], box[1], box[3]))
        bad += 1
        if out is not None:
            os.makedirs(a.diff, exist_ok=True)
            with open(os.path.join(a.diff, 'diff-%d.ppm' % n), 'wb') as f:
                f.write(b'P6\n%d %d\n255\n' % (wa, ha) + bytes(out))
    print('%d of %d frames identical' % (len(both) - bad, len(both)))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
