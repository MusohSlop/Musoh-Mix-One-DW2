#!/usr/bin/env python3
"""Prepare status updates from a passing incremental verifier report."""

import argparse
import datetime
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
LEDGER = "status/ledger.json"
PROGRESS = "status/progress.json"
EXACT = ("exact", "exact-macro", "exact-asm")
STATES = (*EXACT, "nonmatching", "todo")

# Reuse the verifier's scope checks without accumulating Python cache files.
sys.dont_write_bytecode = True
sys.path.insert(0, str(ROOT / "tools"))
import check_changed


def require(condition, message):
    if not condition:
        raise ValueError(message)


def git(*args):
    return subprocess.check_output(
        ["git", "-C", str(ROOT), *args], text=True, encoding="utf-8"
    )


def commit(ref):
    return git("rev-parse", "--verify", "--end-of-options", ref + "^{commit}").strip()


def read_committed(ref, path):
    return json.loads(git("show", f"{ref}:{path}"))


def validate_previous(previous, head):
    latest = git("log", "-1", "--format=%H", head, "--", LEDGER, PROGRESS).strip()
    require(previous == latest, "--previous must be the latest committed status checkpoint")
    require(
        not git("status", "--porcelain", "--", LEDGER, PROGRESS),
        "commit or restore pending ledger and progress edits first",
    )
    for path in (LEDGER, PROGRESS):
        require(
            (ROOT / path).read_text(encoding="utf-8") == git("show", f"{previous}:{path}"),
            f"{path} differs from the committed checkpoint",
        )


def validate_baseline(report, progress):
    baseline = report["baseline"]
    require(baseline == commit(baseline), "report baseline must be a full commit ID")
    full = progress["last_full_verification"]
    full_source = full["commit"]
    if baseline != full_source:
        paths = git("diff", "--name-only", full_source, baseline, "--").splitlines()
        require(
            paths and all(
                path.startswith("status/") or path == "tests/test_section_ranges.py"
                for path in paths
            ),
            "report baseline must be the last full verification or its status checkpoint",
        )
        require(
            read_committed(baseline, PROGRESS)["last_full_verification"] == full,
            "report baseline records a different full verification",
        )


def validate_coverage(report):
    _, current, selected = check_changed.select(report["baseline"])
    units = {"main:" + current[side]["source"]: side for side in selected}
    checked = report["checked_units"]
    require(
        isinstance(checked, list) and len(checked) == len(units) and set(checked) == set(units),
        "report units do not match the committed incremental scope",
    )
    expected = {
        (unit, address)
        for unit, side in units.items()
        for address in current[side]["functions"]
    }
    rows = report["functions"]
    require(
        isinstance(rows, list) and len(rows) == len(expected)
        and {(row["unit"], int(row["address"], 0)) for row in rows} == expected,
        "report functions do not match the committed incremental scope",
    )
    return units


def verification_counts(report):
    checked = len(report["checked_units"])
    if "local_cache" not in report:
        return checked, checked, 0
    cache = report["local_cache"]
    hits, misses, bypassed = (cache[key] for key in ("hits", "misses", "bypassed"))
    require(
        all(type(value) is int and value >= 0 for value in (hits, misses, bypassed)),
        "invalid report cache counts",
    )
    require(hits + misses + bypassed == checked, "report cache counts do not cover checked units")
    return checked, misses + bypassed, hits


def update_ledger(ledger, progress, report, units):
    entries = {int(entry["address"], 0): entry for entry in ledger["functions"]}
    head = report["head"]
    sidecars = {unit: read_committed(head, side) for unit, side in units.items()}
    reconstructed = progress["reconstructed_toolchain"]
    matches, scores = [], []
    for row in report["functions"]:
        entry = entries[int(row["address"], 0)]
        cfg = sidecars[row["unit"]]
        require(
            row["unit"] == entry["unit"] and row["symbol"] == entry["symbol"],
            f"report ownership or symbol differs from the ledger at {row['address']}",
        )
        state = cfg.get("state", "exact")
        tier = cfg.get("tier", "exact")
        require(
            row["current_claim"] == {"state": state, "tier": tier},
            f"report claim differs from the committed sidecar for {entry['symbol']}",
        )
        if row["status"] == "MATCH":
            require(state == "exact" and tier in EXACT, f"unexpected match for {entry['symbol']}")
            if entry["state"] in EXACT:
                require(entry["state"] == tier, f"exact tier changed for {entry['symbol']}")
                continue
            require(entry["state"] == "nonmatching", f"unsupported promotion for {entry['symbol']}")
            entry["state"] = tier
            entry.pop("score", None)
            matches.append((entry["symbol"], entry["size"], tier))
            wave = progress["units_by_kind"]["wave"]
            wave["claimed_functions"] += 1
            wave["counted_functions"] += 1
            profiles = [p for p in reconstructed["by_profile"] if p in cfg["compile"]]
            if profiles:
                reconstructed["functions"] += 1
                reconstructed["bytes"] += entry["size"]
                for profile in profiles:
                    reconstructed["by_profile"][profile] += 1
        else:
            require(
                isinstance(row["status"], str) and row["status"].startswith("MISMATCH")
                and entry["state"] == state == "nonmatching",
                f"invalid result or exact regression for {entry['symbol']}",
            )
            if cfg.get("score") != entry.get("score"):
                require(type(cfg.get("score")) is int, f"invalid score for {entry['symbol']}")
                scores.append((entry["symbol"], entry.get("score"), cfg["score"]))
                entry["score"] = cfg["score"]
    return matches, scores


def totals(entries):
    result = {"functions": len(entries), "bytes": sum(entry["size"] for entry in entries)}
    for state in STATES:
        matching = [entry for entry in entries if entry["state"] == state]
        key = state.replace("-", "_")
        result[key + "_functions"] = len(matching)
        result[key + "_bytes"] = sum(entry["size"] for entry in matching)
    matched = [result["exact_bytes"], result["exact_macro_bytes"], result["exact_asm_bytes"]]
    keys = ("exact_percent_bytes", "exact_or_macro_percent_bytes", "byte_matched_percent_bytes")
    for index, key in enumerate(keys, 1):
        result[key] = round(100 * sum(matched[:index]) / result["bytes"], 3) if result["bytes"] else 0.0
    return result


def update_progress(ledger, progress, report, checkpoint, report_path, counts):
    checked, rebuilt, cached = counts
    entries = ledger["functions"]
    progress["overall"] = totals(entries)
    progress["game"] = totals([entry for entry in entries if entry["group"] in {"game_c", "game_cpp"}])
    progress["groups"] = {
        group: totals([entry for entry in entries if entry["group"] == group])
        for group in progress["groups"]
    }
    now = datetime.datetime.now(datetime.timezone.utc).isoformat(timespec="seconds")
    ledger["generated_utc"] = progress["generated_utc"] = now
    full = progress["last_full_verification"]
    progress["verification_mode"] = "incremental"
    progress["verification"] = (
        f"Checkpoint {checkpoint} freshly compared {checked} changed wave units against the original. "
        f"It rebuilt {rebuilt} units and reused {cached} cached objects. "
        f"Unchanged units retain full checkpoint {full['checkpoint']} ({full['commit'][:8]})."
    )
    progress["incremental_verification"] = {
        "baseline": report["baseline"],
        "head": report["head"],
        "checked_units": checked,
        "rebuilt_units": rebuilt,
        "cached_units": cached,
        "report": report_path,
        "result": report["result"],
    }


def install_status(outputs):
    """Prepare every file before replacement and restore prior files on write failure."""
    with tempfile.TemporaryDirectory(prefix=".local-accept-", dir=ROOT / "status") as scratch:
        prepared = []
        for index, (relative_path, contents) in enumerate(outputs.items()):
            destination = ROOT / relative_path
            staged = Path(scratch) / f"{index}.new"
            staged.write_bytes(contents)
            backup = None
            if destination.exists():
                backup = Path(scratch) / f"{index}.old"
                backup.write_bytes(destination.read_bytes())
                staged.chmod(destination.stat().st_mode)
                backup.chmod(destination.stat().st_mode)
            prepared.append((destination, staged, backup))
        installed = []
        try:
            for destination, staged, backup in prepared:
                os.replace(staged, destination)
                installed.append((destination, backup))
        except OSError:
            for destination, backup in reversed(installed):
                if backup is None:
                    destination.unlink()
                else:
                    os.replace(backup, destination)
            raise


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--previous", required=True, help="latest committed status checkpoint")
    parser.add_argument("--checkpoint", required=True, type=int, help="new checkpoint number")
    parser.add_argument("--report", required=True, type=Path, help="incremental verifier report JSON")
    parser.add_argument("--expect", action="append", default=[], metavar="SYMBOL",
                        help="expected new exact symbol, repeat for each promotion")
    args = parser.parse_args(argv)
    try:
        require(args.checkpoint > 0, "--checkpoint must be positive")
        head = commit("HEAD")
        previous = commit(args.previous)
        validate_previous(previous, head)
        report_path = f"status/checkpoint{args.checkpoint}_incremental.json"
        target = ROOT / report_path
        require(
            not target.exists() and not target.is_symlink() and not git("ls-tree", head, "--", report_path),
            f"{report_path} already exists",
        )
        report_bytes = args.report.read_bytes()
        report = json.loads(report_bytes)
        require(report["result"] == "PASS", "report must have result PASS")
        require(report["head"] == head, "report head differs from current HEAD")
        for failures in ("invalids", "exact_regressions", "unexpected_matches"):
            require(report[failures] == [], f"report has {failures}")
        progress = read_committed(previous, PROGRESS)
        ledger = read_committed(previous, LEDGER)
        validate_baseline(report, progress)
        units = validate_coverage(report)
        counts = verification_counts(report)
        matches, scores = update_ledger(ledger, progress, report, units)
        actual, expected = {match[0] for match in matches}, set(args.expect)
        require(actual == expected, f"expected new matches {sorted(expected)}, found {sorted(actual)}")
        update_progress(ledger, progress, report, args.checkpoint, report_path, counts)
        summary = json.dumps({
            "new_matches": matches,
            "improvements": scores,
            "checked_units": counts[0],
            "rebuilt_units": counts[1],
            "cached_units": counts[2],
            "previous_checkpoint_commit": previous,
            "overall": progress["overall"],
            "reconstructed_toolchain": progress["reconstructed_toolchain"],
        }, indent=2)
        outputs = {
            LEDGER: (json.dumps(ledger, indent=1) + "\n").encode("utf-8"),
            PROGRESS: (json.dumps(progress, indent=2) + "\n").encode("utf-8"),
            report_path: report_bytes,
        }
        require(commit("HEAD") == head, "HEAD changed during acceptance")
        validate_previous(previous, head)
        require(not target.exists() and not target.is_symlink(), f"{report_path} already exists")
        install_status(outputs)
    except (KeyError, TypeError, ValueError, AttributeError, OSError, subprocess.CalledProcessError) as exc:
        print(f"Cannot accept checkpoint: {exc}", file=sys.stderr)
        return 1
    print(summary)
    return 0


if __name__ == "__main__":
    sys.exit(main())
