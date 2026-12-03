# Lane native-win: Step 14.4, the game as a native Windows executable

Read first: docs/pc_port/native/lanes/README.md, docs/pc_port/native/HANDOFF.md ("The task" and "Tools"),
NATIVE_PLAN.md sections 1, 13, 14 (14.4 above all) and 15 and its Progress status block, AGENTS.md's last
section, port/host_windows/README.md, `port/host_windows/*.c`, `port/host_linux/` (the Linux program: game and host
linked into one ordinary executable, which is what Windows should get too), `tools/pc_port/pc_link.py` (stage 3: the
port compile, the Windows image `dw2win.elf`), `port/include/dw2_host.h`.

## Where things stand (main, 2026-12-03)

Steps 1-8, 10.1-10.3 and Step 9 for Linux are done: the Linux program is an ordinary relocatable executable (PIE,
address randomisation on, no mapping at a PS2 address, the heap an arena, the game thread on the host's stack, no
timer signal, no float trap). On Windows the same game image is still an ELF file (`dw2win.elf`) that `dw2.exe`
(launcher.c: an image at 0x00100000 holding the PS2 range) and `dw2host.dll` (host_main.c: an ELF loader that maps
the 32 MB PS2 RAM section at 0x00100000 and its mirrors; linux_abi.c: about 65 Linux C library functions; signals.c:
Linux-style signals, `DW2_WATCHPAGE`) load and serve. Main decided (Progress) that the Windows side of Step 9.7 (the
reservation, the RAM section, `DW2_WATCHPAGE`) goes with this lane's rewrite rather than being patched in a loader
that is deleted.

## Goal (NATIVE_PLAN 14.4)

1. Build the game for Windows directly with the MinGW-w64 i686 compiler the host already uses: every game unit and
   `port/src` compiled by `i686-w64-mingw32-gcc`/`g++` into COFF objects (a `--target windows` in pc_link.py, or a
   second compile pass like today's `port_win`, whichever keeps pc_link's stage 2 renaming, C++ pairing, inline
   aliases and stubs working: i686 COFF names carry a leading underscore; `-fno-leading-underscore` plus aliases for
   the C library names the image imports is one way, adapting stage 2's name tables is another: decide, and log it),
   linked with the host's code (video.c, vk.c, input.c, audio.c, the settings) into one PE executable per release,
   `dw2-us.exe`, `dw2-jp.exe`, ... (or one `dw2.exe` with a DLL per release: decide and log). The launcher picks the
   release by the disc found, as now.
2. The C library: MinGW's (msvcrt/ucrt) directly; what the port calls that Windows lacks gets a small Windows
   implementation in the host (no Linux emulation layer: no `linux_abi.c`).
3. Threads and thread data: the port's threads through the C runtime or Win32 directly; the thread block
   (`DW2_THREAD_BLOCK`, today `%fs:0x14` set by the loader) becomes ordinary `__thread`/TLS of the compiler if MinGW's
   emulated or native TLS is fast enough, else stays the host's block (measure: the raster and drawing threads read
   it per pixel batch).
4. Delete `linux_abi.c`, the ELF loader in `host_main.c`, `signals.c` (all of it: no signal is needed after 10.1 and
   10.2), the launcher's PS2 reservation and image base, the RAM section and mirrors, `DW2_WATCHPAGE`, and the
   `dw2win.elf` link in pc_link.py. Crash logs come from a Windows unhandled-exception filter (`SetUnhandledExceptionFilter`:
   the faulting address, registers, a frame-pointer backtrace named by the image's own symbols, as the Linux host
   writes it), the only handler installed.
5. Stack alignment: the game's objects assume what GCC assumes on i686 Windows when they are compiled for it (4-byte
   incoming); keep `-msse2 -mfpmath=sse` and the game thread's MXCSR set-up (flush-to-zero, denormals-are-zero,
   exceptions masked). Check x87 float returns and struct returns now that every object is compiled by one compiler
   for one ABI (they agree by construction; the narrow-return wrappers stay).
6. Test (never on this PC: Windows Defender removes dw2.exe outside the folder Daniel excluded). The guest has Wine
   (Daniel, 2026-12-03): run the Windows program there headless (xvfb, the same environment variables as
   tick_ab.sh: DW2_LOCKSTEP, DW2_FIXED_SEED, DW2_DIGEST, DW2_TICKSHOTS, DW2_PAD) and compare its digest and frames
   with main's Linux baselines (digest_compare.py, shot_compare.py): every tick equal and the frames identical is
   this lane's exit test (if Wine's Vulkan cannot draw on the guest, the digest alone, and say so). Also: the build
   of all five releases with no unresolved name; `objdump -p` shows only Windows system DLLs and the Vulkan loader
   (and SDL2 if used); `DYNAMIC_BASE` set, nothing at a fixed address. The Linux build must stay exactly as it is
   (Free Mode A/B against main's baseline) after every change to shared files.

## Files

**native-win owns** `port/host_windows/` (all of it), the Windows parts of `pc_link.py` (the target switch, the
Windows link; small separate hunks: main edits pc_link.py too, for the -m64 switch), `port/include/dw2_host.h`'s
thread-block part, and port/src hunks under `#ifdef DW2_HOST_WINDOWS` (or `_WIN32`). Shared with main:
`port/src/runtime.c`, `platform.c` (small separate hunks). Must not edit: game sources (`src/`, `include/`): if a
game unit does not build with MinGW, describe it in the hand-back (main or a lane makes the PC-guarded change with
verify5), and the renderer (`render*.c`, `display.c`, `draw2d.c`, `native_*.c`: main's).

## Hand-back

Commits on `native-win` (merge main before the final build), this file's State, a Progress entry in
NATIVE_PLAN.md on the branch, and a final message: what was deleted, how the executable is built, what remains to
run on Windows, the tests.

## State

- 2026-12-03: lane opened by main (branch `native-win`, worktree `..\worktrees\native-win`).

## Log
