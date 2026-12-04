# The renderer interface

Native plan, Step 0.1 (docs/pc_port/NATIVE_PLAN.md). `port/include/dw2_render.h` is what the game's PC code and
the port's native drawing call; `port/src/render.c` implements it.

## A draw

A draw is a material (`r_material`) and vertices (`r_vertex`), after `r_object` has named what they are of (the
name pairs what two ticks drew, for the pictures between them).

- The material's fields come in groups (`R_SET_*`). A group that is not given stays as the draw before left it,
  as the game's drawing state does: a stage block sets its texture once and draws many strips.
- A vertex is the game's drawing coordinates in pixels, its depth (larger nearer, the game's own range until
  Step 6), its colour, its texture coordinate (a fraction of the texture's size with Q, or texels), its fog, and
  whether it only carries a strip on.
- A texture is a handle. During the packet period the game's data names a texture by the descriptor it holds
  for it (`r_texture_game`); Step 5 gives the handles pixels of their own (`r_texture_create`).

## The packet period

A draw goes into the drawing thread's queue as a command (a mark quadword and the command's quadwords), in order
with everything before and after it. Since Step 6 (lane native-hw2) the queue carries only the renderer's commands:
draws, the drawing state that is no part of a material by name (`r_state`: target, depth buffer, scissor, origin,
texture alpha, fog colour, a transfer's set-up; `r_state_word` reads the game's words into it), a load's pixels and
what the draws are of. The drawing thread keeps that state as named fields (`port/src/render_gpu.c`, `render_material`,
`render_state`) and the translator there draws from it through the host's `dw2_gpu_api` (a material by name, since
lane native-gpu); there is no GIF tag, GS register or GS memory any
more. Textures come from the loaders' table (`texstore.c`), a target's picture used as a texture is a copy on the
host, and a load into a buffer's place goes into its target.

What the native VU programs compute (`native_model.c`, `native_stage.c`) reaches the renderer as draws by name: the
models emit `r_vertex` themselves, the stage, arrow, particle and scene programs' output is drawn from its runs
(`runs_draw`; lane native-byname: no GIF data is read since its second run).

## Checked

2026-12-01, US, Linux build, lockstep:

- A Free Mode briefing and battle with `DW2_NATIVE=models,stage,clipped,effects,vu0`, against the same with
  `render` added: 30 of 30 frames identical, the same simulation (tools/pc_port/shot_compare.py,
  digest_compare.py). Every model, stage block, clipped block and arrow of those frames went through `r_draw`,
  between packet draws, at their depth.
- The opening with movies: 6.2 million native packets drawn as draws, none left as packets. (Its frames cannot
  be compared by number: the opening keeps time with the clock, not the ticks.)

## The game's 2D (Step 4)

`DW2_NATIVE=2d`: the port's `sceVif1PkRef` (`port/src/render_pk.c`) reads a packet the game hands to the frame
by reference, when it holds only drawing data behind VIF codes that pass it on (DIRECT) or wait (FLUSH, NOP),
into the renderer's draws at once (`dw2_render_direct`), and puts a mark in the frame's packet where the
reference would have been (`r_record_mark`; consecutive ones share a mark, since the game's packets have room
for their own references only). The stream plays the recorded draws when it reaches the mark. The reader takes
both of the layouts the game keeps its 2D in (a quadword a register, and a list of 64-bit registers) and passes
the drawing-state words that are no part of a material on as they are (`r_state_word`: the drawing area, its
origin and clip, the dither).

2026-12-01, US, Linux build, lockstep, a Free Mode run with every native family and `2d`: 30 of 30 frames
identical to the packet path, the same simulation. The census then shows, besides the renderer's draws, only the
double-buffer set-up (`gDBuff`), the briefing's stage environment (`Brief_stgenv`) and the texture uploads
(`LoadImageEnv` and two heap buffers). The opening adds the heap packets of its scenes, which carry pictures (image
transfers), `g_gsDBuff` and `g_sprite`.

The game's 2D still lays itself out as packets for the PS2's drawing chip, and the renderer reads that layout:
that reading is what is left of criterion 1 (section 1 of the plan) for 2D.

## The display (Step 6, lane native-gpu)

What the screen shows is named state of the renderer (`r_display` in `dw2_render.h`, `port/src/display.c`): the two
screens (screen 1 the game's double buffer, screen 0 and the write-back the feedback blur's, which is not drawn yet),
how they mix, interlace and field mode, each screen's buffer and rectangle. The game says it under its PC guard
through `r_display_put` (a display record of its double buffer), `r_display_word` (the feedback's words), the double
buffer's calls (`r_dbuff_init`, `r_dbuff_swap`, `r_half_offset`; the opening's `r_dbuff1_*`), `r_display_reset`,
and asks for the field and the blanks with `r_display_field`, `r_vsync`; `r_sync` waits for the drawing. It takes
effect at once (the render thread reads it when it shows a frame), as the display registers did. The game's records
(its double buffers, LoadImageEnv and the other image set-ups) keep their layout: the game's code reads and changes
their words, so the port fills them as the SDK's library did and reads them by name where they take effect
(`r_draw_state`, `r_image_load`, `r_image_store` in render.c; since lane native-byname with the word counts and primitive said by the caller, no tag read). No GS library unit is linked into the PC build and the
GS's register page (0x12000000) is not mapped.

Since lane native-libs (2026-12-02) the game's 2D builders say what their packets held as `port/include/dw2_draw2d.h`
calls (`port/src/draw2d.c`), which make the same draws this reader made; `render_pk.c` (the port's `sceVif1PkRef` and
the libraries' begin/close calls), `dw2_render_direct` and `direct_scan` are gone. `gif_scan` still reads the natives'
output and the draw environments' GIF data.

## The frame's command lists without packets (Step 6, lane native-lists)

Since lane native-lists (2026-12-02) nothing is written into the game's packets or display lists for the renderer:

- **The lists** (render.c) are kept per packet of the game's (`gVif1Packet`, `gPacket`) and per display list of the
  opening's (RunOpening's two, the loading picture's `g_displayList`, InitGraphics', WriteFrameBufferImmediate's on the
  stack: `r_list_begin`). An entry is a recorded piece (`r_record_mark`, `r_record_at`), a job of the natives
  (`r_list_job`, `r_list_mark`: its number) or a job of the opening's scenes (`r_list_scene`), with the place the game
  had written up to when it was added; a list is played in the order of its places when it is sent (`r_send`).
  main_callback sends a list that has entries (`r_list_entries`). The packet libraries are out of the PC link.
- **The opening's builders** (the C++ scenes' textures, effects, sprites, trails, fans and strips) say their blocks
  with draw2d.c's calls (`d2_list_begin`, `d2_ref`, `d2_direct`, `d2_image`, `d2_late`, `d2_list_end`); a block the
  old list referenced is said by a function of its unit when the list is played (`d2_late`), as the DMA read it then.
  The raw reader (`r_list_read_raw`, `r_list_tag`) and the check `DW2_D2CHECK` are gone.
- **Drawing-state records** (the double buffers' set-ups, `set_dimx`, an image load's set-up, the stage's register
  writes) are read as (value, address) pairs (`r_state_pairs`), not as GIF data; the model natives give draws.
- `DW2_SENDHASH=1` logs a hash of the drawing thread's commands per lockstep tick (`=TICK`: that tick's commands): the
  measure each step of the lane was compared with.

(Then `gif_scan` behind `dw2_native_draw` still read the stage, arrow, particle and scene natives' kicks as GIF data;
lane native-byname's second run took it out: below.)

## Reading by name (lane native-byname, 2026-12-03)

Section 1 item 1's port side. The `native=` switch (`DW2_NATIVE`, `dw2_native_on`, dw2.ini `native=` on both hosts) is
gone: every family is drawn natively, there being no other path since Step 6. What the renderer and the natives took
from GIF tags or VIF codes they now take by name:

- **Drawing set-ups** (`r_draw_state(pairs, n, has_prim, prim)`, which replaces `r_draw_env(record)`): the double
  buffers say how many words their records hold (display.c, by record; the library's tag quadwords are left empty),
  set_dimx hands its one dither pair, SetGsRegster its pair and the primitive it starts (PRIM 0). Image loads count
  their texels' quadwords from the transfer's size and format (`image_qwc`); the load and store records keep no tag or
  VIF code. The opening's texture transfers (WriteFrameBuffer.cpp `dw2_list_xfer`) count theirs from the transfer's
  TRXREG and DPSM; AddTextureFromDIB writes no image tag on the PC.
- **The trail** (d2s_ref_locus): the strip's PRIM is kept by itself in the strip tag's place (InitLocusData 0x24c;
  set_locus_tex_on turns its texture bit 4 on and off). The round shadow's PRIM is the constant 0x26d.
- **The stage's set-ups**: the program a set-up starts is named (`DW2_STAGE_*`, port/include/dw2_native.h) where the
  MSCAL and MSCNT were (init_env_packet, the briefing map).
- **Runs** (`dw2_run`, port/include/dw2_native.h): where a program copied a GIF tag from its input into what it drew,
  the game's PC data holds a run by name (a count of pairs or vertices, the primitive, the last run); the arrows
  (InitArrow), the battle particles (set_vu1_part_obj) and the opening's particles (MakeParticleDataPS2, ParticleVu1)
  are drawn from their runs by `runs_draw` (native_stage.c), draw for draw what `gif_scan` made of the tags.
- **The battle's models**: the model file's batch header (its vertex count and primitive, in the GIF tag the file
  carries) is read once per batch as the file's format (`batch_count`, `batch_head`), and the output names them; the
  weapons' TEX0 is a field.

Second run: the rest. The stage's cells and set-ups hold runs (draw_one_cell_image; set_stage_draw_env,
draw_stage_transparent and set_world_env's vertex template; no EOP at a batch's close), the stage file's blocks' and
the model files' prims' tags are read into runs when laid out at the MARK (`file_run`: the files' format), the plane's
and the flag's strips are runs by name; THIRD, Stage_base_code, SECOND, FIRST, FOURTH, the clipper and the scenes'
five engines copy and kick runs (FixEngine and ShadowEngine name their primitive), and `runs_draw` draws every
kick: `gif_scan`, `dw2_native_draw` and `dw2_draw_native` are deleted. `tools/pc_port/port_words.py`
(`final_audit.py port`) passes.
