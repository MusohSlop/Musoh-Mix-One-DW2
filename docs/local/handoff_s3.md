# Handoff: s3

Session s3 works in `F:\Claude Decomps\DW2\worktrees$1` on branch `matching-s3`, guest checkout
`/home/dw2/wt/s3`, guest scratch `/home/dw2/dw2-cache/s3/`. Read `docs/WORKFLOW_V2.md` and `AGENTS.md` first.

## Lane

mid (score 11-50), fresh rows first; then deep. Rewrite plainly from the listing when an old draft is far; 30-minute cap per row.

## Start

1. `python -B docs/wf/claim.py whoami` must print `s3`.
2. `python -B docs/wf/vm.py setup` once, then `python -B docs/wf/claim.py next --lane mid --n 3`.
3. Work each claim under its cap, install MATCHes, commit, `docs/wf/gate.py`, then `gate.py --record`.

## State (update every round)

- Round 27 (~19:20Z): matches ModifyVertex (per-arm normal + count copy) and scenario_apear_army (mask set at its store),
  both recorded. Helpers E/F/G run 3-4 idle parks each with a -dg/-dl first method (brief: scratchpad helper_brief.txt).
  SetGraphicMode moved to the legal 990721+991111a profile (same 105). draw_farscene climb seed 377 in guest
  /home/dw2/dw2-cache/s3/climb_fs (check out/ for improvements).
- Round 26 (~18:55Z): every queue lane is empty; work comes from idle parks (`claim.py next --lane any --dry --parks 2`).
  Score-2 tie rows (Link*obj family, sceGsSetHalfOffset, g_SetEventName, UpdateCobj, load_stage_texture, init_stage_fog)
  stay with s2: run `claim.py who` first. Helper gains: army_leader_dead_check_and_mes 37, IYNMake 61, _updateRefImage 45.
  Helpers on ModifyVertex (uv priority lead) and check_chara_coregion / scenario_apear_army / CheckInFobj / LoadClut0.
  Brief for fresh helpers: scratchpad helper_brief.txt. Create__10CModelDatai: latch local-alloc analysis in s3_r26.
- Round 17 (~15:30Z): parked after lever tests (shared temporaries, per-site helper copies, flat stores): set_leader_name 81,
  get_replaydata 522, CheckInFobj 17, _SetDispPosAll2 18, OptionCsr1Put 90, sceGsSetDefDispEnv 26, pad_stagesel 44,
  LevelContOfView 29, _EventCatapultExec 17, OptionOpEdCommonPut 211, Init__8CScene08 146. The 068 nonmatching rows now use divnop.
  Helper subagent: Daniel's card reportedly allows one (s2 limits); I asked the coordinator for his actual answer first.
- Round: 16 done (~15:20Z). set_complement_pos MATCH and recorded (d6a9e800). 068_stgclear is now compiler-uniform on
  990721-divnop. set_complement_rot (61) is still open in that TU. OBackMake 877.
- Round: 14 done (~14:24Z). KPutsSeatSub 89->38: blk.py climbs with FUNC_MARKER on the inline helper, then a per-site
  copy of the helper for the top band. Next: set_stagesel (s2 park, not live), draw_sheet2D, other rows with inline
  vertex helpers.
- Round: 13 done (~13:26Z). Option sprite rows: flattening the SetPosition helpers into explicit px/py temporaries
  plus z/x/y stores, then a 560 s `blk.py` climb, narrowed three rows (198, 102, 210). Main's rule for 068: after
  set_complement_pos or set_complement_rot matches under divnop, re-profile all six exact 068 units (own assemblers),
  gate those first, then gate the row. Climbs: `REPO=/home/dw2/wt/s3 VOL=... blk.py UNIT_JSON SRC MARKER 560 SEED OUT`
  (sync the guest first with `vm.py sync`), and wait with a guest-side pgrep loop.
- Round: 12 done (~13:00Z). No match; seven rows parked with s3_r12 sidecar notes. set_complement_pos sidecar now
  uses divnop+991111a (17). Next: deep lane (main: 24 free rows; then `--lane any` and `--parks` with a new lever).
  Claimed LoadClut0ToAdr (274, deep): the target disassembly is in scratchpad lc0a_target.txt; rewrite it plainly
  from LoadClut0 and the listing. Shell note: the Bash tool collapses a doubled backslash to one even inside quoted heredocs, so write
  backslashes in Python as chr(92).
- Round: 11 done (~12:30Z, far lane). No match. CollideWithParticle (cylinder) 142->59, init_comalgo 176->170,
  set_complement_rot 63->61; parked SMES_ActInMess 43, init_fade 155, still_gtmake 165, AddPlanePacket 81.
  Profile-blocked: init_comalgo needs 990721-divnop + 991111-01-swap (srand's volatile T1_COUNT load fills the jal delay
  slot only under the swap assembler); no exact 016_comalgo unit uses it. set_complement_rot needs divnop; all six exact
  068_stgclear units stay MATCH under divnop (scratchpad tuprof.py TU FROMCC TOCC checks this).
  New levers: (1) compute a square from the fields first, then take the scalar copies, to get the original mov.s copies;
  (2) a block-local `float zero = 0.0f` gives mtc1 zero + SWC1 stores instead of sw zero; (3) take an address into a
  pointer before a volatile asm when the original holds it across; (4) -da shows which pass made a copy: GCSE PRE hoists
  outer loop increments (side+1) into new pseudos in nested loops (init_comalgo).
- Round: 8 done (~12:05Z). Rounds 7-8 (deep): Scene10 Init 339->145 and Scene08 Init 157->146 by moving to the
  family profile (Scene10: divnop, no -fno flags; Scene08: divnop, SetupCut4/6 re-profiled, still exact) and writing
  loops plainly (for(i...) instead of next-trick/cursor loops). OptionGcXYGet 16->12. Lever: rows whose sidecar uses
  -fno-gcse/-fno-strength-reduce crutches can drop a lot when rewritten plainly under the TU's profile.
- Round 6 (~11:20Z). Rounds 5-6: no new matches; still_anime 30->25; GameLoop gated+recorded after main's
  GameMain re-profile (tip b85020cb). Parked ~20 mid rows (notes in claim ledger + sidecars). Mid lane's free rows are
  now mostly deep register-allocation ties; next: remaining fresh mid (MMcMkDirSub, SetLine, get_shortest_root,
  pad_stagesel) or deep lane. Trials: one compile stream (tb.py xargs -P 1) per main's CPU rule.
- Round 4 (~10:40Z). Round 3: _EventMeteorAnim MATCH (recorded tip 39f48680). Round 4: no match;
  _EventCatapultExec 30->17, set_camera_player 24->8, SetLightMotion re-profiled to 991111a (13), LevelContOfView 29 parked.
- Round 2 (2026-11-19 ~10:15Z). Round 2: no matches; general_object_clip2 34->28; parked ShiftOfView,
  draw_sheet, set_complement_pos (profile-blocked: best scores need a profile no exact TU sibling uses),
  move_to_target_org 12, CHumanObj ctor 33 (source in shared header 158_HumanObj.h).
- Tools: scratchpad `tr.py`/`tb.py` (Windows) push variants to guest `/home/dw2/dw2-cache/s3/t.py UNIT SRC NAME [show]`;
  tb.py runs a folder of variants in parallel and sorts by score. RTL dumps: add `--flag=-dg --flag=-dl` to t.py.
  Write variant files with newline='
'.
- GameLoop MATCH on branch `s3-gameloop-pending` (301277d0, profile 990721 + 991111-01-swap). Not recorded: waits for main
  to re-profile GameMain (Daniel's yes pending), then rebase onto main and gate normally.
- Check the profile first: `python -c` over the TU's exact sidecars; gate refuses a profile no exact sibling uses
  (an empty TU is fine). Override profile in trials with env T_COMPILE='[...]' (t.py/tb.py).
- Parked: Scene04 Init 18, Scene01 Init 13, check_chara_coregion 14, RunOpening 14 (sidecar notes list what was tried).
- Levers that worked: function-scope shared temporaries (square/degrees across phases) pin FP regs; reload a pointer
  (c = p->actor) to recover an original copy; move an address/pointer statement ahead of a packed value.
- Earlier levers: a single flag set after a block (reorg fills the branch delay slot from the target, so one
  assignment gives the original's duplicated stores, and fewer refs shift global-alloc priority); per-site helper
  variants where two inline call sites issue constants in different orders; store order inside crossjumped tails.
- greg/lreg priority = floor_log2(refs)*refs/live (refs weighted x2 inside loops); use the dumps to see which pseudo
  outranks which before guessing.
