# Near-miss analysis (wave 6, NM1)

Scope: the 44 nonmatching units with diff score <= 5 (scratchpad `near5.txt`). Method: compile with
`--flag=-da` (all RTL dumps), `--flag=-dp` (insn UIDs in the .s) and `--flag=-dS --flag=-dR
--flag=-fsched-verbose-6` (sched1/sched2 dependency tables with priorities, ready lists per cycle).
Then read the decision code in `toolchain-src/gs-src-2.9-ee-990721/gcc` (haifa-sched.c, local-alloc.c,
global.c, alias.c, c-common.c, toplev.c) to find the exact tie-break.

Dropped by root (already exact on main): battle_algo_unit_renkei, set_damage0, sceDevVif0PutErr,
sceDevVif1PutErr, sceCdInit, _sceRpcGetPacket, _motionComp0.

## Result

| address | symbol | unit | profile | tier |
|---|---|---|---|---|
| 0x23c020 | check_circle_line | src/game_c/028_attack/check_circle_line | 990721-divnop + 991111a | exact-macro |

Also confirmed independently, before root's note arrived: sceDevVif0PutErr and sceDevVif1PutErr match with
`u_int` return (`err` computed, stored, returned). This is the same form LE put on main.

The profile matrix (divnop / 991111-01-swap / both) changes no other unit on the list. Every score stays the same.

## How the compiler decides each class (the useful part)

### 1. Order of passes (toplev.c, 990721)
`... cse2 -> flow -> combine -> regmove -> sched1 -> lreg (local-alloc) -> greg (global/reload) -> flow2 -> sched2
-> jump2 (cross-jumping, JUMP_CROSS_JUMP) -> dbr`. **sched2 runs before cross-jumping.** If the original has
identical stores duplicated in two arms, each arm is scheduled on its own. jump2 then merges the common tail
into the join block. So an original that looks like "the store stays before a later load at a join label" can
come from per-arm stores (see SetUpDownMobj).

### 2. haifa rank_for_schedule (sched1 and sched2)
Ready-list order, in this sequence:
1. INSN_PRIORITY: the critical path to the block end, where each edge costs the insn's latency (load or store 2,
   ALU 1, call 1). The block's jump depends on everything live-out with cost 1, so insns whose value is used
   only in later blocks get priority 2 (cost + jump).
2. **sched1 only (before reload):** INSN_REG_WEIGHT = (#SET/CLOBBER in the pattern, *including a store to memory*)
   minus (#REG_DEAD + #REG_UNUSED notes, hard regs included). The lower weight wins. Results:
   - an argument move `aN = pseudo` whose pseudo dies there has weight 0 and beats a store whose value is
     still live (weight +1);
   - a store whose constant pseudo dies there (last use of a cse-shared constant) beats the other stores of that
     constant.
3. Class against the last scheduled insn (data-dependent with latency > 1 loses).
4. More forward dependents wins. Anti-dependences count: a load followed by an aliasing store has one more.
5. INSN_LUID: the position in the insn stream. **For sched2 this is the sched1 output order.** Many sched2 ties
   are therefore decided by a sched1 weight decision.

Two issue slots per cycle (EE). Insns picked in the same cycle are printed in pick order.

### 3. local-alloc ties (local-alloc.c block_alloc/combine_regs)
For `r0 = op(r1, r2)`, local-alloc tries operand 1, then operand 2.
- If operand 1 is a **hard register** that dies there (a parameter combined into the insn), the output gets
  that hard register as a `qty_phys_sugg` suggestion. That gives it a quantity, so no tie with operand 2 is
  tried.
- If operand 1 is a local pseudo that dies there, the output is tied to it.
- A local is never tied to a global (reg_qty -1). A local whose suggestion is free goes in the first pass
  (suggested regs first), before the quantities sorted by priority:
  `floor_log2(refs)*refs*size/(death-birth)`.

So a result can land in v0 only if it has no hard-reg suggestion from a dying parameter, or if it gets a copy
suggestion v0 because the value is returned (PutErr).

### 4. Type-based alias sets (c_get_alias_set, -fstrict-aliasing on at -O2)
- Every pointer type has its own alias set.
- A struct or union access, a char type or a bitfield gets alias set 0, which conflicts with everything.
- The C++ vptr load has its own set (vtable pointer type).
- The vtable-entry `delta` load (lh) has set 0, so it depends on every earlier store.
- Before reload, base_alias_check separates different symbols. After reload (sched2) hard-reg bases are often
  unknown, so anti-dependences appear that sched1 did not see.

## Per unit

| unit | score | diverging pass and decision | fix / status |
|---|---:|---|---|
| check_circle_line | 4 -> **0** | sched2: needs the div.s latency; the VU0 sqrt asm is volatile (barrier), and the original issues `intercept` (sub.s) before it | **MATCH**: divnop, native `/`, `intercept` computed before `length = ee_vu0_sqrt(...)` |
| LinkGobj, LinkPobj, LinkSobj, LinkCobj, LinkMobjList, LinkBobjList | 2 | local-alloc: `head` (pseudo 85, local to block 0, 2 refs) takes the first free reg, v0. The tail load sits in the else block; dbr pulls it into the bne slot, from the target, as v0. The original has head in v1, so v0 was occupied during block 0 or head was a global ranked after a global tail. Loading tail in block 0 makes tail global: local-alloc keeps head in v0 and tail gets v1 (the reverse). cse rewrites `object->next = head` in the then-arm to $0, so head cannot become global that way | open: no natural C found that puts head in v1 |
| CreateFromSDF__13CSceneManagerPUI80 | 2 | sched2 t=14: li v0,1 (28, prio 12 through sw m_bAlias -> lh vtbl.delta, alias set 0) beats sw m_pData (27, prio 11). The original needs 27 to depend on the vptr load (35, prio 11 -> 27 = 13). That requires the m_pData store to alias the vptr load, i.e. alias set 0 | **MATCH (scratch)** with `union { UI80 *m_pData; ... };` in CSdfReader (include/168_SceneManager.h, not my file). Plausibility of a union there is for root; -fno-strict-aliasing does not work (both stores then alias) |
| result_refrection | 2 (natural) | local-alloc: in `off = t*20400 + q*80; leader = base + off` the sum is a local that dies into global `leader`, so it ties to t*20400's quantity (a0). The original has the sum in a1 (leader's reg): the sum was `leader` itself (set twice) or a global pseudo | open: only the rejected pointer-reuse form matches; `&group_info.side[t][q]` = 25 (q*80+base first) |
| sceGsSetHalfOffset, sceGsSetHalfOffset2 | 2 | sched1 weight: the halfoff test `sll a3,16` (kills a3, weight 0) beats `y = ofy<<4` (ofy still live: cse rewrote the else `y<<=32` into ofy<<36, weight +1). sched2 then ties on LUID (both prio 2) and keeps that order. With `int halfoff` + `(short)` the sll gets a late LUID but still wins on weight | open: needs ofy dead at `y = ofy<<4` and the sll later; the original's else arm reads ofy, so not seen |
| SetUpDownMobj | 2 | sched2 in the join block: lbu state (prio 3) is hoisted over sh phase. The original's order comes from **per-arm phase stores merged by jump2 after sched2** | per-arm `object->phase = ... ? 300 : 0;` fixes the order; combine then picks `lshiftrt:DI` (dsrl) for `(flags>>4)&1` in the second arm only, so dbr cannot merge the two shifts (score 4). Open |
| init_stage_fog | 2 | sched1: all 4 float stores prio 2. Weight: a store that is the last use of the shared 255.0 pseudo wins, then LUID | source order base, alpha, near, far, scale, enable gives the original store order. Left: `li a0,3` (issued at t=4 in sched1 on the idle ALU) has a lower LUID than the first store, so it ties ahead in sched2. Open |
| read_event_motion | 2 | sched2 t=16: lw ofs (150) and addu s0 (125) are both prio 10. 150 wins on dependent count, 5 vs 4: an **anti-dep to the `m->flag = 0` store** (int vs int, bases unknown after reload) plus the s2 restore | open: needs 150 with <= 4 dependents (different alias set for EventMotion.flag vs EventSec.ofs) or 125 with one more |
| CollisionDetectUnitLine | 2 | sched1 t=32: `a1 = &direction` (244; the pseudo dies, weight 0) beats `up[0] = 0.0f` (218; the 0.0 pseudo f21 stays live until `normalUL.v[1] = 0`, weight +1). sched2 ties on LUID | open: both pseudos have the same lives in the original (f21 shared, &direction recomputed in the loop). up order swap, `= up[0]`: worse |
| g_SetEventName / g_SetEventSuper | 2 / 2 | sched1/sched2: the memcpy a1 move (text dies, weight 0) co-issues with `li 1` and beats the a0/a2 moves. In Name the original's t=1 partner of li is the a2 move (later moved into the jal slot by dbr); in Super it is the base address | open: mirror-image ties set by the sched1 cycle the li lands in; for Name the a2 move would need a weight below the a1 move's |
| interpolate_motion (B TU) | 4 | sched1 then sched2 LUID: the loop-top copies `t1 = first+1`, `t0 = bone+1` (late UIDs from the biv rewrite) lose the LUID tie to `p = bone->rot` / `i = 0` (all weight +1) | open; native `/` + divnop/shortloop gives the same 4 |
| InitDispList | 2 | class-B short-loop NOP count (see toolchain_b) | open (toolchain) |
| LoadBankData | 2 | sched2 tie at a block end (sw menuLoadVoice vs addiu a0,v1,3, both prio 1-2) | not analysed deeper |
| SMES_DrawStage | 2 | sched2: a no-op `extendsidi2` takes a cycle, so lui co-issues with dsll | not analysed deeper |
| Update__9CHorseObj / Update__9CHumanObj | 2 / 3 | local-alloc: the node base ties to the node sum (a0) | same class as result_refrection |
| _GLOBAL_$I$s_flagDefs | 2 | epilogue restore order (991111-01 only) | not analysed |
| get_replaydata1, sceCdReadIOPm, set_main_graph, _sceSifSendCmd | 2-5 | sched2 store/address ties | not analysed deeper (set_main_graph needs non-grounded volatile) |
| CalcLineMinMax, DispShadow, force_move_base | 4 | loop giv order / check_dbra_loop reversal | not analysed |
| Init__8CScene05, OnHandleVSync__Fi, UpdateCobj, ExecEvFireSmokeShipOne, mark_field2 | 4-5 | argument load order / combine extension order / stack slot order / regalloc | not analysed |

## Source levers derived (reusable)
- **Constant-latency barriers:** volatile asm (VU0 macros) is a scheduling wall. Compute values the original
  issues before the asm block in statements before the macro (check_circle_line).
- **sched1 reg weight decides most sched2 ties.** An insn that is the last use of a pseudo is scheduled earlier
  among equal-priority insns. To move a store earlier, make it the last use of its value (for a cse-shared
  constant, the statement order decides which store is last). To keep an argument move later, keep its
  pseudo alive.
- **Per-arm duplicated stores** survive sched2 and are merged afterwards (jump2 cross-jump). Use them when the
  original keeps a store ahead of an independent load at a join.
- **Dependent count counts anti-dependences.** A load before an aliasing store has an extra dependent and wins
  ties. Field types (alias sets) change this; union/char/struct accesses are alias set 0.
- **local-alloc:** a dying parameter as the first operand gives the result that hard register. The result can
  only land in v0 through a return-value copy suggestion. If the binary leaves the value in v0, return it
  (PutErr).

# NM2 (wave 6, second near-miss analyst)

Scope: the units NM1 left "not analysed deeper" plus NM1's open items with a named next step. Same method
(`-dp -dS -dR -fsched-verbose-6`, plus `-dr -ds -dG -dL -dc -dl -dg`, then the decision code in haifa-sched.c,
loop.c, gcse.c, alias.c, c-common.c, global.c). `_sceSifSendCmd` was already exact on main (skipped).

## Result

| address | symbol | unit | tier | lever |
|---|---|---|---|---|
| 0x260998 | LoadBankData | src/game_c/045_msnd/LoadBankData.c | exact | if/else form of `index` (then-arm ends in a jump during sched2) |
| 0x2b85b8 | get_replaydata1 | src/game_c/068_stgclear/get_replaydata1.c | exact | `count++` position (gcse PRE insertion order) |
| 0x2ac4e8 | ExecFogStageParam | src/game_c/061_eveffect/ExecFogStageParam.c | exact | per-case stores + `case 4:` falling into `default:` |
| 0x2b10e0 | _SetEffectFireBlowSheet | src/game_c/062_evefctt/_SetEffectFireBlowSheet.c | exact | `Vector` as struct, not union (alias set) |

Header-only fixes found (verified in scratch, need root):
- **sceCdReadIOPm** (include/248_eecdvd.h): `CdReadData.buf/intr/pos` as `unsigned int` (u_int RPC words). The
  lbn store then aliases the buf/intr/pos stores and gets 13 sched2 dependents (beats `addiu s0`, 12). Scratch:
  sceCdReadIOPm AND sceCdRead both MATCH (casts optional; without casts gcc only warns).
- **062_evefctt** (include/062_evefctt.h): `Vector` as `struct {float element[4];}`. Changes nothing for the
  3 units that include it (0/86/42 before and after); matches what _SetEffectFireBlowSheet needs.
- **read_event_motion** (include/056_eventini.h): the EventMotion field at 0x0c typed `char *` (it is `Motion.attacks` in the 024_ddinit/025_dispunit view of gEventMotion). The ofs load then has no anti-dependence on the `m->flag = 0` store. Scratch: read_event_motion MATCH, release_event_motion still MATCH, init_event_motion unchanged (64).
  025_dispunit/024_ddinit `Motion` view of the same object).

## New per-class findings

1. **Live-out values get +1 priority only when the block ends in a jump (sched2).** A then-arm that falls through
   gives its live-out results priority 1 (leaf), so a store (leaf priority 2 = its cost) wins. Writing the same
   logic as `if (c) {...} else x = y;` makes the then-arm end in `b join` during sched2 (ties go to LUID). dbr later
   steals the one-insn else arm into the branch delay slot and threads the jump away, so the layout is the same as
   the original's fall-through (LoadBankData).
2. **gcse PRE insertions are emitted in expression-index order.** Late-UID insns at a block end (`PRE: redundant
   insn ... reaching reg is N` in the .gcse dump) are inserted by `pre_insert` in hash-table index order, and the
   index is the expression's first occurrence in the insn stream. The statement that first computes an expression
   decides where its PRE copy goes in every insertion block (get_replaydata1: `count+1` must first appear after
   `matrices[index]`).
3. **Per-case stores + fall-through cases recreate cross-jumped switch layouts.** jump2 merges identical tails only
   (`swc1; b`), so cases that differ in anything else before the store stay separate. A `case K: x = 1;`
   that falls into `default:` gives the original's "default/case K both jump to the shared store" layout. dbr
   threads `b default` into `b store` (ExecFogStageParam).
4. **Alias sets, corrected:** c_get_alias_set returns 0 only for bitfields, aggregate types and any access whose
   COMPONENT_REF path goes through a **union**. A plain struct field has its field type's set (so NM1's "struct
   access = 0" holds only for unions/aggregates). A union-typed vector (`union {u128; float[4]}`) therefore conflicts
   with every load in sched2 (unknown bases after reload): it adds anti-dependences that win dependent-count ties.
5. **Dependent count also counts output dependences between stores of the same alias set.** Making RPC-struct
   fields `u_int` instead of pointers gave the first store 3 more dependents (sceCdReadIOPm).
6. **sched1 weights come from REG_DEAD notes in the pre-scheduling order** (find_pre_sched_live, before any
   reordering). The .sched dump shows notes recomputed for the new order, so read the .combine dump to see which
   insn really had the death. For call arguments, expand emits the hard-reg loads in argument order (a0, a1, a2,
   f12, a3). The last load from a shared base pointer has weight 0 and moves first (Init__8CScene05).
7. **Epilogue restore order is decided by the class rule.** `ld s0` is anti-dependent on the last s0-based store
   (class 2) and loses to `ld ra`/`ld s1` (class 3). It can go first only if ra/s1 are class 1, i.e. true-dependent on that
   store. `fixed_scalar_and_varying_struct_p` separates frame slots from MEM_IN_STRUCT stores, so they never are
   for `this->field` stores (_GLOBAL_$I$s_flagDefs: open).
8. **combine picks DImode shifts after a label.** `(zero_extract (reg:QI) 1 4)` re-expanded in an arm entered by a
   label (combine has no last-set info there) becomes `lshiftrt:DI (subreg:DI QI)` = dsrl. In the fall-through arm
   it stays SI. This is the SetUpDownMobj per-arm blocker. Polarity, `!= 0`, `& 0x10` and int/u8 locals do not fix it.
9. **Loop reversal (check_dbra_loop) happens in the rerun loop pass.** Pass 1 strength-reduces the givs, so in
   pass 2 the counter has `giv_count == 0` and `no_use_except_counting` holds, and the loop is reversed even with calls.
   To keep an up-counting signed `slti` loop, pass 2 must still see a giv or use of i, or a non-LT compare
   (DispShadow: open).
10. **gcse/loop giv increment order** is the reverse of discovery order of the *representative* givs.
    combine_givs ties go to giv_number, i.e. the later of two equal DEST_ADDR givs becomes the representative
    (CalcLineMinMax: the point load happens twice because of float* aliasing, so its representative is the
    second load. Open).

## Per unit

| unit | score | diverging pass and decision | status |
|---|---:|---|---|
| LoadBankData | 2 -> **0** | sched2: `sw menuLoadVoice` (leaf prio 2) beat `addiu a0,v1,3` (leaf prio 1) | **MATCH**: `if (bank==3){voice=rand()%3; menuLoadVoice=voice; index=bank+voice;} else index=bank;` |
| get_replaydata1 | 2 -> **0** | gcse PRE: `count+1` (expr 100) inserted before `index<<6` (expr 120) at the k-loop preheader | **MATCH**: `count++` after g_set_objMatrix |
| ExecFogStageParam | 2 -> **0** | sched2 join block: lhu fog->time (long chain) beat swc1 fog->target | **MATCH**: per-case `fog->target=` and `case 4: active=1;` falling into `default:` |
| _SetEffectFireBlowSheet | 4 -> **0** | sched2: `ld FIRE1_TEX` had an anti-dep on the union-typed position store (3 deps vs 2) | **MATCH**: `typedef struct {float element[4];} Vector;`, FIRE1_TEX passed directly |
| sceCdReadIOPm | 2 | sched2 t=2: `addiu s0` (12 deps) beat `sw lbn` (10) | header fix above (scratch MATCH, also sceCdRead) |
| read_event_motion | 2 | NM1: lw ofs has 5 deps through the anti-dep on `m->flag = 0` (int/int) | header: offset 0x0c is `char *attacks` in the Motion view (025_dispunit/024_ddinit); a pointer type would remove the anti-dep. **scratch MATCH** with `char *flag` (release_event_motion stays exact, init_event_motion unchanged 64) |
| set_main_graph | 2 | sched2 t=65: `sb gbCrtBCol_R` (class 3) beats `sw gbCrtOnFlag` (class 2, output-dep on the volatile sd gClearColor) | With gClearColor+gbCrtOnFlag volatile, the original order sd,sw,sb,sb,sb is unreachable unless R/G/B also depend on the sd (volatile). Without either volatile, sw moves above sd (2). Blocked by the volatile rules |
| _GLOBAL_$I$s_flagDefs | 2 | sched2 epilogue: class rule (finding 7) | open; needs the last s0 store to be non-MEM_IN_STRUCT |
| Init__8CScene05 | 4 | sched1 weight: REG_DEAD of `&info` on the a2 (weather) load (finding 6); sched2 then follows LUIDs | open: the original needs sched1 LUIDs a0 < a2 < a1, which no single death placement gives |
| CalcLineMinMax | 4 | loop: giv increment order (finding 10) | open; `p > max` / pointer local forms 9 |
| DispShadow | 4 | loop pass 2 reverses the signed counter (finding 9) | open |
| force_move_base | 4 | sched2 t=4: `addiu v1,lo(map_info)` (4 deps) beats `lwc1 p->x` (2 deps; deps across the fptosi call are flushed) | open |
| OnHandleVSync__Fi | 4 | expand/combine: `(u16)(x>>13)&1` folds the &1 after the andi 0xffff; int-proto + `(u16)(...&1)` folds the 0xffff away (7); bitfield struct gives lbu (12) | open; the original keeps andi 1 then an unfolded andi 0xffff |
| UpdateCobj | 4 | dbr moves lw count into the beq slot (ours); the original fills it from the fall-through | open |
| ExecEvFireSmokeShipOne | 5 | cse: the inlined pack_color tree is already `(g<<8|b<<16)|(a<<24|255)` at .cse (255 pairs with alpha); 16 operand orders and macro forms 5-83 | open |
| mark_field2 | 5 | local-alloc: z+500 (2 refs, short life) is allocated before 1.0 (3 refs, life 11) and gets f0 | open; 12 statement orders 5-14 |
| _request_end | 5 | global-alloc: client (87) and func (88) global; 87 allocated first gets v0; a0 needs a preference that `a0 = mem(c+32)` does not give (set_preference strips one level only) | open |
| init_stage_fog | 2 | NM1: `li a0,3` LUID before the first store | all 720 orders of the 6 stores: best 2, none 0 (not an order problem) |
| SetUpDownMobj | 2 | per-arm stores fix sched2; combine dsrl in the label arm (finding 8) | open |
| Link* family | 2 | NM1 analysis stands (head local -> v0) | not re-attempted |
| Update__9CHorseObj | 2 | NM1: same class as result_refrection | not re-attempted |
