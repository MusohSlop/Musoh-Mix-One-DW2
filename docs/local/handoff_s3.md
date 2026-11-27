# s3 handoff (EU lane start, 2026-11-27 01:30Z)

## State
- US: every s3 row is US-exact; last recorded tip 530a52af (Write2048 trio, Fable's fix). US is 100% and linked.
- matching-s3 = main bc7a701b (EU setup) merged; nothing open. Helper worktrees s3a..s3d (branches matching-s3a..d)
  exist and can be fast-forwarded to matching-s3 (`git -C ../s3X merge --ff-only matching-s3`).
- Next: EU (SLES_500.57). s3 owns 133 rows in docs/census/eu_owners.tsv: 044_kanji 73, 059_evefunc 10, 004_view 9,
  003_system 8, 067_stage_init 6, 016_comalgo 5, 049_item 4, 002_main 3, 017_minimap 3, and 1-2 each in 028, 035, 037,
  048, 063, 118_Scene05, 129_Scene10, 253_audiodec. Loop: docs/WORKFLOW_V2.md "Region work: Europe" (gate and rtry have
  an EU mode). Guards nest: `#if DW2_REGION >= DW2_REGION_EU ... #elif DW2_REGION >= DW2_REGION_US ... #else ... #endif`.

## How s3 ran the US lane (worked well)
- Me: merge/route only; 3-4 helpers in worktrees s3a..s3d, one TU group each, ~25 tool calls per round, resumed
  with SendMessage for follow-up rounds (they keep context). Brief template (copy into docs/local/ when starting):
  helper works only in its worktree, reads WORKFLOW_V2 region section, guards only, migrate.py for legacy units,
  rtry one at a time per worktree, no include/ edits (report header needs), commit each MATCH locally, short report.
  Helpers write CRLF with Windows Python unless told to write bytes/LF.
- Gate: commit, merge main (proof base must be an ancestor), `python -B docs/wf/gate.py`, then `--record` on GATE OK.
  The gate fails on untracked files under docs/ and on non-src paths (keep drafts as .c.txt or in scratchpad).

## Levers that closed US rows (reuse for EU)
- Register ties: declaration types matter (KPutsMain: callee declared `void` fixed two spots); an early `return` in an
  inline changed reload's round-robin spare reg (set_menu_VS); `int m = kc.moji_w;` local reordered hoisted constants.
- Zero-byte FAKEMATCH `__asm__("" : : "r"(v));` after a value's last use lengthens its life and flips a local-alloc tie;
  needs profile 2.9-ee-990721-divnop-1104-edetach-easm (on plain divnop-1104 it is a sched barrier). KPutsR2L, tango.
- /28 trap pattern in 060: the inlined TU function with the divisor as a parameter (g_set_font_moji US body).
- Delay-slot copy (Soukatsu): assign the pointer local in both arms of the if.
- Write2048 trio (Fable): an inline result with one arm per case label + sceMcSync(0,&Mc2Data.command,&Mc2Data.result),
  no cmd/card locals; cross-jumping makes the unsplit la.
- Struct widths/offsets change per region: guarded members/array dims (stgclear1_set: rows of 8 shorts in US).
- bindings_us/.sdata offsets: compute from the region's .sdata/.rodata start; static counters bind by the region's
  symbol name (counter.348).
