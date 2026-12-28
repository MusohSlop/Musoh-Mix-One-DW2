#!/usr/bin/env python3
"""Test a full-size US fog wall screenshot at tick 5350, before walking forward.

The roof edge distinguishes the four AA modes even when the pre-presentation
fields match. The colour bands are calibrated for the 5x 16:9 Windows replay
on an RTX 4080 SUPER. See native/PERF_HANDOFF.md for the camera and route.
"""
import argparse
from pathlib import Path
import struct
import zlib

from check_fog_wall import pale


WIDTH, HEIGHT = 4270, 2160
STRIDE = 1 + 3 * WIDTH


def read_shot(path):
    """Only the renderer's own RGB PNG format, without an image library."""
    png = path.read_bytes()
    if png[:8] != b"\x89PNG\r\n\x1a\n" or png[12:16] != b"IHDR":
        raise ValueError("expected a Windows Vulkan screenshot")
    if struct.unpack_from(">II5B", png, 16) != (WIDTH, HEIGHT, 8, 2, 0, 0, 0):
        raise ValueError("expected a 4270x2160 RGB screenshot")
    pos, chunks = 8, []
    while pos < len(png):
        size, kind = struct.unpack_from(">I4s", png, pos)
        end = pos + size + 8
        if zlib.crc32(png[pos + 4:end]) != struct.unpack_from(">I", png, end)[0]:
            raise ValueError("damaged screenshot")
        if kind == b"IDAT":
            chunks.append(png[pos + 8:end])
        pos = end + 4
    if kind != b"IEND":
        raise ValueError("missing end of screenshot")
    rgb = zlib.decompress(b"".join(chunks))
    if len(rgb) != HEIGHT * STRIDE or any(rgb[::STRIDE]):
        raise ValueError("expected original unfiltered scanlines")
    return rgb


def wall(rgb):
    # Same window as the approach in check_fog_wall.py. Allow a few isolated
    # colour matches on antialiased silhouettes, never a contiguous streak.
    dark = count = longest = 0
    for y in range(95 * 10, 130 * 10):
        pos = y * STRIDE + 1 + (107 + 40) * 15
        streak = 0
        for i in range(pos, pos + 345 * 15, 3):
            dark += rgb[i] < 75
            if pale(rgb[i], rgb[i + 1], rgb[i + 2]):
                count += 1
                streak += 1
                longest = max(longest, streak)
            else:
                streak = 0
    if dark < 0.75 * 345 * 35 * 50:
        raise ValueError("camera missed the wood")
    return count, longest


def roof(rgb):
    # First sky-to-roof transition in each column. Select points with
    # uninterrupted sky above and solid dark tiles directly below.
    def blue(x, y):
        return rgb[y * STRIDE + 3 * x + 3]

    solid = low = middle = high = light = 0
    for x in range(round(.255 * WIDTH), round(.385 * WIDTH)):
        for y in range(round(.15 * HEIGHT), round(.33 * HEIGHT)):
            b = blue(x, y)
            if b < 205:
                break
        else:
            continue
        if min(blue(x, yy) for yy in range(y - 4, y)) < 213:
            continue
        if max(blue(x, yy) for yy in range(y + 2, y + 5)) > 72:
            continue
        solid += b < 46
        low += 46 <= b < 92
        middle += 92 <= b < 140
        high += 140 <= b < 190
        light += 190 <= b
    if solid + low + middle + high + light < 260:
        raise ValueError("camera missed the watchtower roof")
    mixed = low + middle + high + light
    if mixed <= 3:
        return "off"
    if middle >= 100 and low + high + light < 5:
        return "msaa2x"
    if min(low, middle, high) >= 50 and light < 5:
        return "msaa4x"
    if high >= 40 and light >= 10 and mixed >= 100:
        return "fxaa"
    raise ValueError(f"unexpected roof coverage bands {(solid, low, middle, high, light)}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("aa", choices=["off", "fxaa", "msaa2x", "msaa4x"])
    parser.add_argument("images", type=Path, nargs="+")
    args = parser.parse_args()
    failed = False
    for path in args.images:
        try:
            rgb = read_shot(path)
            count, longest = wall(rgb)
            observed = roof(rgb)
            print(f"{path.name}  {observed}, {count} pale pixels, longest run {longest}")
            failed |= observed != args.aa or count > 12 or longest > 2
        except (ValueError, OSError, struct.error, zlib.error) as exc:
            print(f"{path.name} failed ({exc})")
            failed = True
    return int(failed)


if __name__ == "__main__":
    raise SystemExit(main())
