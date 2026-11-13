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
