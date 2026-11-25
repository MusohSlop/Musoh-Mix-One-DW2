# Handoff: s2 (scores 5 to 60, tool lane)

Worktree `F:\Claude Decomps\DW2\worktrees\s2`, branch `matching-s2`, guest checkout `/home/dw2/wt/s2`. Older state: `docs/local/archive/handoff_s2_1120.md` and the round reports.

Read `docs/WORKFLOW_V2.md` (section "Layout of 11-25" first) and `AGENTS.md`. Then, from this worktree:

1. `type "F:\Claude Decomps\DW2\decomp\.git\dw2-ledger\ALERT.txt"` (no file means all is well), then
   `git merge main` and `python -B docs/wf/claim.py whoami` (must print `s2`).
2. `python -B docs/wf/vm.py run true` (if it fails, start `local-runtime\Start-Dw2BuildGuest.ps1`), `vm.py setup`,
   `vm.py sync`.
3. `python -B docs/wf/claim.py next --lane any --n 40 --dry` lists your rows; take rows by name with `claim.py take`.
4. Read the row's sidecar history. Trials in guest scratch `/home/dw2/dw2-cache/s2/`; per-call temp files.
5. Install a MATCH, commit, `docs/wf/gate.py`, then `gate.py --record`. cycle.py merges it within the hour.

Helpers: two at most, one row each, fresh for each row, C only, no installs, permuters `-j1`, stop at 150k tokens or
120 tool calls. Check the weekly percent before each launch (80%: none; 90%: wrap up). At about 225k tokens (74k fixed, 150k work) of your own
context, update this file and the round report (`docs/local/round_reports/s2.md`), commit, gate, record, ask the
coordinator for a fresh thread (send_message `@parent`), and end.

## Start here

- First rows, by bytes per point: `_SetEvScheduler` (16, 5,180 B; a 6 with a FAKEMATCH device exists, scratch notes
  in the sidecar `s3_r30_*`), `ChaseOfView` (53, 7,980 B), `OCommandMsgOnOff` (27, 3,588 B). Then KPutsVifTrans,
  set_interpolate_motion, check_near_unit, AddStripSpr, KCNT_DrawCount, the rest from `next`.
- `_SetEvScheduler` was s3's: the sidecar names the open haifa adjust_priority boost in case 3.
- Tool lane: one attempt, two working days at most, sched2 issue order (WORKFLOW_V2, Layout of 11-25). Diagnostic cc1
  builds are in the guest at `/home/dw2/dw2-cache/s2/bld` (do not delete; ask main before changing pins).
- CClothObj Update matched and merged 11-25.

## State (update every round)

- 11-25 reset: no claims in hand.
