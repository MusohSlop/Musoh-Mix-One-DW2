# The port's own PS2 address map

Written by hand (lane native-memory, 2026-12-02); the generated lists ([README.md](README.md)) cover the game's
sources and the port's literal addresses, this one the places where the port *is* the PS2 address map: the
mapping, the layout of the image, the stack, the build's address and ABI assumptions. One row per site. "When"
uses the order of NATIVE_PLAN.md section 13 (9.1 registers, 9.2 scratchpad, 9.3 mirrors, 9.4 stack, 9.5 heap, 9.6
address independence, 9.7 delete); "64" marks what x86-64 needs besides.

## Mapping and heap (port/src/ps2mem.c, port/include/ps2mem.h)

| Site | What it does | Change | When |
|---|---|---|---|
| ps2mem.h:5-9 | `DW2_RAM_BASE` 0x00100000, `DW2_RAM_SIZE` 32 MB, `DW2_HEAP_TOP` 0x01f58000: the window | gone with the window | 9.7 |
| ps2mem.h:11-15 | `DW2_REG32/64`, `DW2_GS_CSR` 0x12001000 | `DW2_GS_CSR` becomes a variable of platform.c (FIELD, VSINT bits) | 9.1 |
| ps2mem.c:41 | `map_fixed`: MAP_FIXED at a PS2 address | deleted with the window | 9.7 |
| ps2mem.c:151-158 | main RAM as one shared object at 0x00100000, the image's writable pages remapped from it | deleted with the window; the image is an ordinary program (9.6) | 9.6 / 9.7 |
| ps2mem.c:159-160 | the uncached mirrors 0x20100000 / 0x30100000 | unmap: after this lane's set_main_graph change no game code of the PC build forms a mirror address (mirrors.md: only library copies the port replaces, and unused headers); the port's DMA model still masks with `& 0x0fffffff` / `0x01ffffff` | 9.3, now possible |
| ps2mem.c:161 | the EE register page 0x10000000 (timers, DMA channels, INTC) | unmap when registers.md has no open row in it; platform.c's DMA channel words (platform.c:731-760) and the library's devvif units read it | 9.1 after Step 6 |
| ps2mem.c:162 | VU memory 0x11000000 | unmap after Step 6 (the natives read VU memory today) | Step 6, then 9.1 |
| ps2mem.c:163 | GS privileged registers 0x12000000 | unmap after the display registers become renderer state (registers.md, Step 6 rows) | Step 6, then 9.1 |
| ps2mem.c:164 | the scratchpad 0x70000000 | unmap after the frame parity word moves (scratchpad.md: `DW2_FRAME_PARITY`) and the DMA model's SPR bit is gone (dmac.c:97, render_pk.c:14) | 9.2 |
| ps2mem.c:106-107 | `heap_check`: each release's PS2 `_end`, the PS2 heap size | keep as the arena's size at first (9.5 says so), then let it grow | 9.5 |
| ps2mem.c:123-124, 167-168 | the heap from `_end` (64 KB aligned) to `DW2_HEAP_TOP`, inside the window | an arena from the host (mmap anywhere) of the release's PS2 heap size; the tick digest then hashes heap pointers as offsets from the arena (platform.c digest) | 9.5 |
| ps2mem.c:177 | `dw2_big_alloc` asks for 0x40000000 first | any address (drop the hint) | 9.6 |
| ps2mem.c:189-199 | `dw2_stage_link_start` (this lane): the stage clipper's list outside the window | stays (it is already an ordinary allocation) | done |
| ps2mem.c:370, 399, 430, 456 | backtraces and the allocator's caller records accept a frame pointer only inside 0x00100000..0x02000000 | test against the game thread's stack bounds (runtime.c knows them) | 9.4 |

## Stack, image and loading

| Site | What it does | Change | When |
|---|---|---|---|
| runtime.c:176-200 | the game thread's stack in PS2 RAM 0x01f80000-0x01fc0000 (`__wrap_main`), because uninitialised locals then read a PS2 address (a tiny float) instead of a host one | `-ftrivial-auto-var-init=zero` for game units, a host stack, no `--wrap=main` (NATIVE_PLAN 13 item 4) | 9.4 |
| runtime.c:146 | the fault handler accepts a saved word as a game pointer only inside 0x00100000..0x01ffffc0 | the image's and the heap's bounds from the linker and the arena | 9.5 |
| cdvd.c:370-434 | `.vutext` / `.vudata` (EE 0x320000-0x3d0000) read from the disc to 0x01f50000 + offset (pc_link `VU_RELOCATE`) | nothing reads VU microcode after Step 6: drop the load and the aliases | Step 6, then 9.6 |
| movie.c:331 | `(u32)path < 0x00100000`: a sector number (the start-up lookup wrote it over the name pointer) or a name | a flag the lookup keeps (sMovieInfo's mode word), not the pointer's value | 9.6, 64 |
| platform.c:96-112 | the census takes a word in 0x100000..0x2000000 of a packet for a pointer | goes with the census (Step 6) | Step 6 |
| platform.c:249-258, 471, 713 | the GS CSR word (FIELD, VSINT) kept in the register page | a variable of platform.c (`dw2_gs_field()`) | 9.1 |
| platform.c:731-760 | the DMA channels' CHCR words at 0x10008000.. read for "transfer running" | the DMA model's own state | Step 6 (main) |
| audio.c:1098 `BANK_HD` | sound bank handles numbered like IOP addresses (names only, never dereferenced) | nothing (names) | - |

## The link (tools/pc_port/pc_link.py, port/host_linux/build.sh, port/host_linux/host.ld)

| Site | What it does | Change | When |
|---|---|---|---|
| pc_link.py:28-29, 156-159 | `VU_SECTIONS` / `VU_RELOCATE`: absolute aliases for the VU programs' addresses | deleted with the VU programs | Step 6, then 9.6 |
| pc_link.py:603, 607-640 | `CODE_BASE` 0x13000000 and the link script that moves the code out of the window | an ordinary link script (no fixed addresses), PIE when address randomisation goes on | 9.6 |
| pc_link.py:786 | `-Ttext-segment=0x00200000`: the data at the PS2 program's start | dropped (9.6 proves it by linking the data 0x10000000 higher first) | 9.6 |
| pc_link.py:787, build.sh:38 | `--wrap=main` (runtime.c's stack) | dropped once the renderer names by whole addresses (native-map: the opening's frames) | 9.6 |
| pc_link.py: every `-m32` (459, 592, 613, 672, 738, 772, 782), build.sh:18, 28 (`ld -m elf_i386`), 39, 49 | the 32-bit target | `-m64` (and `elf_x86_64`) behind one switch, with the lists below done | 64 |
| pc_link.py:476-521 (abi_shims.py) | every call's declaration checked against its definition **on i386**: sizes of stack words, x87 float returns | the same check with x86-64's rules: arguments in registers (an unprototyped call that passes fewer arguments reads a register, not a stack word), floats in SSE registers (the x87 return problem of abi_shims.py:275 is gone), structures by value by size class | 64 |
| pc_link.py:545-600 | narrow returns (bool, char, short) extended by a wrapper, as the EE does | still needed on x86-64 (the callee leaves the upper bits there too); the wrapper's types become x86-64's | 64 |
| pc_model.py | the EE data model on 32-bit x86: `long` -> `long long`, `-malign-double` | on x86-64 `long` is already 64-bit and doubles 8-aligned; keep the rewrite for file-backed structures only (BUILD_PLAN 5.1 item 3) | 64 |
| host.ld | the Linux host's data outside the window | an ordinary link | 9.6 |

## The Windows host (port/host_windows)

| Site | What it does | Change | When |
|---|---|---|---|
| host_main.c:225 | the list of plain pages (registers, scratchpad) mapped at PS2 addresses | as ps2mem.c:161-164 | 9.1-9.2 |
| host_main.c:232-262 | the 32 MB RAM section at 0x00100000 and the two mirrors, the PE headers kept at 0x00100000 | deleted with the window | 9.7 |
| host_main.c:380-392 | the image's segments placed in and around the window, `DW2_HEAP_TOP` checked | an ordinary image | 9.6 |
| launcher.c:14-20 | `dw2_window_reserve[0x01f00000]`, image base 0x00100000 | deleted with the window | 9.7 |
| linux_abi.c:83-100 | the PE headers copied back to 0x00100000 for CreateThread | deleted with the window | 9.7 |
| signals.c:499-520, 644 | `DW2_WATCHPAGE`, and the PS2-range test of a faulting address | deleted (NATIVE_PLAN 13 item 7) | 9.7 |

## Where these rows stand (lane native-map, 2026-12-02)

- Done: the register pages (ps2mem.c:161-162 rows, host_main.c:225: nothing mapped at 0x10000000 or 0x11000000;
  `DW2_REG32/64` gone), the scratchpad (nothing at 0x70000000; its uses named in `port/src/named_memory.c`,
  including move_comalgo's snapshots, a data word of 016_comalgo the audit could not see), the mirrors (nothing at
  0x20100000 or 0x30100000), the uninitialised locals (game units built with `-ftrivial-auto-var-init=zero`; the stack stays in
  PS2 RAM for the renderer's names), the backtraces' frame test (the calling thread's stack), `dw2_big_alloc`'s hint,
  the Windows loader for a relocatable image (ET_DYN: bias, R_386_RELATIVE and PC32; built, not run).
- The heap is `heap_arena` (ps2mem.c): in the window by default (`HEAP_ANYWHERE 0`), anywhere with DW2_HEAPAT or
  the switch. Proven anywhere: dumps of single ticks (dump_compare.py) and frames.
- `pc_link.py --pie` links the image relocatable (no CODE_BASE, no -Ttext-segment, `-z notext`; build.sh takes
  the flags from link_flags.txt). Off by default.
- Waiting for the renderer to name what it draws by whole addresses (render.c `list_sent`, `r_list_tag`,
  `list_events`; draw2d.c `d2_name`: lane native-lists' files): the heap anywhere, the data and code at no fixed
  address (PIE), the frame's packet buffers off 0x100000 (named_memory.c has the code ready in the lane's log), the
  VU programs' load and aliases (`VU_RELOCATE`, cdvd.c) once the opening's builders no longer refer to them; then
  the window, ps2mem.h, host.ld, the launcher's reservation, linux_abi.c's PE header copy and DW2_WATCHPAGE (9.7).

## The 64-bit rows (lane native-m64-port, 2026-12-03)

- The switch: `pc_link.py --m64` (every compile and link of the script through `march()`/`pic()`, the default
  linker script of `gcc -m64`, the x86-64 libraries, `width.txt` in the link folder), `port/host_linux/build.sh`
  (`-m64 -fpie`, `ld -m elf_x86_64`, the x86-64 C library for hide.map), `pc_win.py` and
  `port/host_windows/build.sh` (x86_64-w64-mingw32: Microsoft x64's calling rules, no `-mabi=sysv` or
  `-mincoming-stack-boundary`, AMD64 COFF relocations, MinGW's own C library names). The 64-bit program is
  position-independent (`-fpie` everywhere, `-pie` without `-z notext`). The 32-bit program builds as before
  (`tools/pc_port/obj_compare.py`: every object identical but the ones a change of port/src meant to change).
- The checks: stage 2b with System V x86-64's rules (abi_shims.py `compare(..., 'sysv64')`: arguments matched by
  register and stack place, structures by their eight-byte classes; `pointer`, `widen`, `words`, `ret`), the
  same calls under Microsoft x64's rules into `abi_report_win64.json` (pc_win.py refuses the 64-bit Windows program
  while it lists a call), the game's calls of the C library's size_t functions (`LIBC64`), and the game's calls
  into port/src (`abi_report_port.json`). The narrow-return wrappers are generated as before (their types are
  x86-64's through the same `ctype`).
- pc_model.py: the same rewrite for both targets (`long` -> `long long`, 4-byte C++ bool, GCC 2.9's aligned
  typedefs); `-malign-double` changes nothing on x86-64. The views of the 64-bit lanes were measured with exactly
  this rewrite (m64_views.py), and Windows' x86-64 `long` is 4 bytes, so the rewrite is what keeps the EE's 64-bit
  `long` there.
- port/src: `dw2_word.h` (`dw2_uptr`, `DW2_PX`); heap.c's arena (twice the PS2 heap in 64-bit), allocator (32-byte
  headers in 64-bit with the allocation number) and debug walks; runtime.c's crash report and float survey on
  x86-64's contexts (the report from constructor 102 in 64-bit); render.c's references (RC_REF: the address in a
  quadword of its own in 64-bit), object names (RC_OBJECT: the high half in the fourth word) and lists by whole
  address; render_gpu.c's block names (`rname`); draw2d.c `d2_name`; the natives' names; named_memory.c's
  `dw2_packet_canon`; movie.c's callbacks and sector number; mods.c's held words; platform.c's probe and profiler;
  the C library's size_t in every declaration of port/src.
- The digest across widths: `port/src/digest64.c`, `tools/pc_port/digest_map.py`, heap.c `DW2_ALLOCLOG`.
