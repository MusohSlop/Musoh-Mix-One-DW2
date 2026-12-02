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

- 2026-12-02: lane opened by main at 493df6b8; merged main up to 1a110d69 (native-textures) before the final A/B.
- Done: the attract opening's C++ scenes off VU1 and the VIF (Log). Builders under the PC guard hand their data
  to port/src/native_stage.c as scene jobs (port/include/dw2_native.h), two MARKs a job; prim packets decoded at
  CModelData::Create; NoLightEngine, FixEngine, ShadowEngine, ParallelEngine, PointEngine and ParticleVu1 run at the
  MARK on their own memory and registers. No VU1 program start, UNPACK or MPG by the VIF in the opening;
  bridge_out and the VIF-started set-ups gone; DW2_SCENEHASH (per-program-run hashes). The opening repeats under
  DW2_LOCKSTEP (the clock-seeded rand and the real-time catch-up are off there), so it can be compared by tick
  frames and digest against a base with the same two fixes (main: take them, then record opening baselines).
- Left: rd() still reads a register lane no set-up has set from VU1's register file, which only the game's VU0
  code writes now (the models' fog in the title and character select, Log); the functions of main's files with no
  caller left are in the Progress entry and the hand-back.

## Log

- Measured (base 493df6b8, US lockstep, the opening, PAD=/dev/null): the opening ran 3,603 steps (52 without their
  picture) in 3,883 vertical blanks; the VIF started NoLightEngine (MSCAL 0, MSCNT 0xb8/0x210), FixEngine
  (0x100/0x358), ShadowEngine, ParallelEngine (0x10, 0x208/0x2d0) and ParticleVu1 (MSCAL 0x2000). A chain dump
  (vertical blank 2400, 60,000 VIF codes) shows the prim packets' shape: UNPACK V4-32 1 to TOPS + 0 (the GIF tag,
  NLOOP the vertex count), V2-32 n to TOPS + 1 (texture coordinates), V4-8 unsigned n to TOPS + n + 1 (colours),
  V3-32 2n to TOPS + 2n + 1 (positions and normals; skinned: V4-32 n positions with the weight, then V3-32 n
  normals), MSCNT; the batches' state as S-32 to TOPS + 273 (vertex mode) and V4-32 to TOPS + 274/282 (matrices);
  the scene block as V4-32 to qw 0-14 (RenderSceneSetup), 15-18 (an object), 19 (depth range or fog), S-8 to qw 15
  (the shadows' alpha). No masked unpack in the opening (the "masked S-32" of native-vu1's note are unmasked S-32,
  cmd 0x60, the vertex mode).
- Decided (agent): the engines and ParticleVu1 keep their own memory image, laid out as they read it (the scene's
  block at qw 0-19, a batch at TOP in the double buffer from qw 20 and 522), and their own register file (ER),
  filled only from the scene jobs, because their arithmetic is the vector unit's instruction by instruction
  (Daniel's decisions 1 and 3): naming every load would rewrite 1,500 lines of exact code without changing what is
  read; nothing else reads or writes that memory or those registers, and no VU register or memory is touched.
  (native-vu1 did the same for the arrows and the battle particles.)
- Decided (agent): a prim packet is decoded once, at CModelData::Create (dw2_scene_load), into its streams' places
  and forms; the data itself is read where it lies when the stream reaches the MARK, because the game can change a
  model's vertices and GIF tag after loading (CModelData::ModifyVertex, SetUseFog) and the DMA read them at the
  transfer. A frame's own vertices (an envelope's, a cloth's) are packets of the same kind, decoded when first met
  (a table by address, checked against the packet's words at every use).
- Decided (agent): a scene job is announced by two VIF MARKs in the upper words of a cnt tag without data (0x4c00 |
  slot << 12, then 0x8000 | index), because a frame has about 6,400 batches and one MARK holds 11 bits of index; TTE
  is on for every list of the opening (RenderSceneSetup sets it, and the PS2's own lists put VIF codes there).
  Builder calls with nothing written in between join one job, so a run of batches costs one tag: the lists are
  shorter than the PS2's.
- Decided (agent): the double buffer moves as vu.c's VIF moves it (TOP is TOPS at each program start, then TOPS =
  BASE + OFFSET when DBF was set, then DBF flips; the engine's upload sets BASE 0x14, OFFSET 0x1f6), because the port
  is the reference for pixel identity and the batches' state is uploaded only twice per run of equal states (the
  game's "repeats < 2").
- Decided (agent): the scenes are native with the "models" family (DW2_NATIVE), ParticleVu1 included (it was under
  "effects"), because the engines and ParticleVu1 share one memory and one double buffer; with "models" off the
  builders write the PS2's words as before (the packet path).
- Decided (agent): with the scenes native, CBaseScene::Create no longer uploads ParticleVu1 and the engines'
  DMA calls (which uploaded each engine before use) are gone: VU1's program memory keeps MPG_Start and the stage's
  code for good.
- Found (base against base, 493df6b8, US lockstep opening, PAD=/dev/null): the opening is not repeatable by tick.
  Two runs of one build drew different steps at the same tick (8 of the opening's 13 tick frames differ, its digest
  from tick 979 to 5478) and ran 3,603 and 3,601 steps (52 and 50 without their picture): the loading picture
  (scene 0) lasts as long as the loading, and a step goes without its picture when the machine took longer than a
  blank. After the opening the runs agree again when both drew the same number of steps (3,551 here). So the
  opening's tick frames cannot show a build's pixels against another's; the comparison is made per program run
  instead (below).
- Added: DW2_SCENEHASH=FILE (native_stage.c): for one program run in 64, chosen by its inputs, a line with a hash of
  what the program reads (its entry, the scene block qw 0-19, the batch at TOP, the batch's state at TOP + 273-285,
  the clip flags it carries on) and a hash of the GS packets it kicks (a packed ST's fourth word, which the GS does
  not read, left out). The same few lines patched into the base's engines (which ran from VU memory) give the base's
  side. Two builds must give the same outputs for the same inputs, whatever steps each drew.
- Tested (first piece, lockstep US opening, base 493df6b8 with DW2_SCENEHASH patched in against this branch):
  277,771 distinct program inputs seen in both runs, every one with the same output (in 13 one run also saw a
  second output for the same input, as the base does by itself 741 times: state the hash leaves out, the stale
  words of the output area); no "NOT DRAWN"; no VU1 program start by the VIF in the whole opening (start_note), and
  a chain dump of 60,000 VIF codes from vertical blank 2400 holds no UNPACK, MSCAL, MSCNT or MPG (MARK, DIRECT,
  FLUSH/FLUSHA only). Of the 246 distinct pictures of this branch at ticks 1000-3550 (every 10th), 93 are pixel for
  pixel one of the base run's (the rest show steps the base run did not show at those ticks). verify5: the 24 wave
  units that changed or include the two changed headers match in five releases; the 11 legacy units (13 functions)
  match in five releases.
- Found (Free Mode against main's baseline d01ccee3, with rd() reduced to the named state): every tick equal up to
  2555, then the simulation differs; 3 of 30 frames differ (the character select). The base's own log says why:
  "register vf 30 as another program left it", 5,373 times, before any stage set-up: in the title and the
  character select the models' fog reads vf30 lanes that no set-up sets and no VU1 program wrote (no program starts
  by the VIF in a Free Mode run): VU1's register file as the game's VU0 code left it (VU0 reaches VU1's registers
  at its addresses 0x4000-0x43ff; vu.c). So bridge_out goes (nothing runs on VU1 to hand registers to), but rd()
  keeps reading a lane no set-up has set from VU1's register file (dw2_vu1_vf_get, dw2_vu1_i, dw2_vu1_clip), counted
  and logged with the value; it goes when the VU0 side gives that state a name (main: vu.c, dw2_vu0.h).
- Found and fixed: with rd() as above the Free Mode frames were 30 of 30 identical but the digest still differed
  from tick 2555 on. The digest dumps at tick 6000 of the base and of this branch with the plane's 16 KB image
  buffer moved out of the game unit (it was a static array in CPlaneObj2::AddChunkNormalPacket's PC branch, which
  moved the game's own data) are byte for byte equal, and every tick's digest is equal: the plane now builds its
  rows in the frame's room (dw2_scene_room). Decided (agent): no PC branch of a game unit adds static data, because
  the game's data layout is part of what the digest compares.
- Found and fixed (the opening in real time, movies on): "a scene MARK without its job", because a step made without
  its picture builds its list again while the DMA still reads the other list, and the frames' four slots were taken
  in turn; on this guest (a software Vulkan) 2,875 of the 3,602 steps went without their picture. A frame's slot now
  follows the display list it is built in (the list's start). Then: the opening ended, no NOT DRAWN, no crash.
- Found (why the opening is not repeatable under DW2_LOCKSTEP, with main's note of the catch-up): StartOpening seeds
  rand with the disc drive's clock (srand(hour + minute + second)), and the opening's stage, time and weather and
  its scenes' randomness follow that seed; RunOpening's catch-up (PC guard) also leaves steps without their picture
  by real time. Fixed under the PC guard, both only with DW2_LOCKSTEP: the clock's hour, minute and second read as 0
  for the seed (StartOpening.c), and no step goes without its picture (RunOpening.cpp). The opening then repeats:
  3,603 steps, 0 without their picture, every tick's digest equal between builds. verify5: both units match in five
  releases. (Before this, two runs could be compared only with the clock frozen, LD_PRELOAD of a clock_gettime
  shim on the guest, kept out of the repository.)
- Found and fixed (the opening's particles, with the clock frozen): 5 of 30 tick frames differed from the base
  (CEffect3D's dust and sparks), deterministically. A logged dump of ParticleVu1's first inputs showed TOP holding
  garbage: the PC wrapper of g_MakeParticlePacketCNT passed its matrix (a class with a copy constructor, by value)
  on to the renamed PS2 body, and that second copy did not copy the rows. The PC branch is now inside the function
  and hands `matrix.rows` over directly. (The scene hash had not caught it: inputs that differ are not compared.)
- Tested (final, merged with main 1a110d69, US lockstep opening, PAD=/dev/null, base = main 1a110d69 with the same
  two lockstep fixes and the DW2_SCENEHASH lines): 43 of 43 tick frames identical, every tick's digest equal
  (12,931), the logged particle inputs identical; DW2_SCENEHASH: all 555,576 distinct program inputs of the base
  run seen in this branch's run with the same output (2 also saw a second output, which the base alone does 1,517
  times); no VU1 program start by the VIF, no NOT DRAWN. verify5: particle_matrix_cursor and particle_data_typedself
  match in five releases.
- Final (merged main 1a110d69, US, Linux guest): Free Mode (lockstep) against main's baseline 1a110d69 (recorded
  by this lane from a clean checkout): every tick equal (11,938), 30 of 30 frames identical, no VU1 program start by
  the VIF. The opening (lockstep, no DW2_SCENEHASH) against the base above: 33 of 33 tick frames identical, the same
  simulation; 3,603 steps, none without its picture; no VU1 program start, no NOT DRAWN. The opening in real time
  with movies (under the lock): ended, no crash, no NOT DRAWN (2,824 of 3,601 steps without their picture on this
  software-Vulkan guest). Lane run done (hand-back to main).
