#!/usr/bin/env python3
"""Launch a fresh, trusted local Deck build with all five text settings.

Run on Linux with a 1280x800 display, for example under xvfb-run. The game
starts from another working directory. Only the data tracks are shared with
the extraction. All binaries, settings, shots and saves used by the test
live in temporary directories.
"""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import time

REGIONS = {"us": "USA", "jp": "Japan", "eu": "Europe", "fr": "France", "de": "Germany"}
LAUNCH = "Dynasty Warriors 2.sh"


def boot(folder, region, deck_flag):
    # Do not let a development override hide missing data or affect a real save.
    env = {k: v for k, v in os.environ.items() if not k.startswith("DW2_") and k != "SteamDeck"}
    if deck_flag:
        env["SteamDeck"] = "1"
    env.update(SDL_AUDIODRIVER="dummy", DW2_NOMOVIE="1", DW2_LOCKSTEP="1", DW2_NOCRASHBOX="1",
               DW2_SHOTDIR=str(folder), DW2_TICKSHOTS="120", DW2_SHOTWIDE="1")
    frame = folder / "frame-120.ppm"
    log = folder / "dw2.log"
    lines = 216 if region in ("us", "jp") else 256
    header = f"P6\n768 {lines}\n255\n".encode()
    size = len(header) + 768 * lines * 3
    deadline = time.monotonic() + 120
    with subprocess.Popen([folder / LAUNCH], cwd=folder.parent, env=env) as game:
        try:
            while game.poll() is None and time.monotonic() < deadline:
                if frame.is_file() and frame.stat().st_size >= size:
                    break
                time.sleep(0.1)
            else:
                details = log.read_text(errors="replace")[-900:] if log.exists() else "no log"
                raise RuntimeError(f"{region} did not reach tick 120\n{details}")
        finally:
            if game.poll() is None:
                game.terminate()
                try:
                    game.wait(timeout=5)
                except subprocess.TimeoutExpired:
                    game.kill()
    image = frame.read_bytes()
    if len(image) != size or not image.startswith(header):
        raise ValueError(f"{region} did not render the expected 16:10 field")
    if len(set(image[len(header):])) < 16:
        raise ValueError(f"{region} startup field is blank or nearly blank")
    text = log.read_text(errors="replace")
    expected = [f"({REGIONS[region]}), 60 ticks a second", "swapchain 1280x800",
                "anti-aliasing fxaa", "internal resolution x2, 64 columns wider"]
    if any(problem in text for problem in ("crash:", "fatal:", "NOT DRAWN", "PAST ITS ROOM")):
        raise RuntimeError(f"{region} reported a drawing or startup failure\n{text[-900:]}")
    if region != "jp":
        expected.append("voices: Japanese from ")
    if text.count("[host] found ") < len(REGIONS):
        raise ValueError(f"{region} did not find all five data tracks")
    for item in expected:
        if item not in text:
            raise ValueError(f"{region} missing {item!r} in log\n{text[-900:]}")
    print(f"{region} passed at 1280x800 with {'Gaming' if deck_flag else 'Desktop'} Mode defaults")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folder", type=Path, help="fresh local extraction containing SHA256SUMS")
    src = parser.parse_args().folder.resolve()
    subprocess.run(["sha256sum", "--check", "--strict", "--status", "SHA256SUMS"], cwd=src, check=True)
    settings = (src / "dw2.ini").read_text(encoding="utf-8")
    if settings.splitlines().count("game=us") != 1:
        raise ValueError("expected the packaged US startup profile")
    for lang in REGIONS:
        with tempfile.TemporaryDirectory() as temp:
            folder = Path(temp).resolve() / "Dynasty Warriors 2"
            folder.mkdir()
            for name in [LAUNCH, *("dw2-" + r for r in REGIONS)]:
                shutil.copy2(src / name, folder)
            (folder / "game files").symlink_to(src / "game files", target_is_directory=True)
            (folder / "save folder").mkdir()
            mods = src / "save folder" / "modifications.ini"
            if mods.is_file():
                shutil.copy2(mods, folder / "save folder")
            (folder / "dw2.ini").write_text(settings.replace("game=us", "game=" + lang), encoding="utf-8")
            boot(folder, lang, deck_flag=(lang == "us"))


if __name__ == "__main__":
    main()
