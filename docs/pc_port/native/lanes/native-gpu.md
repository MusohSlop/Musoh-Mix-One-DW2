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
- Done: (1) bdc9faa3 the display by name and every sceGs* call replaced (Free Mode, soak, opening, verify5: Log);
  (2) d621ea61 gs.c + gs_gpu.h folded into `port/src/render_gpu.c`; (3) 824d29a3 dw2_gpu_api by name (version 11),
  render.vert/render.frag, the renderer setting gone; main 50be5a61 merged (d9036232); (4) 34a85d0b the image
  set-up records' tags written whole (JP). Exit test done (Log; NATIVE_PLAN Progress): US Free Mode, soak, opening,
  EU/FR/DE/JP Free Mode, Windows host build, verify5, `nm`, CPU time. Handed back 2026-12-02.
- Left (not this lane's or later): render_pk.c (sceVif1PkRef and the other packet-library replacements), gif_scan,
  direct_scan and the `r_list_*` reader lose their callers as native-libs goes on (render.c is this lane's file:
  main or the next lane deletes them then); the GS's arithmetic kept where it defines pixels (the renderer's state
  word in render_gpu.c, `r_state_word`/`r_material_word` reading the game's words, render.frag) as documented
  exceptions; the feedback blur (its state is named in r_display, drawing it is Daniel's later change);
  docs/pc_port/native/memory/registers.md and mirrors.md still list the removed sites (memory_report.py, native-memory's
  generator, not re-run).
- Guest helpers (scratchpad `native-gpu/`): `build_ref.sh REF [DIR]` (a commit into ~/wt/DIR, built in the
  background into /tmp/native-gpu/lin), `g.sh CMD` (a command without a sync), `ab.sh TAG KIND` (on the guest as
  $OUT/ab.sh: a lockstep US run in a folder of its own, compared with $BASE), `rbuild.sh`, `rruns.sh` (regions),
  `guard.pl`/`left.pl` (the call sites' PC guards; what the PC build still compiles of the GS library).

## Log
- Decided (agent): the order of work: (1) the display set-up and every sceGs* call in one change (bdc9faa3), because
  the display's registers, the GS library's records and the field bit hang together (the page goes only when all
  are gone); (2) gs.c and gs_gpu.h folded into `port/src/render_gpu.c` (d621ea61); (3) `dw2_gpu_api` by name
  (dw2_host.h version 11, the shaders renamed render.vert/render.frag); (4) settings that mean nothing; then the
  exit test.
- Decided (agent): the game's double-buffer and image records keep their layout (include/194_graphdev.h's: the
  game's code reads and changes their words, SetGraphicMode, main_callback, the feedback, the opening), and the port
  fills them as the SDK's library did (port/src/display.c, from the matched library source, bit fields included:
  a field the library set leaves the rest of its word), reading them by name where they take effect
  (r_display_put; the drawing set-up through the renderer's state words). Handles or named structures there would
  change the game's data layout for no pixel.
- Decided (agent): the display takes effect at once (r_display_state, read by the drawing thread when it shows a
  frame), not in the order of the draws, because that is what the registers did (the game wrote them ahead of the
  drawing still queued) and frame_switch's choice of what to show depends on it.
- Decided (agent): writing the GS's CSR (sceGsResetGraph: RESET 0x200, FLUSH 0x100) cleared the port's FIELD bit
  until the next field update; the PS2's FIELD is read-only and does not change so. r_display_reset does not
  touch the field. (No difference in the tests: Free Mode, soak and the opening every tick equal.)
- Decided (agent): `g_InitPCRTC` gets a plain C name on the PC (its C++ name carried the GS type `sceGsDBuff`);
  the opening's header declares it extern "C" under the guard.
- Found: the US build takes CGrayOut::GrayOut from a legacy unit under src/legacy/slot-F/artifacts
  (`advance_compare.c`): its GS calls linked to stubs until it got the guard too (seen by `nm`: three sceGs stubs).
- verify5 (bdc9faa3's 33 wave units and 14 legacy units, 47 functions): the same as at the parent 75f3c47f in every
  release (jp 40/40 + 30 legacy exact; us 40/40 + 29, 1 failed claim; eu, fr, de 39/40, KanjiLoadUV as before, + 24,
  6 failed claims: the parent gives the same).
- (2) the fold, d621ea61 (US, lockstep): Free Mode against 40b703d4 every tick equal (12,188) and 30 of 30 frames
  identical; the opening, run beside the Free Mode run, differed (ticks 2303-2340, then frames from 2100 on: the
  timeline shifted), and run again alone matched native-hw2/91efbdaa: every tick equal (11,691) and 55 of 55
  frames identical. Found: the opening's known unrepeatability under DW2_LOCKSTEP (native-hw's Log) shows with two
  runs side by side; the fold changed no code. Opening A/Bs of this lane run alone from here on.
- (1) the soak, bdc9faa3: against 40b703d4/us_soak every tick equal (27,347 compared) and 30 of 30 frames identical.
- (3) the interface, 824d29a3 (US, lockstep): Free Mode against 40b703d4 every tick equal (12,341) and 30 of 30
  frames identical; the opening alone against native-hw2/91efbdaa every tick equal (12,179) and 55 of 55 frames
  identical; the Windows host builds (dw2.exe, dw2host.dll, the launcher; not run: Defender); `nm`: no symbol of
  sceGs, dw2_gs_, dw2_gif_, dw2_dma_ (31 of the exit test's patterns remain, all native-libs': sceDma 4, sceGifPk 10,
  sceVif1Pk 17).
- Merged main 50be5a61 (Step 10.2) at d9036232: r_vsync waits with dw2_vblank_wait (main's note to the lane: a wait
  on the game thread must poll the blanks) and returns the display's field.
- The merged d9036232 (lockstep): US Free Mode every tick equal (12,860) and 30 of 30 frames; the soak every tick
  equal (24,932) and 30 of 30; the opening alone every tick equal (13,748) and 55 of 55; EU, FR, DE Free Mode
  against builds of 40b703d4 every tick equal and 30 of 30 frames each; JP 22 of 30 (from frame 4400: text at the
  screen's bottom) and the digest from tick 4944. Main's own 50be5a61 JP build matched the base (30 of 30, every
  tick), so the difference was this lane's.
- Found and fixed (34a85d0b): the Japanese PutKanji and KanjiLoadUV keep their image set-up record on the stack;
  the library's sceGsSetDefLoadImage set its tags' fields only and left the rest of the tag words as the stack had
  them, which the 2D reader then took for a prim, a flag or a count. Without the library the stack under the record
  is another, so the garbage changed. **Decided (agent):** r_image_load_init (and r_image_store_init) write the
  tags whole (a static record, LoadImageEnv, gets the same words as before). JP Free Mode with it: 30 of 30 frames
  identical against 40b703d4; the digest differs from tick 4944, and the dumps of tick 5000 differ in 510 words,
  every one by -0x40: the pointers into the game's static data, moved 64 bytes by the port's (the graphdev data unit
  left the link), as native-hw2 found at the same tick.
- With the fix (34a85d0b, lockstep): US Free Mode against 40b703d4 every tick equal (11,217) and 30 of 30 frames;
  EU (8,137 ticks compared), FR (10,656), DE (11,639) against builds of 40b703d4 every tick equal and 30 of 30
  frames each; JP 30 of 30 frames (digest: the static data's move, above). The soak and the opening were run on
  d9036232 (above); the fix changes only stack-held image records, which US does not use (Free Mode the same).
- CPU time (the guest, not the reference PC: real time, US Free Mode 180 s, the software Vulkan, under the lock,
  alternated; CPU seconds from /proc): main 50be5a61 (the merge's other parent, so main's Step 10.2 is in both) game
  threads 111.2 and 117.5, the whole process 382.0 and 385.7; this lane (34a85d0b) 114.5 and 114.9, 390.3 and 383.1:
  no worse within the runs' spread. (Against 40b703d4 itself the numbers would mix in main's Step 10.2.)
