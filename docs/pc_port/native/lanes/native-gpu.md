# Lane native-gpu: Step 6's port side (the display set-up, the renderer interface, gs.c folded into render.c)

Read first: docs/pc_port/native/lanes/README.md, NATIVE_PLAN.md sections 1, 3, 9, 10 and 15 and its Progress status
block, AGENTS.md's last section, docs/pc_port/native/lanes/native-hw.md (both runs: State and Log; what is left is
its items 7 and 8), docs/pc_port/native/render.md, docs/pc_port/native/effects/README.md (what the renderer
interface lacks), docs/pc_port/native/memory/registers.md and mirrors.md.

## Where things stand (main 8ffe73f5, code of 40b703d4)

dmac.c, the VIF, VU1, the GS register model, the GIF parser and the GS memory model are gone. render.c records a
frame's renderer commands; the render thread plays them; gs.c keeps the drawing state as named fields and its GPU
translator (`gs_gpu.h`) draws from them through the host's `dw2_gpu_api` (`port/include/dw2_host.h`, Vulkan in
`port/host_windows/vk.c`, also the Linux host). Textures come from the loaders' table (`texstore.c`). What is left on
the port side:

1. **The display set-up.** `gs.c` (disp_reg, frame_switch, the frame dump) and `gs_gpu.h` (gpu_frame, disp_rows,
   g_frame_rgb) still read PMODE, SMODE2, DISPFB1/2 and DISPLAY1/2 at 0x12000000 (the mapped page in ps2mem.c). The
   game writes them through the graphics library: `sceGsResetGraph`, `sceGsSetDefDBuff(Dc)`, `sceGsSwapDBuff(Dc)`,
   `sceGsPutDispEnv`, `sceGsSetHalfOffset(2)`, `sceGsSyncV`, `sceGsResetPath` (src/library/194-207_graphdev), and
   its own callers: 003_system (init_system, set_main_graph, SetGraphicMode, main_callback, set_main_callback,
   movie_endingfunc, init_pad), 013_padfunc/bInitPad, the opening (135_OpeningManager InitGraphics, InitOpening,
   RunOpening; 101_Scene00 OnHandleVSync), 164_effctlow's `g_InitPCRTC__FP10sceGsDBuff`, slot_B_cd_callbacks,
   slot_F222. Under the PC guard these call renderer functions that say what is shown (which target, which
   rectangle, the half-pixel offset, interlace and field, the blend of the two circuits as the translator uses it
   now), the port keeps that as named state, and nothing reads 0x12000000 any more; the graphdev units leave the PC
   link (pc_link.py's lists) once nothing calls them. This lane takes **every `sceGs*` symbol** `nm` still finds
   (28 at 40b703d4, and `g_InitPCRTC__FP10sceGsDBuff`): besides the display set-up, `sceGsPutDrawEnv`,
   `sceGsSetDefDrawEnv(2)`, `sceGsSetDefClear`, `sceGsExecLoadImage/StoreImage`, `sceGsSetDefLoad/StoreImage`,
   `sceGsSyncPath`, `sceGsVSCfunc/id`, `sceGsVersion`, `sceGszbufaddr`, the `sceGs*Mode` data; lane native-libs
   takes `sceDma*`, `sceGifPk*` and `sceVif1Pk*`. The feedback blur is **not** this lane's (Daniel: after
   Step 5, its own change): keep what is shown pixel-identical to today.
2. **`dw2_gpu_api` as the renderer interface** (Step 6 item 10, native-hw's item 8). Its calls already name targets
   by id; what is GS-shaped is the draw's flags (`dw2_gpu_draw`), `texture_copy`'s TA0/TA1/AEM conversion and the
   shaders' GS arithmetic. Make it the interface the renderer speaks (materials, blend, depth, alpha test, fog,
   clamps, by name), the GS's arithmetic kept where it defines pixels (the shaders' blend and alpha maths, as
   documented exceptions), and settings and diagnostics that mean nothing any more removed.
3. **Fold** `gs.c` and `gs_gpu.h` into `render.c` (or a renderer unit beside it with its own name): no file named
   for the GS, no `dw2_gs_`/`dw2_gif_`/`dw2_dma_` symbol, no GS register names in the port's interface. `gslib.c`
   and `render_pk.c` too if they are only the old shape.
4. Exit test: US Free Mode, soak and the opening against main's baselines of 40b703d4 (`~/dw2-baselines/main/
   40b703d4/{us_free,us_soak}`; for the opening, the lane baseline `~/dw2-baselines/native-hw2/91efbdaa/opening`,
   `PAD=/dev/null`, side by side if the opening's timing caveat in native-textures' Log bites): every tick equal and
   frames identical; EU, FR, DE, JP Free Mode frames identical (region_run.sh, against builds of 40b703d4); the
   Windows and Linux hosts build (Windows not run: Defender, see AGENTS.md); no read of 0x12000000 in the port
   (a grep and, if the page can go, ps2mem.c no longer maps it); every edited game unit matching the PS2 in five
   releases (verify5); CPU time per thread on the guest no worse than at 40b703d4 within the spread.

Work in steps that each keep the pictures identical (one change per commit, A/B against the baseline of the commit
before). The order is the lane's call; record it.

## Files

For this lane's run, **native-gpu owns** `port/src/gs.c`, `gs_gpu.h`, `render.c`, `render_pk.c`, `gslib.c`,
`texstore.c`, `port/include/dw2_render.h`, `dw2_host.h`, the hosts' renderers (`port/host_windows/vk.c`, its
shaders, the Linux host's renderer), `tools/pc_port/pc_link.py`'s unit lists, and the game units of item 1 (the
graphdev library units and their callers listed there). `platform.c`, `runtime.c` and `ps2mem.c` are shared: small
separate hunks. Must not edit: the game units of lane native-libs (its brief) except the ones listed in item 1;
`vu.c`, `native_vu0.c` (lane native-vu0b). Lane native-libs builds its builders on `dw2_render.h`'s present calls
(`r_draw`, `r_material`/`r_vertex`, `r_state_set`, `r_texture_game`, `r_object`, `r_send`): keep their meaning (add,
do not rename, while both lanes run). What in render.c only reads packets (`gif_scan`, `direct_scan`, `r_list_*`)
loses its callers as native-libs goes on: leave it until then.

## Hand-back

Commits on `native-gpu` (merge main before the final A/B), this file's State updated, a Progress entry in
NATIVE_PLAN.md on the branch, and a final message to main: what is gone, the exit test's results item by item, what
is left.

## State

- 2026-12-02: lane opened by main (branch `native-gpu` from 8ffe73f5, worktree `..\worktrees\native-gpu`).

## Log
