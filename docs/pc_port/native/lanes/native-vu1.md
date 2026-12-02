# Lane native-vu1: Step 6 for the remaining VU1 families, then the frame parity word

Read first: docs/pc_port/native/lanes/README.md (rules, the guest, baselines per main commit, the scratchpad rule),
NATIVE_PLAN.md sections 3, 7 and 10 and its Progress status block, docs/pc_port/native/lanes/native-stage.md (the
lane before this one did the same for the stage and the models: read its State and Log first, and follow its
method), docs/pc_port/native/layouts/inline_blocks.md, effects_2d.md and opening.md, docs/pc_port/native/effects/
(notes on the opening's scenes), docs/pc_port/native/memory/scratchpad.md, docs/pc_port/vu1_programs.md.

## Goal

1. **The remaining VU1 families off VU1 and the VIF**, as native-stage did for the stage and models: the arrows
   (`DrawArrow`, MPG_Start's DRAW_ARROW, `draw_arrow` in native_stage.c), the particles (`ParticleVu1`,
   `particle_run`, `dw2_native_particles`), and the C++ scenes' engines (`NoLightEngine`, `FixEngine`, the shadow,
   parallel and point engines, `dw2_native_engines`, `CEffect3D::AddChunkAlphaPacket`'s MSCAL 0x400) and anything
   else that still starts a VU1 program (the logs' "registers from other programs" count, `bridge_out`, and a census
   of MSCAL/MSCNT with `DW2_CHAINDUMP`). Their natives keep their inputs as named state set when their set-ups arrive;
   their builders (under the PC guard, both game_c and legacy twins) hand the natives data instead of VIF words; no
   fallback to the vector unit. Exit: no VU1 program starts in a US Free Mode run, the soak, and the whole attract
   opening (`DW2_GSCENSUS` / the chain dump show no MSCAL, MSCNT, MSCALF or UNPACK); frames identical and digests
   equal against main's baseline (`~/dw2-baselines/main/<sha>/`, `tools/pc_port/base_run.sh`); EU, FR, DE, JP Free
   Mode frames identical; the opening without a crash; every edited game unit matching the PS2 in five releases.
2. **The frame parity word** (`0x70003ffc`, memory/scratchpad.md): a variable `dw2_frame_parity` and a macro
   `DW2_FRAME_PARITY` for all ~140 readers in the game (under the PC guard) and `slot_now()` in native_stage.c and
   native_model.c, in one commit, with the five-release proof of every edited unit and the same A/B.
3. Report which `vu.c` and `dmac.c` functions have no caller left.

## Files

For this lane's run, **native-vu1 owns** `port/src/native_stage.c`, `port/src/native_model.c`,
`port/include/dw2_native.h` and the game units its items touch (AGENTS.md says so). Must not edit: `port/src/gs.c`,
`gs_gpu.h`, `render.c`, `render_pk.c`, `dmac.c`, `vu.c`, `port/include/dw2_render.h` (main's; main works on Step 5
there meanwhile). Need something from vu.c? Say exactly what in your brief's Log and the hand-back.

## Hand-back

Commits on `native-vu1` (merge main into it before the final A/B so the only difference is the lane's work), this
file's State updated, a Progress entry in NATIVE_PLAN.md on the branch, and a final message to main: what no longer
touches VU1/VIF, the test results, the vu.c/dmac.c functions with no caller left.

## State

- 2026-12-02: lane opened by main at the main commit it branches from. Nothing done yet.

## Log
