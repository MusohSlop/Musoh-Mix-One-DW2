# Lane native-stage: Step 6 for the stage and the models (natives on named state, builders without VIF codes)

Read first: docs/pc_port/native/lanes/README.md (rules, the guest, the scratchpad rule), NATIVE_PLAN.md sections 3,
5, 6 and 10 and its Progress status block (the "shape of Step 6" decision), docs/pc_port/native/render.md,
docs/pc_port/native/model_format.md, docs/pc_port/native/stage_format.md, docs/pc_port/native/layouts/stage_env.md,
unit_slot.md and inline_blocks.md, docs/pc_port/vu1_programs.md.

## Goal

Today the stage's and the models' VU1 programs run as C (`port/src/native_stage.c`, `native_model.c`), but they
still take their inputs from VU1 registers and memory that the VIF fills from the game's packets (UNPACKs of
`set_world_env`, `set_stage_draw_env`, `init_env_packet`, `InitDrawVU1`, the cells' and models' blocks), and the
set-up programs (MulMatrix, Stage_initialize, Stage_Giftag_trans, INITIALIZE) leave their results in VU registers
for the drawing programs. Main's commit 1cdb96d1 started: `init_env_packet` hands its packet to the natives
(`dw2_native_env`), which put its matrices into VU memory without the VIF reading them.

1. **Named state.** Replace, in these two files, every `dw2_vu1_vf_get/set`, `dw2_vu1_mem_get/set`,
   `dw2_vu1_vi_*`, `dw2_vu1_i`, `dw2_vu1_acc_set`, `dw2_vu1_pc*`, `dw2_vu1_clip*`, `dw2_vu1_micro_*`,
   `dw2_vu1_program_is` and `dw2_vif1_*` the stage and model families use by named native state: the world-to-screen
   and clip matrices and the fog of `set_world_env`, the MulMatrix products of an env, the camera and depth range of
   `InitDrawVU1`, and so on, each set when its set-up arrives in the stream and read by the drawing natives. Keep the
   VU's arithmetic exactly (pixel-identical, Daniel's decision 1).
2. **No fallback to the vector unit** for these families: where a native cannot draw a batch today it hands it to
   the VU; measure how often (logs say 0 in the runs so far) on all five releases; once 0 everywhere, the fallback
   paths go, with a loud log line if one is ever needed.
3. **Builders without VIF codes** (game units under the PC guard): `init_env_packet`, `set_world_env`,
   `set_stage_draw_env`, `set_mipmap_off`, `set_alphatest_on(2)`, `set_draw_ministage_env`,
   `draw_general_object_one`, `draw_stage_transparent`, `draw_one_cell`/`FlushCells`/`close_stage_base_data`, the
   briefing map, `draw_model_vu1`/`disp_unit`/`InitDrawVU1`, the weapons: each hands the natives its data (a pointer
   and a kind, read when the stream reaches it, as today's MARK jobs are) instead of writing UNPACK/MSCAL/DIRECT
   words. Several exist twice (a `game_c` unit and a legacy `slot_A*` unit; the US link takes the legacy ones for
   most): change both. Until main's command list replaces the VIF stream, a job is still announced by a VIF MARK.
4. Exit test: a US lockstep Free Mode run and soak, and the opening, with frames identical and the same tick digest
   as main at the lane's branch point (compare also two runs of the base: lockstep is repeatable on main since
   2026-12-02 but for a few ticks around character select); the same Free Mode on EU, FR, DE and JP (pads in
   tools/pc_port/pads/); every edited game unit matches the PS2 in five releases (verify5.sh); the stage and model
   families call no `dw2_vu1_*`/`dw2_vif1_*` function.

## Files

For this lane's run, **native-stage owns** `port/src/native_stage.c`, `port/src/native_model.c` and the stage and
model game units above (AGENTS.md says so). May add declarations to a new `port/include/dw2_native.h`. Must not
edit: `port/src/gs.c`, `gs_gpu.h`, `render.c`, `render_pk.c`, `dmac.c`, `vu.c`, `port/include/dw2_render.h` (main's).
If a function of `vu.c` is needed (a new accessor, or one to go), ask main with a message saying exactly what.

## Hand-back

Commits on `native-stage`, this file's State updated, a Progress entry in NATIVE_PLAN.md on the branch, and a final
message to main: what no longer touches the VU/VIF, the test results, and which `vu.c`/`dmac.c` functions have no
caller left.

## State

- 2026-12-02: lane opened by main at the main commit it branches from. Nothing done yet.

## Log
- 2026-12-02 (lane, first piece, being tested): named state and builders' jobs. `native_stage.c`: jobs of kinds
  cells, env, draw environment, GS register writes, camera, each announced by a MARK 0x4000 | slot << 12 | index;
  named state `denv` (set_stage_draw_env's qw 98-107) and `st` (what Stage_initialize, MulMatrix and INITIALIZE leave
  in vf01-31, I, the clip flags, the program at START); the drawing programs read `st` (rd(), rd_I(), rd_clip());
  the clipper's memory is its own with SCRNCLIP2 at qw 104-107; the blocks are laid out from zero, not from VU
  memory; nothing is fed to the VIF after a batch. The edge with the vector unit's registers (`bridge_out` before any
  other program start, `rd` taking an unset register from vu.c, counted) is the only place the stage and models
  touch vu.c, plus the set-ups a builder outside the lane still starts through the VIF (CEffect3D's MSCAL 0x400).
  Builders under the PC guard hand data (`dw2_native_env`, `_drawenv`, `_direct`, `_gs`, `_initdraw`), which write
  the VIF's words only when the family is off (DW2_NATIVE without stage/models). `native_model.c`: camera from
  InitDrawVU1's job copy, fog from the named vf30 (`dw2_native_fog`), no fallback to the vector unit at the MARK
  (logged "NOT DRAWN"), DW2_NATIVECHECK gone (stubs kept for gs.c/vu.c). Committed 605a9eee (US A/B passed, verify5 passed on the 15 units).
- 2026-12-02 (lane, second piece, 48f261d2): the cells without UNPACK words: with the stage native, draw_one_cell
  writes each cell as the program reads it at TOP (21 whole quadwords), FlushCells/close_stage_base_data/
  flush_blocks close the batch with the count (`dw2_native_cell_image`); and the clipper's qw 67 fix (Log).
- 2026-12-02 (third piece, dc054e82): draw_weapon's DIRECT TEX0 as a weapon job (`dw2_native_weapon_tex`).
- Tested at dc054e82 against the branch point 5257fb3c (lockstep, Linux guest): US us_free (battle frames
  identical, the rest as base against base), US us_soak 600 s (PASS, 13 of 13 frames identical), FR fr_free (13 of
  13 identical; digest differs from 2484 only by group_def_data's address, 0x40 lower in this link: dump compared),
  JP jp_free (13 of 13 identical; digest differs from 4944 on only by group_def_data's address, 0x40 lower:
  518 words at the dump of tick 6000, and at 4821-4831, a loading spot), EU eu_free and DE de_free (PASS, the same
  simulation; 13 of 13 identical). No NOT DRAWN line in any run. verify5: all 18 edited units match in five
  releases.
- NEXT (a fresh session can continue from here): after the guest is back (its /tmp is gone: rebuild the base from
  ~/wt/native-stage-base or `git archive 5257fb3c`, copy discs one at a time from pc-windowsgamefiles), run
  EU and DE free (pads eu_free, de_free; scratch script region_ab.sh in the lane's scratchpad folder), the JP
  digest dump at tick 6000 (DW2_DIGESTDUMP), and the opening (attract with movies, real time, under the lock:
  no crash, no NOT DRAWN). Left by design: the unit packet's prebuilt VIF words (built once, read as data), the
  models' game-thread path to the vector unit (shape / no camera: logged, none seen), the set-ups CEffect3D still
  starts through the VIF (MSCAL 0x400; logged, read from the named draw environment), the parity word.


## Log

- Measured (base, branch point 5257fb3c, US lockstep Free Mode 330 s): the natives' own counters say no stage block,
  env set-up or model went to the vector unit ("to the vector unit 0 (program), 0 (shape)", "0 through the VIF").
- Decided (agent): the builders keep writing the PS2's VIF words for the packet path, but only through the port
  (`dw2_native_env` and the others write them when the family is off) because the packet path is the reference
  until the VIF goes (Step 6); the game units under the PC guard write only data.
- Decided (agent): BASE/OFFSET stay in the MARK quadword of set_stage_draw_env's and InitDrawVU1's jobs because the
  families still on the VIF (particles, engines, arrows) share the double buffer; the MSCAL flips they replace are
  undone by OFFSET in every one of them.
- Decided (agent): the named register state keeps the vector unit's overlap (INITIALIZE loads the camera into the
  same fields as MulMatrix's products) because a program reads registers, not meanings; per-lane ownership tells
  what was set here; anything else is fetched from vu.c and counted.
- Decided (agent): DW2_STAGECHECK no longer covers the stage's batches and set-ups, DW2_VUSETUP no longer applies
  to them, and DW2_NATIVECHECK is gone, because the vector unit no longer receives their data; the proof is the A/B
  against the branch point (frames and digest) on five releases.
- Decided (agent): set_stage_draw_env's DIRECT block (FOGCOL, TEST, TEXA, TEX1, ALPHA) goes to the GS through the
  same job kind as the Stage_Giftag_trans writes (a kick, PATH1) because only its content reaches the GS.
- Decided (agent): what Stage_Giftag_trans leaves in vf25-28/vi02/vi03/TOP+0x106, MulMatrix's ACC/vi01/vi02/vi15,
  Stage_initialize's qw 67 and INITIALIZE's qw 383/vi02/vi14 are not kept because no program reads them before
  writing them (MulMatrix rewrites vf25-28; the native models take the depth from their job).
- Found (A/B, 2026-12-02): the first piece (605a9eee) drew the clipper's polygons with a wrong GIF tag: their tag is
  qw 67 of VU memory, which Stage_initialize copies from qw 99 and DrawScissorPolygon only gives a count; the
  first piece dropped that copy as unread. Seen as a grey shape at the bottom of US battle frame 7800 (base against
  base identical there). Fixed: `st_qw67`, put into the clipper's memory with SCRNCLIP2.
- Main's note (2026-12-02): native-memory proposes `dw2_frame_parity` for the parity word 0x70003ffc read in
  slot_now() of both files; left for after this lane's work (it needs the five-region proof of ~140 units).
