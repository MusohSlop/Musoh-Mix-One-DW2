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

Helpers: two at most, one row each, fresh for each row, C only, no installs, permuters `-j1`, stop and report at about 25 tool
calls (no token self-checks; overrides the 150k / 120-call lines in the brief). Check the weekly percent before each launch (80%: none; 90%: wrap up). At about 225k tokens (74k fixed, 150k work) of your own
context, update this file and the round report (`docs/local/round_reports/s3.md`), commit, gate, record, ask the
coordinator for a fresh thread (send_message `@parent`), and end.

## Start here

- Decision 10 (WORKFLOW_V2, Daniel 11-26 00:17Z): rules are guidelines. Any rule (profile limits, shared headers, macros, FAKEMATCH
  devices, inline asm) may change when a byte MATCH needs it; tag the device (`FAKEMATCH:` or tier exact-macro), every existing match stays
  exact in main's proof, irreversible steps still go to Daniel. Earlier dead ends in residue.md can be reopened under it.

- Method that works (11-25: 8 rows to 0 in one session): one fresh helper per row (xhigh for scores over 200, default below) with
  `docs/census/notes_s3_helper_brief.md` (SCRATCH = your session scratchpad) plus a row paragraph: rewrite plainly from the
  listing on the idioms of the newest exact siblings, combine changes that each score worse alone. A second fresh helper starts
  from the first one's draft. Helpers use 165k-300k each whatever the prompt says; about 0.5% of the weekly limit per row.
- Cheap lead work between helper reports: `docs/local/s3_tools/vclimb.py` (random climb over statement order and alternative
  forms; closed MKNJ_SetCharaName 128 -> 0).
- Rows (11-26 01:00Z): `InitEnvelope` is exact (r39). Left: `SetGraphicMode` (65 installed, claimed; best draft 54 with a FAKEMATCH device in `docs/census/notes_s3_setgraphicmode_652c.c.txt`, sidecar s3_r41..s3_r41d) and `WriteFrameBuffer` (exact 01:20Z, r41 helper 4: user locals mask, ref, dir before r fix the preheader LUID order). InitGraphics, KMakeSp and _getRef0
  went to s2 (their claims are s2's). All olddor units are on 1104 now, so new matches in those TUs use 1104 (already in the sidecars after the merge). Try each row on the test compiler too (next line).
- Test compiler (coordinator, 11-25 21:21Z): cc1 with Sony's 4 Nov 1999 reload fix, `/home/dw2/dw2-cache/tcid/b_r00A/cc1` (cc1plus beside it, read only); `t.py --cc1 ...`; drop
  compensating locals before scoring. It matched AddStripSpr. Gating waits for main to pin it.
- Lever (s2, init_stage_fog, 11-25): after reload an argument register holding a pointer has no alias base, so in sched2 stores through it conflict only by
  alias set; on one-slot-off rows retype one stored field (int, float or union) to change dependents and priority.
- tb.py scores a C++ row as `score 10 invalid=1` unless env `T_SYM=<mangled symbol>` is exported in the same shell.
- Lever (round 35, WriteFrameBuffer 86 -> 13): write each packet pair as one region with about 27 alternative cursor forms (`p[0];p[1];p+=2`, `q=p;p+=2;q[0]..`,
  inline Put/Put2/Pair3 returning p, `({U*q=p++;*q=x;})`, ...) and let vclimb pick per pair: loop.c's giv combining follows the form.
  A guarded `if (i < n) do {} while` gives a reload in the preheader that `for` lets PRE delete.
- tb.py / tr2.py take UNIT without `.unit.json` (with it they print nothing), and a Windows path for the variant dir.
- Round 34 levers: (1) move a block with its local array into an inline (`ProjectName` with its own `v[4]`): its stack address stays out of gcse PRE, so each
  call gets a fresh `addiu` and stores use the base register; arrays allocated last in the frame are a sign of this. (2) a free sched2 slot: `never = x & 1; p = &a[(never << 1) & 1];`
  in the same block (FAKEMATCH, use filler); try it when insns with no dependants land two slots early. (3) inline accessor returning a reference (`At(array, i)`)
  forms element addresses in registers; by-reference setters. (4) form a record by `&a[i]` each iteration and once more inside the helper: multiplier constants pair
  and loop.c hoists both. (5) `T **slot = &a[i]` changes a loop across move_movables' insn limit. (6) member int instead of bool/char (alias set).
  (7) a loop-wide constant (-1) for a signed /32 sign test joins reload's spill rotation.
- Helper cap: 25 calls holds (round 37: 26 calls 195k, 13 calls 107k).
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

- Form scan on the guest (round 36, WriteFrameBuffer 13 -> 8): `docs/census/notes_s3_formscan_*.py` (send.py uploads and runs; h.py random picks
  from a `//@{ a ||| b //@}` template, filtered on an asm property such as loop store offsets and bases; pairs.py exhaustive over two regions) does
  3,600 compiles in 5 minutes with 8 jobs. Filter on the structural property the original shows, not on the score. `notes_s3_rtl.py FILE UID1 UID2`
  prints condensed RTL of a dump; `--flag=-dL` shows which givs loop.c combines, derives and reduces (two runs).
- Lever (s2, g_EventSetCinemaScope): write a `/` or `%` expression again at each use instead of a local: cse folds the divide, but the duplicate's div
  trap stays as a zero-byte insn that orders stores and lengthens the divisor's life (sign: one `break 7` with stores ordered oddly around it).

## State (update every round)

- 11-25 (15:40Z-): exact Bri_main, Bri_set, Bri_init, SetupObjects__8CScene00, init_minimap (recorded, merged).
- 11-25 (17:35Z-): exact init_stagesel 2,456 B, MKNJ_SetCharaName 220 B, calc_unit_matrix 3,340 B, RenderTriangle3 2,120 B, set_charsel 2,552 B,
  init_charsel 1,948 B, draw_farscene 2,268 B; all recorded.
- For main: `ee_vu0_store_vumem_viadd` (include/ee_macros.h) now has a byte-identical user (init_charsel); its PROVISIONAL note can go.
- 11-25 (18:42Z-19:45Z, round 34): exact SetAutomaticLightInfo 2,124 B, Init__8CScene08 2,044 B, get_replaydata 2,020 B, MKNJ_DrawName 2,144 B,
  CollisionDetectLine 1,996 B (99 -> 0: (array[0] + x + z*16) address form, tail test duplicated in both arms, inline Kind()); all recorded. No claims held.
  KCNT_DrawCombo 373 -> 350 installed. For main: `active` in include/125_Scene08.h should be int (Init__8CScene08 keeps a local copy of the structs; SetupCut4/6 not retried).
- 11-25 (19:40Z-20:40Z, round 35): no new exact. WriteFrameBuffer 86 -> 13 (installed; left: the loop's twin giv. The original keeps s0+24 in t0 and a copy a2
  (`daddu a2,t0` before the loop, `daddu t0,a2` after `sw zero,0(t0)`), stores word 2 at -16(a2) and word 3 at -12(t0); ours has a2 = s0+8. Form b10 (word 2/3 as
  p=Put2(p,..) twice, 22) shows the same twin copy on s0+28, so the right mix of forms should give it; but a full 1,680-variant cross
  (word 0/1 form Pair3 or p[0];p[1], 20 forms of word 2/3, 42 forms of word 6/7) found nothing under 13: next vary word 4/5 and the image/transfer reads, or read the
  -dL loop dump for which giv the original derives the s0+24 twin from).
  AddTextureFromDIB 225 -> 129, KCNT_DrawCombo 350 -> 208 (197 with a climbed form). battle_algo: 3 vclimbs (forms and order, with spare[4]) best 91, no gain;
  finding: in the original sched2 puts enemy->data's load first only because the dead `li v0,100` shares v0, so fix the local-alloc choice, not the order.
  Main's Scene08 `active` int header is merged; Init__8CScene08 still keeps its local structs (optional cleanup).
- 11-25 (20:15Z-, round 36): exact AddTextureFromDIB 1,624 B (129, default helper, 179k; one FAKEMATCH barrier); gated. WriteFrameBuffer 13 -> 8 (installed): only the loop's twin pointer update is left (`daddu t0,a2` for our
  `addiu a2,a2,32`, and the a2/t0 names that follow). Template `docs/census/notes_s3_wfb_t5.cpp`; the base picks there are [22,6,0,0,0,0]. Next ideas: run 2 biv T24
  must be updated so cse2 or a non-replaceable giv gives the copy; try word 6/7 forms whose q copy is live past the p increment (non-replaceable giv, see x PUT2 on word 7),
  4-word forms over words 4 to 7, and q shared between two pairs. KCNT_DrawCombo: helper, 45 trials, no gain (sidecar s3_r36).
  tb.py: one compile failure blanks the whole batch, 96 variants printed nothing (keep under 60), and names differing only by case collide. No claims held.
  Helpers this round 224k and 179k (the caps in the prompt do not hold); weekly 14% -> 15%.
- 11-25 (21:05Z-21:30Z, round 37): exact CreateFlagData 1,420 B (174, lead), set_menu_VS 1,640 B (250, xhigh helper, 26 calls), draw_model_vu1 1,356 B (91, default helper, 13 calls);
  recorded. SetGraphicMode 105 -> 65 (installed). Levers: (1) registers of two counters swapped between two loops in our listing: swap the variables' roles there, the author reused
  i/j the other way round (174 -> 112); (2) an inline taking a pointer by reference makes it address-taken in cse1: plain `p += n * 16` at EVERY site (one leftover site cancels it);
  (3) one counter shared by all loops lets PRE hoist i + 1 and stops strength reduction; (4) a ternary's place in the store run decides whether loop.c hoists its constants;
  (5) `for (..; j++, k++)`; (6) memset before the p advance; (7) `/ 2048` signed for `>> 11` gives an unused spill slot (frame +16) and keeps the tail call; (8) native `/` instead of the
  ee_div_s macro; `(int)(float)(c ? a : b)` with the ternary as direct operand; (9) `t = &data[side][i]`, then `(base[side] + id)->f` written twice with no pointer local.
  Merge main before gating: a criss-cross merge base made the gate list main's files once (a second `git merge main` fixed it).
- Patch 15 (`2.9-ee-990721-divnop-1104`, proof base 8774218f, replaces 07-14) is pinned on main (11-25 21:42Z). As-is rescores on it: SetGraphicMode 65, InitEnvelope 75, WriteFrameBuffer 8 (266
  without the header union): no change, so each row needs its devices dropped one by one there. Do not edit exact units' compile lines while main moves the olddor units to 1104.
- Levers from s2 r114 (handoff_s2.md, 'Levers of r114'): (1) retry drafts on 1104 with the compensating locals removed; (2) a `do {} while (0)` macro inside a loop raises the allocation
  weight of every ref in it (loop depth), so try plain-block macros (SearchLine 297 -> 59 from that alone).
- WriteFrameBuffer round 37: helper, 10,700 structural variants, stays 8 (sidecar s3_r37). Stop form scans on it; only a 1104 retry without the union, or a main-side loop.c look, is left.
- 11-25 (21:50Z-22:35Z, round 38, on 1104): InitEnvelope 75 -> 16 (installed, lead work, no helper). Levers: (1) cse folds the /4 rounding `+3` into `+13` through
  a temporary; writing the count in place (`words = count; words += count*2; words += 10; pk += words/4`) keeps the original's separate `addiu +3`; (2) declaration order
  of two loop-carried locals (nextPrim before nextIndex) swaps their global registers; (3) the FAKEMATCH 16-byte cookie form for SShapeData. Left (sidecar s3_r38):
  three sched-only reorders in the primitive block (preheader -1 before 144; packet load before the node lhu; addu a0 after sll v1). Next: a fresh default helper on
  that block (sched1 priorities: `-dS` dump; cc1plus rejects -fsched-verbose), or a lead vclimb over E/I placement with extra forms for the node read.
  SetGraphicMode: two vclimbs over the store block (int and long fbp forms) and the store order frame1, frame2, disp1, dispfb, disp0 found nothing under 65
  (orig: frame2 ORs the int-masked fbp like frame1, dispfb the sign-extended long one). Helpers on KMakeSp/_getRef0 were stopped at the rebalance (no results).
  New s2 levers (coordinator 21:56Z): an inlined setter called with its own globals' current values is zero bytes but takes v0/v1 in local-alloc; an array-element
  address passed straight as an inline parameter has no alias base in gcse (a local pointer has).
- 11-25 (22:40Z-23:10Z, round 39): exact InitEnvelope__10CModelData 960 B (16 -> 0, lead, no helper; recorded). New tool: cc1/cc1plus accept
  `--flag=-fsched-verbose-5 --flag=-dS --flag=-dR`; the dump's `debug_dependencies` table prints prio, cost and deps per insn for each block, and the
  ready lists show each pick (ties go to the smaller LUID). Lever: a load through a union member (alias set 0) gets an anti dependence on any later store,
  which raises its sched1 priority by one; reading the field through a plain cast pointer drops it (InitEnvelope's node index). Also: loop.c hoists loop
  constants in source order (compute the expression that needs -1 before the one that needs 144 to swap them in the preheader).
  SetGraphicMode: the original's dsll32/dsra32 pairs are DI->SI truncations; `long fbp`, frames `fbp & 0x1ff`, dispfb `(int)fbp & 0x1ff` gives the 652 B
  multiset (112, schedule and local-alloc left: frame pointer must get v1). Weekly 22%.
- 11-25 (23:10Z-00:10Z, round 40, lead only, no helper): SetGraphicMode stays 65 installed; cause of the 652 B draft's 112 pinned (sidecar s3_r40).
  Local-alloc ties frame (12 refs, life 72) and the w*32 qty (6 refs, life 24) at 5000 and the earlier qty wins. Frame's life holds two
  `(use (reg ST))` insns that combine leaves in block 4 when it drops the /2048 bias; with `>> 11` frame gets v1 at once (but the frame is 80 B).
  With the uses in block 4 no sched1 tie order can let frame win, so look for the 16 B spill outside block 4 on top of `>> 11`.
  New tools: `docs/local/s3_tools/ls3.py` (ls2 fixed for mult3 and sign_extend(plus) ties; reproduces the block exactly; env BLK, BLKNO, V=1),
  `srch3.py` (srch with the same fixes, LAST may be END), `hsim.py` (haifa-like list scheduler on a `-fsched-verbose-5 -dS` dump plus ls3; PT=1
  tries +-1/+-2 priority on each insn). WriteFrameBuffer not touched this round. Context ran out at 245k (the tie analysis took most of it).
- 11-25 (23:30Z-01:00Z, round 41, six helpers, no lead trials): WriteFrameBuffer 8 -> 2 (installed, gated, recorded). Lever: the twin pointer as a giv: a pointer
  declared in the loop after word 0/1 (`U*t=p+2;`), words through t and a guard-initialised r (`r=p+6;` in the guard, `r=t+10;` at the loop end); cse2 turns t's init
  into the original's copy. Left: the guard's `r=p+6` ties the two hoisted lui in the preheader and wins on LUID (loop.c puts movables after all user code), so in the
  original r's init must be a loop.c giv init (helper 4 running on that at 01:00Z; its result goes in the sidecar). SetGraphicMode 652 B draft 112 -> 54 (notes, not installed:
  devices only with a MATCH): `>> 11` plus a hidden bias-free divide in the zpsm&2 arm (`t4 = (height+63)/64*4, h = t4/4;`) gives the 96 B frame outside block 4; store order
  frame1, frame2, disp0.display, dispfb, disp1.display; only the dispfb load through a plain cast. Left: sched2 needs a zero-byte insn of priority 7-13 at block 4's head
  (every issued insn takes a slot on mips; reload deletes CLOBBERs; combine's USEs get priority 1). Stop on SetGraphicMode unless a new source of such an insn turns up.
  Helpers 124k-168k each (16-25 calls); weekly 23% -> 26%.
- 11-26 (00:12Z-, round 42): rows left in s3: WriteFrameBuffer 2, SetGraphicMode 65 (54 draft), and the four 047_option rows (OMakeMsgVifgt 79,
  Ls5Make 73, OptionAnimeBackElastic 113, OptionAnimeCommandMove 73; owned by s3, untouched since r30-r32, not in the claim queue, take by name). Claimed all six.
  WriteFrameBuffer (sidecar s3_r42): sched1 preheader tie, insn 424 (r=p+6) has the same priority (2), reg weight and dependent count as the
  loop-moved luis 883/885 and wins on LUID; the original's order is ours with 424 at t2, so its r init is emitted after move_movables (a
  strength-reduce init). r at the loop top loses the twin copy (36-47). Asm ideas under decision 10: a zero-byte `asm("" : "+r"(x))` is an
  insn with chosen dependences and an issue slot (SetGraphicMode needs exactly that at block 4's head, priority 7-13: try `+r` on h or the
  frame pointer there); for WFB it must not sit on 424's chain.
  Exact: OptionAnimeBackElastic 1,152 B (113 -> 0, default helper, plain C: scalars c0..c5 instead of color[6] with one chained =0, i = phase/200
  as its own statement, inline PackHalf; gated and recorded). OMakeMsgVifgt 79 -> 49 diagnostic only (still needs the YY views; notes file).
  OptionAnimeCommandMove: helper, stays 73; simpler source installed (int time), cause in sidecar s3_r42.
  Next: Ls5Make (73, untouched since r30; give it the OABE idioms), SetGraphicMode with the zero-byte asm lever, WriteFrameBuffer giv-init idea. Weekly 27%.
- 11-26 (00:30Z-, round 43, new lead; the older r41 lead was stopped after it matched WriteFrameBuffer__8CTexture 1,088 B, d88352cc, recorded).
  Claims: SetGraphicMode, OMakeMsgVifgt, Ls5Make, OptionAnimeCommandMove. Decision 10 lets a zero-byte asm be a device, but gate.py still blocks
  added inline asm: an asm MATCH needs main to change the gate (and record the rule) before it can be installed; asm drafts stay in notes.
  Ls5Make 73 -> 35 -> 17 installed (plain C, three helpers; sidecar s3_r43, r43b, r43c): route each vertex's gScreenX + xN through a function-scope
  var (y, s) so the shift is not tied to the dying sum. Left: shared x for vertices 2-3 in t1 (orig a2): the original's vertex-2 x is a local not tied
  to its sum; asm life extension 105+. SetGraphicMode asm drafts 58 / 52 (notes_s3_setgraphicmode_asm58/asm52.c.txt; lever: `__asm__("" : "+r"(w) : : "memory")`
  makes the loads depend on it, prio 14, so it issues first and the qty tie flips; block 4 head matches). Left there: mask prio, -512 too early, tail order.
  Exact: OptionAnimeCommandMove 412 B (helper 2 from the asm-40 draft, plain C: corner temps BR.x, BR.y, TL.x, TL.y with the shift, then width/height; TL.x store first; arm-2 x right after sx). Main let gate.py accept zero-byte asm with a FAKEMATCH tag (c45777ef). tb.py prints nothing if any variant fails.
  OMakeMsgVifgt asm diagnostic 79 -> 12 (notes_s3_omakemsgvifgt_asm12.c.txt: input asm `"r"(x)` after KPutsSetRGBAll gives x a 6th ref; z order z1, z2,
  height, z0, z3). Left: local-alloc priority of the gResV_div/quotient qty (1818) above the OFontUVSize address (1739); needs the quotient's use 2+ insns
  later, the address life 42 or less, or a 5th address ref (sidecar s3_r43b). SetGraphicMode helper 3 leads _mka97 / _dhasm90 (sidecar s3_r43b).
  Claims still held: SetGraphicMode, OMakeMsgVifgt, Ls5Make (all four 047/003 rows untouched by others). Weekly 30% at 01:40Z. Next: OMakeMsgVifgt
  (closest, 12), then Ls5Make 17, then SetGraphicMode on mka97.
- 11-26 (01:35Z-02:10Z, round 44, new lead): no new exact. OMakeMsgVifgt stays 12: lalloc_sim2 reproduces block 5 of the asm12 -dl dump; new tools
  `docs/local/s3_tools/rwalk.py` (random dependency-respecting adjacent swaps of a dump's block, sim check), `minset.py` (greedy-minimise each hit), `mtest.py`
  (apply named moves). Target: BOTH gResV_div load 155 before li 12 197 (they lose to a gScreenX+li12 dual issue at t=17) AND left+size 223 before the
  OFontUVSize shift/lo_sum 268/264 (prio 13 vs 14). Helper: `+r`(y) asm after the barrier gives the first half (t3) but costs a sched2 slot (108); no plain-C
  cause found (sidecar s3_r44, s3_r44b). Ls5Make stays 17 (helper, sidecar s3_r44): sim does not reproduce its block 1 (opens with a note, live-in params);
  fixing that is the next step, then the same rwalk search. SetGraphicMode not touched. Claims still held: OMakeMsgVifgt, Ls5Make, SetGraphicMode.
  Weekly 31% at 01:45Z. Next: SetGraphicMode on mka97 (sidecar s3_r43b), then Ls5Make sim fix.
- 11-26 (01:57Z-02:50Z, round 45, new lead, three helpers, weekly 32%): no new exact. All three rows now need the same thing: a
  sched1-only device (an insn or dependence present in sched1 but gone before sched2). Every zero-byte asm stays in sched2 and takes
  an issue slot (no MD_SCHED_VARIABLE_ISSUE on mips), which is what breaks each asm draft.
  OMakeMsgVifgt 12 (sidecar s3_r45): (a) 155<197 plus (b) 223 just before 268 suffices; no successor raises 223 by exactly one, and only
  an output asm takes 197's t=17 slot. Ls5Make 17 (s3_r45): new block-1 sim `docs/local/s3_tools/ls5_sim3.py` (bad 0, also better on
  other blocks) and climber ls5_hc3.py/ls5_fixd.py: no sched1 order of the current RTL gives the original allocation, so the RTL must
  differ (vertex-3 local in v0 living past the gScreenY load). SetGraphicMode 52 (s3_r45): asm52's sched1 order already simulates the
  original allocation; only its mk asm's sched2 presence is wrong (mka97 has the right sched2 head). Tools sgm_rmove/tryo/ana.py.
  Next: (1) look for a CLOBBER-producing source form (reload deletes CLOBBERs and REG_EQUAL USEs) with the right sched1 priority;
  (2) suggested to the coordinator: a tool-lane cc1 change so an empty-template asm takes no sched2 issue slot (affects only the new
  asm devices; needs main's full proof). With it, asm52 (SetGraphicMode) and OMakeMsgVifgt's +r(y) draft (108) may close.
  Claims still held: OMakeMsgVifgt, Ls5Make, SetGraphicMode.
- 11-26 (02:32Z-03:20Z, round 46, lead only): no new exact. Main pinned patch 16 (ec30fb30), profiles `2.9-ee-990721-divnop-1104-easm`
  (empty asm takes no sched2 slot, deps stay) and `...-1104-easmdel` (empty asms deleted at sched2 start, sched1 links dropped); the gate
  counts both as the -1104 sibling. Use -easmdel (set T_COMPILE with --compiler-version; pass Windows variant dirs to tb.py in single quotes,
  a "$VAR\dir" path made tb.py print nothing). Scores on -easmdel: SetGraphicMode asm52 46 (stock 52; all registers right, only block 4's
  sched2 order: see sidecar s3_r46 for both uid orders); OMakeMsgVifgt asm12 12, asm12 + "+r"(y) + "+r"(left+size) 84; Ls5Make 17.
  CLOBBER probe (guest dw2-cache/s3/clob/ct.c): no plain-C sched1-only CLOBBER with dependences exists (complex: concat clobber, no deps;
  union/struct constructors: flow deletes it; TImode: unsupported).
  New tool `docs/local/s3_tools/s2sim.py DUMP BLOCK [t,0 phantom]` (env TGT, EXTRA="uid:pred,..", DROP): haifa sched2 sim on a
  `--flag=-fsched-verbose-5 --flag=-dR` .sched2 dump; reproduces asm52's first 19 insns. Finding: the original's block-4 head needs a
  zero-byte insn taking slot 2 at t1 (a phantom gives 279 267 281 289 260 ...), then -512 (299) waits on a dependence and ld 224/64/56/24
  issue later than priority 6 allows. With -easmdel no empty asm can be that sched2 occupant; options: a combine USE (none found yet), or ask
  main for a third variant where an asm tagged differently (or a non-volatile empty asm with outputs) is kept in sched2 while the others go.
  Next (fresh lead): (1) default helper on SetGraphicMode from asm52 on -easmdel with s2sim (find the source form that gives the original
  sched2 order), (2) default helper on OMakeMsgVifgt on -easmdel (re-run the r44-r45 asm ideas: each asm's sched2 cost is gone; best 84 pair
  draft = asm12 + `__asm__("" : "+r"(y))` after the barrier + `{unsigned ls = left + size; __asm__("" : "+r"(ls)); ... = ls << 4;}`),
  (3) Ls5Make on -easmdel with asms on locals that stay live after the asm. Claims still held: OMakeMsgVifgt, Ls5Make, SetGraphicMode. Weekly 34%.
- 11-26 (03:00Z-04:30Z, round 47, lead + seven helpers, weekly 34% -> 36%): no new exact. T_COMPILE must be a JSON list (t.py json.loads it):
  `export T_COMPILE='["--small-data","8","--compiler-version","2.9-ee-990721-divnop-1104-easmdel","--assembler-version","2.9-ee-991111-01-swap"]'`.
  SetGraphicMode (sidecar s3_r47..r47d): s2sim fixed (anti latency = cost, chain-order luids: s3_tools/sgm_s2x.py reproduces the whole block;
  sgm_beam.py, sgm_dsx.py). Extra slot-taking asms reach at most 25-27/36 of the original order, so a "keep one asm in sched2" compiler
  variant was NOT requested. Key finding: jump2 cross-jumping runs AFTER sched2 (guest toplev.c 4284 vs 4308): `hs = h * 32;` at the end of
  both if/else arms puts the sll in each arm for sched2 and jump2 merges them (block 4 head then matches). Drafts: notes_s3_setgraphicmode_xj58
  (asm-free, 58 on all three profiles), _xj70, and best _xj50.c.txt (mk = C right after the if, then `__asm__ __volatile__("")` FAKEMATCH pin:
  50 stock, 50 easm, 56 easmdel, all registers right). Left: -512 issues before mk (same prio 5, more dependents) and in the original only after
  the dsra32 of v0 at 0x194: it needs a dependence or a code-free block split. Next: on xj50 (stock), look for the source of -512's late issue
  (cross-jump-like tails for the -512 user, a value through a second split arm, or the -512 computed from a register that is set late).
  OMakeMsgVifgt (s3_r47..r47c): best draft notes_s3_omakemsgvifgt_zz12.c.txt (12): asm12 + +r(y) after the barrier + FAKEMATCH local
  zz = 65535 before the barrier fixes the sched1 half (a) with the right order. Left: local-alloc tie t2/t3 (quotient qty number lower wins);
  sim fixes: address or quotient 5 refs, or left+size before the sll plus the gResV_div load before the y asm. Diagnostic _swap95.c.txt gets
  t2/t3 right but moves the left chain. Needs a sched1-only +1 for left+size that leaves left = gScreenX + x alone.
  Ls5Make (s3_r47): stays 17; vertex-3 gScreenY r356 keeps v0 (anti dep on trap 484), asms on live locals 46-942.
  Claims still held: SetGraphicMode, OMakeMsgVifgt, Ls5Make (the only s3 rows left). Next: SetGraphicMode on xj50, then OMakeMsgVifgt zz12.
- 11-26 (03:45Z-04:40Z, round 48, lead + two helpers, weekly ~37%): no new exact. SetGraphicMode 50 -> 42 (draft
  docs/census/notes_s3_setgraphicmode_bf42.c.txt, not installed: still has the t4 divide device; 42 on stock, -easm, -easmdel, every register
  right, no asm pin needed). Lever: write the GS updates as SDK bit-field stores through local bit-field views (GsDisplayF.DH, GsFrameF.FBP,
  GsDispfbF.FBP as in sceGsSetDefDBuffDc.c's sibling types; long fbp = zbuf1.ZBP + ((w*hs)>>11); dispfb gets (int)fbp; order frame1, frame2,
  dispfb, disp[0], disp[1]). Left: block 4 sched2 order only. Sim (docs/local/s3_tools/r48/s2p.py = sgm_s2x with priority overrides, abeam2.py,
  sim10.py; up.py uploads files to the guest, r.sh/flt.py print a side-by-side range): the whole original block comes out when the pre-sched2 RTL
  writes v1 (frame) right after sd64 and again after sd96. Real compiler: any such writer in the source also binds sched1 (loads after it), so
  registers break (96-164); helper found no plain form (sidecar s3_r48, s3_r48b). Next: ask main for a compiler variant where tagged empty asms take
  no part in sched1 (stay after the preceding insn) but keep their dependences in sched2; or a source where the loads are naturally separate
  from the stores without changing the code.
  OMakeMsgVifgt stays 12 (helper, sidecar s3_r48): diagnostic notes_s3_omakemsgvifgt_ycomm14.c.txt (top = y / gResV_div + gScreenY) puts the
  OFontUVSize address in t2 but local-alloc then ties the quotient, not gScreenY, to top; next: a form that ties top with gScreenY while the quotient
  still loses priority. Ls5Make not touched (17). Guest scratch pruned (inodes 86% -> 73%; tb.py's in/ dirs pile up, prune them each round).
  Claims still held: SetGraphicMode, OMakeMsgVifgt, Ls5Make.
- 11-26 (04:20Z-05:00Z, round 49, new lead + two helpers, weekly 38%): no new exact. Ls5Make stays 17 (helper, ~290 trials + permuter; sidecar s3_r49:
  stack-param writes, plain vertex-2/3 rewrites, store orders all 17+; the RTL does not move). OMakeMsgVifgt stays 12 (helper, ~80 trials; sidecar s3_r49:
  equal-12 variant `int d = gResV_div` with +r(y) after it; the original allocation needs BOTH li 12 (195) after the gResV_div load and left+size (221)
  before the address sll (266); move 1 needs another high-priority sched1 occupant at t=17; on -easmdel an extra empty asm there costs nothing in sched2).
  SetGraphicMode: waiting on main's patch 17 (-divnop-1104-eglue / -eglue-easm, branch main-pin17 d7dfb0be, not registered: cc1 aborts on bf42 with
  `"+r"(frame)` after the GS stores; a fresh main will say when ready). Claims renewed: SetGraphicMode, OMakeMsgVifgt, Ls5Make.
  Next: SetGraphicMode on patch 17 when ready; OMakeMsgVifgt: find the t=17 sched1 occupant (empty asm with a high-priority chain, easmdel) plus a left+size
  form; Ls5Make needs a different idea (local-alloc order; consider asking main for a diagnostic cc1 that prints local-alloc qty order, or a whole new shape).
- 11-26 (04:40Z-05:45Z, rounds 50-51, same lead, five helpers total this thread, weekly 39%): no new exact. Merged main (patch 17 v2, c96c4891:
  `-divnop-1104-eglue` / `-eglue-easm`, gate counts them as -1104). SetGraphicMode 36 on both eglue profiles (notes_s3_setgraphicmode_eg36.c.txt =
  bf42 + glued "+r"(frame) after the frame1 store). Sim: one more v1 writer right after sd64 gives the whole block 4, but that asm sits after frame's last
  use (disp[1] DH), so flow deletes it. Asked the coordinator/main (05:25Z) for an eglue change: glued "+r" empty asms not deletable when the output is dead;
  test = eg36 + "+r"(frame) right after the disp[1] DH store. Ls5Make stays 17 (r50: late-asm lever fails, volatile input asms are barriers; r51 on eglue:
  partial notes_s3_ls5make_eglue76.c.txt gets vertex-2 regs right but the asm's refs raise x2l's priority). OMakeMsgVifgt stays 12 (r50: the second
  "+r"(y) asm gets fix 1 and the quotient t3 but breaks the left chain, 108; ymid61 diagnostic). Claims held: all three.
  Next: SetGraphicMode as soon as main reports the dead-output eglue fix; OMakeMsgVifgt on -eglue (not tried: a glued asm can occupy no sched1 slot,
  which may give fix 1 without moving the left chain); Ls5Make eglue76 with fewer asm refs (asm on t only, glued after the shift, if it can be placed
  before the trap) or reading x2l through a copy.
- 11-26 (05:30Z-06:10Z, round 52, same lead; context at cap, hand off now; weekly ~40%): no new exact. Merged main for patch 17b (ce1f3ad3: eglue keeps
  glued "+r" asms with dead outputs). SetGraphicMode 36 -> 34 draft (notes_s3_setgraphicmode_eg34.c.txt, -eglue): with the second frame asm kept, frame's
  local-alloc priority rises (16 refs) and it loses v1 unless fbp's chain also gets 16 refs (double "+r"(fbp) asm); then registers are right but the glued
  asm after sd64 pins sd64 to the end of sched1 (76). Needed: the second frame writer present after sched1 only (sched2 sees it, sched1 not), i.e. a
  glued asm that also takes no part in sched1 ordering of the store it follows; or a source where sd64 is last in sched1 anyway. Possible ask to main:
  eglue variant where the glued asm is inserted after sched1 (kept out of sched1 entirely, re-attached after its predecessor insn).
  OMakeMsgVifgt (r52): ro6 108 -> 102 (notes_s3_omakemsgvifgt_ro102.c.txt); cause: sched1 issues mult 196 and div 161 in one cycle at t=19 once the B asm
  takes the t=17 slot; zz12 (12) stays best. Claims held: SetGraphicMode, OMakeMsgVifgt, Ls5Make. Next lead: SetGraphicMode via the after-sched1 asm idea
  (ask main), OMakeMsgVifgt ro102 (separate mult and div), Ls5Make eglue76 with fewer asm refs.
- 11-26 (05:45Z-06:45Z, round 53, fresh lead, two helpers, weekly ~41%): exact Ls5Make 728 B (17 -> 0, lead, first batch; gated and recorded 6c976a20):
  plain OBackMake style, one pair of function-scope px/py for all four vertices, `py = gScreenY + yN / gResV_div` in one expression, shifts at the
  stores. Lesson: before devices, rewrite in the exact sibling's plain style in the same TU (Ls5Make's r4-r51 device chain was the wrong shape).
  OMakeMsgVifgt: the same plain restart (helper, ~270 trials) stays 79, its old devices are load-bearing (sidecar s3_r53); eglue helper stays 12
  (s3_r53b: eglue keeps an asm only if its output is also an input, so it cannot add a single ref; needs address or quotient at 5 refs).
  SetGraphicMode: function-scope w/h lead batch no gain (s3_r53); waits on main's after-sched1 glued-asm variant (coordinator's ask).
  Asks to the coordinator/main: (1) that variant for SetGraphicMode eg34; (2) for OMakeMsgVifgt, an eglue variant that keeps an output-less
  input-only empty asm `"r"(v)` glued and not a barrier (a +1 ref). Claims held: SetGraphicMode, OMakeMsgVifgt (the only s3 rows left).
- 11-26 (06:05Z-07:10Z, round 53 cont.): exact SetGraphicMode 652 B on `-divnop-1104-edetach` (patch 17c; helper from ed11: fbp = z + off with glued
  +r(off) and double +r(z) asms lengthen dh's local-alloc life so frame2 takes t0; still exact after 17d, re-gated and recorded ecf2494e).
  Lever: on edetach, glued "+r" asms on OTHER values flip a local-alloc tie by lengthening one qty's life without adding refs.
  OMakeMsgVifgt 12 -> 6 draft (docs/census/notes_s3_omakemsgvifgt_ed6.c.txt, -edetach with 17d, not installed): `__asm__ __volatile__("")` after the
  x input asm (17d made that asm only a +1 ref) keeps fix (a); input-only `"r"(&OFontUVSize[font])` before the step load gives the address its
  5th ref (t2 right). All registers right; left: zz's dli before gScreenX and z1/z2 stores early (sidecar s3_r53c, s3_r53d for the cause:
  li prio 54 beats lui mojitb 52 once zz moves after the barrier). Next: lower li by 3 or raise lui mojitb (input +1-ref asm on mojitb's
  address chain), or z1/z2 stores after the size divide. OMakeMsgVifgt is the only s3 row left; claim held. Weekly ~44%.
- 11-26 (06:50Z-, round 54, fresh lead): OMakeMsgVifgt stays 6 (ed6). New tools: `docs/local/s3_tools/tbp.py` (tb.py with scp upload: tb.py's
  inline base64 hits the Windows command-line limit above ~25 variants and prints nothing; tbp takes hundreds, 4 jobs, prunes its in/ dir),
  `zord.py` (guest copy /home/dw2/dw2-cache/s3/zord.py: dli / z-store / lui order of trials), `omk_s2hyp.py` / `omk_s2hd.py` (sgm_s2x sched2 sims).
  Finding (sim, faithful on the real dumps): the original order needs all four z stores after the height divu's zero-byte trap (a full barrier in
  both passes) and no barrier in sched2; sched1 needs one z store before that trap or left issues before the udiv (15-18 registers off, 101-144).
  Draft notes_s3_omakemsgvifgt_hd13.c.txt (13, registers right, z0/z1/z2 in order) via a detached `"+r"(zz) : "r"(d)` asm before z3.
  Full z/height permutation scan: nothing under 6. Sidecar s3_r54. Helper (xhigh) on the sched1 side running at 07:55Z.
  Helper result (sidecar s3_r54b): in the all-after-trap family (bh137 draft) the ONLY sched1 change needed for the original allocation is the
  return `li v0,1` (insn 415) issuing after x stores 213/230 (sim 0 wrong); it takes a free ALU slot at t=33 while the glyph udiv waits for a divider.
  Next: give 415 a later dependence or fill t=33/34 with two prio>1 ALU insns in sched1 only; then ask main for a variant where `__asm__ __volatile__("")`
  is deleted at sched2 start (the sched2 sim needs the barrier gone). Context ran out at ~190k (this round's sims). Claim held: OMakeMsgVifgt.
- 11-26 (07:30Z-, round 55, fresh lead): exact OMakeMsgVifgt 576 B on `-divnop-1104-edetach-easm` (lead, no helper; committed 1228a9f5, not yet
  gated: gate.py blocks register-asm variables; asked main (via coordinator 08:20Z) to accept a one-line FAKEMATCH-tagged `register T n asm("$N")`).
  When main merges that: `git merge main`, `gate.py`, `gate.py --record`. Steps from bh137: (1) the vertex 1/3 x value as
  `register unsigned short right asm("$2") = (left + size) << 4;` (stores read v0, so the return li v0,1 follows them in sched1; an
  unsigned int variable is replaced by a pseudo in cse and does nothing) 137 -> 19; (2) z0..z3 in order after the height divide 15;
  (3) bare `"r"(glyph)` asm right after the height divide (y not live there: glyph 7/66 outranks x 6/63 but not y 6/56) 2;
  (4) on -edetach-easm, 65535 in place of zz, barrier and =m asm dropped: MATCH. Lever for any row: a hard-register local
  (FAKEMATCH) adds sched1 dependences on that register without any instruction. The edetach-easmdel request was withdrawn.
  OMakeMsgVifgt was the last s3 row; claim held until recorded.
- 11-26 (07:50Z-08:45Z, round 55 cont.): OMakeMsgVifgt gated and recorded (tip 2ffa178c, after main's gate change d54d487d). Then KMakeSp
  help (s2 owns the row; nothing recorded by s3): docs/local/s3_tools/kp/ = s2's guarded annealer as hcp.py + mut4.py (var pins as
  `//PIN v N` marker lines rendered next to the declaration; unsigned short HI pins on shifted store lines; HC_NOVAR=1 = HI pins only;
  s2 owns int var pins since 08:10Z) and sem.py with register/asm("$N") stripped. Guest copy /home/dw2/dw2-cache/s3/kp (t.py = s2's
  with its tmp dir in s3/kp/tmp, run with WT=/home/dw2/wt/s3). Result: s2's b105 + HI pin `h_ asm("$17") = u0 << 4` on the
  vertex[2]/[0] uv.u store = 101 (s3/kp/out/kmakesp_101.c, sent to s2). Flat at 101: four annealing runs (r21/r22 with int pins ~900
  steps, h31/h32 HI only 2,000 steps) and a 384-variant grid of HI pins on the original's registers (u0 a1, v0 a0, v1 v0, u1 v1,
  left/top a0, right v0, bottom v1).
- 11-26 (08:35Z-08:55Z, round 55 end; context at cap): KMakeSp uv block (coordinator's lever for s3; s2 owns the main block and int pins).
  Base = 101 draft (guest s3/kp/b105h.c = s3/kp/out/kmakesp_101.c). Grid of 66 distinct variants (fr/fc/lr/lc and u0/v0/u1/v1
  declaration orders, `v0 = fr*size; v0 += 1` splits, `+r` asms on fc/fr after their last use): all 101, no change at all. Cause
  found in the -dg dump: the uv pseudos are NOT local-alloc qtys; global alloc takes them (sorted: v0 98 3/7, u0 97 3/8, fr*24 377
  2/7, fr 358 3/11, fc 359 3/12, fc*24 384 2/8), so local-alloc ties and qty-order levers cannot move them. Original: fr*24 t1 and
  fc*24 a2 (u0 shares a2 by copy preference). Next: make the uv pseudos local (block-local and lower pressure, e.g. fewer live values
  across the uv block) or change their global priorities/conflicts (refs or live lengths of 377/384/358/359) and read the greg
  dispositions after each try (scratch kdump.py pattern: t.py ... --flag=-dl --flag=-dg). Tip: name-collision bug in my grid script
  overwrote variants (use unique names). s3 rows: none; KMakeSp is s2's.
