# Handoff: s2

Session s2 works in `F:\Claude Decomps\DW2\worktrees\s2` on branch `matching-s2`, guest checkout
`/home/dw2/wt/s2`, guest scratch `/home/dw2/dw2-cache/s2/`. Read `docs/WORKFLOW_V2.md` and `AGENTS.md` first.

## Lane

tool (done for now), then near. Near lane by compiler-dump tie-break analysis (status/nearmiss_analysis.md).
Up to two xhigh subagents allowed for tie-break analysis.

## Start

1. `python -B docs/wf/claim.py whoami` must print `s2`.
2. `python -B docs/wf/vm.py sync`, then `python -B docs/wf/claim.py next --lane near --n 3`.
3. Work each claim under its cap, install MATCHes, commit, `docs/wf/gate.py`, then `gate.py --record`.

Guest helpers in `/home/dw2/dw2-cache/s2/` (copies of the scratchpad files):
- `t.py UNIT [--src F] [--cv X] [--av Y] [--cc1 PATH] [--flag F] [--noflags] [--dump L] [--keep DIR] [--full|--quiet]`:
  compile with the sidecar profile (overrides allowed) and print diff.py. `WT=dir` env switches the checkout.
- `var.py UNIT BASE.c SPEC.json`: run named replace-variants of a source and print each score.
- `lr.sh CC1 UNIT...`: loop-count report per pass, needs the diagnostic cc1 `bld/diag/gcc/cc1`
  (env `DW2_LOOPREPORT=1`; built from `bld/diag.py` on the recount variant tree `bld/rc`).
- `loops.py DUMP`: summarize short backward loops of an RTL dump.

## State (update every round)

- Round: 2 done (11-19 ~11:10Z). Tips recorded: 355c4162 (round 1), f2da9ad2 (round 2).
- Claims in hand: kpmDispSetTags (104, live), init_motion_table (3, not started).
- Matched: CheckAttack (852 B).
- Tried and parked:
  - InitDispList, InitDispData, init_event_motion, InitSelectCharaModels, InitFaceAnim: no principled
    patch 06. The diagnostic cc1 shows init_event_motion's inner loop (padded 2 in the original) and
    init_motion_data2's (unpadded) have identical RTL and counts after every pass; InitDispList counts 4 at
    every pass but its original needs 5 (1 cc1 NOP + 1 assembler NOP). Needs a source with a transient insn.
  - SMES_ActOutMess (1): regmove optimize_reg_copy_1 rewrites `c += t` to read `a`; blocking it moves `a`
    from t3 to t1 (score 6). Sidecar key s2_r2_regmove.
  - kpmDispCreate: its tail call is already emitted; differences are elsewhere (162), not tool work.
- Levers that worked:
  - 990721 sibcall.c drops every sibling call when frame_offset != 0: a struct/array local blocks the closing
    tail call. Scalars fix it (kpmDispSetTags 218 -> 104). Scan of all 242 nonmatching units: no other
    tail-call mismatch.
  - alias.c write_dependence_p's fixed_scalar heuristic never fires for anti/output deps (it passes
    rtx_addr_varies_p an address, which has no MEM), so after reload only alias sets separate a load from a
    later store through a hard-reg base. Dropping -fno-strict-aliasing (TU default profile) plus a union field
    (alias set 0) where the original still aliases gave CheckAttack MATCH. Candidates on non-default flags:
    set_vu1_part_obj (4), SetMotion__13CBaseModelObj (4), g_SetEventSpecial (4, -fno-gcse), revise_angle (10).
