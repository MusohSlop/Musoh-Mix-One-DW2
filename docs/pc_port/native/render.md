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

A draw goes into the GS thread's queue as a command (a mark quadword and the command's quadwords), in order
with everything before and after it. Since Step 6 (lane native-hw2) the queue carries only the renderer's commands:
draws, the drawing state that is no part of a material by name (`r_state`: target, depth buffer, scissor, origin,
texture alpha, fog colour, a transfer's set-up; `r_state_word` reads the game's words into it), a load's pixels and
what the draws are of. The GS thread keeps that state as named fields (`port/src/gs.c`, `render_material`,
`render_state`) and the GPU translator (`gs_gpu.h`) draws from it; there is no GIF tag, GS register or GS memory any
more. Textures come from the loaders' table (`texstore.c`), a target's picture used as a texture is a copy on the
host, and a load into a buffer's place goes into its target.

`DW2_NATIVE=render` sends what the native VU programs compute (`native_model.c`, `native_stage.c`) through the
renderer: `dw2_native_draw` reads the layout those programs leave their output in (as the vector unit left it
for the drawing chip) into draws. That reader goes when those files write `r_vertex` themselves.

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
