#!/usr/bin/env python3
"""Collect a battle save pickup and Continue in a fresh x64 Linux process.

Requires the matching pc_link.py --m64 output and local disc image.
Only a temporary executable and temporary save directory are used.
"""
import argparse
import json
import os
from pathlib import Path
import resource
import struct
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parents[2]
REGIONS = {"us": 1, "eu": 2, "fr": 3, "de": 4}
PROMPT = (",5610:-,5700:left,5709:-,5750:cross,5758:-,5880:left,5887:-,"
          "5930:cross,5938:-,6070:left,6080:-,6130:cross,6138:-")


def link_test(link, exe, region):
    plan = json.loads((link / "win_plan.json").read_text())
    if not plan["m64"] or plan["region"] != region or plan["pal"]:
        raise ValueError(f"expected a 64-bit {region} link with the default 60 Hz timing")
    libs = subprocess.check_output(["gcc", "-print-file-name=libstdc++.so.6"], text=True).strip()
    subprocess.run([
        "gcc", "-m64", "-O2", "-fpie", "-pie", "-Iinclude", "-Iport/include",
        "-Wno-discarded-qualifiers",  # SyncMemoryCard passes volatile fields to sceMcSync.
        "-DDW2_PLATFORM=1", f"-DDW2_REGION={REGIONS[region]}",
        "-o", exe, "@" + str(link / "objects.txt"), "port/tests/card_pickup.c",
        "-Wl,--wrap=GameLoopSave,--wrap=SetItemResult,--wrap=Mc2ExtSysMakeWrite",
        "-Wl,--wrap=scenario_load_stage_status",
        link / "aliases.ld", libs, "-lm", "-rdynamic", "-Wl,--no-warn-rwx-segments",
        "-Wl,-T," + str(link / "pc.ld"),
    ], cwd=ROOT, check=True)


def check_files(card):
    files = [p for p in card.rglob("*") if p.is_file() and p.name != "modifications.ini"]
    images = {p.stat().st_size: p for p in files}
    if (len(files) != 4 or 964 not in images or images[964].read_bytes()[:4] != b"PS2D"
            or not any(n in images for n in (99208, 99212))):
        raise ValueError("expected the two icons, profile and battle data")
    for size, offset, used in ((8192, 0x1f98, 8096), (0x2c800, 0x25820, 0x25830)):
        data = images[size].read_bytes()
        check, inverse = struct.unpack_from("<HH", data, offset)
        actual = sum(n for (n,) in struct.iter_unpack("<H", data[:offset])) & 0xffff
        if actual != check or check ^ inverse != 0xffff or any(data[used:]):
            raise ValueError(f"invalid checksum or padding in {images[size].name}")


def play(exe, card, disc, pad, resume):
    env = {k: v for k, v in os.environ.items() if not k.startswith("DW2_")}
    env.update(DW2_GAMEFILES=str(disc), DW2_SAVES=str(card), DW2_NOMOVIE="1",
               DW2_FIXED_SEED="1", DW2_LOCKSTEP="1", DW2_NOMODS="1", DW2_PAD=pad)
    if resume:
        env["DW2_EXPECT_CONTINUE"] = "1"
    result = subprocess.run([exe], cwd=exe.parent, env=env, capture_output=True, timeout=240)
    marker = b"card test: restored battle" if resume else b"card test: collected pickup"
    if result.returncode or marker not in result.stderr:
        raise RuntimeError(f"game exited {result.returncode}\n{result.stderr[-1200:].decode(errors='replace')}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("region", choices=REGIONS)
    parser.add_argument("link", type=Path)
    parser.add_argument("disc", type=Path)
    args = parser.parse_args()
    resource.setrlimit(resource.RLIMIT_CORE, (0, 0))
    disc = args.disc.resolve(strict=True)
    route = (ROOT / "tools/pc_port/pads" / f"{args.region}_soak.txt").read_text().strip()
    with tempfile.TemporaryDirectory(prefix="dw2-pickup-") as scratch:
        exe, card = Path(scratch) / "dw2", Path(scratch) / "save"
        card.mkdir()
        link_test(args.link.resolve(), exe, args.region)
        play(exe, card, disc, route.split(",5400:")[0] + PROMPT, False)
        check_files(card)
        print(f"{args.region} pickup and both save images passed", flush=True)
        play(exe, card, disc, route.split(",4560:")[0], True)
        print(f"{args.region} Continue restored the battle")


if __name__ == "__main__":
    main()
