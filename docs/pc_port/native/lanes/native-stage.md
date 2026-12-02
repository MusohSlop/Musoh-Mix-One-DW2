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
