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

- r110 (11-25, lead only, no helpers): KCNT_DrawCount MATCH (1,704 B, plain C, commit 062575f3, gated and recorded).
- AddStripSpr stays 18 (read s2_r110, s2_r109_hP, s2_r109_hS in the sidecar). r110 closed the order/alias/advance space. Untested: a header
  word emitted from another block, and a queued post-increment (`*pkt++ = A | inline_call()`), which copies the old pointer before the increment.
  Look at `r110/p1.out` and `r110/p2.out` first: the two 25-minute climbs (pcl.py) had no gain by the time this was written.
- Left: CollideWithParticle 33 (plain C ends at the volatile PROJECT macro barrier; ruling in the sidecar; not worked in r110). The parked rows
  wait for Daniel's approval (coordinator): do not work them until the coordinator confirms and owners.tsv changes.
- `-fno-sched-interblock` (s3's finds-no-region lever; trial only) changes neither open row. vclimb.py is `docs/local/s3_tools/vclimb.py`.
- Lever of r110 (KCNT_DrawCount): an insn in a branch delay slot may come from the block BEFORE the branch, not from the target. If sched2 seems
  to need an invisible insn at a block head, assume that the slot insn was never in that block: here `cond1 || (t = G, !x && ..)` loads t
  between the two tests, so the load is global, is not moved by loop.c and leaves the arm's head. Check this on the sched2 rows.
- From s3 (18:42Z): signed `size/16` where a draft has `size>>4` (frame size, s7/s8 swap, sched1 order); a statement-expression macro with a
  local array frees its slot for later inlines.
- Guest inodes: finished helper dirs and the patch-14 trees are packed in `s2/arch/*.tar.zst` (tar --compare clean, then removed). To read one:
  `zstd -dc --long=31 arch/NAME.tar.zst | tar -xf - PATH`. `s2/pack.sh` does this; pack finished helper dirs before each new helper.
- `install.py` reads and checks the source before writing and refuses an empty or body-less file.
- r109 levers to try first on the parked rows:
  1. Guarded inline: a static inline setter whose parameter has an exact sibling's default/clamp guard (`if (!size) size = 24;`), called with
     constants. The guard folds to nothing; the parameter is a pseudo set on two paths, which changes sched1 and allocation. Both parts needed.
  2. Forced label (FAKEMATCH, last resort): `static void *keep = &&l; do { l: ; } while (0);` puts a live label behind a LOOP_BEG note:
     p2align 3 pad (a lone nop before a block) and no jump-over-jump inversion. It disables loop.c for the loops around it, so use cursors.
  3. `col = row[i]` after a counted loop: the exit index is known only after loop.c, so cse2 folds it and gcse cannot make a register copy.
     Copy i to another local before resetting it so that the order of the resets stays free.
  4. Cursor first in the for-increment list (`col += 4, src += 32, i++`) gives the original's addiu order in copy loops.
  5. Array brace initialisers, `int v[2][2] = { {..}, {..} }` from non-constant pointer reads: store_constructor emits one (clobber (mem:BLK)) per
     brace level (3 here): zero-byte refs in sched1's 32-entry pending list; also gives the 16-byte temp copy. C++ structs use memset instead.
  6. A value stored through another alias set (`*(void **)p = 0` among u32 stores) loses its output dependences and frees a sched1 slot.
  7. A constant local set twice, not consecutively (`dc = 0; .. dc = K;`), is not hoisted by loop.c; a single set is.
- `docs/local/s2_tools/slw.py` is the SetLightWithLocal grid (pattern for a many-variants grid over whole bodies); `prof.py TU` prints the
  profiles of a TU's exact units; put.py needs an absolute Windows path.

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

- 11-25 r110: claims in hand: AddStripSpr (18), CollideWithParticle (33). Weekly usage 10%. Helper names used: hA to hS (none in r110).
- The r110 lead passed the 225k restart rule (292k): check get_usage after every row and before every grid of more than one round.
- `docs/local/s2_tools/install.py UNIT SRC KEY NOTE [cv av]` writes a MATCH source and sidecar; then commit, gate, record.
- A helper's reported tokens include the fixed prompt (hI: 196k for 28 tool calls, hH: 285k for 52); ask for fewer, larger batches.
- `docs/local/s2_tools/vr.py VARFILE` (guest `s2/vr.py`): scores a dict of string-replacement variants of one unit in parallel.
- Keep startup output small: do not run `git branch -a`, `ls` of guest s2/, or whole sidecars (about 60k tokens were lost to that).
- Context rule (coordinator, 11-25): restart at about 150k message tokens (about 225k total).
