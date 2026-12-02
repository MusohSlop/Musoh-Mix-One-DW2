# Lane native-lists: Step 6's last part (no packet anywhere: the opening's lists, the natives' jobs)

Read first: docs/pc_port/native/lanes/README.md, NATIVE_PLAN.md sections 1, 9, 10 and 15 and its Progress status
block, AGENTS.md's last section, the briefs and Logs of native-libs (its State: what is left), native-gpu and
native-scenes, docs/pc_port/native/layouts/ (index.md: "how a builder records under the PC guard"; opening.md),
docs/pc_port/native/render.md, `port/include/dw2_render.h`, `port/include/dw2_draw2d.h`.

## Where things stand (main 462afce0)

No game unit calls `sceDma*`, `sceVif1Pk*`, `sceGifPk*`, `sceDev*` or `sceGs*` (native-libs, native-gpu); the 2D
builders record renderer calls through `draw2d.c`. What is left of packets:

1. **The opening's raw display lists**: about 40 builders in 25 C++ units still write DMA records (tags, refs) that
   render.c's `r_list_open_raw` / `r_list_read_raw` / `r_list_tag` / `ref_events` read.
2. **Packet words written at init**: init functions still write the packets' VIF codes and GIF tags; nothing reads
   them, but `DW2_D2CHECK` compares the recordings against them. They and the check go together once (1) is done.
3. **The natives' job storage**: render.c's marks (`r_record_mark(_gif)`, `r_list_open`, `r_list_direct/mark/
   mark_tag/code`), `native_stage.c` and `native_model.c` keep the frame's lists and the natives' jobs in packets,
   built with 10 packet-library functions (`sceVif1PkCnt`, `Align`, `AddCode`, `Terminate`, `AddDataN`,
   `OpenUpkCode`, `AddUpkData32N`, `CloseUpkCode`; `sceGifPkCnt`, `Terminate`) that `pc_link.py`'s
   `PC_LIBRARY_KEEP` still links; and `gif_scan` reads the natives' output and the draw environments as GIF data.

## Goal (NATIVE_PLAN Step 6's exit test, the last items)

1. The opening's builders record renderer calls (draw2d.c's calls, or recorded command lists per builder where a
   list is built once and replayed), under the PC guard, unit by unit with verify5.
2. The natives' jobs and the frame's command list are plain C structures (a job: which native, its named inputs;
   the frame: the renderer's command list), not packets; the natives draw through `r_draw`/`r_state_set` (or the
   recorded forms they produce now) without GIF data; `gif_scan` and the draw environments as GIF data go (the
   environments by name, `r_draw_env`).
3. Delete: the init functions' packet words (under the PC guard), `DW2_D2CHECK`, the `r_list_*` reader,
   `r_record_mark(_gif)`, `PC_LIBRARY_KEEP` and the packet library units 220-246 from the PC link, and any port
   code left without a caller. Also `iop_modules` (003_system's data, with init_system's module loads under the PC
   guard: the IOP is not there).
4. Exit test (Step 6's): US Free Mode, soak and the opening against main's baselines of 68b20760
   (`~/dw2-baselines/main/68b20760/{us_free,us_soak,opening}`): every tick equal (a digest move of the game's
   static data by the port's size is a pointer shift: prove it with dumps of one tick, every differing word by the
   same amount) and 30/30, 30/30, 55/55 frames identical; EU, FR, DE, JP Free Mode frames identical against builds of
   68b20760; the Windows host builds (not run: Defender); `nm` on the US image: **no symbol matching `sceDma`,
   `sceVif`, `sceGif`, `sceGs`, `sceDev`, `sceVu0`, `sceVpu`, `dw2_gs_`, `dw2_gif_`, `dw2_dma_`, `dw2_vu` or `iop_`**;
   every edited unit matching the PS2 in five releases; CPU time per thread on the guest no worse than 68b20760's
   within the spread (real time, under the lock).

## Files

For this lane's run, **native-lists owns** `port/src/render.c`, `render_gpu.c`, `display.c`, `draw2d.c`,
`native_stage.c`, `native_model.c`, `port/include/dw2_render.h`, `dw2_draw2d.h`, `dw2_native.h`, the opening's C++
units and the init functions of item 3, and `tools/pc_port/pc_link.py`'s library lists (shared with native-map:
small hunks). Shared: `platform.c`, `runtime.c`. Must not edit `ps2mem.c`, `ps2mem.h`, the host link scripts or the
cache-call and mirror sites (lane native-map); where a unit has both, edit only your lines.

## Hand-back

Commits on `native-lists` (merge main before the final A/B), this file's State updated, a Progress entry in
NATIVE_PLAN.md on the branch, and a final message to main: what is gone, the exit test item by item, what is left.

## State

- 2026-12-02: lane opened by main (branch `native-lists` from 462afce0, worktree `..\worktrees\native-lists`).

## Log
