# Lane native-m64-run: the 64-bit program runs the game (Step 9, 64-bit, Daniel's decision 5)

Read first: docs/pc_port/native/lanes/README.md, NATIVE_PLAN.md sections 1, 13 (Step 9, "64-bit") and 15 and its
Progress status block, AGENTS.md's last section, the briefs of native-m64-port (its "How to build and run the 64-bit
program" and "For the 64-bit lanes": the call lists), native-m64-types (State, Log: the views, `m64_views.py`,
`m64_split.py`, `PC_SDK_PATCH`, the "Left" lists) and native-m64-data (include/dw2_fileptr.h, `m64_extern_sizes.py`),
docs/pc_port/native/memory/layouts64.md and pointers64.md.

## Where things stand (main, 2026-12-03)

`pc_link.py --m64` builds the whole program for x86-64 (lane native-m64-port, merged); the 32-bit program is
unchanged by the 64-bit work (object identity, every lane). The 64-bit program runs headless (`DW2_NOHOST`) and its
wide digest equals the 32-bit run's on every tick it reaches, but it stops at tick 40: TITLE_Init passes a pointer to
CRYSTAL_Init, which declares that parameter as an `int`. The guest now has `libsdl2-2.0-0:amd64`,
`mesa-vulkan-drivers:amd64` and `wine64` (Daniel's standing approval), so the 64-bit program can run with its host
(frames) and the 64-bit Windows program under Wine.

Known work (the lanes' lists):
- 54 calls passing a pointer where the callee takes an `int` or the reverse; 96 calls passing a C library size
  declared `unsigned int`; msPlayMovie and its legacy copies (slot_E133, slot_E83) passing the movie callbacks as
  ints; SPrimData (a 16-byte file record with a pointer; native_model.c's model-header views follow it)
  (native-m64-port's brief, "For the 64-bit lanes").
- The display model (`Display`, 0x21e0, about 38 views under 25 names; slot_D31's `model + 0x2140`), the other C
  types (Model, Matrix, Motion, Army, Entry, FieldCell, Header, Actor, ...), goal 2's rest of pointers64.md
  (native-m64-types' "Left").
- Data units whose `static` globals hold pointers in 4-byte room: 043_miyalist/_data.c's list globals
  (`SheetObjStack` ... `EndOfEvContObj`), `ZsortEffectObj` (6400 bytes on x86-64: clearList clears
  `800 * sizeof(void *)`), 059_evefunc/_data.c's `_sMotEveData` (at least 0x9f8); `m64_extern_sizes.py` misses
  statics (native-m64-types run 4).

## Goal

1. **The 64-bit US program runs Free Mode, the soak and the opening** with its wide digest equal to the 32-bit
   program's tick for tick (`digest_map.py`, `DW2_ALLOCLOG`, as native-m64-port's brief shows), first headless, then
   with its host and frames compared with the 32-bit program's (`shot_compare.py`: identical). Fix what stops it, in
   the order the program meets it; use the lists above to fix whole classes at once (a tool that finds every call
   whose argument and parameter differ in width is better than one site at a time: native-m64-port's x86-64 link
   check already lists them).
2. **The other four releases** in 64-bit: Free Mode with the wide digest equal to their 32-bit runs.
3. **The 64-bit Windows program** (`port/host_windows/build.sh` from a `--m64` link) under wine64 on the guest, in
   lockstep: equal to the 64-bit Linux program.
4. Throughout: **the 32-bit programs stay exactly as they are** (object identity of all five releases against
   main's tree, debug stripped, as the 64-bit lanes did; or the lockstep A/B where objects change), every edited game
   unit matching the PS2 in five releases (verify5; data units with data_check_all.py), the SDK-assisted units only
   through `PC_SDK_PATCH`.

## Files

**native-m64-run owns** the 64-bit work everywhere: game units' structure views, casts and PC branches for 64-bit,
the data units' 64-bit sizes, include/dw2_fileptr.h and the 64-bit headers, `PC_SDK_PATCH` entries, the 64-bit
tools (`m64_*.py`, `digest_map.py`, `abi_shims.py`), `pc_link.py`, `pc_win.py`, `pc_model.py`, the build scripts,
`port/src/digest64.c`, `heap.c`, and small 64-bit hunks in other port files. Shared: lane native-byname runs at the
same time and owns render.c, render_gpu.c, draw2d.c, display.c, native_stage.c, native_model.c, native_dev.c and the
renderer headers, and the game units' item-1 PC branches: a 64-bit fix there is a small separate hunk, or describe
it in the hand-back. Must not edit port/host_windows/posix.c, port/src/runtime.c, port/src/frame_parity.c,
port/host_windows/settings.c (main's this round).

## Hand-back

Commits on `native-m64-run` (merge main before the final tests), this file's State, a Progress entry in NATIVE_PLAN.md
on the branch, and a final message: how far each 64-bit program runs, the wide digest and frames per test, the
32-bit proof, what is left, every "Decided (agent)".

## State

- 2026-12-03: lane opened by main (branch `native-m64-run`, worktree `..\worktrees\native-m64-run`); it takes over
  native-m64-types' and native-m64-port's 64-bit leftovers (both lanes done).

## Log
