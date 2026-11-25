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

- 11-25 reset: s2, s3, s4, s5 tips merged (3,638 exact, 90.11%). Backup branch `backup/pre-reset-1125` marks main before.
- 11-25 15:45Z full proof of 11caab2f: 3,638 exact, 0 failed claims. Proof base a66ce51f (ledger refresh on top of it).
  Set the base to a refresh commit whose parent is the proven commit, and merge that into main, so later unproven
  commits are never inside the base. Copy files with MSYS_NO_PATHCONV=1 (Git Bash rewrites guest paths otherwise).
- Both profile blockers are solved. vu0LoadMatrix passes element addresses (990721 cc1plus crashed on array asm
  operands). Uniform now, proven against a66ce51f: 141_ClothObj 990721-divnop/991111a, 135_OpeningManager
  990721-divnop/991111-01-swap, 008_mdlview 990721/991111-01-swap, 072_mainknj 990721-divnop/991111a.
- Finding (docs/census/matrix_1125.tsv, uniform_1125.tsv; tools docs/wf/matrix.py, uniform.py): one profile,
  `2.9-ee-990721-divnop-olddor` + `2.9-ee-991111-01-swap`, keeps 1,427 of 1,482 exact sidecar units MATCH (1,193 under
  990721/991111a) and 257 of 291 TUs uniform. 28 of the 37 TUs with open rows are uniform under it. Of the 55 other
  units, 18 match under 990721-shortloop/991111-01-swap and 37 fail both (listed in the matrix). Better row scores
  under it: RenderTriangleScissor 36 -> 28, check_near_unit 53 -> 47, KCNT_DrawCombo 389 -> 373. No row got worse.
- Cycle: `python -B docs/wf/cycle_loop.py` as a background command runs the hourly cycle while the Windows task is not
  registered, and exits (waking main) on an alert, a rollback, a full-proof request or a changed lane report.

## Next

1. Re-profile the exact sidecars of the 28 uniform TUs with open rows to divnop-olddor / 991111-01-swap (decision 3 and
   9), prove with merge_all.prove, commit, tell both lanes; log it in WORKFLOW_V2 "Profile blockers".
2. Ask s2's tool lane for (or build) a combined divnop + olddor + shortloop cc1 and run matrix.py with it: if about
   1,445 units stay MATCH, it replaces the per-file profiles.
3. `rescore.py` start and collect, then `queue.py`; update owners' scores in WORKFLOW_V2 "Scores".
4. 011_light: every exact unit matches under shortloop / 991111-01-swap; SetLightWithLocal's true distance is 18.
