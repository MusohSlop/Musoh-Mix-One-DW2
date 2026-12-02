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
- Done: (1) the lists (1129cd36, 5cb7ac4d: default on), (2) (5cb7ac4d), (3) read where sent (599cfcea), (4) dmac.c
  deleted (f0a64e7e), (5) VU1 and the VIF out of vu.c, vu_compile.py out of the build (11157668), the lists' GIF
  data through the renderer (dbc52928). Tested after each (Log, commit messages); EU, FR, DE, JP Free Mode 30 of 30
  frames identical against builds of 1607a527.
- Next, in order: (6) the GPU translator driven by the renderer's materials: render_cmd (gs.c) turns a material back
  into GS register writes for g_state_build (gs_gpu.h, a `ctx` of TEX0, FRAME, ...); give gs_gpu.h a state of named
  fields set by the commands, then gs.c's GIF parser (gif_qwords, now only the fallbacks: dw2_render_play's GIF
  references, dw2_gs_native when dw2_native_draw declines, play_gif's count) and reg_write go. (7) The GS memory:
  the crystals' local copy (gpu_xfer local to local, then the face's texture read back: gt_download), CEffect2D's
  target textures (texture_copy), the grey-out's StoreImage (dw2_gs_store_image reads vram), loads into targets
  (ClearLine), the display set-up (PMODE/DISPFB read by frame_switch and disp_rows); effects/README.md has the
  renderer calls they need. The grey-out as its own commit (its picture differences listed). (8) dw2_gpu_api.
  (9) The game side, PC guard: 003_system's sceDev*/sceDma*/sceGs*/sceGifPk*/sceVif1Pk* calls, the gVif1Packet
  buffers (now list memory), InitDrawVU1's packet, the ~40 opening builders that still write the PS2's records
  (r_list_read_raw reads them), the 2D builders' library calls; the nm exit test counts 76 symbols of its patterns.
- Lane baselines on the guest's disk: `~/dw2-baselines/native-hw/dbc52928/{us_free,opening}` (the lane's last code; the VU1
  memories moved the game's static data again at 11157668, so compare the next step with these, not 1607a527's).
- The lane's guest helpers (a build of a synced copy, a lockstep run in a folder of its own, five-release runs, a
  per-thread CPU measurement under the lock) were removed from the guest at the hand-back; copies are in the
  session scratchpad's native-hw folder. The guest's `/tmp/native-hw` and `~/wt/native-hw-*` are cleared.

### Second run (branch `native-hw2`, from main e4fa5b2e)

- Baselines of e4fa5b2e (the branch point; its code is dbc52928's but for a log line): recorded by this run into
  `~/dw2-baselines/main/e4fa5b2e/{us_free,us_soak,opening}` (us_free 330 s, 14,293 ticks; us_soak 700 s, 36,113
  ticks; the opening PAD=/dev/null 420 s, 14,064 ticks, `pads/opening_ticks.txt`; the guest was quieter than in the
  first run, so more ticks).
- (6) done: the GPU translator draws from named state; gs.c's GIF parser and register model are gone (commit
  "native-hw2: the drawing state by name").
- (7) done but the display set-up: the crystals' copy into the texture table (3c1f86c5), no GS memory (91efbdaa:
  loads go into the targets, textures only from the table, StoreImage and frame dumps read the targets), the
  grey-out by the game's arithmetic (its own commit). Left of (7): the display set-up (PMODE, DISPFB, SMODE2,
  DISPLAY read at 0x12000000 by gpu_frame, frame_switch, disp_rows, g_frame_rgb; the game writes them through
  sceGsSetDefDBuffDc/sceGsSwapDBuffDc/sceGsPutDispEnv, so it moves with (9)).
- Lane baselines (the game's static data moved at 91efbdaa, -4160 bytes, proved by dumps): `~/dw2-baselines/
  native-hw2/91efbdaa/{us_free,us_soak,opening}`; compare later steps with these.
- The grey-out by the game's arithmetic: 405875bb. The port's own dw2_gs_* names are dw2_draw_* (no port symbol
  matches the exit test's patterns any more).
- The hand-back's tests (f118c4b2, Linux, lockstep): US Free Mode 30 of 30 frames identical against main's baseline
  e4fa5b2e and the same simulation as the lane baseline 91efbdaa (14,448 ticks); EU, FR, DE, JP Free Mode (330 s,
  region_run.sh) against builds of e4fa5b2e: 30 of 30 frames identical in each, the digest differing from tick
  2555/2510/2552/4944 by the static data move (EU dump of tick 3000: 510 words, all by -4160); the Windows host
  builds (not run: Defender); `nm`: 59 symbols of the exit test's patterns, all the game's; no game unit edited
  (verify5 not needed); performance in the Log.
- Not done, in order: (7) the display set-up (with (9): the game's sceGsSetDefDBuffDc/sceGsSwapDBuffDc/
  sceGsPutDispEnv/sceGsSyncV/sceGsSetHalfOffset calls become renderer calls, then gpu_frame, frame_switch,
  disp_rows and g_frame_rgb stop reading PMODE/DISPFB/DISPLAY/SMODE2 at 0x12000000); (8) dw2_gpu_api as the renderer
  interface (its calls already name targets by id, not GS block: what is GS-shaped is the draw's flags and
  texture_copy's TA0/TA1/AEM conversion, the shaders' GS arithmetic; a rewrite of vk.c's interface, and gs.c and
  gs_gpu.h then fold into render.c); (9) the game's library calls: 59 symbols of the exit test's patterns remain,
  all the game's (the sceVif1Pk*/sceGifPk*/sceDma*/sceGs* library units the game links, sceGsVSCfunc/Id, the
  sceGs*Mode data, and the C++ name g_InitPCRTC__FP10sceGsDBuff), from about 160 game units: their builders
  must record renderer commands themselves (layouts: docs/pc_port/native/layouts/), unit by unit with verify5.
- The run's guest helpers: `~/hw2/` on the guest (copies in the session scratchpad's `native-hw2` folder).

## Log
- Decided (agent): the order of work in State, because each piece then removes one layer with the others still
  in place to compare against (the chain stays the reference until the lists are proven equal by the check mode).
- Decided (agent): a frame's command list is kept per packet the game builds (gVif1Packet, gPacket, the opening's
  display lists), each entry with its place in the packet, and played in the order of the places, because the
  game reserves room and fills it later (FlushCells, set_alphatest_on2's callers) and the libraries and builders
  write forward: the place order is the order the packet would have had, without a tag being read. Data an entry
  names is read when it is played, as the DMA read it (the game rewrites some after queueing them).
- Decided (agent): DW2_LIST=check walks the chain and compares every MARK, DIRECT block, GIF tag, 2D piece and
  source mark with the list (each kind of difference logged once, with the data and the code that reserved the
  room), because "measure, do not read" finds the raw writers of the frame packet that reading the code misses.
  Found that way: particle_matrix_send's DIRECT block (copied with sceVif1PkAddDataN) and draw_farscene's clamp
  block and references to Fscenes; both now record their entries (PC guard).
- Decided (agent): VU0's resident program is put into the VU0 interpreter's memory by dw2_vu0_code_load (the two
  MPGs of VU0_MPG_Start, checked by their codes) instead of a VIF0 transfer, because the interpreter stays until
  Step 7.2 and nothing else needs the VIF0; VU1 gets no program (none runs).
- Found: removing stage_mpg_send's static array (PC branch) moved the game's static data 64 bytes down; the
  digest then differs from the base only by pointers into it (dumps of tick 3000: 510 words, all -0x40). Lane
  baselines of 5cb7ac4d are recorded for later steps (`$OUT/b2`).
- Decided (agent): the opening's display lists (RunOpening, CScene00's vertical-blank list, InitGraphics,
  WriteFrameBufferImmediate) are read into their lists where the game sends them (r_list_read_raw: cnt, ref,
  refs and end records one after the other, with their VIF codes; nothing followed), because some 40 builders
  in 25 C++ units still write the PS2's records there; like Step 4's 2D reader this reads a layout the builders
  write, and their rewrite to record directly is left (the list of builders: docs/pc_port/native/layouts/
  opening.md and index.md). The scenes' MARKs are recorded by their builders (sc_tag) as before.
- Decided (agent): the render thread replaces the DMA thread one for one (a queue of sends in the order the game
  makes them, a channel busy until what was sent on it is played), because the frames' timing (frame N played
  while N+1 is built, data read when played) is what keeps the pictures identical; the game's waits
  (sceGsSyncPath, the library's) wait on that. A send without a list is logged and not drawn (none in the tests).
- Decided (agent): what the game's VU0 code stores at VU1's register addresses (0x4000-0x43ff of VU0's data
  space: the fog switch to vf30) is kept by name in native_stage.c (vu0_put_vf, vu0_put_vi) and is what rd()
  reads for a lane no set-up has set, because no VU1 program runs: that storage was VU1's register file only in
  name. vu.c keeps the VU0 interpreter (Step 7) and nothing of VU1 or the VIF; vu_compile.py leaves the build.
- Decided (agent): the GIF data the lists hand on (DIRECT blocks, GIF packets' tags) is read into the renderer's
  draws and state words by the 2D reader's gif_scan on the render thread (dbc52928), because that reader was proved
  pixel-identical on the game's 2D (Step 4) and then the GS thread's queue carries only renderer commands: the
  step before gs.c's GIF parser can go. What it does not read still goes to the GS as it is, counted
  (dw2_gs_stats[7]) and logged; none in Free Mode or the opening. No static was added for the count: a port static
  moves the game's data (the digest then differs by pointers).
- (second run) Decided (agent): the drawing state that is no part of a material is read out of the game's words in
  render.c (`r_state_word` -> `r_state`, named groups R_ST_*), next to `r_material_word`, and the GS thread's queue
  carries only renderer commands (draws, named state, transfers' pixels, what the draws are of, the tick and grey-out
  marks), because then gs.c keeps no register and parses no GIF tag: the translator's state is a struct of named
  fields (`rs`: per set-up the texture's descriptor, texel use, wrap, origin, scissor, blend, tests, target, depth
  buffer; the texture alpha, fog colour, transfer). The texture stays named by the game's descriptor (its TEX0
  arithmetic, decided in Step 5). What the old register writes did besides setting state is kept where it decides a
  picture: every state change makes the translator build its state again at the next vertex (as every register
  write above 5 did), a new primitive starts a new run, a change of the target's base turns the frame, a texture's
  palette is loaded where its descriptor is set. Vertex words given on their own (RGBAQ, ST, UV, XYZ) are kept as
  named groups (R_ST_COLOUR ...; none seen in the tests, counted). GIF data the reader does not take is not drawn
  (logged): none in Free Mode, the soak or the opening (the base's own count of it, `dw2_gs_stats[7]`, was 0, and
  so was "left as packets"). Removed with the register model: DW2_GSLOG, DW2_GSCENSUS (and
  `tools/pc_port/census_run.sh`), DW2_TEXPROV, DW2_VRAMDUMP, the frame log's pixel and texture-cache lines.
- Found: the port's data moves with any change of the port's own data (strings, statics: `symdiff.py` in the
  scratchpad, -896 bytes for the game's read-only tables, -576 for some of its data, after this change), yet every
  tick's digest stayed equal: the digest's data holds no pointer into what moved this time.
- (second run) Measured before (7) (a scratch build with a census of every path that still read or wrote the GS
  model's memory, not committed; US lockstep): Free Mode: the crystals' copies (5,754: a readback of the shown
  frame's rectangle into memory, the faces' texture then decoded from it) and a new target's first upload (black);
  the opening: 529 loads into a target's place (ClearScreen's 32-bit lines over the 16-bit buffers, ClearLine's 480
  16-bit lines, the demo's textures loaded over the opening's save buffer), 8 targets given up for another
  format's buffer (each read back first), two StoreImages (the grey-out), 17 frames shown from memory (nothing
  drawn since a load), two textures from memory (the demo's, loaded over the save buffer: their blocks were marked
  a picture by the readbacks). No palette, no content hash and no copy outside the crystals.
- Decided (agent): the crystals' copy is read from the target at the GS's resolution and stored as the copy stores
  it (5:5:5:1) into the texture table (tn_store), because that is exactly what the readback into memory and the
  decode from it gave (the faces' texels at x1 are the same; texture_copy at the internal resolution would keep 8
  bits a channel and filter, other pixels). The faces stay at the GS's resolution, as before.
- Decided (agent): without the memory, a load into a target's place goes into the target: in its own place and
  format as its pixels (what the upload of the memory gave); in another format only when it loads zeros into
  whole blocks (the target's pixels in those blocks cleared, the others as the memory gave them back, gt_stored);
  otherwise the target is given up (the buffer holds something else now; the next use starts it black), because
  translating other formats' bytes across the swizzles is the memory model again, and the three such loads seen
  (all at the opening's end) are never shown: the tick frames stay identical, and in the window the buffer shows
  black where the memory showed ClearLine's black lines. A new target starts black (the memory never written);
  the old upload of what the memory held (a given-up target's picture read in another format) is not repeated.
- Decided (agent): a texel or palette entry the table does not hold reads 0 (counted, logged per texture), and a
  block "something else than a loader wrote" no longer makes the whole texture the GS model's: the loaded texels
  are read where they are (the demo's two textures over the save buffer were the only ones; their pictures in the
  tick frames stayed identical).
- Decided (agent): the grey-out repeats the game's loop in the shader (DW2_GPU_GRAY: aref's low byte the steps,
  its second byte GRAY_STEP, 2 or 3 in the PAL builds; the bytes overshoot and wrap) on the picture kept at the
  internal resolution, instead of letting the game's loads reach the target (which would give the same bytes at
  x1 but the GS's resolution at x6). Daniel's decision (Progress, 2026-12-02) stands.
- Found (second run): the attract opening is not always repeatable under DW2_LOCKSTEP. Two 150 s runs of builds
  that differed only in a scratch hook taken after tick 4000 gave digests differing from tick 1438 (run beside
  two other game runs) and, run again alone, from tick 3482 to 3584 only (equal before and after); the 420 s
  opening runs of every step here matched the baseline. Since the opening's scene state is not in the digest, its
  tick frames are the opening's real test (55 of 55 at each step here).
- Found (second run): the grey-out's steps cannot be compared as tick frames (they are shown without a frame shot)
  nor read back at the GS's resolution for a per-pixel proof (the opening's buffers are field targets of two rows a
  line); the shader's loop is the game's by its code (gs.frag against GrayOut__8CGrayOuts.c).
- Performance (second run; the guest, not the reference PC: real time, US Free Mode 180 s, the software Vulkan,
  under the lock, alternated; CPU seconds from /proc): the game's threads (the game, render and GS threads, unnamed,
  summed) e4fa5b2e 118.3 and 120.3, f118c4b2 126.3 and 117.7: no worse within the runs' spread; the whole process
  451.2 and 451.4 against 462.2 and 462.3 (+2.4%, nearly all of it llvmpipe's rasterizer threads). The measurement on
  the reference PC is main's.
