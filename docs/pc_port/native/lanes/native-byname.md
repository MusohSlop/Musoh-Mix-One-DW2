# Lane native-byname: no VIF code or GIF tag read on the PC (section 1 item 1, the port side)

Read first: docs/pc_port/native/lanes/README.md, NATIVE_PLAN.md sections 1 (item 1), 10 (Step 6) and 15 and its
Progress status block, AGENTS.md's last section, docs/pc_port/native/lanes/native-initwords.md (State and Log: how
the census decides, the exceptions table) and native-lists.md (its "Left"), docs/pc_port/native/memory/packetwords.md
("Read on the PC": the work list), docs/pc_port/native/render.md, port/include/dw2_render.h, dw2_draw2d.h,
dw2_native.h.

## Where things stand (main, 2026-12-03)

Section 1 item 1 of the definition of done: "No DMA chain, VIF code or GIF tag is built or read at run time." The game
side is done but for the words the PC still reads (lane native-initwords: `tools/pc_port/packet_words.py` VERDICT
PASS, every remaining site an exception of class "read" naming its reader). On the port side:

1. **The natives read their inputs as packet words**: native_stage.c's `env_mark` (the stage program's MSCAL/MSCNT in
   the environment's last quadword), `brief_mark`, `lay_out` / `third` / `base_code` (the cells' GIF tags and EOP),
   `drawenv_mark` (the vertices' tag of the 10 quadwords), `draw_arrow` / `vm_kick` (the arrows' tag templates),
   `dw2_native_particle_env` and `sh_end` / `dw2_scene_block` (the particles' tag and register list), `sc_decode`
   (the cloth's and envelopes' UNPACK/MSCNT frame packets), `dw2_scene_image` (the plane's tag), render.c's
   `r_draw_env` / `dw2_render_play` (SetGsRegster's and gSetDIMX's records), `d2s_ref_locus`
   (include/dw2_setprim_rec.h: the trail's PRIM from its tag word), WriteFrameBuffer.cpp's `dw2_list_xfer` (a texture
   image's tag NLOOP). 42 sites in packetwords.md's "Read on the PC" table, each with its reader.
2. **The natives write their output as GIF data** that render.c reads back: `dw2_native_draw` / `gif_scan` (render.c,
   about line 255-391), fed by native_model.c (`draw_batch`, `emit`) and native_stage.c; the comment there says "It
   goes when those files write r_vertex themselves".
3. **The `native=` switch** (`DW2_NATIVE`, `dw2_native_on` in native_model.c and native_stage.c, host_linux.c's
   `ini_get("native")`) still selects families whose packet path is gone since Step 6 (the game's "natives off"
   paths are PS2-only since native-initwords).

## Goal

1. Every reader of item 1 takes its value by name (a field, an argument, a constant the reader knows: the program a
   stage environment starts is a property of the environment, the trail's PRIM is its primitive), then the words go
   from the game's PC branches (under the PC guard, PS2 text in the `#else`, verify5) and their rows from
   packet_words.py's exceptions table; the census stays PASS with fewer "read" rows, ideally none.
2. The natives emit draws (`r_vertex`, `r_draw`, the renderer's recorded forms) themselves; `dw2_native_draw` and
   `gif_scan` go, and any port code that builds or decodes a GIF tag or VIF code at run time with them.
3. `native=` / `DW2_NATIVE` / `dw2_native_on`: every family always on, the switch and its ini key gone (dw2.ini's
   defaults, docs that name it).
4. A port-side census for item 1: extend packet_words.py (or a sibling) so the final audit can check that port/src
   builds and reads no VIF code or GIF tag (decoders of tag fields: `& 0x7fff` NLOOP, `>> 47` PRIM, NREG/FLG fields,
   VIF opcode switches), with documented exceptions only where a file format carries such words (none expected).
   Add its verdict line to `tools/pc_port/final_audit.py` (new subcommand or a line in `source`).
5. Tests after every commit: lockstep A/B of the US 32-bit program against main's tree built beside it (both
   `DW2_DIGESTREL=1`, side by side): every tick equal and the frames identical (Free Mode 30/30; the opening's blur
   frames 2700/2800 vary between two runs of one program); the soak and the opening before handing back, the other
   four releases' Free Mode (standing5 or side by side), verify5 for every edited game unit, the census. The
   pictures must stay pixel-identical (Daniel's decision 1): the natives' draws must reach the renderer as the same
   vertices, states and blending.

## Files

**native-byname owns** port/src/render.c, render_gpu.c, draw2d.c, display.c, native_stage.c, native_model.c,
native_dev.c, port/include/dw2_render.h, dw2_draw2d.h, dw2_native.h, include/dw2_setprim_rec.h, the game units'
PC branches of the item-1 sites, tools/pc_port/packet_words.py and docs/pc_port/native/memory/packetwords.md, and
the `native=` lines of port/host_linux/host_linux.c (small hunk). Shared with lane native-m64-run (64-bit; it edits
game structure views, casts and port files for 64-bit): keep hunks small and separate, merge main often. Must not
edit: port/host_windows/posix.c, port/src/runtime.c, port/src/frame_parity.c, port/host_windows/settings.c (main's
this round), pc_link.py and the build scripts (native-m64-run's).

## Hand-back

Commits on `native-byname` (merge main before the final A/B), this file's State, a Progress entry in NATIVE_PLAN.md
on the branch, and a final message: what reads by name now, what is gone, the census (game and port) before and
after, the tests item by item, every "Decided (agent)".

## State

- 2026-12-03: lane opened by main (branch `native-byname`, worktree `..\worktrees\native-byname`).
- 2026-12-03, first run (commits on the branch: the Log's last entry has the tests):
  - **Goal 3 done**: `dw2_native_on`, `DW2_NATIVE` and dw2.ini's `native=` are gone (native_model.c, native_stage.c,
    host_linux.c, the Windows host's settings writer and reader in video.c and its README row; the game's three
    `dw2_native_on("stage")` calls in close_stage_base_data, draw_one_cell, flush_blocks). `dw2_scene_on()` stays,
    returning 1 (24 game units call it; see the Log).
  - **Goal 1, read by name now** (packet_words.py's read rows: 42 sites in 23 functions at the branch point, 17 in 11 now):
    SetGsRegster, set_dimx and the double buffers (`r_draw_state(pairs, n, has_prim, prim)` replaces `r_draw_env`;
    no tag in display.c's records, none in r_image_load_init/r_image_store_init: `image_qwc`), the opening's
    texture transfers (dw2_list_xfer: TRXREG and DPSM; AddTextureFromDIB writes no image tag), the trail's PRIM
    (InitLocusData, set_locus_tex_on, d2s_ref_locus), the round shadow's PRIM (a constant), the stage set-up's
    program (`DW2_STAGE_*` in init_env_packet, draw_briefing_object, draw_briefing_stage; env_mark), the arrows'
    model (InitArrow), the battle particles (set_vu1_part_obj) and the opening's particles (MakeParticleDataPS2):
    runs (`dw2_run`, port/include/dw2_native.h) where the programs copied GIF tags, drawn by `runs_draw`.
  - **Goal 2, partly**: the models (emit by name, the weapons' TEX0 a field), the arrows, both particle programs
    emit draws without a tag (runs_draw); native_dev.c (a VIF lister) deleted. **Left**: `gif_scan` /
    `dw2_native_draw` for the stage programs' kicks (THIRD, Stage_base_code, SECOND, FIRST, FOURTH, the clipper's
    sm_kick) and the scenes' engines (vm_kick in nolight, fixengine, shadow, parallel, point), with sc_decode.
  - **Goal 4 done (the tool)**: `tools/pc_port/port_words.py` and `final_audit.py port`: VERDICT FAIL with the left
    sites listed (they are Goal 2's rest), 0 faults in its table.
  - **Next** (in this order): the cells (draw_one_cell_image, FlushCells/close_stage_base_data/flush_blocks:
    runs in place of the two tags, EOP gone) and THIRD's kick through runs_draw; the stage file's blocks converted
    to runs when queued (dw2_native_ref's snapshot: a file-format reader, documented in port_words.py) so
    Stage_base_code, SECOND, FIRST, FOURTH and the clipper (its qw 67 template: set_stage_draw_env's vertex tag
    as a run) copy runs; the scenes: sc_decode's frame packets (CClothPrim, CreateEnvelope, CreateFlagData, the
    plane) as runs/fields, the engines' kicks through runs_draw; then gif_scan and dw2_native_draw deleted, the
    port census PASS; dw2_scene_on and the game's dead fallbacks after it.
- 2026-12-03, second run (commits c20af1cdd, 5dcedcd88 on the branch; the Log's last entry has the tests):
  - **Goal 2 done**: every native output is drawn by its runs' names (`runs_draw`); render.c's `gif_scan` and
    `dw2_native_draw`, render_gpu.c's `dw2_draw_native`, native_stage.c's `vm_kick` and the tag walks of `sm_kick`
    and `sh_end` are deleted. The stage: the cells (draw_one_cell_image) and the set-ups' vertex template
    (set_stage_draw_env, draw_stage_transparent, set_world_env) hold runs, the closers mark no EOP; the stage file's
    blocks' tags are read into runs at the MARK (`file_run`/`file_runs`); THIRD, Stage_base_code, SECOND, FIRST,
    FOURTH and the clipper copy runs. The scenes: a batch's tag at TOP (the model files' prims) is read into its run
    when laid out (`sc_lay`); the plane's and the flag's strips are runs by name in the game; the five engines kick
    runs, FixEngine and ShadowEngine name their primitive.
  - **Goal 4 done**: `port_words.py` / `final_audit.py port` **PASS** (0 sites outside 26 documented: the model and
    stage files' formats, the vertices' ADC bits, numbers of a tag's shape).
  - **Goal 1**: packet_words.py PASS, read rows 17 sites in 11 functions -> **5 in 3**: the scenes' frame vertex
    packets the game builds with an UNPACK (and an MSCNT): CClothPrim (include/141_ClothObj.h), CreateEnvelope,
    CreateFlagData's strip header; their reader is sc_decode.
  - **Next** (in this order): those five as by-name calls (a `dw2_scene_*` call naming the stream's place, count,
    format and continue, in AddChunk__9CClothObj, slot_D324 and the envelopes' AddChunk callers, the packets' VIF
    words guarded out: about 8 C++ units and a header that lane native-m64-run also edits); then `dw2_scene_on()`
    and the game's dead fallbacks (Goal 5: 24 game units call it).
- 2026-12-03, third run (from main 3b2708a2f; the Log's last entry has the tests):
  - **Goal 1 done**: packet_words.py PASS with **no "read" rows** (5 sites in 3 functions -> 0; its vif sites 30 -> 25).
    The scenes' frame vertices are streams the game names: `dw2_scene_stream(p, data, at, count, form, cont)`
    (port/include/dw2_native.h) in AddChunk__9CClothObj, slot_D324 (the cloth's shadow) and the envelopes' three
    AddChunk callers (CLightModelObj::AddChunk, CModelObj::AddChunk, CLightModelObj::AddChunkShadowPacket): this
    frame's n positions and n normals from the buffer's word 1, V3, to TOP + 2n + 1, then continued. CClothPrim's
    constructor (include/141_ClothObj.h lines 278-283 and 295, a PC branch inside the inline constructor) and
    CreateEnvelope (InitEnvelope__14CLightModelObj) allocate the buffers and write no UNPACK and no MSCNT on the PC.
    A flag's strip (CreateFlagData) holds `dw2_stream {form, cont, at, count}` where the PS2 had its UNPACK;
    sc_decode takes it by its fields (and keeps decoding the cloth file's and model files' packets: a file format,
    port_words.py's row).
  - **Goal 5 done**: `dw2_scene_on()` is gone (port/src/native_stage.c, port/include/dw2_native.h, dw2_scene_load's
    test) with the dead fallbacks behind it in its 24 game units: RenderShadow__10CBaseScene, CScene07::RenderScene,
    SR::RenderObject, SR::RenderStage, CClothObj::AddChunk, CPlaneObj2::AddChunkNormalPacket, CS::AddChunkFixObj,
    CS::RenderTriangleScissor (its DMA reference now in the `#else`), CSceneManager::RenderSceneSetup, the four
    ModelObj AddChunks, slot_A121, A171, D255, D285, D324, E18, F47, F48 (ref_prim's DMA reference), the trials
    unit call_header (F247), particle_data_typedself, particle_matrix_cursor. The PC branches keep only the scene
    path; the PS2 text is unchanged in the `#else`.
  - Censuses: packet_words.py PASS (0 outside, 0 read, 0 faults); `final_audit.py port` PASS (0 outside 26
    documented).
  - **Left** (for main): docs/pc_port/native/memory/pointers64.md (memory_report.py, native-m64-run's generator) still
    lists slot_F47/F48's ref_prim DMA words (rows 27-28), gone with the fallback: regenerate at the merge. Item 1's
    lane work is done; nothing is left in this brief's goals.

## Log
- 2026-12-03 (first run). Decided (agent): the per-change picture test is the renderer's command stream, not only the
  30 frames: both programs run with `DW2_SENDHASH=1` (render_gpu.c: a hash of the drawing thread's commands per
  lockstep tick) and every tick's hash must be equal in Free Mode (two builds that queue the same commands draw the
  same pictures, at every tick, not only the 30 saved). Measured first: base against a copy of itself, Free Mode
  12,479 ticks, 0 differ; the opening 11,839 ticks, 19 differ (lone ticks 1079 and 3583 and the blur window 2678-2802,
  the same command counts): the opening's hash, like its frames 2700/2800, varies between two runs of one program, so
  there a difference counts only outside that pattern.
- Decided (agent): `native=` removed from the Windows host too (port/host_windows/video.c's settings writer and
  reader, README.md's row), small hunks in main's files, because the goal names dw2.ini's defaults and that host
  writes them. `dw2_scene_on()` stays and returns 1: 24 game units call it, several of which native-m64-run edits now;
  their dead fallbacks go with the scenes' conversion (State, Next).
- Decided (agent): `r_draw_state(pairs, n, has_prim, prim)` replaces `r_draw_env(record)`: the callers say the count
  and the primitive (set_dimx 1 pair; SetGsRegster 1 pair and PRIM 0; the double buffers the count their record was
  set up with, kept by display.c per record, 22 with the clear). The records' tag quadwords are left empty (zero) on
  the PC: nothing reads them. The recorded reference keeps the record's address less 16 as what the draws are of, so
  the command stream is the same.
- Decided (agent): an image's texel quadwords are computed from the transfer's size and format (render.c `image_qwc`
  for r_image_load; WriteFrameBuffer.cpp `dw2_image_qwc` from TRXREG and DPSM for the opening's texture lists), the
  formula r_image_load_init had. Checked with a temporary comparison against the tag's NLOOP in Free Mode and the
  opening (no difference logged), then removed.
- Decided (agent): the trail keeps its PRIM by itself in the strip tag's place (InitLocusData writes 0x24c on the PC,
  set_locus_tex_on's PC copy turns bit 4, TME, on and off instead of bit 51 of the tag word; the game tests the bit
  itself, so the word stays the game's).
- Decided (agent): the stage set-up's program is named in the word where its MSCAL was (`DW2_STAGE_*`, whose numbers are
  env_mark's own); the MSCNT always followed the MSCAL in the same quadword, so `st_wait` and its check went.
- Decided (agent): runs (`dw2_run {count, kind, prim, last}`) stand where a program copied a GIF tag from its input
  into its output; the program reads the count from the run's first word as it read NLOOP, and `runs_draw` makes, run
  for run, the draws gif_scan made of the tags (pairs through r_state_pairs, vertices or quads into one draw with the
  run's primitive). Kinds: pairs, vertices (S T Q, colour, XYZF2) with or without a primitive, quads (a colour and
  four corners: the particles'). Done for the arrows, the battle particles and ParticleVu1; the stage programs and the
  engines next (State).
- Decided (agent): the model file's batch header (the vertex count and primitive in the GIF tag the model file
  carries) is a file format (NATIVE_PLAN section 1's "what stays"): read in two small functions (batch_count,
  batch_head), documented in port_words.py; the output carries them by name and emit() reads no tag.
- Decided (agent): port/src/native_dev.c (`DW2_MODELDUMP`, a lister of the model blocks' VIF codes for Step 1's
  loader) deleted with its two calls in draw_model_vu1's and draw_weapon's PC branches.
- Decided (agent): the port census is a text census of the sources as written (port/src, port/include, the hosts,
  include/dw2_*.h), by shapes (a tag's NLOOP/EOP/PRE/PRIM/FLG/NREG taken out or built, a VIF command taken out, the
  VIF codes' constants, register lists), with a table of exceptions by file, function and shape (numbers of the same
  shape: volumes, a vertex's ADC bit, register fields, addresses; the model file's format); a stale row fails it, as
  in packet_words.py. Its VERDICT counts what is left: FAIL until gif_scan's callers are converted.
- 2026-12-03 (first run, final tests at 077f8c922, main 938834423 built beside, both `DW2_DIGESTREL=1 DW2_SENDHASH=1`):
  US Free Mode 13,373 ticks every tick equal, 30/30 frames, 13,343 hashes all equal; soak 32,044 equal, 30/30,
  32,006 hashes all equal; opening 13,890 equal, 53/55 (2700/2800, the blur), 35 hashes differ, all in the blur's
  windows (2649-2809, 13341-13498) with equal command counts (main against itself: 19 such ticks). JP, EU, FR, DE
  Free Mode (region_run.sh, 330 s): 30/30 frames and every hash equal in each (10,335, 13,152, 13,391, 14,050), no
  float trap; digest every tick equal in JP, EU, DE; FR's from tick 2510 by a static data move only (dumps of tick
  3000: 510 words, all `.data` pointers, all by -0x1000). verify5: 10 wave units (close_stage_base_data,
  draw_one_cell, AddTextureFromDIB, WriteFrameBuffer, init_env_packet, draw_briefing_object, InitLocusData,
  draw_model_vu1, InitArrow, set_vu1_part_obj) and 6 legacy units (slot_A183, A92, A123, C02, E288,
  particle_data_typedself: 9 functions) match in five releases. packet_words.py PASS (read rows 42 sites in 23
  functions -> 17 in 11); port_words.py FAIL (43 sites in 24 functions at main -> 27 in 13; 0 faults in its table).
- 2026-12-03 (second run). Decided (agent): the stage file's blocks are read into runs at the MARK, after
  lay_segment, by the program's own layout (`file_runs(prog)`), not when queued: which program a block runs (and so
  where its tags lie: Stage_base_code's sets have three arrays and an optional group header, the others four arrays
  and three header quadwords always) is known only when the set-up job before it has run. The snapshot taken when
  queued is what is read, so nothing changes in time. `file_run` is the one reader of the files' tags (the stage
  file's and the model files' prims at TOP), documented in port_words.py as a file format; a quadword that is already
  a run (its second word a run's kind, where a GIF tag's bits 32-45 are zero) is left as it is, so the game's own
  data (the flag's strip) can give runs by name through the same path.
- Decided (agent): the run's fourth word is its flags (`DW2_RUN_LAST`: the program's output ends with it, what vm_runs
  stops at; `DW2_RUN_LIST`: the stage sets' list bit, which the file keeps in the tag's fourth word past its NREG
  registers and SECOND and FIRST test); the field was `last`. New kinds `DW2_RUN_COLOURED(_PRIM)` for
  Stage_base_code's vertices of two quadwords (colour, position): S and T 0 and Q 1, what gif_scan's register state
  held at a tag without ST.
- Decided (agent): the clipper kicks the length it wrote (`sm_kick(a, n)`: the empty run 1 quadword; the pairs' run, its
  two pairs, the vertices' run and three quadwords a vertex) where the PS2's XGKICK read tags to EOP; its first kick,
  the A+D tag with no loop and EOP, is an empty run of pairs (nothing drawn, as before; r_object still named).
- Decided (agent): FixEngine and ShadowEngine give their output run the primitive their LOI word carried as a tag's
  upper word (0x301e4000: PRIM 0x3c; 0x30224000: PRIM 0x44), by name (FIX_PRIM, SHADOW_PRIM); the register value
  itself is still computed (the programs' I and vf21/vf31 lanes as before).
- Decided (agent): `runs_draw(q, n, name, size)` takes the size r_object is given, so each caller names its draws as
  dw2_draw_native did (the stage: the job's quadwords; the arrows, particles and engines: the kick's).
- Decided (agent): the scenes' frame packets (CClothPrim, CreateEnvelope, CreateFlagData's UNPACK) are left for the
  next run with their read rows: by-name calls need about eight C++ units and include/141_ClothObj.h, which lane
  native-m64-run edits for 64-bit now; the port side's census passes with sc_decode documented as their reader and
  the model files' decoder.
- 2026-12-03 (second run, final tests at 5dcedcd88, main 22ae7f19d built beside (US) and main's builds of
  22ae7f19d in /tmp/base-22ae7f19d (JP/EU/FR/DE), both `DW2_DIGESTREL=1 DW2_SENDHASH=1`, side by side; main had not
  moved): US Free Mode 11,908 ticks every tick equal, 30/30 frames, 11,878 hashes all equal; soak 29,183 ticks equal,
  30/30, 29,145 hashes all equal; opening 10,723 ticks equal, 53/55 (2700/2800, the blur), 10,591 hashes of which 36
  differ, all in the blur's window 2657-2809 with the same command counts (main against itself: 19 such ticks in the
  first run). JP, EU, FR, DE Free Mode (region_run.sh, 330 s): digest every tick equal (10,690, 13,096, 12,705,
  13,019), 30/30 frames and every hash equal in each (10,660, 13,058, 12,667, 12,981), no float trap. The Windows
  host builds (port/host_windows/build.sh: dw2-us.exe, dw2.exe, dw2-launcher.exe; not run: Defender). verify5: the
  wave units draw_one_cell, close_stage_base_data, AddChunkNormalPacket, CreateFlagData and the legacy units
  slot_A182, A183, A185, A88 match in all five releases. packet_words.py PASS (read rows 17 sites in 11 functions ->
  5 in 3); port_words.py / `final_audit.py port` PASS (27 sites in 13 functions -> 0 outside 26 documented).
- 2026-12-03 (third run). Decided (agent): the frames' vertices are named by one general call,
  `dw2_scene_stream(p, data, at, count, form, cont)` (the stream's place, count, form and continue, as the second run's
  Next said), not a cloth-only call: the cloth's and the envelopes' streams are the same (2n V3 vectors to TOP + 2n + 1,
  then MSCNT) and the forms are the ones sc_decode knew. The buffers keep their layout (the vertices from word 1, so
  CLOTH_UPDATE_PACKET and the envelopes' writers are unchanged); word 0 and the words after the vertices are left
  unwritten on the PC (nothing reads them; the digest does not cover the heap). The stream is recorded as the one
  segment of an `sdec`, the same operation (SC_BATCH) the decoded packet was, so the MARK reads the same memory.
- Decided (agent): the flag's strip names its stream in its own first quadword (`dw2_stream`), because the cloth's
  AddChunk (and slot_D324) cannot tell a flag's texture packet from the cloth file's: both are an SClothTex record
  (address, quadwords), and no field of it says which. sc_decode takes a first word 1..5 (a stream's form; a file's
  packet begins with its UNPACK or a NOP 0) as the record, as file_run takes a run already written; `cont` sits in word
  1 and is 0 there, because SClothTex::VertexCount looks for the vertex count in word 1 first.
- Decided (agent): the stream's vertex count in AddChunk__9CClothObj and slot_D324 is taken as CClothPrim's constructor
  takes it (SClothTex::VertexCount: the texture packet's NLOOP, word 1 or 4; a small static helper over the unit's own
  view) rather than a new CClothPrim field, a structure whose views native-m64-run keeps.
- Decided (agent): CS::RenderTriangleScissor's shared tail (the batch's DMA reference after the PC's early return) moved
  into an `#else`, since the PC branch now always returns; the PS2 text is unchanged. slot_F47/F48's ref_prim keeps
  only the scene call.
- Decided (agent): one commit for Goal 1's last rows and Goal 5 (they touch the same PC branches: the cloth's and the
  envelopes' AddChunks); a first build with Goal 1 alone passed both censuses (vif sites 30 -> 25) before Goal 5 went in.
- Decided (agent): the opening's lone draw-hash ticks (2133/12824 and 3583/14274: one tick a loop, the same command
  counts) are run-to-run variance like the blur's windows: a second side-by-side run had tick 2133 equal and tick
  3583's two values swapped between the programs.
- Decided (agent): pointers64.md (native-m64-run's generated table) is not regenerated in this lane: its generator
  compiles every unit for x86-64 and that lane edits it now; its two ref_prim rows go at main's merge.
- 2026-12-03 (third run, final tests at 123df7b40, main 3b2708a2f built beside (US) and region builds of both trees
  (JP 2010, EU/FR/DE 2055 units, 0 failed), both `DW2_DIGESTREL=1 DW2_SENDHASH=1`, side by side; main had not moved):
  US opening 14,608 ticks every tick equal, 53/55 frames (2700/2800, the blur), 14,399 draw hashes of which 36 differ,
  all with the same command counts (the blur's windows 2667-2809, 13343-13492 and lone ticks 2133/12824, 3583/14274;
  a second run: 2133 equal, 3583's values swapped: variance); Free Mode 13,808 ticks every tick equal, 30/30, 13,778
  hashes all equal; soak 29,219 ticks every tick equal, 30/30, 29,181 hashes all equal. JP, EU, FR, DE Free Mode
  (region_run.sh, 330 s): digest every tick equal (8,464, 12,305, 12,582, 13,307), 30/30 frames and every hash equal
  in each (8,434, 12,267, 12,544, 13,269), no float trap. The Windows host builds (port/host_windows/build.sh:
  dw2-us.exe, dw2.exe, dw2-launcher.exe; not run: Defender). packet_words.py PASS (read rows 5 -> 0, vif sites 30 ->
  25); `final_audit.py port` PASS (0 outside 26 documented). verify5: 29 wave units and 14 legacy units (16
  functions) match in all five releases (the commit message lists them).
