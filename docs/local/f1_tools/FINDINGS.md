# Write2048 trio (050_memcard, US): findings of the f1 thread (2026-11-27)

Result: Mc2ExtIcoMakeWrite2048, Mc2ExtGameMakeWrite2048 and Mc2ExtGameMakeWrite2_2048 are byte MATCH in plain C on the
sidecar profile (2.9-ee-990721 + 2.10-ee-001003-1), no devices.

## What the drafts had wrong

The score-13 drafts read the join (`lui v0; addiu v0,v0,2784; lw v0,16(v0)`, nop in the Mc2GetMcType slot, command address
in s0) as "a card pseudo with REG_EQUIV Mc2Data that got no hard register". That is not what happens:

- Forcing the card pseudo unallocated (diagnostic cc1, DW2_NOALLOC) gives score 20: reload loads the address with
  gen_reload, which goes through the movsi expander and splits it (lui v1 / addiu v1); reorg then hoists the lui into the
  switch delay slots.
- The original's pair is one unsplit `la v0,Mc2Data` (length 8, so reorg cannot hoist it; case 1 of the same function
  has the split form and its lui is hoisted). Before reload move_operand rejects a symbol source, so the insn was made
  after reload.
- It is made by jump2's cross-jump (jump.c find_cross_jump): when two tails differ in one insn and both insns carry a
  REG_EQUAL/REG_EQUIV note with the same constant, both sources are replaced by the constant so the tails merge. After
  reload `(set v0 (symbol_ref Mc2Data))` is valid and prints as `la`.

## The source shape

The result inline has one arm per case label (case 0: load; case 1: -11; case 2: load; case 3: -11; default: load), as
CalcMcSize's CalcResult already has. cse follows jumps into the single-use case-0 and case-2 labels, so in those arms
`&Mc2Data` becomes `&Mc2Data.command - 12` (a related value of the sync block's argument); that use keeps the command
address in s0 across both calls. The default label has two uses, so its `&Mc2Data` stays lo_sum on the shared HIGH (s4).
Three tails `base = ...; lw v0,16(base)`, two different base insns, all REG_EQUIV Mc2Data: cross-jump rewrites them to
`la v0,Mc2Data` and merges them. A merged `case 0: case 2: default:` arm (HandleResult, CardResult(card)) has nothing
to cross-jump, which is why every card/cmd draft stopped at 13.

Lesson: an unsplit `la` of a large symbol where the hard register set is not full is a cross-jump signature: look for
duplicated arms in the source, not for an unallocated pseudo. `lascan.py` lists every unsplit la in the built units.

## Tools here (diagnostic only)

- `u.py` (guest ~/dw2-cache/f1): US trial of one source: cpp -DDW2_REGION=1, cc1, as, tools/diff.py against SLUS_200.79.
- `gpatch.py`: adds DW2_NOALLOC="regno,..." to global.c; plain-990721 tree at guest ~/dw2-cache/f1/bp (cc1 in bp/gcc).
- `rtl.py DUMP FUNC`: one line per insn of an RTL dump. `lascan.py DIR...`: unsplit la in every unit's .s.
- `put.py`, `run.sh`, `show.sh`: copy variants to the guest and score or diff them.

# DW2 Europe hard cases: findings of the f1 thread (2026-11-27, 02:25Z-03:25Z)

All four are MATCH in rtry for JP, US and EU (source commits on matching-f1: 763d7f38, a9aa3811, 6d592279, a7d47cf3).

- **__8CGrayOutii (154_GrayOut).** sched1 already had `v0 = self` after the first store; sched2 moved it. With an int
  `bGrayStart` its store may alias the int member stores, so its store depends on them and they get priority 3 against the
  move's 2. Declaring `bGrayStart` with its own 4-byte type (an enum) puts it in another alias set: all are
  priority 2 and the lower LUID (the move) goes first. Read the sched2 dump's priority column before trying store orders.
- **KPutsStandard (044_kanji).** haifa ranks ready insns by priority, then INSN_REG_WEIGHT (minus one per REG_DEAD note),
  then LUID. The last statement's store also carries the base register's death (weight -2) and jumps the queue; whether an
  earlier store slips in first depends on the parity of the ALU insn count (US 11, EU 12 with the lui+ori base). One order
  works for both: locals `width, height, top` set after put_mode (keeps the li order), `kc.y = top` right after them, and
  `kc.offset_y = 0` as the last statement.
- **SetupObjects__8CScene00 (101_Scene00).** The spilled values are gcse PRE reaching registers. They are created in
  hash-bucket order, hash = sum of codes + regno + constants, bucket = hash mod (insn count / 2 | 1); reload hands out stack
  slots in pseudo-number order. `gcsepatch.py` adds DW2_GCSE_EXPR (forced table size), DW2_GCSE_REGSHIFT / DW2_GCSE_REGFROM
  (shift the regno term for pseudos from a number on) and DW2_GCSE_DIAG; `sosize.py` scans them against the original's
  slot use, `preexp.py` lists reaching regs with expression and bucket, `sotry.py` measures source variants. The scan said:
  table 853 or 855 (ours 851) and the second loop's pseudos 2 to 6 lower. Source: an index local before two `?:` array
  lookups (one pseudo fewer each, all regions) and six EU-only dead zero-initialisations (FAKEMATCH, +1 insn each at gcse).
- **StageClear (068_stgclear).** Register choice follows global-alloc priority (floor_log2(refs) * refs / live length) and
  first-fit over s0..s7, fp; stack slots follow pseudo numbers. From the original: step in s7 means its priority sits just
  below the first loop's constants, so the closing loop's skip flag is its own variable (skip2), not step; slots 16, 20, 24, 28
  = wait, seat, faded, volume means wait is declared first, and its `sw zero` in the delay slot means it is assigned last.
  One declaration list now serves all regions.

Tools added: `cc.py` (cpp + cc1/cc1plus with dumps), `u.py --region`, `slots.py` (slot -> pseudo), `socmp.py`, `sc.sh`.
Diagnostic tree with cc1plus: guest ~/dw2-cache/f1/bd (divs-1104 + gcsepatch.py).

# TITLE_Init (081_title, EU): parked at score 2 (f1, 2026-11-27 03:05Z-03:50Z)

Not matched. What was established (all with the stock 2.9-ee-990721 cc1 and dumps; base = matching-s6 a0386e11):

- The original's `lui a1,0x3b` at +0x2b0 is an ordinary insn that sets a block-local pseudo (allocated a1 by its tie
  with the lo_sum), not a reload insn: order_regs_for_reload marks a register that is live after the insn as a bad spill
  register, so a reload for `a1 = lo_sum(X, sym)` can never pick a1 (a draft with the lo_sum kept in the loop reloads
  the HIGH into a0 instead and scores 17). So at local-alloc time the tile block holds `rH = high(TitleBgTexInfo)` or a
  copy of it, then `rL = lo_sum(rH, sym)`, and haifa issues rH with `a0 = fade + 16` in the same cycle.
- In our RTL gcse PRE hoists `high(TitleBgTexInfo)` to the loop preheader (reaching reg, no hard register, REG_EQUIV),
  loop.c then substitutes the single-use copy into the lo_sum and hoists the lo_sum as well (run 1: threshold 44 after
  six moves, 44 * life 4 = 176 >= 165 insns; with more insns run 2 moves it anyway, 56 * 6 >= 141). Reload turns the
  argument copy `a1 = r230` into one unsplit `la`.
- Things that keep the lo_sum in the loop but do not match: a `col` pointer local (life 3, removes the insn whose slot
  the order needs: score 2), +14 loop insns from dead sets (run 2 still hoists: 2), the address in a twice-set local
  (not a movable in either run; split lui/addiu appear, but the HIGH is still the PRE register, so it is a reload into a0: 17).
- So the open question is narrow: why is the HIGH of the tile call's address a real in-block insn in the EU original,
  i.e. why did PRE not replace it. `-fno-gcse` is far off (228), so gcse runs. Not explained.

# set_motion_effect (021_frame, EU/FR/DE): MATCH (f2, 2026-11-27 05:35Z-06:35Z)

Source commit on matching-f2 (source only, row owned by s7). rtry: JP, US, EU, FR, DE MATCH.

- **The lwc1 cur / lhu motion order at 0x168 is not a sched1 choice to fight.** lcm.c here is the block-based Muchnick
  LCM with latein == delayin: a block that holds the earliest read of an expression keeps its own read AND gets a second
  load inserted at its end (before the jump) for the later redundant reads. Insertions go in expression-index order.
  The original's order (HImode f->motion load, then f->current) is that insertion order, so f->current must also be a
  PRE insertion in the first block. A read is only in gcse's table when its destination is a pseudo: `fptosi(f->current)`
  loads straight into $f12 (a simple MEM costs 2, not more, so expand_call makes no pseudo) and is invisible to PRE.
  Source: keep `cur = f->current` and its uses in the 110 and 103 arms, and read the 105 arm as
  `fptosi(cur105 = f->current)`. gcse deletes the 105 read and inserts `r = M[f]` after the motion load; cse2 turns that
  into `r = cur`, makes r the class head (its last use is later than cur's) and rewrites cur's uses to r; combine then
  merges `cur = M[f]` into the copy, which sits at the inserted position.
- **Sound block registers (entry s0, target s1, ch s3) and f in s2.** Global alloc is by priority
  (floor_log2(refs) * refs / live length), first fit from s0. voice, a, se and entry all sit in s0 in the original, the
  two frame targets in s1. A target variable that only lives over its own five insns has the top priority and takes s0.
  It takes s1 only if it conflicts with voice (priority 24705) and ranks below it but above f (5314). One variable
  `frame` for both targets plus a zero-byte `__asm__("" : : "r"(frame))` after `f->voice = voice` (FAKEMATCH) does that.
  The natural source that keeps the target live across the voice switch is not known.
- Tools: `sme.sh` (EU score of variants), `smed.sh` (same with gcse/lreg/greg/sched dumps kept), `ga.py DIR` (global
  alloc order with hard reg, refs, live length, priority and first set of every pseudo). Read `ga.py` before trying
  variable-role permutations: 176 blind permutations found nothing, the priority table gave the answer in one step.

# DE/FR hard cases (f2, 2026-11-27 06:35Z-09:10Z)

All rtry MATCH in JP, US, EU, FR, DE unless noted; source-only commits on matching-f2, plain C.

- **stgclear0_init (068, DE), 61c73858.** Germany's nine-argument g_make_moji_vifgt2 call adds 16 bytes of outgoing
  arguments, so the xy array is at sp+16 instead of sp+0. A caller array passed to an inline helper is then a pseudo
  `r = fp+16` (in the other regions it is a plain copy of sp), gcse and loop.c hoist it, and it is spilled. The original
  has `addiu aN,sp,16` at every use: the helpers (MakePanel, and a MakeStar for the star loop body) own their
  `int xy[4]`. An inlined function's frame is one stack temporary whose address integrate.c substitutes into each use,
  and the two helpers reuse the same slot. Lesson: when a region grows the outgoing-argument area, look for helper
  locals instead of caller arrays passed down.
- **set_butaijyoho (060, DE), f4fb5d24.** The two out-of-line `b X; li v0,1` stubs are loop.c moving a loop's exit
  block (find_and_verify_loops) behind the nearest BARRIER at the loop depth of the jump target. That needs (1) a
  bottom-tested differ() whose only jump out of the loop is the early return, and (2) the call site at loop depth 0:
  a `do { } while (0)` macro around it counts as a loop and blocks the move. Also a real code difference: the two
  German titles skip the rank word as well as the space.
- **set_pc_pos (054, FR), 0462612e.** France's CselBuff members sit above 0x7fff, so their addresses are
  `base + 0x8000` in another register and cse can no longer prove that the base[] stores do not alias the radius
  store. The source order shows through: radius is stored first and read back after base[0] and base[1]. One block order
  now serves all regions (found with climb_pp.py, adjacent moves, two rounds).
- **pad_charsel (054, FR), 97eb0ba4.** The confirm test is written out in both arms (no shared `confirm:` label);
  cross-jump merges the copies where the tails are equal, which they are not in France (timer store base).
- **set_charsel (054, FR): MATCH.** Besides the text and layout constants, two source facts that only France
  shows. (1) `b->target = (d = b->previous - target, f = b->timer, get_target(d, f, target));`: a right-hand side that
  is not a bare call makes expand_assignment form the store address (`b + 0x8000`) before the operands, cse turns it
  into a copy of the slot/count address register, and the previous and timer loads then go through the copy. With
  `x = call()` the call is expanded first and the address is recomputed after the branches. (2) The first placement
  loop reads `(float)csel_buff->count` inside the loop expression (loop.c hoists it together with the loop's
  address), the second one uses the local `cnt`.
- **draw_charsel (054, FR): MATCH with a France-only FAKEMATCH.** On top of Japan's `never` device: a
  `do { } while (0)` around everything up to the mode text (puts csel_buff in v1) and a `frame = frame`
  self-assignment before kiri_move (the a1 extension then follows `a3 = 0`). In sched1 the tie between the extension
  and `a3 = 0` is decided by INSN_REG_WEIGHT (the extension has a REG_DEAD, so it normally wins), not by LUID. Found by
  the permuter in seconds once it started from the wrapped draft; from the plain draft it found nothing in 15 minutes,
  so restart the permuter from each better base. The natural source is not known.
- Tools: `rs.sh REGION SYM ADDR UNITDIR name...` (any region, FULL=1 diff, DUMP=1 dumps), `u.py` knows fr and de,
  `climb_pp.py` (statement-order climb for one block).
