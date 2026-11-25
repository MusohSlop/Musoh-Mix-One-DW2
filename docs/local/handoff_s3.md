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

- Method that works (11-25: 8 rows to 0 in one session): one fresh helper per row (xhigh for scores over 200, default below) with
  `docs/census/notes_s3_helper_brief.md` (SCRATCH = your session scratchpad) plus a row paragraph: rewrite plainly from the
  listing on the idioms of the newest exact siblings, combine changes that each score worse alone. A second fresh helper starts
  from the first one's draft. Helpers use 165k-300k each whatever the prompt says; about 0.5% of the weekly limit per row.
- Cheap lead work between helper reports: `docs/local/s3_tools/vclimb.py` (random climb over statement order and alternative
  forms; closed MKNJ_SetCharaName 128 -> 0).
- Next rows: `SetAutomaticLightInfo` (359, 2,124 B), `MKNJ_DrawName` (133, 2,144 B; sibling MKNJ_SetCharaName now exact: second
  read of a field for the divide, atlas addresses read first), `Init__8CScene08` (139), `get_replaydata` (138), `CollisionDetectLine` (99),
  `set_menu_VS` (250), `AddTextureFromDIB` (225), `KCNT_DrawCombo` (373), `CreateFlagData` (174), `draw_model_vu1` (91), `SearchLine` (273),
  `OptionAnimeBackElastic` (113), `OptionAnimeCommandMove` (73; lead's vclimb 65 had an illegal TL.x store order, legal best 71, not installed).
- Levers (11-25): a function ending in a leaf block (final counted loop `for (i = 0, p = a; i < n; i++, p++)` that loop.c reverses) makes
  haifa drop every region (no interblock motion anywhere); arrays local to inlines keep stack addresses out of gcse PRE; a statement-expression
  macro with a local array frees its slot for later inlines; void return of a void-like operator drops the r2 set at the call;
  block-local vs function-scope decides global vs local allocation; a constant computed inside a small loop is hoisted later.
- Lever (draw_farscene 84 -> 0): write a qword count as `size/16` (signed) where the draft has `size>>4`: same instruction at the end, but the
  divide leaves unused spill slots (frame +16), longer live ranges and a different sched1 order. Try it on any packet row whose frame is short.
- Profiles: open units already carry their TU's profile (mostly 990721-divnop-olddor / 991111-01-swap). 135 InitGraphics does
  not assemble there. 009, 017, 036, 068 stay mixed; any profile an exact TU unit uses is allowed.
- `_nomem` macros only in a MATCH. A draft that needs a header change goes to main through the coordinator (draft kept as
  docs/census/notes_s3_*, install after the merge).

## State (update every round)

- 11-25 (15:40Z-): exact Bri_main, Bri_set, Bri_init, SetupObjects__8CScene00, init_minimap (recorded, merged).
- 11-25 (17:35Z-): exact init_stagesel 2,456 B, MKNJ_SetCharaName 220 B, calc_unit_matrix 3,340 B, RenderTriangle3 2,120 B, set_charsel 2,552 B,
  init_charsel 1,948 B, draw_farscene 2,268 B; all recorded. Claims in hand: OptionAnimeCommandMove, OMakeMsgVifgt, Ls5Make, OptionAnimeBackElastic.
- For main: `ee_vu0_store_vumem_viadd` (include/ee_macros.h) now has a byte-identical user (init_charsel); its PROVISIONAL note can go.
