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

- Method that worked 11-25 (Bri_main 916 to 0, Bri_set 912 to 0, Bri_init 1217 to 0): one fresh xhigh helper per row with
  `docs/census/notes_s3_helper_brief.md` (copy it to the session scratchpad; its SCRATCH is that folder) plus a row
  paragraph; a second fresh helper (default effort under 60) starts from the first one's draft. About 250k-450k tokens each,
  2-3% of the weekly limit per large row. Best yield first: largest bytes, rewrites.
- Next rows: `init_stagesel` (520, 2,456 B), `calc_unit_matrix` (253, 3,340 B), `set_charsel` (156), `init_charsel` (162),
  `draw_farscene` (333), `RenderTriangle3` (348), `SetAutomaticLightInfo` (359), `Init__8CScene08` (139), `get_replaydata` (138),
  `MKNJ_DrawName` (133), `CollisionDetectLine` (99), `set_menu_VS` (250, last 060 row), `KCNT_DrawCombo` (373), `SearchLine` (273).
- Profiles: open units already carry their TU's 11-25 profile (mostly 990721-divnop-olddor / 991111-01-swap). 135 InitGraphics does
  not assemble there. 009, 017, 036, 068 stay mixed; any profile an exact TU unit uses is allowed.
- `_nomem` macros only in a MATCH. A draft that needs one is installed with the plain macro and the draft kept as docs/census/notes_s3_*.

## State (update every round)

- 11-25 (15:40Z-): exact Bri_main 6,324 B, Bri_set 4,460 B (recorded).
- Bri_init 7,480 B: MATCH needs `ee_unit_matrix_nomem` from main (branch s3-unit-matrix-nomem, d9f8b656). When main has
  it: `git merge main`, change both `ee_unit_matrix(unit)` calls to `ee_unit_matrix_nomem(unit)` in Bri_init.c, score 0, state
  exact, drop score, commit, gate, record. Claim in hand.
- g_SelLR_init (s2's row): match note docs/census/notes_s3_g_SelLR_init_match.c.txt handed to s2 through the coordinator.
- In flight when this was written: helpers on SetupObjects__8CScene00 and init_minimap (claims in hand); results and drafts
  in the session scratchpad (SetupObjectsest.c, init_minimapest.c) until installed.
