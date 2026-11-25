# Handoff: s3 (scores over 60, rewrites)

Worktree `F:\Claude Decomps\DW2\worktrees\s3`, branch `matching-s3`, guest checkout `/home/dw2/wt/s3`. Older state: `docs/local/archive/handoff_s3_1120.md`, s4/s5 archives, round reports.

Read `docs/WORKFLOW_V2.md` (section "Layout of 11-25" first) and `AGENTS.md`. Then, from this worktree:

1. `type "F:\Claude Decomps\DW2\decomp\.git\dw2-ledger\ALERT.txt"` (no file means all is well), then
   `git merge main` and `python -B docs/wf/claim.py whoami` (must print `s3`).
2. `python -B docs/wf/vm.py run true` (if it fails, start `local-runtime\Start-Dw2BuildGuest.ps1`), `vm.py setup`,
   `vm.py sync`.
3. `python -B docs/wf/claim.py next --lane any --n 40 --dry` lists your rows; take rows by name with `claim.py take`.
4. Read the row's sidecar history. Trials in guest scratch `/home/dw2/dw2-cache/s3/`; per-call temp files.
5. Install a MATCH, commit, `docs/wf/gate.py`, then `gate.py --record`. cycle.py merges it within the hour.

Helpers: two at most, one row each, fresh for each row, C only, no installs, permuters `-j1`, stop at 150k tokens or
120 tool calls. Check the weekly percent before each launch (80%: none; 90%: wrap up). At about 225k tokens (74k fixed, 150k work) of your own
context, update this file and the round report (`docs/local/round_reports/s3.md`), commit, gate, record, ask the
coordinator for a fresh thread (send_message `@parent`), and end.

## Start here

- Largest rows: `Bri_init` (1217, 7,480 B), `SetupObjects__8CScene00` (877, 6,828 B), `Bri_main` (916, 6,324 B), `Bri_set`
  (912, 4,460 B), `init_minimap` (819, 3,748 B), `calc_unit_matrix` (253, 3,340 B). Bri_* share one TU (060_briefing,
  profile 990721/991111a, no divnop): move one idea through all three.
- Closest large rows: `CollisionDetectLine` (99), `get_replaydata` (138), `MKNJ_DrawName` (133 on its own profile, 141
  allowed), `Init__8CScene08` (139), `set_charsel` (156), `init_charsel` (162), `KCNT_DrawCombo`, `draw_farscene`.
- `MKNJ_DrawName`, `draw_model_vu1` and `RenderTriangleScissor` (s2) are reprofilable if their siblings stay exact
  (`docs/census/reprofile_1125.tsv`).
- A plain rewrite from the listing first for anything over about 400; structure and size before registers.

## State (update every round)

- 11-25 reset: no claims in hand.
