# Lane native-hw: Step 6's end (the command list; DMA, VIF, VU1 and the GS model deleted)

Read first: docs/pc_port/native/lanes/README.md, NATIVE_PLAN.md sections 1, 3, 9, 10 and 15 and its Progress status
block (the "shape of Step 6" decision, the Step 5 decisions, the feedback blur decision by Daniel), AGENTS.md's last
section, the briefs and Logs of native-stage, native-vu1, native-scenes and native-textures (what is native now and
how), docs/pc_port/native/render.md, docs/pc_port/native/effects/ (README.md: what the renderer interface lacks),
docs/pc_port/native/memory/registers.md and mirrors.md (what waits on Step 6).

## Where things stand (2026-12-02, main at the lane's branch point)

Every VU1 program runs in C at a VIF MARK on named state (stage, models, arrows, particles, the opening's scenes);
no VU1 program is started by the VIF in Free Mode, the soak or the opening; the VIF stream of a frame carries MARKs,
DIRECT 2D packets (read by the 2D path into renderer commands) and FLUSHes. The renderer's commands go through the
GS thread's queue and are played as GS register writes (`gs.c`'s `render_cmd`) into the GPU translator (`gs_gpu.h`).
Textures and palettes come from the loaders' table (`texstore.c`), but for three target pictures (the crystals; two
in the opening's demo), which still read the GS memory model. One fallback reads VU1's register file: `rd()` in
native_stage.c for vf30.z of the title and character-select models, written only by the game's VU0 code
(native-scenes' Log).

## Goal (NATIVE_PLAN Step 6, items 1-10)

1. Tag `last-packet-renderer` at the branch point (a local tag; never push).
2. **The frame's command list**: the game thread records every draw, state word, texture load and native job of a
   frame in order (the 2D recorder of render.c generalised); `main_callback`'s `sceDmaSend` hands the frame's list
   to the render thread instead of starting a chain; data a command references is read when it is played (as now).
   No VIF MARK, no DMA chain walk.
3. **Delete** `port/src/dmac.c`, the VIF and VU1 parts of `vu.c` (the VU0 interpreter stays until Step 7.2's last
   primitives: the resident program's calls and INIT_REGS), `gslib.c`, and gs.c's GIF parsing and GS register model:
   the GPU translator is driven by the renderer's materials and vertices directly (pixel-identical: the same
   vertices, states and blending reach Vulkan). The three target-picture textures and the screen effects that read
   the picture (crystals, CEffect2D passes, grey-out, the display set-up) move to renderer operations
   (`r_copy_scene_to_texture`, targets, post passes; effects notes), so the GS memory model goes. The grey-out follows
   the game's own arithmetic (decided, its own commit with its picture differences listed). The feedback blur is
   **not** part of this lane (Daniel: added after Step 5, as its own change).
4. The game-side leftovers under the PC guard: InitVU's uploads, stage_mpg_send, particle_mpg_send, InitDrawVU1's
   packet, the sceVif1Pk*/sceGifPk*/sceDma*/sceGs*/sceDev* calls of 003_system, the two gVif1Packet buffers; the empty
   hooks `dw2_native_stage_code`/`dw2_native_model_code` (slot_E108, slot_A247); `rd()`'s fallback (give vf30.z of the
   VU0 code a name).
5. The host's GS-shaped API (`dw2_gpu_api`: targets by GS block, read/write, texture_copy with TA0/TA1/AEM) becomes
   the renderer interface; settings and diagnostics that mean nothing any more go (item 10 of the step).
6. Exit test (Step 6's, NATIVE_PLAN section 10): US Free Mode and soak against main's stored baselines (every tick
   equal, frames identical), the opening against a stored opening baseline (`PAD=/dev/null`; lockstep repeats it
   now), EU/FR/DE/JP Free Mode frames identical, Windows and Linux builds, no symbol matching `sceDma`, `sceVif1`,
   `sceGif`, `sceGs`, `dw2_gs_`, `dw2_gif_` or `dw2_dma_` in the linked image (`nm`), every edited game unit
   matching the PS2 in five releases, and performance no worse than `last-packet-renderer` (the Windows host's
   profiler, docs: the measurement in Progress; a run on Daniel's PC is not possible from the guest: measure CPU time
   per thread on the guest against the tag instead, and say so).

Work in steps that each keep the pictures identical (one family or one deletion per commit, A/B each against the
stored baseline of the commit before). The order is the lane's call; record it.

## Files

For this lane's run, **native-hw owns** `port/src/gs.c`, `gs_gpu.h`, `render.c`, `render_pk.c`, `dmac.c`, `vu.c`,
`gslib.c`, `texstore.c`, `native_stage.c`, `native_model.c`, `port/include/dw2_render.h`, `dw2_native.h`,
`dw2_host.h`, the host's renderer (`port/host_windows/vk.c`, its shaders) and the game units its items touch
(AGENTS.md says so). `platform.c` and `runtime.c` are shared: small separate hunks. Main only merges and tests.

## Hand-back

Commits on `native-hw` (merge main before each A/B), this file's State updated, a Progress entry in NATIVE_PLAN.md
on the branch, and a final message to main: what is deleted, the exit test's results item by item, what is left.

## State

- 2026-12-02: lane opened by main at 1607a527 (tag `last-packet-renderer`).
- Baselines of 1607a527 on the guest: `~/dw2-baselines/main/1607a527/{us_free,us_soak,opening}` (us_free 330 s, 12,948
  ticks; us_soak 700 s, 29,409 ticks; the opening PAD=/dev/null 420 s with `pads/opening_ticks.txt`).
- Order of work (decided, Log): (1) the frame's command lists beside the chain, a check mode, then lists by default;
  (2) the leftovers that feed the VIF without a list (InitVU's uploads, stage_mpg_send, particle_mpg_send, the GIF
  channel's raw sends SetGsRegster/set_dimx); (3) the opening's raw display lists recorded by their builders;
  (4) dmac.c replaced by the render thread's send queue; (5) the VIF and VU1 out of vu.c, rd()'s fallback named;
  (6) the GPU translator driven by materials (gs.c's GIF parser and register model out); (7) the target pictures and
  screen effects as renderer operations (the GS memory out); the grey-out as its own commit; (8) dw2_gpu_api.
- Done: (1) infrastructure (1129cd36, DW2_LIST, default the chain). In progress: (1) the check's findings, (2).
- Guest helpers (not in the repository): `~/nhw-gbuild.sh TAG` builds the synced tree as `~/wt/native-hw-TAG` into
  `$OUT/TAG/lin`; `~/nhw-grun.sh BUILD NAME SECS "ENV" [PAD] [TICKS]` runs it in lockstep into `$OUT/BUILD/ab/NAME`.

## Log
