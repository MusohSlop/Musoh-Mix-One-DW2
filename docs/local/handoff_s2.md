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

- r112 (11-25, 19:15Z to 20:10Z): matched g_SetEventNameDynamic (272), init_event_motion (188), InitSelectCharaModels (532), all FAKEMATCH,
  recorded at cca1ac5f. Rows left, all claimed, none in flight: PadFlush (500, 2), InitFaceAnim (368, 2), g_EventSetCinemaScope (304, 2),
  init_stage_fog (140, 2), AddStripSpr (1996, 18). CollideWithParticle (33) is CLOSED by the coordinator ruling (sidecar s2_r107_ruling): no helper.
  Read a row's ruling keys before launching a helper (r112 spent one on it).
- Lever of r112, dead backward goto (patch 03 pads ANY backward jump, also in dead code; it does not reset at jumps or calls): at the end of an
  explicit do-while countdown body, `again: { int never = (int)p != 0; if (never & 2) { STORE; k = 0; q = 0; goto again; } }`.
  NOPs = 5 - m after the last LOOP_CONT or else the label (m = insns in the arm before the goto, the jump around counts 1). The arm must kill the
  counter and cursor, the tested value must vary in the loop, the sizes pointer is set unconditionally in the outer loop. jump2 deletes it all.
  Solved sources: src/game_c/056_eventini/init_event_motion.c, 024_ddinit/InitSelectCharaModels.c. The second one adds a depth-1 never-taken
  store arm before `base =` that raises count's refs/live and so fixes the global-alloc order (read -dl/-dg first: priorities).
- Next, InitFaceAnim (2): device with m=4 (one NOP) gives 36 at best because j/q swap (t0/t1), set-up order and one slt slot; apply the second
  arm idea (a never-taken arm that raises the right pseudo's refs) and check first that the NOP is at +0xa8 (guest s2/iC/, shortloop profile;
  064_faceanim has only this function, so the profile needs main's decision before the gate).
- g_SetEventNameDynamic lever: a separate `length` variable (not a reused parameter) fixed the address register; the USE device's X
  (`never`) got a real life as the offset value (`never = *entry; text += never`), so it needs no stack slot.
- PadFlush (hY): the last preheader's lui needs another v0 local live over it. g_EventSetCinemaScope (iA): trap and addu tie at priority 4 and the trap
  wins on dependents 6 to 5; lead guest s2/iA/lead15.c. AddStripSpr (iD): lead guest s2/iD/v44.cpp (tag order right, X = a0 wrong); the r110 header
  climbs were rerun (3 seeds, 1,200 s): best 30, conclusive. Untested: inline u32 *& emission helpers (give each variant its own timeout).
- The gate may hang in a guest ssh call (r112, 10 minutes with no guest process): stop it, merge main, rerun.
- What worked in all three: the helper starts from the listing (guest `s2/lst/<UNIT>.txt`), drops the draft's compensating locals and
  devices, uses the exact siblings' form (helpers, macros, profile), and combines 2 to 3 changes that each score worse alone.
  Launch text pattern: the hX brief (name the row, guest dirs, lst file, the solved examples below, hard stop); `brief_1125.md` carries the rest.
  1. msSePointEnv: a reload of a counter stands at the HEAD of the join block in sched2; reorg finds it redundant on the branch path and
     retargets the branch past it, so it looks as if it belonged to the other arm. Plain helper calls, `operation << 28` inside the helper.
  2. move_comalgo: the right shared counter (j) alone scored 54; giving another loop's counter its own variable fixed the order.
  3. SetViewOneShot: profile of an exact sibling (divnop + swap) + ordinary ee_copy16 (swap fills the b slot) + native `/`.
  4. draw_event_flag (hW, device): a term combine proves zero but cse and flow do not, `((x << 1) & 1)`, `((x & 1) >> 1)` or `((x * 16) & 0xf)`
     on an X live into the block (unset local or a variable set in an earlier block), leaves `(use (reg X))` at the block head: a zero-byte
     sched2 issue slot. X's hard register must not be set early in the block. FAKEMATCH, only for a whole MATCH; try plain forms first.
     Try it next on g_SetEventNameDynamic, g_EventSetCinemaScope and any other "one slot late" row, with each candidate X.
  5. ScissorTriangle (hX, plain C++): all stores of a tag pair through one union; output loop as a guarded `while (1)` with the test as a
     bottom break (no LOOP_CONT dominator, so loop.c keeps a giv's init at the loop end); cross-jumped copies of a push in both arms.
- Guest `s2/hU/lib.py`, `tpl.py`: shape and register differences scored separately (0.35 s per variant); copy and set ADDR, SZ, dirs.
- Profiles: 7 compilers x 5 assemblers on the remaining nine rows (r111/prof.py): no profile changes any score below the recorded one.
- AddStripSpr (18) and CollideWithParticle (33) stay claimed, low priority. AddStripSpr: the two r110 header climbs (best 30) were killed
  by this lead after 13 minutes, so they are inconclusive; rerun in guest s2/r110: `python3 pcl.py SEED SECONDS b30`.
- Lever of r110 (KCNT_DrawCount): an insn in a branch delay slot may come from the block BEFORE the branch, not from the target:
  `cond1 || (t = G, !x && ..)` loads t between the two tests, so it is global, not moved by loop.c, and leaves the arm's head.
- From s3: signed `size/16` where a draft has `size>>4`; a statement-expression macro with a local array frees its slot for later inlines;
  `-fno-sched-interblock` shows leaf-block region drops (trial only).
- Guest inodes: pack finished helper dirs with `s2/pack.sh` (verified archives in `s2/arch/`).
- `install.py` reads and checks the source before writing and refuses an empty or body-less file.
- init_stage_fog, lead r111 (2, not matched): a dead arm `else if (s & 0x100) { p++; p->enable = 0; }` after the ==3 test gives the exact
  order from +0x1c on (13, order base alpha near scale.. as `banfse`, s loaded mid-way; guest r111/v_banfse3a.c): left are the early lui v0 and
  p a0 / hi copy a2 / li v0 (want a2, a3, a0), because li 3 no longer overlaps the lui v0 life. `int t = 3` stored in the arm is
  33 to 57 in that shape. `-fno-schedule-insns` (diagnosis) with all orders: best 30, so sched1 did run in the original.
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

- 11-25 r112: claims in hand: PadFlush, InitFaceAnim, g_EventSetCinemaScope, init_stage_fog, AddStripSpr (CollideWithParticle closed). Weekly usage
  14% when last read. Helper names used: hA to hZ, iA to iE (next iF). Helpers with a call cap, a token count after every compile batch and
  a 150k stop used 126k to 143k, except iD (171k, a grid with slow compiles).
- Last tip recorded: cca1ac5f (proof base 1abc05be). A commit made after it holds only this handoff and the round report.
- 056_eventini is uniform on 990721-shortloop + 991111-01-swap since r112 (a new match can only be gated after main has merged its sibling's profile).
- `docs/local/s2_tools/install.py UNIT SRC KEY NOTE [cv av]` writes a MATCH source and sidecar; then commit, gate, record.
- A helper's reported tokens include the fixed prompt (hI: 196k for 28 tool calls, hH: 285k for 52); ask for fewer, larger batches.
- `docs/local/s2_tools/vr.py VARFILE` (guest `s2/vr.py`): scores a dict of string-replacement variants of one unit in parallel.
- Keep startup output small: do not run `git branch -a`, `ls` of guest s2/, or whole sidecars (about 60k tokens were lost to that).
- Context rule (coordinator, 11-25): restart at about 150k message tokens (about 225k total).
