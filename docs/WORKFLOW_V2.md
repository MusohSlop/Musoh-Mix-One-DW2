# DW2 workflow v2 (2026-11-19)

This is the working sheet for every DW2 session (main, s2-s5). It applies the HW:DE workflow v2 to the PS2
target. Read this, `AGENTS.md` and your handoff note (`docs/local/handoff_<session>.md`) at the start of a
session; open other docs or disassembly only for the function in hand. Where an older note disagrees, this
page wins; `AGENTS.md` still holds the project's standing rules.

## Decisions in force (Daniel, 2026-11-19)

1. Setup round done; five sessions: main plus s2-s5.
2. main refreshes `status/ledger.json` and `status/progress.json` after each full proof (the ledger is no
   longer frozen); matching sessions never edit `status/`.
3. A new match may use only a compile profile (compiler, assembler, `-G`, language, `--flag`s) that an exact
   unit in the same TU already uses on main. No new `--flag=-fno-...`. Mixed TUs stay as they are and get
   audited in the closing round. `gate.py` enforces it. Re-profiling an already exact unit is allowed
   when it stays MATCH and that makes its TU uniform (Daniel, 11-19 10:46Z): land the sibling's
   re-profile first (through the gate), then the new match uses that profile.
4. The tool lane (s2) may build and pin a new opt-in patched cc1 (short-loop patch 06), regression-tested on
   every exact function in the affected TUs. No maspsx-style `.s` rewrite step for now.
5. Separate sessions replace subagent lanes. helpers per session follow guest capacity under decision 9 (keep the 1-minute load under the vCPU count; today s2 two, s5 three, s3 and s4 one)
   (Daniel, 11-19 15:45Z; s5's second under decision 9): tie-break and climb analysis on the session's own claimed rows, permuters at
   `-j1`, no installs (the session reviews and gates every result).
6. No ChatGPT/Codex slots.
7. Unchanged from 11-18: any change that yields a whole-function byte MATCH is allowed (volatile, unused
   locals, dead code, prototype or type changes in your unit) when tagged `FAKEMATCH:` with what the original
   does. Inline asm, `.word`/byte emission, copied bytes and guessed bindings stay banned. Shared-header
   changes go through main.
8. Local commits only. Nothing is pushed. No Drive uploads.
9. Standing approval (Daniel, 11-19 16:53Z, in main's thread): "take the recommended option on compiler
   patches, profile changes, shared header or macro changes, and helpers, as long as every existing match
   stays exact and the change is re-proved." Main and the lanes apply it themselves (full proof for header
   and tool changes; helpers within guest capacity). Ask Daniel only when there is no clear recommendation,
   when a choice changes the goal, or when a step cannot be undone (pushes, deletions, anything off this PC).

## Layout

| Thing | Where |
| --- | --- |
| Root checkout (main session, branch `main`) | `F:\Claude Decomps\DW2\decomp` |
| Session worktrees (branch `matching-sN`) | `F:\Claude Decomps\DW2\worktrees\sN` |
| Shared ledger (claims, gates, tips, merges, scoreboard, proof base) | `decomp\.git\dw2-ledger\` |
| Ranked queue | `docs/census/queue_MMDD.tsv` (rebuilt by main with `docs/wf/queue.py`) |
| Guest VM (12 vCPU, 16 GB) | `local-runtime\Start-Dw2BuildGuest.ps1`; SSH 127.0.0.1:22647 |
| Guest proof checkout with runtime | `/home/dw2/dw2-cache/full158/checkout` (do not edit) |
| Your guest checkout | `/home/dw2/wt/<session>` (`docs/wf/vm.py setup` / `sync`) |
| Your guest scratch | `/home/dw2/dw2-cache/<session>/` |

All `docs/wf/*.py` run with the Windows Python from your checkout: `python -B docs/wf/<tool>.py`.

## The loop for a session

1. **Get functions.** `python -B docs/wf/claim.py next --lane LANE --n 3` hands out the top free rows of your
   lane and claims them in the same call. `--dry` only lists. `--parks` also lists parks idle for 2 hours or
   more (read the note; take them with `claim.py take`). For one you picked yourself:
   `claim.py take SYMBOL --note "..."`; it is refused while another session's claim is live.
   `claim.py who SYMBOL` shows the owner. Claims go stale after 3 hours with no event: `claim.py renew`.
2. **Read the sidecar history first.** Every `.unit.json` keeps the trial history. Do not repeat a recorded
   hypothesis. Then compile trials in your guest scratch folder (pattern:
   `local-runtime/lane-kanji-register-packet.py`; `tools/diff.py` scores, `tools/check.py --relocate` decides).
3. **Caps.** Score 10 or less: 20 minutes. Score 11-50: 30 minutes. Larger: 45 minutes, unless the score is
   still falling fast. When the cap runs out: write one short history key in the sidecar, install the source
   only if the full object scores lower, then `claim.py park ADDR --note "what is left"` and move on. A
   fresh far draft rewritten plainly from the listing often beats polishing an old one.
4. **Three times makes a rule.** When a lever closes three functions, tell main in your round report (or
   sooner): main turns it into a sweep script or climber transform over every remaining unit.
5. **Install a MATCH.** Write the source and sidecar on Windows (`"state": "exact"`, drop `"score"`, keep the
   right `"tier"`, add one short key naming the decisive change, tag any device `FAKEMATCH:`). Commit on your
   branch. Then `python -B docs/wf/gate.py`. Only on `GATE OK` run `python -B docs/wf/gate.py --record`.
   main merges recorded tips; never merge into main yourself.
6. **Fresh starts.** Update `docs/local/handoff_<session>.md` (lane, claims in hand, what you tried, levers
   that worked) every round and restart from it every round or two. The ledger carries the state.

## What the gate checks

`docs/wf/gate.py` proves the committed HEAD in your guest checkout with `docs/local/local_verify.py`
against the proof base, and blocks on: uncommitted changes; matching sessions touching anything outside
`src/`, `docs/census/notes_*` and `docs/local/handoff_<session>.md`; added inline asm or byte emission; an added
`volatile` without a `FAKEMATCH:` tag on its line or in the comment block directly above; a newly exact
function you have not claimed or that main already has; a profile no exact same-TU unit uses; and any
regression, invalid result or non-MATCH among the newly exact functions. A header change needs a full proof:
the gate says so, and main runs it.

## Lanes (queue of 11-19: 253 functions, 320,340 B)

| Lane | Rows | Bytes | Who | What |
| --- | ---: | ---: | --- | --- |
| `tool` | 7 | 2,884 | s2 | short-loop patch 06 (`InitDispList`, `InitDispData`, `init_event_motion`, `InitSelectCharaModels`); tail-call condition probe (`kpmDispSetTags`, `kpmDispCreate`); `InitFaceAnim` NOP |
| `near` | 48 | 32,676 | s2 after tool work, s5 later | score 10 or less; compiler-dump tie-breaks (`status/nearmiss_analysis.md`), climber, permuter |
| `donor` | 43 | 68,668 | s5 | 3+ exact siblings of the same name family in the TU (`scenario_*`, `GDISP_*`, `OptionOp*` ...): copy the closest exact sibling, rewrite where the listings differ |
| `mid` | 55 | 50,216 | s3 | score 11-50, fresh rows first |
| `far` | 60 | 63,340 | s4 | score 51-200, most bytes per point first |
| `deep` | 36 | 73,944 | s4 after far, s3 after mid | score over 200 |
| `giant` | 4 | 28,612 | anyone | only when every lane runs under about 1 KB/h |

Giant notes (s4, 11-19, two xhigh rounds without a bank): `Bri_main` and `Bri_init` carry 990721-divnop, which
no exact `060_briefing` unit uses, so a match must come under the sibling profile (990721, no divnop).
`ChaseOfView`'s last blocker is the MOVE_REAR frame-address pseudo held in s0 across `sceVu0ScaleVector`
(6 sites) where the original rematerializes it; exact `MoveRearOfTarget` keeps it in s0 too, so the cause is
the surrounding source shape, not the compiler.

A session under 2 KB/h for a full round moves to the best-yield lane on the scoreboard. When your lane
has no free rows, run `claim.py next --lane any --n 3` (all lanes in order) and `--parks` for parks idle 2 h+
(read the note, bring a new lever); never sit idle and never take a live claim.

Profile-blocked rows: a recorded score that needs a profile no exact same-TU unit uses is not a real
distance. `docs/wf/rescore.py` rescores those rows under the allowed profiles (`docs/census/rescore_*.tsv`);
use that score. Guest CPU is shared: one compile stream per session and permuters at `-j2` at most.

## main's merge cycle (every 30-45 minutes)

In the root checkout on `main`: `python -B docs/wf/merge_all.py`. It merges each session's newest recorded
tip one at a time, re-proves main in `/home/dw2/wt/main`, rolls back any tip whose proof fails, and writes a
scoreboard line (functions, bytes, % of 1,183,728, KB/h per session). After shared-header or tool changes,
and at least once a day, main runs the full proof in the guest (`rebuild_sdk_assisted.py`, then
`verify_all.py --status DIR`), copies the new `status/ledger.json` and `status/progress.json` in, commits
them, records that commit with `merge_all.py --set-base COMMIT`, and rebuilds the queue.

Every report carries the status line from `python -B docs/wf/status.py`, for example:
`3,451/3,704 functions (93.2%) | 863,388/1,183,728 B (72.94%) | plain C 56.77% | 253 left`.

## Levers that matched before (try these before inventing new ones)

Workflow v2 round 1 (11-19, each closed or narrowed rows in two or more lanes):
- Function-scope shared temporaries, now 6+ wins: declare the value once at function scope and reuse it
  (also a float reused as an argument, e.g. the fmodf argument reused for the distance, gives the right FPR).
- Move the stores of a freshly computed value to right after its definition, ahead of unrelated store runs
  (the climber only permutes within a run, so this is a hand move).
- When a constant or address in a packed value lands one register off, put the pointer/address statement
  ahead of the value computation (`_EventMeteorAnim`).
- One flag assignment after a block instead of one per arm reproduces the original's duplicated stores
  (reorg fills the delay slot from the target) and lowers the flag's global-alloc priority (`GameLoop`).
  `--flag=-dg --flag=-dl` dumps (trial only) show pseudo priorities.
- Read through `(base + i)->field` instead of a local pointer in a snapshot loop (`army_data_calc`).
- One load into X then `addu Y,giv,X; move X,Y; addiu Y,Y,k`: the original formed the same address twice and
  reload_cse_regs merged the second sum into a move. Compute it twice through a helper that advances the
  register holding the first sum (`address += which*size`) before the second is formed (3 wins: the
  `Update__9CHorseObj` / `CHumanObj` / `CBaseModelObj` trio; `result_refrection` is the same class).
- Separate goto tests for bit checks stop fold_truthop merging them into one mask (`calc_block_cnt`).
- An explicit `else flag = base;` in a nested if lets reorg fill the delay slot from the fallthrough; fields
  read relative to an earlier constant pointer restore cse's related-value base folding (s5).
- Rotated loop exit: when the original's loop exit sits outside the block window ours rotates, move the `break`
  (or exit test) out of that window so loop.c keeps the original rotation (s4).
- Reaching-register copies: read the global again at the use instead of reusing a local copy; the second read
  becomes the copy the original keeps (s4; BowAiming's read-twice is the same lever).
- A missing co-issue partner in the original usually means a scheduling barrier or a zero-byte no-op move
  (a same-register extendsidi2): look for that before re-ordering statements (s2). An empty
  `do { } while (0)` loop note acts as such a barrier (tag FAKEMATCH; KPutsR2L/KPutsClearL2L).
- Climbs: 400-600 s per run pays off on far rows (OptionAnimeCommandTSMove 97 -> 43); 60 s runs only suit near rows.
- Counter reuse: when a later loop reuses an outer counter, gcse PRE can hoist `i+1` above an inner loop and
  loop.c then never records `i` as a biv, so `i*K` stays unreduced while LICM still hoists invariants. When the
  original keeps a multiply in the loop but hoists constants, reuse or swap counters between loops
  (`InpYNPutFadeOut`: the later quad loop on `j`).
- Inlined division: an inlined helper doing `x / g` folds one divide trap away in gcc 2.9; write the body out
  at the call site (`GDISP_DrawPlayer` 298 -> 2; same cause as `OCommandMsgSetPos`).
- Table indexing stops loop.c hoisting a `lo_sum` out of the loop (`CRYSTAL_MakeCubePacket` 303 -> 206).
- This cc1's fold() calls Cygnus reduce_expression_tree_depth, which rebalances `+` chains: assignment
  subexpressions (`t = a + b; t += c;`) are the plain-C way to keep the original's tree (s4).
- A hoisted, spilled constant is rematerialized at each use, and the register its reload lands in shifts
  reload's spill set for the rest of the block: put one dependent read first as its own statement
  (`level*10+150` before the `hp*30` sum, `set_to_unit_group`). An `int` quotient with `rest -= (short)q`
  keeps the raw quotient where a `short` local sign-extends in place.
- Counter priority: update_equiv_regs doubles a pseudo's live length at each REG_EQUAL constant set until a
  non-constant set, so `if (x != key) { key = x; n = 0; } else n++;` halves the counter's global-alloc priority
  against `n++; if (...) n = 0;` and moves it out of a callee-saved register (`CLightModelObj::AddChunk`).
- decomp-permuter cannot parse C++ (`extern "C"`): C++ rows need hand work, blk.py or stm.py.
- The last use of a value (REG_DEAD) sets sched1 order and local-alloc priority; separate statements also hide
  pairs from reduce_expression_tree_depth (`ExecEvFireSmokeShipOne`).
- Steer gcse by reading a field through `*(p = &f->x)`, directly, or via a cached local per test arm
  (`set_motion_effect`).
- An insn with no in-block dependencies fills the earliest sched2 ALU slot: give that slot to the statement the
  original puts there by placing it at the head of the block (`SetULine`).
- A function-level pointer still live after a loop makes cse2 build the loop bound from it (`draw_minimap`).
- Global-alloc priority is floor_log2(refs)*refs/live: reading a value earlier lengthens its life and flips the
  allocation order (`SetULine`, `check_near_group_detour`).
- Loop-invariant order: a dead store of a constant reorders the hoist slots, and dead stores that enlarge a
  loop let a borderline constant hoist in loop.c's second pass after IV setup (`CModelObj::AddChunk`,
  `GDISP_DrawPlayer`). Dead stores are a device: tag FAKEMATCH. No help on scheduling or allocation ties.
- Alias-set retyping (3 wins: `AddChunkNormalPacket`, `CScene10::Init`, `CScene04::Init`): a one-word wrapper
  struct (`struct XData { XHeader *data; };`) declared as a `union` gets alias set 0, so loads depend on int stores
  as in the original; an int member stored next to int loads retyped as a local enum gets its own alias set and
  drops a false dependency (fixes sched2 ties). Try both on every C++ scene/object row.
- Split a two-set variable (`x = load; x -= 12;`) into single sets (`raw = load; x = raw - 12;`) when sched1
  issues its load too late: plain C, no device (`LoadClut0`). Empirical; sched1 here is haifa, the cause is
  not established.
- Guarded do/while (`i = 0; if (n != 0) do { ... } while (++i < n);`) keeps combine from merging `i = 0` into
  the copied exit test of a for loop (`CalcPolyCamera`).
- `x = 0` gets REG_EQUAL and update_equiv_regs doubles its live length for global-alloc priority; an init that
  only combine folds (`(u32)(u8)row >> 8`) gets none. Use it to diagnose "priority one notch off" swaps.
- Parallel helpers: use per-call temp files in trial drivers; a shared temp file races (s4, s3's t.py).
- Rows on a disallowed `-fno-strength-reduce` profile: loop.c keeps a constant multiplier in a register only when the
  loop body exceeds about 66 insns; extra `item++; continue;` arms (crossjump removes them later) push the loop
  past it, so `mult i, reg` is no longer a giv and nothing is reduced, under the allowed profile
  (`OptionSetAnimeCommandFade`). Splitting `if (a || b) return 0;` into two early returns fixes a REG_EQUAL swap.
- Local-alloc simulator (s3, `docs/local/s3_tools/lalloc_sim.py` and `lalloc_reord.py`, see `lalloc_README.txt`):
  re-runs GCC 2.95 local-alloc for one block of a `-dl` dump, printing each qty's priority and hard register;
  `lalloc_reord.py` moves insn A before B to find the sched1 order that gives the original's allocation; then
  find the source change that makes sched1 issue that order (tied priorities issue in source order). Closed
  `OBackMake`. Use it on any block-local register swap before trying statement orders blind.
  s5's fixed version `docs/local/s5_tools/ls2.py` models DImode qtys, s-register assignment, call crossing,
  hard-register lifetimes and copy suggestions (it reproduces `kpmDispCreate`); `srch.py` anneals over legal
  sched1 orders. Prefer ls2.py.
- PRE drops a global reload across stores to a different symbol; assigning a pointer twice (per-entry address in
  the loop, then the global) hides the store base and keeps the reload (s4).
- Dual-issue filler order: named function-scope constants (`int last = 15;`) declared before a countdown counter
  take the free call-delay slots so the counter init pairs as in the original (s4).
- Consecutive loops: reuse one counter `i`, otherwise PRE hoists the `i+1` latches (s4; see counter reuse above).
- Every `-fno-*` crutch row so far has matched or narrowed on its allowed TU profile once rewritten
  (DMES_InitFont, MKNJ_InitTex, AddPlanePacket, InitFeedBack, OptionSetAnimeCommandFade): never keep a crutch.
- Short-loop padding count (`InitDispList`, `InitDispData`, under 990721-shortloop): the reconstructed pad pass runs
  after regmove and before sched1, so an insn that survives cse/gcse/flow1/combine/regmove counts toward the
  six even if later passes delete it. A loop-copy transient (`for (...; entry = e + 1) { e = entry; e->... }`,
  with dead `e = 0;` before and after the loop) adds one counted insn and the original's NOP count. FAKEMATCH.
  Re-check every row parked for "short-loop NOP count" (init_event_motion, InitSelectCharaModels, InitFaceAnim).
- Zero-byte sched2 filler (`draw_charsel`): pass a value as `long` through a local prototype (FAKEMATCH) so a
  same-register extendsidi2 survives; it prints nothing but takes a sched2 slot. Keep combine from folding it by
  keeping the value live past it (`int never = v != 0;` used later, e.g. `10 + (never & 2)` in a following call's
  argument; combine folds that to 0). Try it on any row whose original lacks a co-issue partner.
- cse path-following merges values across a join the original kept apart: `nb = 0;` placed close before the
  label (not at the function top: cse2's extended block must reach it), a never-taken `goto L`, and
  `L: if (nb) return;` at the join. The label's real use makes cse1 start a fresh block, the boundary survives gcse
  PRE, then cse2 folds `nb == 0` and jump deletes the test: no trace. gcse cprop never folds it (FAKEMATCH, whole
  MATCH only; `get_next_field`). With `nb = 0` too far away a daddu/bne stays in the output. Second form (`CheckInFobj`): label at the join, and `do { nb = 0; } while (0); if (nb) goto L;`
  inside the preceding branch body; the loop notes stop cse1 folding `nb`, cse2 folds the goto later.
- sched1-only barrier (`g_SetEventSpecial`): `{ int never = v != 0; if (never & 2) x.field = 0; }` (the dead arm must
  hold a store). combine folds the test but leaves a jump around the dead store, which ends the block in sched1;
  jump2 deletes jump and store after reload, so sched2 sees one block and no code remains (FAKEMATCH). For rows
  whose sched1 order is wrong but sched2 is fine. Caveat (s5): the jump-around is also a local-alloc block
  boundary, so values live across it become global pseudos; it only works when those values are already global
  (on init_stage_fog and KPutsStandard it fixes the order but breaks the registers).
- Zero-byte filler from combine's block-head USE (`g_SetEventName`): `never = length & 1; memcpy(buf, text, length +
  ((never << 1) & 1));` combine folds the zero and deletes the setter, and distribute_notes leaves `(use never)` at
  the block head, which takes a sched2 slot and prints nothing. `never` needs a real life in another block where its
  natural hard reg is call-clobbered and free, or regclass gives it a stack slot. Works in any block (FAKEMATCH).
- Plain-C alternative for cse merges (`WriteFrameBuffer` 206 -> 86): build an address in an integer reassigned
  step by step (`unsigned a = ctx * sizeof(T); a += (unsigned)this; a += 16; T *p = (T *)a;`) instead of one
  expression; the reassignment makes cse1 drop the product's class entry but keep the constants, so the multiply is
  redone as in the original. No device.
- Negative constant offsets through a cast or macro can reach our 64-bit-host cc1 as unsigned (0xFFFFFFB8), and MIPS
  LEGITIMIZE_ADDRESS splits them into a hi/lo anchor (`addiu a3,t3,-30336; ld 32728(a3)`). Write the subtraction
  directly (`*(s64 *)((char *)p - 0x48)`) to get the original's `ld a0,-72(t0)`. Look for +-0x7fxx anchors where the
  original has small negative offsets (`Bri_main`).
- Block-move climb: s5's `/home/dw2/dw2-cache/s5/blk.py` (now also the central climber, auto3) first moves
  every user of a fresh value right after its definition, then random 1-3 line block moves.
- In sched2 only alias sets separate a load from a later store: a unit carrying `-fno-strict-aliasing` may
  match under the TU default profile with a FAKEMATCH union on the one aliased field (`CheckAttack`).
- The SDK `SCE_GS_SET_*` macro form beats a typed helper for OR-constant grouping.
- Parameter copies into locals can fix callee-saved register order (`general_object_clip2`).
- 990721's sibcall pass refuses a tail call whenever the frame has a stack slot: a function that must end in
  `j callee` keeps its locals in registers (scalars, not a local struct) (`kpmDispSetTags` 218 -> 104).
- Goto loops help some loops and hurt others (goto loses loop notes): try both, keep the better.
- Once a row is under about 25, the central permuter queue (`docs/wf/permq.py`) takes it when the guest
  has spare cores; do not start your own permuters above `-j2`.

Round 4 (carry widely):
- Declare a temporary once at function scope when the same calculation appears twice (4 of lane V1's 5).
- Write the loop as a goto loop instead of while/for to change register priority (`sceSifExecRequest`).

Rounds 1-3:
- u8/char stores are alias set 0 and block later loads: put a field load before the next byte store. A read
  through a union, char or bitfield pins stores after loads.
- Reusing one function-scope variable across two arms makes it a global pseudo; an in-place `x |= y;`
  removes a temporary that stole an argument register.
- `T *p = &global;` at the top of a loop body changes loop.c hoisting; a typed struct-field view of a big
  global keeps `%lo(sym)` in the base.
- Down-counting loops written up-counting let loop reversal emit the original counter order.
- Caller-side guard plus an inline setter taking the stored values as arguments sinks constant loads.
- A repeated store of the same pointer keeps it alive; gcc deletes the duplicate store.
- `ret = cond ? 1 : 0; ret = ret && a && f()` forms recover movn sequences.
- Implicit `this` instead of a local copy; an enum type for a flag field (separate alias set).
- Write a divide or constant at the call site, not inside an inline helper (integrate.c folds constants).
- `nop; nop; div.s` can be native `/` under `2.9-ee-990721-divnop` when a same-TU exact unit uses it.
- In sched1 the last statement of a store block issues first: put the field the original stores first last.
- Spill-slot order follows gcse PRE hash-bucket order: change declaration order or reuse a sibling's body.
- Advance a cursor in its own statement (`p += 4;`); `for (i = K; ...)` from a constant start recreates
  `base + const` cursors.
- Statement-order climber: `python3 /home/dw2/dw2-cache/shared/hc3.py UNIT "FUNC(" SECONDS SEED - TAG`
  (cap 10 minutes, nice it); permuter: `tools/permute.sh` with `-j1`, 10 minutes. Read winners by eye.

## Toolchain facts (from `status/shortloop_study.md`, `status/toolchain_b.md`)

- R5900 short-loop erratum: loops of 6 or fewer instructions with one back branch get NOP padding.
  The binary shows three toolchain signatures by TU: A (990721 cc1 + as991111a padding, reproducible),
  B (cc1 pads before scheduling: `009 010 011 017 024 025 041 049 055 056`) and S (assembler branch swap:
  `004 021 028 029 048 098`). `990721-shortloop`/`-recount` and `991111-01-swap` reconstruct B and S
  partly.
- Tail calls (`j callee` with the stack pop in the delay slot) are emitted by the 990721 profile: 53 exact
  functions end that way. A function that should end in a tail call and does not has a source-shape cause.
