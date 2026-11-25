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

- Done on 11-25: _SetEvScheduler, ChaseOfView, OCommandMsgOnOff, ShiftOfView (20,252 B; tips 00209014, 8fa692e7).
- FIRST: patch 14 (reload). KPutsVifTrans (installed 19, claim held) is checker MATCH on a trial cc1 where find_equiv_reg's dead
  register stays the reload reg but is not inherited (hE). Candidates, all opt-in: A = inherit only if live before the insn
  (replaces patch 11; `docs/local/s2_tools/patch14/14-reload-equiv-dead.patch`, guest `s2/hE/cc1_14`; every exact unit in the
  hE sweep unchanged, but nonmatching CollideWithParticle 50 -> 64); B = keep 11 and add "dead and not a spill register"
  (mode 4 of `DW2_EQDEAD` in guest `s2/hE/cc1_e`, source `s2/hE/reload1.c`; only KPutsVifTrans changes, hE recommends it, but it
  is fitted to one row and its C++ sweep is missing). hE's runs used the od5d build for every profile. Next: sweep A and B over
  all exact units on their own variants (scmp.py), package the winner on its own branch for main (tool files are main's), then
  install KPutsVifTrans under the TU profile once pinned.
- Then rows by bytes per point: set_interpolate_motion (17, 1,612 B), CHumanObj ctor (33), check_near_unit (47 under
  divnop-olddor+swap), AddStripSpr (47), KCNT_DrawCount (57), RenderTriangleScissor (28), CollideWithParticle (50, legal now), rest
  from `next`. Re-check `claim.py next` first: the scores moved.
- Profile rule: install a match only under the TU's exact-sibling profile (27 TUs are now divnop-olddor + 991111-01-swap; re-profile
  the sidecar when it carries the old one and re-run the checker).

## Helpers

Brief: `docs/local/s2_tools/brief_1125.md` (one row, one name, guest scratch `/home/dw2/dw2-cache/s2/<NAME>/`; names hA to hE used).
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

- 11-25: claims in hand: KPutsVifTrans (19). Weekly usage 3% at wrap-up.
- Context rule (coordinator, 11-25): restart at about 150k message tokens (about 225k total).
