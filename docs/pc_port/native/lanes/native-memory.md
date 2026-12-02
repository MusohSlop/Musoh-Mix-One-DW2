# Lane native-memory: Step 9 preparation (the PS2 address map, and 64-bit)

Read first: docs/pc_port/native/lanes/README.md (rules, the build guest, its lock and load cap), NATIVE_PLAN.md
sections 3, 13 (Step 9, with "64-bit": Daniel's decision 5 is 64-bit with Step 9) and 16, AGENTS.md's last section,
docs/pc_port/BUILD_PLAN.md section 5.1 (64-bit notes).

## Goal

Make Step 9 a list main can work through without searching, and do the parts that are local and neutral.

1. **Every remaining use of PS2 addresses**, in game code (`src/**`) and port code (`port/**`):
   - the scratchpad (`0x70000000..0x70003fff`): the double-buffer index at `0x70003ffc` (read as a literal in
     `draw_model_vu1`, `set_main_callback`, the natives' `slot_now` and others), the stage clipper's draw-link list
     (`037_stageclp`), temporaries and packet building;
   - the uncached mirrors (`| 0x20000000`, `| 0x30000000`) and kernel-segment addresses (`0x80000000..`);
   - the hardware register pages (`0x10000000` timers, DMA, INTC; `0x11000000` VU memory; `0x12000000` GS);
   - pointers used as numbers: address-range compares, pointers in 32-bit fields with flag bits, pointer
     differences across objects, pointers stored in `int`/`u32` fields of structures read from disc.
   Re-run `tools/pc_port/data_false_pointers.py`; it must report none.
2. **Structures read from disc or laid over a buffer**: for each, its PS2 size and its pointer fields (what
   `tools/pc_port/layout_audit.py` and `pc_model.py` know, plus what the audit finds). Add size assertions under the
   PC switch where they change nothing (no PS2 byte, no PC behaviour).
3. **64-bit**: from 1 and 2, the list of what must change for `-m64` (pointer fields in file-backed structures,
   pointer/int casts, the x87 float-return shim, the ABI assumptions of `pc_link.py`), each with the proposed change.
4. Write it to `docs/pc_port/native/memory/`: an index (`README.md`) and one list per area, **one item per site**:
   file:line, what it does, the proposed change, and whether it waits for Step 6 (most scratchpad and VU-page
   uses go with the packet code) or can be done now.
5. Make a change yourself only where it is local, behaviour-neutral, and proven: tick digest and frames identical on
   all five releases (lockstep runs, `tools/pc_port/tick_ab.sh` and the pads in `tools/pc_port/pads/`), every edited
   game unit matching the PS2 in five releases (`verify5.sh`).

## Files

May edit: `docs/pc_port/native/memory/**`, new read-only analysis tools under `tools/pc_port/`, game units under the
PC guard (only for item 5), `port/src/ps2mem.c`, `port/include/ps2mem.h`, `port/src/platform.c` and `runtime.c`
(small separate hunks, item 5 only). Must not edit: `port/src/gs.c`, `gs_gpu.h`, `render.c`, `render_pk.c`,
`dmac.c`, `vu.c`, `native_*.c`, `port/include/dw2_render.h`.

## Exit test

The index lists every site the audit finds in the five releases' sources, each with a proposed change and its
dependency; `data_false_pointers.py` reports none; any change made passes item 5's proof.

## Hand-back

Commits on `native-memory`, this file's State updated, a short entry in NATIVE_PLAN.md Progress (on the branch;
main merges), and a final message to main: counts per area, what was changed, what waits on Step 6.

## State

- 2026-12-02: lane opened by main. Nothing done yet.

## Log
