#!/usr/bin/env python3
"""Assemble a personal Steam Deck transfer from local Linux builds and discs.

This archive includes disc images. Keep it outside the repository. It contains
only explicitly selected data tracks, never the contents of an installation.
"""
import argparse
import gzip
import hashlib
import io
import os
from pathlib import Path
import struct
import tarfile
import tempfile

PORT = Path(__file__).resolve().parents[2] / "port"
HOST = PORT / "host_linux"
TOP = "Dynasty Warriors 2"
REGIONS = {"us": b"SLUS_200.79", "eu": b"SLES_500.57", "fr": b"SLES_500.58",
           "de": b"SLES_500.59", "jp": b"SLPM_620.05"}


def disc_region(path):
    """Match image_region in host_linux.c. Ignore cue sheets and audio tracks."""
    raw = path.stat().st_size % 2352 == 0
    with path.open("rb") as f:
        def sector(n):
            f.seek(n * 2352 + 24 if raw else n * 2048)
            return f.read(2048)
        header = sector(16)
        if len(header) != 2048 or header[1:6] != b"CD001":
            return None
        lsn, size = struct.unpack_from("<I4xI", header, 158)
        for i in range(min(16, (size + 2047) // 2048)):
            data = sector(lsn + i)
            p = 0
            while p + 33 <= len(data) and 33 <= data[p] <= len(data) - p:
                name = data[p + 33:p + 33 + data[p + 32]].split(b";")[0].upper()
                for region, exe in REGIONS.items():
                    if name == exe:
                        return region
                p += data[p]
    return None


def game_files(folder):
    images = {}
    for path in sorted(folder.iterdir()):
        if not path.is_file() or path.suffix.lower() not in (".bin", ".iso"):
            continue
        region = disc_region(path)
        if not region:
            continue
        if path.name.lower().startswith("undub"):
            if region != "us" or path.suffix.lower() != ".iso":
                raise ValueError(f"Expected a US UNDUB ISO in {path}")
            region = "undub"
        if region in images:
            raise ValueError(f"More than one image for {region} in {folder}")
        images[region] = path
    missing = (set(REGIONS) | {"undub"}) - images.keys()
    if missing:
        raise ValueError("Missing disc data for " + ", ".join(sorted(missing)))
    return images


def contents(binaries, media, mods):
    # Normalize script and configuration line endings on Windows.
    def plain(path):
        return path.read_bytes().replace(b"\r\n", b"\n")

    yield "Dynasty Warriors 2.sh", plain(HOST / "deck_start.sh"), 0o755
    yield "START HERE.txt", plain(HOST / "STEAM_DECK.txt"), 0o644
    yield "MODIFICATIONS CREDITS.txt", plain(PORT / "MODIFICATIONS CREDITS.txt"), 0o644
    yield "dw2.ini", plain(HOST / "deck.ini"), 0o644
    for region in REGIONS:
        exe = binaries / ("dw2-" + region)
        with exe.open("rb") as f:
            h = f.read(64)
        if h[:6] != b"\x7fELF\x02\x01" or h[18:20] != b"\x3e\x00":
            raise ValueError(f"Expected native x86-64 Linux executable at {exe}")
        yield exe.name, exe, 0o755
    if mods:
        yield "save folder/modifications.ini", plain(mods / "modifications.ini"), 0o644
    for region, path in game_files(media).items():
        yield "game files/" + region + path.suffix.lower(), path, 0o644


class Reader:
    """Hash the bytes that actually go into the tar stream."""
    def __init__(self, source):
        self.source = source
        self.hash = hashlib.sha256()

    def read(self, n):
        b = self.source.read(n)
        self.hash.update(b)
        return b


def package(files, output):
    if output.exists():
        raise FileExistsError(output)
    with tempfile.TemporaryDirectory(dir=output.parent) as scratch:
        temp = Path(scratch) / "deck.tar.gz"
        with temp.open("wb") as dst, gzip.GzipFile(
                filename="", mode="wb", fileobj=dst, compresslevel=3, mtime=0) as gz, \
                tarfile.open(fileobj=gz, mode="w", format=tarfile.USTAR_FORMAT,
                             copybufsize=1024 * 1024) as tar:
            for folder in (TOP, TOP + "/game files", TOP + "/save folder"):
                d = tarfile.TarInfo(folder)
                d.type, d.mode = tarfile.DIRTYPE, 0o755
                tar.addfile(d)
            sums = []
            for name, data, mode in files:
                member = tarfile.TarInfo(TOP + "/" + name)
                member.mode = mode
                with (data.open("rb") if isinstance(data, Path) else io.BytesIO(data)) as f:
                    member.size = f.seek(0, os.SEEK_END)
                    f.seek(0)
                    reader = Reader(f)
                    tar.addfile(member, reader)
                    sums.append(f"{reader.hash.hexdigest()}  {name}\n")
                    print(name, member.size, flush=True)
            payload = "".join(sums).encode("ascii")
            manifest = tarfile.TarInfo(TOP + "/SHA256SUMS")
            manifest.size = len(payload)
            tar.addfile(manifest, io.BytesIO(payload))
        if output.exists():
            raise FileExistsError(output)
        temp.rename(output)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--binaries", type=Path, required=True, help="Folder of five Linux x64 games")
    ap.add_argument("--game-files", type=Path, required=True, help="Five data tracks and US UNDUB ISO")
    ap.add_argument("--mods-from", type=Path, help="Read only modifications.ini from this save folder")
    ap.add_argument("output", type=Path, help="New .tar.gz outside the source tree")
    args = ap.parse_args()
    if PORT.parent in args.output.resolve().parents:
        ap.error("Keep personal archives outside the source tree")
    package(list(contents(args.binaries, args.game_files, args.mods_from)), args.output)


if __name__ == "__main__":
    main()
