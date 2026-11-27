# Handoff: s7 (US lane, 11-26 21:11Z-23:40Z)

## State
- Branch matching-s7 (worktree worktrees/s7), main merged in at dfd9f034. Local commits only; main proves and merges.
- Helper worktrees: worktrees/s7a, s7b, s7c (branches matching-s7a/b/c), clean, at or behind matching-s7. Helpers edit
  uncommitted there with brief local-runtime/us2/tu_helper_brief.md; s7 commits in the helper worktree, rebases onto
  matching-s7 and fast-forwards matching-s7.
- 27 of 28 s7 rows US MATCH in rtry with JP unchanged (all JP units MATCH):
  - 997ffa28 054_charsel set_ps_cursor/charsel_main_loop/charsel_main + 065_loading (6 migrations; NowLoadingSub as 991111-01-swap)
  - 8daea403 007_gmain GameLoop/GameMain + US-only GameLoopSave; 042_maindata force/init_can_cheat + US-only continue_start_player_data
  - d99e5070 045_msnd InitSnd/LoadBankData/LoadBankSet; 017_minimap init_minimap/set_situation_minimap
  - 886e15dc 004_view MoveOfView (new src unit over the SDK record), pause_camera_cont, load_win_camdata; 058 BobjCont
  - 339aea66 026_unitalgo battle_algo_unit_range1_attack (profile -> divnop-1104 + 991111-01-swap), unit_algo_one (src copy of SDK record)
  - bd633778 / 48ff13ef 072 MKNJ_SetCharaName / MKNJ_ChgCharaName (ChgCharaName: FAKEMATCH-tagged `unsigned cells=15;`)
  - 1f57a0d6 / 233481a7 016 US-only save_comalgo / load_comalgo (load_comalgo: FAKEMATCH-commented Timer0 volatile read)
- For main's proof: MoveOfView and unit_algo_one are hand-made src copies of SDK records (migrated_from sdk:...); the gate's
  region-migration rule was written for legacy units.

## Open: MKNJ_DrawName (072_mainknj, US 0x2c49b0, 2324 B), parked
- Best draft: branch wip-s7-drawname (458/581 instructions aligned, US MISMATCH @0x4: frame 560 vs 576). Four helpers.
- Original frame has an unused 16-byte caller-save slot at sp+336 (hard reg 1..11 by slot order), then t4/t5/t6 at 352/368/384.
  Mechanism (990721 source): haifa-sched update_reg_usage keeps a stale REG_N_CALLS_CROSSED for multi-block pseudos;
  caller-save.c setup_save_areas reserves a slot for it. j/alpha/k+1/s+1/NameDisp are ruled out (a crossing pseudo gets a
  free s-reg first): look for a long-lived, few-use (>4 refs) low-priority value; unchecked: pseudo 121 (dbuf, a3).
- One-register shift (NameDisp t2 vs original a3): NameDisp's gcse reload is scheduled by sched1 at t=3, ahead of H(1)<<4 in a3.
  `u64 ea = alpha;` before `j = MojiIndex(*s)` places it exactly like the original (issue-slot competition), but ea crosses
  ToUpper and permutes the s-regs (411). Next: a form of that copy that does not out-rank the s-reg values.
- The original clamp is `li v0,47; movz a0,v0,v1` = if-form `if (j >= 48) j = 47; return j;` (ChgCharaName's is the ?: movn form).
- Scratch (session scratchpad, may be cleared): h2 (var.py scorer ignoring reloc addends, dump.py), h3 (xa.sh crossing-pseudo
  list, ra.py, vH.c), drawname_lst.txt (full US listing). Guest dumps /home/dw2/dw2-cache/s7b/h2/{d0,dH}.
