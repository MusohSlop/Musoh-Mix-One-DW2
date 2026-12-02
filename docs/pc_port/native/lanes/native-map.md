# Lane native-map: Step 9's first part (the PS2 address map taken apart, 32-bit)

Read first: docs/pc_port/native/lanes/README.md, NATIVE_PLAN.md sections 1, 13 (Step 9) and 15 and its Progress
status block, AGENTS.md's last section, docs/pc_port/native/memory/ (README.md and every list: the to-do list of
this lane, written by native-memory), docs/pc_port/native/lanes/native-memory.md, `port/src/ps2mem.c`,
`port/include/ps2mem.h`, `port/host_linux/host.ld`, the Windows host's address reservation.

## Where things stand (main 462afce0)

Steps 6 (all but native-lists' last part), 7 and 8 are done: no game unit drives the GS, DMA, VIF or VU, and the
display and timers are named. ps2mem.c still maps the 32 MB window at 0x00100000 and its two uncached mirrors, the
register pages (timers, DMA, INTC, VU, GS: the GS page already unmapped by native-gpu) and the scratchpad; the
game's data is linked at 0x00200000 and code at 0x13000000; the heap is the PS2's 27 MB inside the window; the game
thread's stack is inside it. The frame parity word is `DW2_FRAME_PARITY` in the game's files already (native-vu1).
Regenerate the lists first (`tools/pc_port/memory_report.py`, read-only): many rows closed with Step 6.

## Goal (NATIVE_PLAN Step 9 items 1-6, 32-bit; the 64-bit build is a later lane)

1. The hardware register pages: no reader left (grep, the regenerated registers.md); unmap them; the survey runs.
2. The scratchpad: what remains gets a named variable under the PC guard; unmap the page.
3. The uncached mirrors: the identity on the PC; remove the mirror mappings; delete the 93 cache calls
   (FlushCache / SyncDCache / InvalidDCache, empty on the PC) under the PC guard.
4. Uninitialised reads: game units compiled with `-ftrivial-auto-var-init=zero`, then the game thread on a normal
   host stack and `-Wl,--wrap=main` dropped; the tick digest says whether zero and the old stale values behave the
   same (any place that differs is a real bug: guard it in source and log it).
5. The heap: an arena from the host at any address, the release's PS2 heap size at first (`heap_check` and
   out-of-memory behaviour comparable).
6. Address independence: no fixed link addresses in `pc_link.py`'s script; the proof link with the data moved by
   0x10000000 (survey + digest); `data_false_pointers.py` reports none; search for pointers used as numbers; then
   address randomisation on. Then delete `ps2mem.c`, `ps2mem.h`, `host_linux/host.ld`, the Windows host's address
   reservation and `DW2_WATCHPAGE` (Step 9 item 7), when native-lists has handed back (its packets may still hold
   addresses: coordinate through main).
7. Exit test (Step 9's): the process map shows no mapping at a fixed PS2 address and the game runs with address
   randomisation on, Free Mode and soak, all five releases; the tick digest identical to main's baselines of 68b20760
   (`~/dw2-baselines/main/68b20760/{us_free,us_soak,opening}`), or differing only by proved pointer moves (dumps of
   one tick: every differing word by the same amount, per object) while the data still moves; once the data no
   longer lies at fixed addresses, judge by frames (30/30, 55/55) and record new baselines with main; a 30-minute
   attract loop ends with the heap where it started; every edited unit matching the PS2 in five releases.

Work in steps that each keep the pictures identical, one item per commit; record the order. Pointer shifts in the
digest are expected here: prove each one, never wave it through.

## Files

For this lane's run, **native-map owns** `port/src/ps2mem.c`, `port/include/ps2mem.h`, `port/host_linux/host.ld`,
the hosts' build scripts and address reservation and the image loader's address handling
(`port/host_windows/host_main.c`, `linux_abi.c` where they map memory), `tools/pc_port/data_false_pointers.py`,
`memory_report.py` and docs/pc_port/native/memory/, and the game units of its items (cache calls, mirrors,
scratchpad, register reads). Shared: `pc_link.py` (with native-lists: small hunks), `platform.c`, `runtime.c`,
`services.c`. Must not edit the renderer and natives (`render*.c`, `display.c`, `draw2d.c`, `native_*.c`) or the
opening's C++ units (lane native-lists); where a unit has both, edit only your lines.

## Hand-back

Commits on `native-map` (merge main before the final A/B), this file's State updated, a Progress entry in
NATIVE_PLAN.md on the branch, and a final message to main: what is unmapped and deleted, the exit test item by
item, what is left for the 64-bit lane.

## State

- 2026-12-02: lane opened by main (branch `native-map` from 462afce0, worktree `..\worktrees\native-map`).

## Log
