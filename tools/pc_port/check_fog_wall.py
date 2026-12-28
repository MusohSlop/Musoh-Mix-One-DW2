#!/usr/bin/env python3
"""Check the US fog wall replay's 640x216 field captures. See native/PERF_HANDOFF.md."""
import argparse
from pathlib import Path

from shot_compare import read_ppm


# The first strip is solid wood while approaching. After the first turn
# a wider, lower strip catches the wall behind combatants. Exclude views
# through the open gate and between the trees where sky is expected.
APPROACH = (5325, 5350, 5370, 5390, *range(5410, 5531, 10))
TURNS = (5680, 5690, 5700, 5715, 5730, 5750, 5780, 5810, 5890, 5905, 5920, 6000, 6020)
TICKS = APPROACH + TURNS


def sample(rgb, left, top, width, height):
    for y in range(top, top + height):
        start = (y * 640 + left) * 3
        for i in range(start, start + width * 3, 3):
            yield rgb[i], rgb[i + 1], rgb[i + 2]


def pale(r, g, b):
    return 165 <= r <= 178 and 188 <= g <= 201 and 211 <= b <= 224


def check(path):
    w, h, rgb = read_ppm(path)
    if (w, h, len(rgb)) != (640, 216, 640 * 216 * 3):
        raise ValueError("expected a full 640x216 field")
    # Reject a missed input, wrong route or blank frame.
    sky = sum(pale(*p) for p in sample(rgb, 40, 1, 345, 34))
    tick = int(path.stem.split("-")[-1])
    left, top, width, height = (20, 90, 505, 24) if tick in TURNS else (40, 95, 345, 35)
    dark = holes = 0
    for r, g, b in sample(rgb, left, top, width, height):
        dark += r < 75
        holes += pale(r, g, b)
    if sky < 345 * 34 * 0.65 or dark < width * height * 0.70:
        raise ValueError("expected the palisade under open sky")
    return holes


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("runs", type=Path, nargs="+", help="DW2_SHOTDIR for each run")
    failed = False
    for run in parser.parse_args().runs:
        try:
            counts = [check(run / f"frame-{t}.ppm") for t in TICKS]
        except (ValueError, OSError) as exc:
            print(f"{run.name} failed ({exc})")
            failed = True
            continue
        print(f"{run.name}  {len(TICKS)} fields, {sum(counts)} fog-coloured pixels across the wood")
        failed |= any(counts)
    return int(failed)


if __name__ == "__main__":
    raise SystemExit(main())
