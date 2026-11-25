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

- Done on 11-25: _SetEvScheduler, ChaseOfView, OCommandMsgOnOff (all MATCH, recorded tip 00209014).
- Next rows by bytes per point: set_interpolate_motion (17, 1,612 B), CHumanObj ctor (33), check_near_unit (47 under
  divnop-olddor+swap), AddStripSpr (47), KCNT_DrawCount (57), RenderTriangleScissor (28), rest from `next`.
  KPutsVifTrans (31) is hE's row: read its report below or in the round report.
- ShiftOfView (parked) has a trial MATCH: docs/local/s2_tools/shiftofview/sov_best.c. Main was asked to make s2 the owner;
  once done: claim, copy over src/game_c/004_view/ShiftOfView.c, sidecar exact, gate. (Reword its FAKEMATCH comment.)
- Profile rule: install a match only under the TU's exact-sibling profile; main re-profiled 27 TUs on 11-25 to
  divnop-olddor + 991111-01-swap (check the sidecar compile keys of siblings first; OCommandMsgOnOff needed it).

## Helpers

Brief: `docs/local/s2_tools/brief_1125.md` (one row, one name, guest scratch `/home/dw2/dw2-cache/s2/<NAME>/`). s3's scratch
from 11-20 is not in the guest; the SetEv sources are saved in `docs/local/s2_tools/setev/` (best_au6.c = 6 with the
case-4 device, best_au10_natural.c, ax_w2.c = 53). Other 11-20 helper scratch: Windows temp
`claude/d0106eca2cdaa095/4873a517-.../scratchpad/helper*` (may be cleared).

## Tool lane notes

Ranking-rule half of the attempt done 11-25: no rule found (`docs/census/notes_s2_sched2_rules.md`, switches DW2_SV in bld/o11).
Not done: the zero-byte-insn sources (struct initialisers in registers, function-value CLOBBER). main should copy the result
to residue.md; this lane cannot edit it.

## State (update every round)

- 11-25: three matches recorded at 00209014 (16,748 B). hE on KPutsVifTrans still running at wrap-up. Claims: KPutsVifTrans.
- Levers new today: dead u8 arm for birthing boost (SetEv); standalone body plus nomem vadd (CircleOfView); duplicate an arm the original
  wrote twice so its reloads rotate last_spill_reg (hC/cc1_arr prints choices); id*K+(base+off) helper address gives daddu copy.
- Context rule (coordinator, 11-25): restart at about 150k message tokens (about 225k total), not 150k total.
- Profiles newly proven by main (legal only once main's re-profiles land): divnop/991111a in 141_ClothObj, divnop/991111-01-swap
  in 135_OpeningManager, 990721/991111-01-swap in 008_mdlview, divnop/991111a in 072_mainknj.
- Own rows under divnop-olddor + 991111-01-swap (scored 11-25): unchanged except RenderTriangleScissor 36 -> 28,
  check_near_unit 53 -> 47, CollisionDetectFobjCamera 49 -> 55, set_interpolate_motion 17 -> 31, SetLightWithLocal 14 -> 18
  (its sidecar profile is not a sibling profile). No new match.
- The dead-arm device (u8 value & 0x100, REG_N_SETS/refs counted by flow, gone by jump2) closed _SetEvScheduler: use it on any
  row where sched1's birthing boost or a global-alloc priority is one notch off.
