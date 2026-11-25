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

- Done in r108 (11-25): CollisionDetectFobjCamera (hK), KPutsSeatSub (hJ), KPutsLoopPlConvert (hL); all plain C, all from fresh helpers on
  rows with long stuck histories. Recorded tip 74e17a39. Fresh helpers (one row, brief + levers below, 100k to 130k tokens each) are the best yield.
- AddStripSpr 42 -> 20 installed (read `s2_r108`; about 2,100 header variants, floor 20). Parked: needs the X copy one insn longer in sched1.
- CollideWithParticle 33 (claim held): new-macro asm MATCH ruled out (`s2/hI/match_newmacro.cpp`, lead only); not worked in r108.
- KCNT_DrawCount parked at 10 (`s2_r107`). KPutsStandard claimed, read, not worked: over 12 helpers failed (sched1 must emit li 1 right after addu).
- Also done in r108: CHumanObj ctor and CHorseObj ctor (main's InitEnvelope bool fix; s3 finding), set_interpolate_motion (hN, plain C).
  Recorded tip 0c8560a9. The s3 notes can be deleted.
- _SetDazzleSprPacket stays 53 (hM, `s2_r108_hM`): the 32-entry pending-list flush lands on pkt[8], the original needs pkt[5]; find 3 to 4 refs that
  vanish after sched1 (repeated loads that reload_cse deletes). Claim held.
- Left in the lane: CollideWithParticle 33, _SetDazzleSprPacket 53, AddStripSpr 20 (parked), KPutsStandard 18 (parked), KCNT_DrawCount 10 (parked),
  SetLightWithLocal 18 (profile-blocked). A fresh helper on KPutsStandard, AddStripSpr and SetLightWithLocal with the r108 levers is the next step;
  then ask main for parked rows or rows of s3. Then the zero-byte-insn half of the tool attempt.
- Best method: make the helper write the listing plainly instead of polishing the old draft, and combine changes that each score worse alone
  (KPutsLoopPlConvert: 67 and 122 alone, 0 together). Read the original's preheader as giv initialisers: `addiu tN,base,K` means array
  indexing in the body (`&A[n]`). Two-step lui/addiu + addiu comes from `&A[n]`, one-step from `&A[CONST + i]`.
- Always check the TU profile first (exact siblings), and score under divnop-olddor + 991111-01-swap.
- RenderTriangle3 shares the light/clamp block of RenderTriangleScissor (check who owns it).

## Levers of r108

- Block macro with plain `{ }` expanded in every switch arm (not do/while(0): loop-depth ref weights; not an inline function: LUID order).
- A .sdata int read by lui/addiu + lwc1 0(reg) + cvt.s.w is a spilled constant-equivalent pseudo reloaded through the constant pool
  (`int intervals = 7` early, used late): drop the invented extern and bind the .sdata section.
- `a = b = K` for store pair order; `offset = x*32 + z*512; p = (T *)((char *)base + offset)` for the address add order.
- Index loop with `p = &a->v[j]` and the full result computed in each arm (inline helper with several returns), stored once after the join.
- A wrong prototype return type (void/int/bool) changes registers after the call: check it before register hunting; permute ctor statement order.
- One function-scope pointer shared across arms and loops; `l = x; r = l + w; x = r + 1;`.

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

- 11-25 r108: claims in hand: CollideWithParticle (33), _SetDazzleSprPacket (53). Weekly usage 7%. Helper names used: hA to hN.
- `docs/local/s2_tools/install.py UNIT SRC KEY NOTE [cv av]` writes a MATCH source and sidecar; then commit, gate, record.
- A helper's reported tokens include the fixed prompt (hI: 196k for 28 tool calls, hH: 285k for 52); ask for fewer, larger batches.
- `docs/local/s2_tools/vr.py VARFILE` (guest `s2/vr.py`): scores a dict of string-replacement variants of one unit in parallel.
- Keep startup output small: do not run `git branch -a`, `ls` of guest s2/, or whole sidecars (about 60k tokens were lost to that).
- Context rule (coordinator, 11-25): restart at about 150k message tokens (about 225k total).
