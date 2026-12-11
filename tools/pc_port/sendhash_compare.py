#!/usr/bin/env python3
"""sendhash_compare.py: did two runs give the renderer the same commands, tick for tick? (native plan Step 9, 64-bit)

    python3 tools/pc_port/sendhash_compare.py RUN_A RUN_B [--frames] [--run N]

RUN_A and RUN_B are lockstep run folders (region_run.sh) whose dw2.log has DW2_SENDHASH's lines ("sendhash tick N:
HASH, C commands": the drawing thread's commands of each tick, hashed as they are queued, port/src/render_gpu.c).
The hash leaves out what differs between the 32-bit and the 64-bit program by its nature (a draw's object address),
so the two widths' runs of one pad log the same line for every tick whose commands are the same.

Two runs of the same program differ too, at a few single ticks (the hosted opening: 5 of 6000 between two 32-bit
runs): what a reference reads when the drawing thread plays it (render.c, "references
read when played") depends on how far the game has got by then. A bug of the 64-bit program shows as a stretch of
ticks (a missing object differs on every tick it is drawn), so the commands pass when no stretch of differing ticks
is longer than N (--run, default 3).

With --frames, also the runs' frames (frame-N.ppm) pixel for pixel, each frame that differs marked by whether the
commands of its tick were the same: such a frame was drawn from the same commands, and its pixels differ in the
rasterizer (on the build guest the 32-bit program's software Vulkan is Debian's i386 lavapipe, the 64-bit one's the
amd64 lavapipe: their results differ by a level here and there, also with GALLIUM_OVERRIDE_CPU_CAPS equal,
native-m64-run's brief).

Last line: "commands: N ticks, D differ (first at T, longest stretch L); frames: I of F identical, R from equal
commands" (the frame part with --frames). Exit status 0 when the commands pass (and with --frames, when every frame
that differs was drawn from equal commands), 1 otherwise, 2 when a run has no sendhash lines."""
import os
import re
import sys

LINE = re.compile(r'sendhash tick (\d+): ([0-9a-f]+), (\d+) commands')


def ticks(run):
    """{tick: (hash, commands)} of a run's log; a tick logged twice (a restart) keeps its last line"""
    out = {}
    try:
        with open(os.path.join(run, 'dw2.log'), errors='replace') as f:
            for line in f:
                m = LINE.search(line)
                if m:
                    out[int(m.group(1))] = (m.group(2), int(m.group(3)))
    except OSError:
        pass
    return out


def ppm(path):
    b = open(path, 'rb').read()
    m = re.match(rb'P6\s+(\d+)\s+(\d+)\s+(\d+)\s', b)
    return (int(m.group(1)), int(m.group(2))), b[m.end():]


def main():
    argv = sys.argv[1:]
    limit = 3
    if '--run' in argv:
        i = argv.index('--run')
        limit = int(argv[i + 1])
        del argv[i:i + 2]
    args = [a for a in argv if not a.startswith('--')]
    if len(args) != 2:
        print(__doc__)
        return 2
    a, b = ticks(args[0]), ticks(args[1])
    if not a or not b:
        print('commands: no sendhash lines in %s' % ' and '.join(r for r, t in zip(args, (a, b)) if not t))
        return 2
    common = sorted((set(a) & set(b)) - {0})        # (tick 0: what was queued before the first tick)
    differ = [t for t in common if a[t] != b[t]]
    longest, run, prev = 0, 0, None
    for t in differ:
        run = run + 1 if prev is not None and t == prev + 1 else 1
        longest = max(longest, run)
        prev = t
    for t in differ[:5]:
        print('tick %d: %s, %d commands | %s, %d commands' % (t, a[t][0], a[t][1], b[t][0], b[t][1]))
    report = 'commands: %d ticks, %d differ%s' % (len(common), len(differ), ' (first at %d, longest stretch %d)'
                                                    % (differ[0], longest) if differ else '')
    ok = longest <= limit
    if '--frames' in argv:
        frames = lambda d: {int(m.group(1)): f for f in os.listdir(d) for m in [re.match(r'frame-(\d+)\.ppm$', f)] if m}
        fa, fb = frames(args[0]), frames(args[1])
        both = sorted(set(fa) & set(fb))
        same = raster = 0
        for n in both:
            sa, pa = ppm(os.path.join(args[0], fa[n]))
            sb, pb = ppm(os.path.join(args[1], fb[n]))
            if sa == sb and pa == pb:
                same += 1
                continue
            equal = sa == sb and n in a and n in b and a[n] == b[n]
            raster += equal
            px = sum(1 for i in range(0, min(len(pa), len(pb)), 3) if pa[i:i + 3] != pb[i:i + 3]) if sa == sb else -1
            print('frame %d: %s pixels differ; %s' % (n, px if px >= 0 else 'sizes', 'commands of its tick equal'
                                                    if equal else 'commands of its tick NOT equal'))
        report += '; frames: %d of %d identical, %d from equal commands' % (same, len(both), raster)
        ok = ok and bool(both) and same + raster == len(both)
    print(report)
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
