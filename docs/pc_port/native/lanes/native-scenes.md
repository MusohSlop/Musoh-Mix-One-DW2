# Lane native-scenes: the opening's C++ scenes off VU1 and the VIF (Step 6)

Read first: docs/pc_port/native/lanes/README.md (rules, the guest, baselines per main commit, the scratchpad rule),
NATIVE_PLAN.md sections 3 and 10 and its Progress status block, docs/pc_port/native/lanes/native-stage.md and
native-vu1.md (the two lanes before this one: read their State and Log, especially native-vu1's "Measured" and
"Proposal" entries, which are this lane's starting point), docs/pc_port/native/layouts/opening.md and feffect2d.md,
docs/pc_port/native/effects/opening_scenes.md, docs/pc_port/vu1_programs.md.

## Goal

The attract opening's C++ scenes still start about 6,400 VU1 programs a frame through the VIF: NoLightEngine,
FixEngine, the Shadow, Parallel and Point engines, and ParticleVu1 through CEffect3D's MSCAL 0x400. Their batches
are the models' prim packets (`CModelData::SPrimData::packet`, built at load, sent by DMA REF) in UNPACK formats
V4-32, V2-32, V3-32, V4-8 unsigned and masked S-32 with STMASK, sent by about 35 builders (native-vu1's Log lists
them), mostly legacy units, with VIF codes in DMA tags.

1. Follow native-vu1's proposal: at `CModelData` load, decode each prim packet once into a native batch beside it
   (count, GIF tag, ST, positions, normals, colours, the envelope's weights); the builders record "camera and lights"
   (RenderSceneSetup), "engine E", "object matrix", "batch B of prim P" as jobs (announced by a VIF MARK until main's
   command list arrives, as the other natives' jobs are); the engines' and ParticleVu1's natives read named `scene`
   state, not VU memory or registers. Pixel-identical, the VU's arithmetic exactly (Daniel's decisions 1 and 3).
2. Then remove what has no caller left: `bridge_out`/`rd()` in native_stage.c, and report the vu.c accessors
   (`dw2_vu1_*`), `dw2_native_setup`'s hook, `dw2_stage_check` and `dw2_native_program_done` that can go (main
   removes them in its files).
3. Exit test: the whole attract opening (lockstep) with no VU1 program start (`start_note`'s census, a chain dump)
   and no UNPACK; its frames identical against main's build at the lane's branch point (the opening's tick frames,
   `PAD=/dev/null` with tick_ab.sh; record the base with base_run.sh or a run of the base build); the opening in
   real time (movies on) without a crash; US Free Mode against main's stored baseline unchanged; every edited game
   unit matching the PS2 in five releases.

## Files

For this lane's run, **native-scenes owns** `port/src/native_stage.c`, `port/src/native_model.c`,
`port/include/dw2_native.h` and the C++ scene and model game units of item 1 (AGENTS.md says so). Must not edit:
`port/src/gs.c`, `dmac.c`, `vu.c`, `render_pk.c`, `platform.c` (main's), and `render.c`, `gs_gpu.h`, `texstore.c`,
`port/include/dw2_render.h` (lane native-textures's for its run). Need a change there? Say exactly what in the
brief's Log and the hand-back.

## Hand-back

Commits on `native-scenes` (merge main before the final A/B), this file's State updated, a Progress entry in
NATIVE_PLAN.md on the branch, and a final message to main: what no longer touches VU1/VIF, the test results, the
functions in main's files with no caller left.

## State

- 2026-12-02: lane opened by main. Nothing done yet.

## Log
