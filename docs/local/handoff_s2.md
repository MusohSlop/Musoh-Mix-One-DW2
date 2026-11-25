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
120 tool calls. Check the weekly percent before each launch (80%: none; 90%: wrap up). At 150k tokens of your own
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

## Helpers

Brief: `docs/local/s2_tools/brief_1125.md` (one row, one name, guest scratch `/home/dw2/dw2-cache/s2/<NAME>/`). s3's scratch
from 11-20 is not in the guest; the SetEv sources are saved in `docs/local/s2_tools/setev/` (best_au6.c = 6 with the
case-4 device, best_au10_natural.c, ax_w2.c = 53). Other 11-20 helper scratch: Windows temp
`claude/d0106eca2cdaa095/4873a517-.../scratchpad/helper*` (may be cleared).

## Tool lane notes (attempt not started yet, two working days at most)

The four rows, what the original issues differently (all 1-2 reorders):
draw_event_flag 0x48 (`daddu s2,zero,zero` one cycle later, with `lw a0`), msSePointEnv 0x438 (`sll` of a just-loaded a1 two slots
later), g_SetEventNameDynamic 0x84 (`daddu a1,s1` one slot later, after the sw), g_EventSetCinemaScope 0x64 (trap/addu tie: the
addu goes first; today's tie is decided by the dependents count, 6 vs 5). Three of four read as a co-issue slot the original left to a
zero-byte insn. Not tried as compiler rules (cost each: one cc1 switch in bld/o11 + a 1,414-unit .s sweep with scmp.py): skip
the dependents-count tie-break in sched2; skip the last-scheduled-class tie-break; requeue position of a newly ready insn;
CLOBBER/USE insns counted as issuing (issue_rate slots); re-sort the ready list only at cycle start. Plain-C sources of
zero-byte sched2 insns still untested: the CLOBBER store_constructor emits for a small struct in a register (`S s = {v};`;
check whether reload1 keeps it), a CLOBBER/USE of the function value (only REG_FUNCTION_VALUE_P clobbers survive reload
in 2.95), inline functions returning structs.

## State (update every round)

- 11-25: hA (xhigh) on _SetEvScheduler and hB on ChaseOfView running from 16:00Z; claims held by s2.
