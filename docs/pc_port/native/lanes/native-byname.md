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
