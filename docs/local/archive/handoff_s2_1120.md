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

- Rounds 75-90 (11-20 05:05Z-05:40Z): exact and recorded check_near_group_detour, draw_charsel (tip f39a2956). Patch 13 (rule 12 still
  records a constant input's fresh reload) pinned on s2-pin13 and merged by main (5ec0c764); 052_farscene moved to olddor and
  init_farscene flipped exact (2db96f6c), waiting for main's proof base before gate/record. get_next_field at 4. Fresh helpers r31,
  brief scratchpad brief_r31.md (all levers): A = a5c417b12077d92d8 (ScissorTriangle 2, _SetDazzleSprPacket 92), B = a0fe558b61ebee1c6
  (CHorseObj ctor 16, g_SetEventName 2), C = a4b3db165dcccc308 (fresh r36, brief_r36.md: ShiftOfView 2, set_stagesel 35); A = a939bb96017354210 (fresh r36: set_interpolate_motion 17, CClothObj Update 47), B = aacd9ca2a9a8c190e (fresh r37: CHorseObj ctor 16, KPutsVifTrans 31); all claims mine. _SetDazzleSprPacket parked at 53. ScissorTriangle parked (trial a33/st_r33.cpp 11, notes s2_r96/r101/r103).
  Tool lanes closed: no-op moves kept to jump2 (rejected), cse path-follow rules (rejected; switches noted in get_next_field's sidecar).
- Rounds 61-65 (11-20 03:15Z-04:15Z): patch 12 merged by main (9298e7e0); OpenGobjectFile and sceGsSetDefDispEnv exact and
  gated and recorded (tip e515058f, proof base 6560da54). Helpers
  are resumed with SendMessage: A = af79c3c61ddc720b5 (init_stage_fog 2, draw_event_flag 2), B = a7b4cd9c04f4ae250
  (ShiftOfView 14, still_gtmake 24), C = aed2685e2101cc4a1 (fresh r26: get_target_unit 6, CClothObj Update 47); A = a8e1ee1b0af0f0bb7 (fresh r26: chk_column_plane 25, check_near_group_detour 29; 016_comalgo nonmatching rows must match on divnop + 991111-01-swap, the exact siblings' profile), B = a796e65098f1294de (fresh r25: get_next_field 7, CollideWithParticle 51); all claims mine. Since: still_gtmake, _initRefImages, init_texture_buffer exact (tip ed904bf6); get_next_field 52 -> 7.
  New lever (C): repeated divisions leave silent div_traps that still take sched2 issue slots; jump2's delete_noop_moves
  also runs after sched2. Parked: _getRef0 688 (no madd patch; s-register pressure), ScissorTriangle 2 (166 re-profile
  is reverted to 990721 if it never closes).
- Rounds 21-23 (11-19 15:50Z-17:00Z): free queue empty in every lane, so helpers work stale parks (claim.py next --dry
  --parks 2, then take). Helpers are fresh subagents each batch, briefed from scratchpad brief_r23.md (rules, guest paths,
  levers). Exact: LoadPixel (cd17d1a4), move_to_target_org (44158886). Narrowed: SetAutomaticLightInfo 364 (rebound
  bindings; main OK'd them, but before gating it exact confirm each rebound literal address holds the source's constant),
  set_charsel 431 (main's ee_vu0_sincos_nomem). Claims: CalcMcSize + Create (CTexture) with helper A (r24),
  ColliSetTransparent + SetLightMotion with helper B (r23); ExecEvFireSmokeShipOne and calc_unit_matrix still held.
- Proposed reload patch 08 (waiting for Daniel's pin choice in the s2 thread, card posted ~16:45Z): combined in-out reloads
  keep the earlier store, and the "eliminate a previous store" site skips the inoperative half. Evidence, builds and
  per-row gains in round report r23 and sidecar keys s2_r23_reload. If pinned: decBs0's TU 254_videodec moves to the 07+08
  profile (all 25 MATCH), draw_sheet's TU 029_effect to divnop+07+08 (all 21 exact stay MATCH). Guest sweep tools:
  sweep.py OUT [CC1DIR] (observation cc1 bld/o8: env DW2_OBS=1 prints OBS1/OBS2/OBSD deletion events, DW2_P07OFF,
  DW2_NO1DOR, DW2_NO2DOR), anal.py OBS OUT; bld/o9 adds DW2_RULED (the 08 rule as an env switch), bld/o9d = divnop + o9.

- Round 9/10 (11-19 13:00Z-): subagents (Daniel's OK, thread 12:34Z) A = aeaed6657484dd594, B = a198a5442384de8de; resume them
  with SendMessage. A now on set_draw_model + load_stage_texture (claims mine), B on msSePointEnv + ExecEvFireSmokeShipOne
  (claims mine). Installed from B: LoadPixel 48, LoadClut0 31 (TU-005 allowed profiles: 990721+991111a with/without
  -fno-gcse, 991111-01+991111a). Parked with notes: powf, _initRefImages, set_stagesel, load_tim_clut_to_adr,
  load_start_player_data, SMES_ActOutMess, SetMotion, LoadTim2ImgToAdr, LoadPixelToAdr.
- Guest scans: opscan.py (commutative operand swaps in nonmatching diffs), pscan.py CC1 STATE [CV] (score all units under an
  alternative cc1), flsweep.sh, dort.sh/dort2.sh (delete_output_reload trace with bld/diag cc1).

- Round 8 (11-19 12:20Z-13:00Z, merged by main): _vfprintf_r exact under the new opt-in profile 2.9-ee-990721-olddor (patch 07,
  tools/ee-gcc-src/patches/07-reload-olddor.patch; Daniel approved pinning in the thread 12:45Z). Binary installed in my
  guest checkout only; archive in handoff-147/downloads; main installs it elsewhere and lands the main-owned doc lines
  (round report r8). Daniel also approved (thread 12:34Z) the two subagents on far-lane rows, same limits: A has
  LoadTim2ImgToAdr + LoadPixelToAdr, B has LoadPixel + LoadClut0.
- Diagnostic cc1 bld/diag now also traces delete_output_reload (env DW2_DOR=1; guest dort.sh UNIT SRC prints it).

- Round 7 (11-19 11:50Z-12:20Z, far lane): sceMpegDemuxPssRing exact, tip 6cde05de. Far claims held: LoadTim2ImgToAdr,
  LoadPixelToAdr, LoadPixel, LoadClut0 (TU 005 rotation family; allowed profiles there: 990721+991111a with or without
  -fno-gcse, 991111-01+991111a). Daniel chose (card via coordinator) to let the two subagents work far rows with the same
  limits; the permission check refused restarting them on the relay, so I asked him to confirm in the thread.
  Also still claimed from round 2: __ieee754_powf, _vfprintf_r (not worked; release if not needed).
- Lever (r7): goto target with loop alignment + steal-from-target slot but exits not marked loop exits = a loop-begin
  note before the label, outside-loop exits: one-pass do/while(0) around the labelled block (FAKEMATCH).
- Lever (r7): SDK enum field types have their own alias set (an enum store does not block an int load).

- Round: 3 done (11-19 11:10Z). Tips recorded: 355c4162 (r1), f2da9ad2/be63846c (r2), a5315711 (r3).
  `git merge main` at the start of every round. One compile stream in the guest (VM shared), permuters -j2 max.
- Round 5 (11-19 12:00Z): CollisionDetectCobj + set_rambuPIKA exact, tip 98ac17bb. Round reports go to
  docs/local/round_reports/s2.md (main reads them from disk). Claims with subagents now: set_interpolate_motion,
  MMcMkDirSub, OCommandMsgSetPosMcps2 (A); SMES_ActOutMess, init_motion_table, g_SetEventSpecial (B).
- Round 4 (11-19 ~11:35Z): KPutsR2L + KPutsClearL2L exact (FAKEMATCH empty-loop barrier), tip 50e705fb.
- Claims in hand: draw_event_flag, g_InitStageEffectWeather, LinkGobj/Pobj/Sobj/Cobj/MobjList/BobjList
  (subagent A; Link* must match under the rescore's allowed profile 990721, see docs/census/rescore_1119.tsv),
  g_SetEventName, g_SetEventSuper, g_SetEventNameDynamic, sceGsSetHalfOffset/2 (subagent B).
  Install their diffs, gate, record. Parked r4 with notes: CalcPolyVert, set_draw_model, close_io_field,
  load_stage_texture, UpdateCobj, ExecEvFireSmokeShipOne, Update__8CScene03 (rescored 12).
- Empty-loop barrier lever (FAKEMATCH): `do {} while (0);` leaves loop notes that haifa treats as a full
  barrier; it delays an independent rematerialized constant (KPuts). Keep stores outside the loop.
- Matched: CheckAttack (852 B); Update__9CHorseObj, Update__9CHumanObj, Update__13CBaseModelObj (2,020 B).
- Parked r3 with sidecar keys s2_r3_*: SetMotion__13CBaseModelObj, init_motion_table, set_vu1_part_obj,
  sceSifCallRpc, g_SetEventSpecial, PadFlush, kpmDispSetTags (s2_r3_loop_single_use).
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
  - Duplicate address sums merged by reload_cse_regs: original `lw X; addu Y,giv,X; move X,Y; addiu Y,Y,k` means
    the address was computed twice. Compute it twice via a helper that advances the first sum's register
    (`address += which*size`) so CSE cannot merge them early (the three Update functions).
  - loop.c scan_loop's loop_has_call single-use substitution hoists an invariant used once, bypassing the
    desirability threshold (kpmDispSetTags). Instrumented diag cc1 in guest bld/diag prints it in -dL dumps.
  - sched1 INSN_REG_WEIGHT: a store/load where a pseudo dies (weight 0) wins ties; sched2 then keeps sched1's
    order via LUID. Many score-2 store-order residuals are this (sceSifCallRpc, g_SetEventSpecial).
- Subagents: briefed with the guest workflow (vm.py run, up.py, t.py, var.py) and the rules; they report diffs,
  I install. Agent A did the Update triple in ~15 min.
