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

- Done on 11-25: _SetEvScheduler, ChaseOfView, OCommandMsgOnOff, ShiftOfView, check_near_unit (hF; tip 882c9dc1 recorded).
- Patch 14 pinned on main (98226667); KPutsVifTrans installed and recorded (tip bb2b1591).
- KCNT_DrawCount parked at 10: read `s2_r107` (qty order wanted, and a sched2 slot that only fits a zero-byte insn; same signature as the four tool-lane rows).
- CollideWithParticle 50 -> 33 installed (hI). `guest s2/hI/match_newmacro.cpp (copy: local-runtime/s2_collide)` is a whole MATCH with a new
  macro; ruled out by the coordinator 11-25 17:02Z (lead only; reopen through main if a second function or SDK source shows the block).
- RenderTriangleScissor and g_SelLR_init (source from s3) are matched and installed. hH's levers (inline operator= / Init() returning a value, indexed clamp loop, giv
  destination counter, packet cursor) may also fit RenderTriangle3, which shares the light/clamp block (check who owns it).
- Best method today: read the original's preheader as giv initialisers. `addiu tN,base,K` next to other pointer inits means an array
  index in the body (`&A[n]` with `n = K0 + i` a variable), not a hand-made pointer; loop-invariant color words belong in the body.
  Two-step symbol + offset (lui/addiu, then addiu) comes from `&A[n]`, one-step from `&A[CONST + i]`. Old drafts with
  hand-written pointers: try it on KPutsLoopPlConvert, KPutsSeatSub, CollisionDetectFobjCamera, AddStripSpr, set_interpolate_motion.
- Always check the TU profile first: check_near_unit's leftovers came from the old assembler (a flipped fallback test plus `% 2` closed it).
- Looked at, no idea: CHumanObj ctor (one local-alloc register, parked note), set_interpolate_motion (long history).
- Then: AddStripSpr (42, claim held, not worked in r107; sidecar s2_r106_hG, best42.cpp), KPutsLoopPlConvert (48, lead in s2_r107), KPutsSeatSub, rest from `next`.

## Helpers

Wait for the helper's real hand-back message before writing anything about its result (on 11-25 this lead invented an hG report
and recorded a false complaint about it; corrected the same day).

Brief: `docs/local/s2_tools/brief_1125.md` (one row, one name, guest scratch `/home/dw2/dw2-cache/s2/<NAME>/`; names hA to hG used).
`docs/local/s2_tools/setev/` keeps the 11-20 SetEv sources. `s2/hC/cc1_arr` (DW2_P07OFF=1 DW2_ARR=1) prints allocate_reload_reg
choices. A helper costs about 160k to 265k of its own tokens for one row; helper reports here cost 1k to 2k.

## Tool lane notes

Ranking-rule half done 11-25: no rule (`docs/census/notes_s2_sched2_rules.md`, copied to residue.md by main). Not done: zero-byte-insn
sources (small-struct initialisers in registers, function-value CLOBBER) for the four sched2 rows.

## Levers new today

Dead u8 arm (`u8val & 0x100`) raises flow's set/ref counts (birthing boost, priorities); standalone body plus the no-clobber vadd
helper; a fully duplicated arm advances last_spill_reg before jump2 cross-jumps it; `id*K+(base+off)` through a helper gives the daddu
copy; pointers assigned at the top in struct order; declare a pointer per arm; drop zero-byte parameter copies.

## State (update every round)

- 11-25 r107: claims in hand: AddStripSpr, CollideWithParticle (33). Weekly usage 5%. Helper names used: hA to hI.
- A helper's reported tokens include the fixed prompt (hI: 196k for 28 tool calls, hH: 285k for 52); ask for fewer, larger batches.
- `docs/local/s2_tools/vr.py VARFILE` (guest `s2/vr.py`): scores a dict of string-replacement variants of one unit in parallel.
- Keep startup output small: do not run `git branch -a`, `ls` of guest s2/, or whole sidecars (about 60k tokens were lost to that).
- Context rule (coordinator, 11-25): restart at about 150k message tokens (about 225k total).
