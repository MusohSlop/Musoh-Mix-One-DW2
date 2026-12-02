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

- 2026-12-02: lane opened by main at the main commit it branches from (6a06eaf2).
- Done, committed: the arrows and the battle particles off VU1 and the VIF (348e42c7); the frame parity word as
  `dw2_frame_parity` everywhere (4dea85d7). US Free Mode against main's baseline 6a06eaf2: every tick equal, 30 of
  30 frames identical, no VU1 program start by the VIF in the whole run (start_note's census). Five-release and soak
  results in the Log.
- Not done (moved to the back, see the Log): the C++ scenes' engines (NoLightEngine, FixEngine, Shadow, Parallel,
  Point), ParticleVu1 and CEffect3D's MSCAL 0x400. They run only in the attract opening (and its C++ scenes), where
  they are still started by the VIF (about 6,400 starts a frame); their natives still read VU memory and registers
  from vu.c. A proposal for main is in the Log.
- Next for whoever continues: the C++ scenes (Log: "Proposal"), then `rd()`/`bridge_out` and the vu.c accessors go.

## Log

- Decided (agent): the arrows' and particles' natives keep the vector unit's register file as the named state's
  `st` (vf lanes, I, clip flags) and write back exactly the lanes each program writes, because programs read
  registers other families left (DRAW_ARROW reads the camera vf04-07 that INITIALIZE or a stage set-up left; the
  models' fog reads vf30.z/.w, which DRAW_ARROW and the particles overwrite): the order-dependent overlap stays as on
  the PS2. ACC, Q and the integer registers are not carried between families (no program reads them before writing).
- Decided (agent): each program has its own memory image (`mem_arrows`, `mem_particles`), filled only from its jobs,
  because DRAW_ARROW and ParticleMpgStart read nothing but their own uploads (the arrow model at qw 0x1a8, the list
  from qw 13; the set-up's qw 0-16, which became the named `part_env`, and the batch at TOP + 1) and write their
  output before kicking it.
- Decided (agent): the particles' data is copied at the builder's call (a frame's snapshot), the arrows' read at the
  MARK, because that is what the PS2 did (particle_matrix_send / send_myself_vu1 copy by value into the packet;
  DrawArrow references gArrowModel and gArrowLW[frame] for the DMA to read).
- Decided (agent): InitArrow, set_vu1_part_obj and set_vu1_part_data still write the VIF words they put into the
  arrow and particle structures (they are the objects' PS2 layout, written once per object, read by nothing on the
  natives' path), because the packet path (DW2_NATIVE without effects) still sends those structures as they are;
  only the builders that put data into the frame's packet changed.
- Decided (agent): the frame parity word keeps the matched code's casts: `DW2_FRAME_PARITY` replaces the plain int
  reads and `DW2_FRAME_PARITY_ADDR` the address in every other form (volatile, unsigned, an int pointer kept in a
  local), because a different cast changes the PS2's code (volatile loads, signedness); on the PS2 both expand to
  0x70003ffc. Legacy units define the PS2 side inline (the PS2 check compiles them without include/).
- Decided (agent): check_hit_part, whose matched source lives outside this repository (artifacts/sdk_assisted), is
  overridden by the same code in port/src/frame_parity.c (pc_link weakens a game copy of a port function), because
  it reads the word and cannot be edited here; when that artifact moves into src/, it can use the macro instead.
- 2026-12-02, first piece (348e42c7): DrawArrow (game_c, the source of every release's link) hands the model and
  list as a job (`dw2_native_arrows_job`); particle_matrix_send and send_myself_vu1 (legacy slot_B_particlesend_v2,
  every release; the game_c twin of send_myself_vu1 too) hand the set-up and the batches (`dw2_native_particle_env`,
  `dw2_native_particle_blocks`). DRAW_ARROW and ParticleMpgStart run at the MARK with no vu.c register or memory
  read or written; the VIF's words only when effects are off. particle_mpg_send no longer tells the natives where
  the program is (the original again). A census of every VU1 start the VIF still makes (`start_note`, in the log).
  Tested: US lockstep Free Mode against 6a06eaf2: 13,718 ticks equal, 30 of 30 frames identical, no VIF start in the
  whole run; the opening (lockstep 300 s) ended without a crash; verify5 of the five edited units: all match.
- 2026-12-02, second piece (4dea85d7): `include/frame_parity.h`, `port/src/frame_parity.c`, 112 game files, the two
  natives' slot_now(). verify5: 65 wave units match in five releases (62 in Japan); 40 legacy units match in Japan
  and fail in the others exactly the claims they failed at 6a06eaf2. US lockstep Free Mode against 6a06eaf2: 13,870
  ticks equal, 30 of 30 identical; the arrows and the particles drawn natively; no VIF start. The opening: ended, no
  crash, no NOT DRAWN.
- Measured (the opening, lockstep, this lane's build): the VIF still starts NoLightEngine (MSCAL 0, MSCNT 0xb8/0x210),
  FixEngine (0x100/0x358), ShadowEngine (0x10/0x208), ParallelEngine (0x2d0), PointEngine (0x510) and, through
  CEffect3D's MSCAL 0x400, ParticleVu1 (0x2000): about 130,000 starts in the first 300 s. A chain dump of one frame
  (vertical blank 2400) holds 6,385 MSCNTs, each after UNPACKs of V4-32 (TOPS + 0, the count and GIF tag), V2-32
  (TOPS + 1), V3-32 and V4-8 unsigned (positions, normals, colours), and 344 masked S-32 UNPACKs with STMASK: the
  objects' batches are the models' prim packets (`CModelData::SPrimData::packet`, built at load and referenced by
  DMA REF), sent by about 35 builders (SR::RenderStage/RenderObject/RenderFloor, CS::AddChunkFixObj, the
  AddChunk/AddChunkNormalPacket/AddChunkAlphaPacket/AddChunkShadowPacket of CModelObj, CBaseModelObj,
  CLightModelObj, CHumanObj, CClothObj, CFixModelObj(2), CPlaneObj2, CEffect3D, CLocus, CSceneManager::RenderScene
  and RenderSceneSetup, CBaseScene::RenderScene/RenderShadow, CScene06/07/09::RenderScene, PostsetChunk,
  CCamera::AddChunk, CTextureManager::AddChunk, g_MakeParticle(Data)PacketCNT), most of them legacy units, in tag
  tricks (VIF codes in the DMA tags' upper words, REFS of an object's own matrix, CALLs of the engine's upload).
- Moved to the back (stuck on scope, not on a fault): the C++ scenes. Handing their data over as jobs means either
  an UNPACK decoder (formats, cycles, masks, rows) inside the natives reading the prim packets, which moves the VIF
  rather than removing it, or the models' prim packets turned into named vertex arrays at load (CModelData) and
  every builder above recording draws: a rewrite of the C++ scene renderer's packet building. Proposal for main
  (Step 6's command list): (1) at CModelData load, decode each prim packet once into a native batch (count, GIF tag,
  ST, positions, normals, colours, the envelope's weights) beside it; (2) the builders record "camera and lights"
  (RenderSceneSetup), "engine E" (the CALL), "object matrix" (the REFS of `obj`), "batch B of prim P" (the REF and
  PostsetChunk's MSCNT) as jobs; (3) the five engines' and ParticleVu1's natives read named state (`scene`: view,
  projection, lights, object matrix, flags; their registers in a register file of their own) instead of VU memory.
  Until then the opening's natives keep bridge_out/rd() and the vu.c accessors.
- Tested after both pieces (4dea85d7), lockstep on the Linux guest, each release's Free Mode pad (360 s) against a
  build of main at 6a06eaf2 run beside it: EU (PASS, every tick equal, 30 of 30 frames identical), DE (PASS, 30 of
  30), JP (PASS, 30 of 30), FR (30 of 30 identical; the digest differs from tick 2510 on only by group_def_data's
  link address, 0x1000 higher in this link because port data grew: the dumps at tick 6000 differ in 536 words, every
  one a pointer into group_def_data, each by exactly 0x1000). In every release the arrows and particles were drawn
  natively and the VIF started no VU1 program.
- Final build (after 4dea85d7: the engines' own memory buffer, comments): US soak (us_soak, 700 s, lockstep) against a
  build of 6a06eaf2 beside it: PASS, 29,423 ticks equal, 30 of 30 frames identical, no VIF start, the arrows drawn
  natively throughout; the opening (lockstep, 300 s): ended, no crash, no NOT DRAWN, the VIF's starts only the C++
  scenes' (above).
- vu.c and dmac.c: no function lost its last caller in this run. The VU1 accessors (`dw2_vu1_vf_get/set`, `vi_get/set`,
  `i`, `clip/clip_set`, `mem_get/set`, `micro_gen/micro_is`, `pc/pc_set`, `top`, `kick`, `acc_set`, `program_is`)
  are still called by native_stage.c for the opening's engines, ParticleVu1, CEffect3D's set-up and the edge
  (`bridge_out`, `rd`); the arrows and particles no longer call any of them. `dw2_vif1_data`'s callers are dmac.c and
  render.c (native_stage.c's stale declaration is gone). Once the C++ scenes are done, all of the above go, with
  `dw2_native_setup`'s hook in vu.c, `dw2_stage_check` in gs.c and `dw2_native_program_done`.
- After merging main (c0d440c8, Step 5's texture store check) into the branch (7516ab13): US lockstep Free Mode
  against main's baseline ~/dw2-baselines/main/c0d440c8 (recorded by this lane): every tick equal (12,720), 30 of 30
  frames identical, no VIF start. Lane run done (hand-back to main).
