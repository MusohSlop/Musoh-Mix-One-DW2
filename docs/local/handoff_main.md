# Handoff: main

Root checkout `F:\Claude Decomps\DW2\decomp`, branch `main`, guest checkout `/home/dw2/wt/main`. Read
`docs/WORKFLOW_V2.md` ("Layout of 11-25" first) and `AGENTS.md`. Local commits only.

## Each start

1. Read `.git/dw2-ledger/ALERT.txt` (present only when something is wrong) and the last lines of `cycle.log`.
2. `python -B docs/wf/status.py`, then the lane reports `F:\Claude Decomps\DW2\worktrees\sN\docs\local\round_reports\sN.md`.
3. If the hourly task is not running: `python -B docs/wf/cycle.py`.
4. If a cycle line asks for a full proof: `rebuild_sdk_assisted.py`, then `verify_all.py --status DIR` in the guest; copy
   ledger and progress in, commit, `merge_all.py --set-base COMMIT`.

## Duties

- The only session that edits headers, `tools/`, `status/`, `docs/wf/`, `docs/census/`, `owners.tsv` and profiles.
- Profile blockers: make vu0LoadMatrix (141_ClothObj) and DisplayDebugInfo / `_GLOBAL_$I$g_pad` (135_OpeningManager)
  match under divnop so divnop matches there become legal.
- Run `docs/wf/reprofile.py` and `docs/wf/rescore.py` (start, collect) after the lanes move several profiles, then `queue.py`.
- No matching rows and no helpers. Restart at about 225k tokens total (74k is fixed overhead); read results, not file dumps.

## Hourly task

Registered by Daniel from the one-line command given in the project thread (not stored here). It runs
`python -B docs/wf/cycle.py` in this folder; `cycle.py --check` is the read-only form.

## State (update every round)

- 11-25 reset: s2, s3, s4, s5 tips merged (3,638 exact, 90.11%). Guest inodes 63%, nothing pruned. Backup branch
  `backup/pre-reset-1125` marks main before the merges.
- Proof base 372565ff (11-20 full proof); later merges are incrementally proven.
