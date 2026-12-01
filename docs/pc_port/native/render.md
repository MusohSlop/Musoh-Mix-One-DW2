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

While part of every frame still comes as packets, a draw goes into the GS thread's queue as a command (a mark
quadword and the command's quadwords), in order with the packets before and after it. The GS thread plays it as
the drawing state and vertices it stands for (`port/src/gs.c`, `render_cmd`): the same as the packet it
replaces, so the picture is the same, and what it leaves set is what the packet left. That bridge goes with the
GS model in Step 6, when the renderer draws through the host by itself.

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
