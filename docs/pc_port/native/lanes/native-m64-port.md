# Lane native-m64-port: 64-bit, the port, the build switch and a digest across widths

Read first: docs/pc_port/native/lanes/README.md, docs/pc_port/native/HANDOFF.md ("The task" and "Tools"),
NATIVE_PLAN.md sections 13 ("64-bit") and 15 and its Progress, AGENTS.md's last section, BUILD_PLAN.md section 5.1,
docs/pc_port/native/memory/README.md, [port.md](../memory/port.md) ("The link"), the "port" and "port, main" rows of
[pointers64.md](../memory/pointers64.md), and the State of lanes native-m64-data and native-m64-types (they do the
game side at the same time).

## Where things stand (main bc6c9a2b, 2026-12-03)

Steps 1-8, 9 (Linux and the Windows side: native-win, merged a55fc1a7), 10.1-10.3 and 14.4 are done. The program is
32-bit (i386 on Linux, i686 MinGW on Windows). Daniel decided 64-bit goes with Step 9 (NATIVE_PLAN 16, decision 5).
The game side's 64-bit work runs in lanes native-m64-data and native-m64-types (second runs); this lane does
everything else the `-m64` build needs, which NATIVE_PLAN gave to main.

## Goal

1. **The switch.** One switch builds the whole program for x86-64: `pc_link.py --m64` (every `-m32` site, the
   link script, `ld -m elf_x86_64`), `port/host_linux/build.sh` and `port/host_windows/build.sh` / `pc_win.py`
   (x86_64-w64-mingw32, installed on the guest) taking it, the hosts compiling for it. The 32-bit build stays the
   default and stays exactly as it is (its objects identical or its lockstep runs equal).
2. **The link's checks for x86-64** (port.md "The link"): abi_shims.py with x86-64's calling rules (arguments in
   registers: an unprototyped call that passes fewer arguments reads a register; floats in SSE registers; structures
   by size class), the narrow-return wrappers with x86-64's types, pc_model.py's EE data model kept for file-backed
   structures only (BUILD_PLAN 5.1 item 3: on x86-64 `long` is 64-bit already).
3. **port/src for 64-bit**: every "port" and "port, main" row of pointers64.md (pointers kept in `u32`, names by
   whole address in render.c / draw2d.c, the canonical words, named_memory.c, heap.c's arena and allocator,
   runtime.c's crash log, frame_parity.c, native_model.c's `nheader`/`nref` views, which must follow the model
   items' 64-bit layout (native-m64-data's hand-back), services.c, cdvd.c, audio.c), each as `uintptr_t` or a
   pointer type, with no change to the 32-bit program's behaviour.
4. **A digest across widths.** The 64-bit program's objects have other layouts (the battle unit is 0x280 bytes, not
   0x250). Give the tick digest a mode in which the 64-bit program hashes exactly the words the 32-bit program
   hashes (each member at its 32-bit offset, pointers as their canonical words), from the two builds' DWARF
   (m64_views.py reads it; a generated table in the port is fine), so a 64-bit run is compared with the 32-bit
   baselines tick for tick (`digest_compare.py`), and frames with `shot_compare.py`.
5. **Build and run** the 64-bit program as far as the game side allows: list the game units that do not compile
   or link for x86-64 (they are the 64-bit lanes'; do not edit game sources), stub nothing that hides a failure. When
   it links: US Free Mode, then the soak and the opening, against main's baselines; every difference found and
   either fixed (port side) or described with its unit (game side).

## Files

**native-m64-port owns** `port/` (all of it: no other lane owns port files now), `tools/pc_port/pc_link.py`,
`pc_win.py`, `abi_shims.py`, `pc_model.py`, the hosts' build scripts, `tick_ab.sh` / `win_ab.sh` /
`digest_compare.py` / `dump_compare.py`, and the "port" rows of the memory docs. Lane native-libm edits
`port/src/mathfix.c` (and a maths file of its own) and may add small link-order hunks to pc_link.py / pc_win.py:
keep yours separate. Must not edit: game sources (`src/`, `include/`): describe what a game unit needs in the
hand-back (the 64-bit lanes or main make the PC-guarded change with verify5).

## Tests

After every commit: the 32-bit US build and a lockstep Free Mode run against `~/dw2-baselines/main/bc6c9a2b9/us_free`
(digest equal, 30/30 frames), or better the 32-bit objects unchanged (debug stripped); the Windows program under
Wine for host changes (`win_ab.sh`). Before handing back: the soak and the opening, the other four releases'
Free Mode (`standing5.sh check` against `~/dw2-baselines/native-bc6c9a2b9`), and whatever the 64-bit program runs.

## Hand-back

Commits on `native-m64-port` (merge main before the final tests), this file's State, a Progress entry in
NATIVE_PLAN.md on the branch, and a final message: the switch, what the 64-bit program does, the game units it still
needs, the tests with numbers, every "Decided (agent)".

## State

- 2026-12-03: lane opened by main from bc6c9a2b (branch `native-m64-port`, worktree `..\worktrees\native-m64-port`).

## Log
