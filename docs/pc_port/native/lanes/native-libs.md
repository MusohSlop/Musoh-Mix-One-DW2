# Lane native-libs: Step 6's game side (the builders record renderer commands; no sceDma/sceVif1Pk/sceGifPk)

Read first: docs/pc_port/native/lanes/README.md, NATIVE_PLAN.md sections 1, 3, 9, 10 and 15 and its Progress status
block, AGENTS.md's last section, docs/pc_port/native/lanes/native-hw.md (both runs; its item 9),
docs/pc_port/native/render.md, `port/include/dw2_render.h`, `port/src/render.c` (the list recorder: `r_list_*`,
`gif_scan`, `direct_scan`, `r_send`, the port's own `sceDmaSend`), and docs/pc_port/native/layouts/ (index.md and
the note of each family: the structures of the packet builders, written for this).

## Where things stand (main 8ffe73f5, code of 40b703d4)

The frame is a list of renderer commands played by the render thread (native-hw). But the game's 2D and effect
builders still build PS2 packets with the SDK's packet library: `sceVif1Pk*` (114 game files), `sceGifPk*` (10),
`sceDma*` (16), linked from the game's own library units (src/library: 215_libdma, 244-246_libvifpk, the GIF packet
units, 216-219 devvu/devvif). render.c reads those packets back into renderer commands (`r_list_*` notes what a
builder made; `gif_scan`/`direct_scan` turn GIF data into materials and vertices when played; `r_send` stands for
the DMA send). `nm` of the US Linux build at 40b703d4 finds 59 symbols matching the Step 6 exit test's patterns:
`sceDmaGetChan/Pause/Reset/Send`, 10 `sceGifPk*`, 17 `sceVif1Pk*`, and 28 `sceGs*` plus `g_InitPCRTC` (the
`sceGs*` ones are lane native-gpu's: the display set-up and drawing environment).

## Goal (NATIVE_PLAN Step 6, item 9: the game side)

1. Under the PC guard, each builder that calls `sceVif1Pk*` / `sceGifPk*` records what it draws as renderer calls
   (`r_draw` with `r_material`/`r_vertex`, `r_state_set`, `r_texture_game`, `r_object`; the layouts notes say what
   each packet's words mean), in the frame's order, instead of building a packet; `sceDma*` calls become the
   renderer's (`r_send` and its wait, or nothing where the list is recorded as it is built). Builders whose packet
   is kept and sent again over several frames (unit slots, inline blocks, menus) keep a recorded command list per
   slot instead (record once, replay). The PS2 branch of every unit is unchanged (verify5, five releases).
2. Work family by family (the layouts notes' families: fade, HUD, kanji text, menus, minimap, briefing, effects 2D,
   feffect2d, grey-out's packet, stage environment, unit slots, inline blocks, the opening's C++ scenes, 003_system's
   frame packet, the legacy slots A-G), each family one commit with its A/B. After the first family, write the
   pattern in docs/pc_port/native/layouts/index.md ("how a builder records under the PC guard") so a second lane can
   take half of what is left; say in the State which families are left.
3. When no game unit calls them, the packet library units and libdma leave the PC link (`tools/pc_port/pc_link.py`'s
   lists), and what in render.c only read packets (`gif_scan`, `direct_scan`, `r_list_*`, the port's `sceDmaSend`)
   is left without a caller: list it in the hand-back; main or native-gpu deletes it (render.c is native-gpu's).
4. Exit test: US Free Mode and soak against main's baselines of 40b703d4 (`~/dw2-baselines/main/40b703d4/{us_free,
   us_soak}`): every tick equal (a digest move of the game's static data by the port's size is a pointer shift:
   prove it as native-hw2 did, dumps of one tick) and 30 of 30 frames identical; the opening (`PAD=/dev/null`)
   against `~/dw2-baselines/native-hw2/91efbdaa/opening`; EU, FR, DE, JP Free Mode frames identical against builds
   of 40b703d4 (region_run.sh); every edited unit matching the PS2 in five releases (verify5; a release that failed
   before the edit may fail after it, shown at the parent); `nm`: no `sceDma`, `sceVif1`, `sceGif` symbol.
5. (Added by main, 2026-12-02.) NATIVE_PLAN section 15's final audit forbids any `nm` symbol matching
   `sce(Dma|Vif|Gif|Gs|Dev|Vu0|Vpu)`. Besides `sceDma*`/`sceGifPk*`/`sceVif1Pk*`, the US build of 40b703d4 links
   `sceDevVif0*` (Continue, GetCnd, GetErr, Pause, PutErr, PutFifo, Reset, Sync), `sceDevVif1*` (the same plus
   GetFifo), `sceDevVu0*` and `sceDevVu1*` (CheckBusy, Continue, Exec, Get/PutCnd, Get/PutDBit, Get/PutTBit, GetTpc,
   Pause, Reset, Sync): the library units 216-219. This lane takes them too: their game callers stop calling them
   under the PC guard (on the PC there is no VIF or VU to reset or wait on), and the units leave the PC link.
   `sceVu0*`/`sceVpu0Reset` are native-vu0b's; `sceGs*` are native-gpu's.

## Files

For this lane's run, **native-libs owns** the game units that call `sceVif1Pk*`, `sceGifPk*` or `sceDma*` (their
PC branches), the library units 215_libdma, 216-219, 244-246 and the GIF packet units, `tools/pc_port/pc_link.py`'s
unit lists (shared with native-gpu: small separate hunks), and a new port file for helpers the builders share if
needed (`port/src/draw2d.c`, `port/include/dw2_draw2d.h`, built on `dw2_render.h`'s calls). Must not edit
`render.c`, `dw2_render.h`, `gs.c`, `gs_gpu.h` (lane native-gpu) or `vu.c`, `native_vu0.c` (lane native-vu0b). A
needed renderer function: describe it in the Log and the hand-back, or put it in draw2d.c on top of the existing
calls. Where a unit also calls `sceGs*` (main_callback, the opening), edit only the packet-library lines; native-gpu
edits the `sceGs*` lines (hunk-separate merges).

## Hand-back

Commits on `native-libs` (merge main before the final A/B), this file's State updated, a Progress entry in
NATIVE_PLAN.md on the branch, and a final message to main: which families record natively, the results, what is
left, what in render.c has no caller.

## State

- 2026-12-02: lane opened by main (branch `native-libs` from 8ffe73f5, worktree `..\worktrees\native-libs`).

## Log
