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

## Log
