#!/usr/bin/env python3
"""Screen local matching targets against the latest committed DW2 ledger."""

import argparse
import json
from pathlib import Path, PurePosixPath
import subprocess


ROOT = Path(__file__).resolve().parents[2]
SOURCE_EXTENSIONS = {".c", ".cc", ".cpp", ".s", ".asm"}


def git(*args):
    return subprocess.check_output(["git", "-C", str(ROOT), *args], text=True)


def address(value):
    return int(value, 0) if isinstance(value, str) else value


def staged_addresses(base, candidate):
    paths = git("diff", "--name-only", "-z", base, candidate, "--", "src/").split("\0")
    sidecars = set()
    for name in filter(None, paths):
        path = PurePosixPath(name)
        if name.endswith(".unit.json"):
            sidecars.add(name)
        elif path.suffix in SOURCE_EXTENSIONS:
            sidecars.add(str(path.with_suffix(".unit.json")))
    for path in sorted(sidecars):
        unit = json.loads(git("show", f"{candidate}:{path}"))
        yield from (address(value) for value in unit["functions"])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("addresses", nargs="*", type=address, help="original function addresses")
    parser.add_argument("--range", nargs=2, metavar=("BASE", "CANDIDATE"), help="two Git revisions")
    parser.add_argument("--status-ref", help="verified status commit (default: latest on HEAD)")
    args = parser.parse_args()
    if bool(args.addresses) == bool(args.range):
        parser.error("supply addresses or --range BASE CANDIDATE")

    status = args.status_ref or git("log", "-1", "--format=%H", "--", "status/progress.json").strip()
    ledger = json.loads(git("show", f"{status}:status/ledger.json"))
    rows = {address(row["address"]): row for row in ledger["functions"]}
    targets = args.addresses if args.addresses else staged_addresses(*args.range)
    blocked = False
    for item in sorted(set(targets)):
        row = rows.get(item)
        if row is None:
            print(f"{item:#x} absent from verified ledger")
            blocked = True
            continue
        print(f'{item:#x} {row["symbol"]} {row["state"]} {row.get("unit") or ""}'.rstrip())
        if row["state"].startswith("exact"):
            blocked = True
    return int(blocked)


if __name__ == "__main__":
    raise SystemExit(main())
