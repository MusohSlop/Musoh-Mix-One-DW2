# Handoff: s4

Session s4 works in `F:\Claude Decomps\DW2\worktrees$1` on branch `matching-s4`, guest checkout
`/home/dw2/wt/s4`, guest scratch `/home/dw2/dw2-cache/s4/`. Read `docs/WORKFLOW_V2.md` and `AGENTS.md` first.

## Lane

deep (`claim.py next --lane deep`), then `--lane any`, then `--parks` with a new lever. Effort high (xhigh test ended).
45-minute cap per row unless the score is still falling fast. set_charsel / set_pc_pos belong to s5: skip them.

## Start

1. `python -B docs/wf/claim.py whoami` must print `s4`.
2. `python -B docs/wf/vm.py setup` once, then `python -B docs/wf/claim.py next --lane far --n 3`.
3. Work each claim under its cap, install MATCHes, commit, `docs/wf/gate.py`, then `gate.py --record`.

## State (update every round)

- Round: 32 next. Round 31: get_target_unit EXACT (label device); overwritten-integer address lever (WriteFrameBuffer 86, CScene08 139). Round 30: stgclear3_init, write_char, LoadClut0ToAdr (005 re-profiled to swap), get_next_field and CheckInFobj (FAKEMATCH block-boundary label) EXACT; SetViewOneShot 2, init_charsel 207, CreateFlagData 174. Round 29: TITLE_Init, init_fade, load_start_player_data, SMES_StartMess, init_comalgo (016 TU re-profiled to divnop+swap), OptionOpEdCommonPut, set_minimap_unit_unit EXACT; move_comalgo 4, check_near_unit 53. Round 28: cavalry EXACT (Daniel yes); -fno list closed (Bri_main 1244, CollideWithParticle 51 divnop); KCNT_DrawCount 106, MKNJ_DrawName 133, OCommandMsgOnOff 33, CollisionDetectLine 108, check_near_group_detour 29. Round 27: CalcPolyCamera, EINF_DrawBan, OptionSetAnimeCommandFade, MKNJ_InitTex, DMES_InitFont, AddPlanePacket, InitFeedBack EXACT (last five on allowed profiles, main: no row keeps a -fno crutch); init_texture_buffer 22, RenderTriangle3 348, ShiftOfView 14, still_gtmake 24. Delete trial dirs of banked or parked rows (main rule). Round 26: CScene04::Init and LoadClut0 EXACT; CalcPolyCamera 8, CScene08 144, get_next_field 52. Round 25: CScene10::Init and check_can_action EXACT; cavalry match pending Daniel; set_stagesel 35, ShiftOfView 19. Round 24: OptionAnimeCommandTSMove EXACT (s3 helper), RenderTriangleScissor 36 (28 olddor). Round 23: CRYSTAL_MakeCubePacket EXACT; set_effects 1, init_minimap 848, KMakeSp 323, chk_column_plane 25. Round 22: ScissorTriangle 10 (2 divnop), set_effects 11, init_farscene 109; several rows diagnosed (s4_r22 keys). Round 21: AddChunkNormalPacket, load_stage_texture, UpdateCobj EXACT; ClothObj 47, set_effects 25. Round 20: draw_minimap EXACT (FAKEMATCH inline), init_farscene 118, chk_column_plane 27, set_effects 29, KMakeSp 366 (profile 990721), ScissorTriangle 49, RenderTriangleScissor 56. Helper briefs must forbid writing into the guest checkout. Round 19: helpers matched set_to_unit_group, ExecEvFireSmokeShipOne, set_motion_effect, SetULine; standing approval for more helpers (Daniel 17:45Z). Round 18: dprint EXACT (olddor + decl move), chk_column_plane 67, ACN lead in s4_r18. Round 17: KPutsVifTrans 31 (helper), set_to_unit_group 101, AddChunkNormalPacket 203; climbs on already-climbed rows gave nothing. Decision 9 standing approval for profile/header/tool changes (main lands header/tool diffs). Round 16: helper found set_minimap_unit_map MATCH needing nomem ee_copy16/sincos header variants (held for main), get_next_field 78, init_minimap 905. One helper subagent allowed (Daniel 15:45Z, WORKFLOW_V2 decision 5). Round 15: RenderTriangleScissor 221->190, init_farscene 444->382 (climbs), KMakeSp parked at 467. Round 14 cut get_next_field 239->92 (parked; per-arm flags reads + climbs). Round 13 cut set_to_unit_group 218->131 (parked) and parked chk_column_plane 222 (no gain). Round 12 (high effort) narrowed KPutsVifTrans 627->239, ScissorTriangle 277->137, AddChunkNormalPacket 240->209 (all parked, s4_r12 keys). Round 11 note: Rounds 10 and 11 on the giant lane banked nothing, so per main (12:45Z) s4 goes back to deep at default effort unless main says otherwise. ChaseOfView parked at 155 (s4_r10), SetupObjects__8CScene00 parked at 929 (s4_r11). Bri_main and Bri_init use 990721-divnop, which no exact sibling in 060_briefing uses, so a match would have to come under a sibling profile (990721, no divnop). Rounds 6-11 parked rows carry s4_r6..r11 notes.
- Cross-jump lever (ChaseOfView): two copies of an inline helper tail are merged unless their asm comes from different source lines; give each copy its own helper (one with ee_vadd_xyzw, one with EE_VADD_XYZW). Keep the helper inline: its locals sit in a BLKmode inline-frame temp, a statement macro's block local is a TImode temp and lands in another slot.
- Frame-address args (`f(a, step)` repeated) get CSE'd into s0 by our build; the original rematerializes them.
  Reported to main; do not spend more time on it in a row.
- Round reports go in docs/local/round_reports/s4.md (commit with the round's work); main reads them from disk.
- set_interpolate_motion and the re-profilable deep rows (init_comalgo, set_pc_pos, set_charsel, MKNJ_DrawName,
  KCNT_DrawCombo) belong to s5 now.
- Earlier parks (s4_* sidecar keys): set_interpolate_motion 23 and AddStripSpr 50 (profiles no exact sibling
  uses); OCommandMsgOnOff 150; Create 22 (C++); Update__9CClothObj 199; set_motion_effect 109;
  OpenGobjectFile/CheckInvolve (disallowed -fno flags); SetULine 60; KPutsLoop 66.
- Permuter perm-cin (-j2, 20 min) may still be running; check output-* before reusing the dir.
- Effort: Daniel wants s4 at xhigh for a few rounds; the session cannot raise its own effort, so main or
  Daniel sets it.
- Before claiming: check the unit profile is used by an exact same-TU unit (queue rows are not filtered).
- Levers that worked: counters stepped in the for increment with the start value before the loop (pad_charsel);
  re-read fields instead of m2c temps and plain if/else-if instead of m2c gotos (set_effects); reuse a dead int for a
  later value (set_stagesel, permuter find); function-scope shared float temp reused as a call argument elsewhere gets that
  arg register's preference (f12); SDK SCE_GS_SET_PRIM macro instead of a typed helper restores OR-constant
  grouping; bitfield stores in the sibling's order (DBP, DBW, DPSM) via a field view; for loop instead of
  guarded do-while flips counter/giv registers.
- Indexing an array inside a loop (maindata.army[side^1][k]) instead of a walked pointer lets loop.c
  rematerialize a base the way the original does; ternary polarity (x==0?b:a) flips movz/movn.
- Mixed *pkt++ / pkt[k]=..;pkt+=n store groups steer packet givs (scratchpad ass_climb.py climbs them).
- Permuter: tools/permute.sh FUNC trial.i DIR flags; run /home/dw2/tooling/permuter/.venv/bin/python
  .../decomp-permuter/permuter.py DIR -j6 under timeout; never pkill with a pattern that matches the ssh line.
- fold_truthop merges `!(v&1)||!(v&2)||!(v&0x80)` into one mask test: write separate goto tests, but
  not inside an inline helper (labels keep address-taken locals in memory).
- After main moves proof_base, `git merge main` into matching-s4 before gate.py.
- Windows wrappers (scratchpad, recreate if lost): t.py UNIT SRC NAME [--ovr PROFILE] scp's one source and runs gt.py; b.py UNIT VARIANTS.py TAG [PROFILE] runs gb.py -j 1. Keep their temp copies OUT of src/. Own hc3 copy: /home/dw2/dw2-cache/s4/hcx/hc3.py (repo = /home/dw2/wt/s4; sync first).
- Tools: guest gt.py/gb.py (pass `-j 1`: one compile stream) (guest batch compile + diff, `/home/dw2/dw2-cache/s4/gb.py UNIT VARIANTS.json TAG`);
  write variant sources with newline='
' (Windows Python writes CRLF otherwise).
