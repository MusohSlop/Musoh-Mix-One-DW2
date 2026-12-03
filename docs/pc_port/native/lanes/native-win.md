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
- 2026-12-03: the Windows program is native: `dw2-<release>.exe`, game + port + host compiled by MinGW-w64 i686 and
  linked as one PE (`tools/pc_port/pc_win.py`, `port/host_windows/build.sh`), plus `dw2.exe` (starts the first
  `dw2-*.exe`, which runs the disc's release) and the settings launcher. Deleted: `linux_abi.c`, `signals.c`, the
  ELF loader and the PS2 address map in `host_main.c`, the launcher's reservation and fixed image base, the RAM
  section and mirrors, `DW2_WATCHPAGE`, `dw2host.dll`, the `dw2win.elf` link and `port_win/` compile in pc_link.py.
  Crash log from `SetUnhandledExceptionFilter`, the only handler. Under Wine on the guest (`tools/pc_port/win_ab.sh`)
  the US program runs Free Mode in lockstep: every one of the baseline's 9,762 ticks equal to main's Linux baseline
  (620c06595) and 30 of 30 frames identical; the attract opening every one of its 8,279 ticks equal and 53 of 55
  frames identical (frames 2700 and 2800 differ by 1 or 2 in red or green in the blurred background, at most 7:
  cause not found, Log). The Linux
  build is unchanged (Free Mode against the same baseline: every tick, 30/30 frames). All five releases build.
- Next (main's or a later lane's): the float maths (Log, "Left"), a run on Daniel's Windows, the docs that still
  describe dw2host.dll (BUILD_PLAN.md, HANDOFF.md, host_linux.c's header comment), the 64-bit Windows build
  (x86_64-w64-mingw32, with the -m64 work).

## Log

- Decided (agent): **a second compile pass from a plan, not a `--target windows` inside pc_link.** pc_link builds the
  Linux program as before and writes `win_plan.json` (each unit in link order with every objcopy operation stages 2,
  2b and 3 did to its object: renames, localize, weaken, globalize, the data's alignment; WIN_OPS); `pc_win.py`
  compiles every unit and `port/src` again with `i686-w64-mingw32-gcc/g++` and replays those operations on the COFF
  objects. The decisions are made once, on the ELF objects, so both programs are the same program; stage 2's code
  (readelf, C++ pairing by demangled signature) stays as it is and the Linux build is untouched. `build.sh` runs
  pc_win.py itself when its objects are older than the plan, so the build commands are the same as before.
- Decided (agent): **names: `-fno-leading-underscore`** for every game and port object (a C name is its assembler
  name, as in ELF: stage 2's names, the generated sources' `__asm__` names and the alias scripts mean the same), and
  build.sh aliases each C library name the objects use to MinGW's (`memcpy = _memcpy`, `__divdi3 = ___divdi3`, the
  formatted output to `__mingw_*`, glibc-like), skipping names a MinGW library defines as they are (`___chkstk_ms`,
  `__tls_index`). The host is compiled with MinGW's own names and reaches the port's by `__asm__` labels.
- Decided (agent): **`-mabi=sysv`** for game and port: MinGW's g++ makes member functions `thiscall` (this in ECX)
  by default, while GCC 2.9's convention and the hand-written C callers of C++ functions pass `this` on the stack.
  **`-mno-ms-bitfields`**: GCC's structure layout (the PS2's), not Microsoft's. **`-mincoming-stack-boundary=2`**:
  MinGW's GCC otherwise assumes 16-byte alignment at entry (tested: no realignment), Windows gives 4.
  `-msse2 -mfpmath=sse` kept; the game thread gets the MXCSR and x87 control word the port's constructors set on the
  first thread (as a Linux thread inherits them), and posix.c's `pthread_create` does the same for the port's
  threads (Windows starts threads with 53-bit x87 precision). Float and struct returns: every game and port object
  is compiled by one compiler with one ABI, so callers and callees agree; nothing in the game or port calls a C
  library function that returns a structure; the narrow-return wrappers stay (pc_link stage 2b, replayed).
- Decided (agent): **weak definitions**: a COFF weak definition binds its own object's references to itself (tested
  under Wine: two copies of a variable), so pc_win.py picks the ELF link's winner (the first strong definition, else
  the first weak one in link order) and makes every other copy an undefined reference in its object (the symbol
  table patched; its bytes stay, unused): 21 in the US link. On PE the assembler also binds an object's references
  to a global it defines itself to its section, not to the symbol, so those relocations are moved onto the
  (now undefined) symbol too: without that the opening crashed (InitScene: g_scene00's constructor, in the
  `_GLOBAL__I_g_pad` unit whose weak copy loses to the data unit's, built its own copy; the scene table points at
  the data unit's, whose vtable stayed null). Free Mode never reaches the opening, so its lockstep had passed.
- Decided (agent): **`#pragma interface` is dropped for MinGW** (pc_syntax.compile_with_model, MinGW only): on PE
  targets g++ makes every function of such a file a linkonce copy emitted only where used, so a unit's own functions
  vanished (slot_A272's AddSmokePacket and 23 others). Without it MinGW emits the inline functions it does not inline
  as linkonce copies; a copy whose name the program defines elsewhere becomes a reference to it (none in the US
  link), one nobody else defines stays (2: an inline constructor Linux inlined everywhere, and its local static).
  Static functions stage 2 makes global keep their symbol with `-Wa,-L` (the COFF assembler drops local names
  beginning with L: LoadBankData).
- Decided (agent): **constructors in the ELF order**: an ELF program runs them by priority, equal priorities in link
  order; MinGW walks a name-sorted `.ctors` list backwards. pc_win.py renames each object's `.ctors` sections
  (`.ctors.!K`, `.ctors.PRIO.!K`, K counting down with the link position) so the walk is the Linux order. The host's
  start (`host_first`, constructor 100) runs before the port's (101 and up, which read the disc), as in
  host_linux.c; `main` sets `dw2_host` after all constructors, as host_linux.c's last constructor does.
- Decided (agent): **one executable per release (`dw2-us.exe` ...) and a small `dw2.exe`** that starts the first one
  present; a program whose disc is another release's starts that release's program in its place with the same
  environment, waits and ends with its exit code (`become`, as host_linux.c executes the other). The option
  screen's TEXT row starts the chosen release's program (`host_restart`). The settings launcher looks for
  `dw2-*.exe`. (One exe with a DLL per release would have needed a loader-like split of game and host again.)
- Decided (agent): **the C library is MinGW's directly** (msvcrt, MinGW's C99 printf); `posix.c` has only the POSIX
  calls `port/src` makes that Windows lacks or has otherwise, with the Linux values port/src passes (it is compiled
  without system headers and declares them itself; native_dev.c and native_stage.c, which this lane may not edit,
  pass `open(..., 0x241, 0644)`): open/read/write/close/lseek/pread on handles, mmap of anonymous memory,
  clock_gettime/nanosleep, opendir/readdir in memcard.c's layout, getenv from Windows' environment (the host sets
  the disc's paths with SetEnvironmentVariable), pthread_create/self, backtrace/dlsym from the program's own COFF
  symbol table, exit/_exit/abort into the host's exit, operator delete into the game's free. `pthread_sigmask` is a
  no-op (render.c and render_gpu.c, main's files, call it; there are no signals). No ELF, no glibc structure but
  memcard.c's dirent, no signal. **qsort is a stable merge sort**: the Linux program's glibc qsort is one, and the
  smoke's depth sort (slot_A272) shows the order of equal elements.
- Decided (agent): **thread data: the executable's static TLS by hand** (`dw2_host.h`): the block lives in
  `.tls$dw2` (services.c), found through `%fs:0x2c`, `_tls_index` and `_tls_start`: three loads, every thread of the
  process has it without set-up. MinGW's own `__thread` is emulated (a call to `__emutls_get_address` each use);
  the block is read once per recording check (render.c), so either would do, but the hand-made one needs nothing
  of winpthreads. No measurement was needed for that.
- Decided (agent): **no signal-based debugging on Windows**: DW2_WATCHDOG, DW2_PROFILE and DW2_FPESITES log that they
  are the Linux program's (platform.c, runtime.c under DW2_HOST_WINDOWS); the host has DW2_HOSTSTATUS and
  DW2_HOSTPROFILE. runtime.c installs no handler on Windows: the host's exception filter writes the crash log.
- Decided (agent): **the tick digest of the Windows program hashes pointers as the Linux program has them**
  (heap.c under DW2_HOST_WINDOWS calls the host's `dw2_win_canon`): its data and code lie elsewhere (another linker,
  another format), so a word pointing into them is taken as symbol + offset and given that object's canonical
  address in the Linux program (`DW2_DIGESTMAP`: the Linux program's `nm -p`; a local name by its rank among the
  locals of that name, both programs being linked in one order); heap pointers from the Linux heap's canonical
  start. Proved at tick 5039 with dumps of both programs compared word by word as symbols: identical.
- Decided (agent): **the preferred image base is 0x60000000** (`DYNAMIC_BASE` stays: Windows may put it anywhere).
  At 0x56000000 Wine relocated it to 0x00120000 (the 19 MB image overlaps the guest's 32-bit Linux mappings there),
  and then game numbers such as 0x00460046 fell inside the program and the digest took them for pointers (it
  differed from tick 5039; the dumps were identical). 0x60000000 is where dw2host.dll lived.
- Decided (agent): the game's own named sections (`.rodata.loading`, `.sdata.*`, `.strings.*`, `.trace_newline`,
  `.sbss`) go into `.rdata` and `.data` in the PE script (they were 50 output sections of their own).
- Decided (agent): `host_exit` ends the process without running the C++ static destructors, as the old host did.
- Decided (agent): **the Wine runs use `DW2_ASPECT=16:10`** (win_ab.sh): the Linux program without a dw2.ini takes
  the shape nearest its screen (xvfb's 1280x800: 16:10, 64 columns more on each side), the Windows one 4:3, and the
  view's width is part of what the game simulates (SetView): at 4:3 the frames differed from tick 800 (the help
  line's crawl) and the digest from tick 5225; at 16:10 every frame is identical.
- Decided (agent): **mmap's "anywhere" is high: from 0xb0000000 downwards** (posix.c), beside the heap's place in a
  digest run (0xa4000000), as Linux maps high. Bottom-up, the port's large buffers (dw2_big_alloc: the frame's
  packet buffers, hashed as their PS2 addresses) lay at 0x0a......, and a unit's number 0x0a5c0000 was taken for a
  pointer into them: the digest differed for single ticks in battle (7580, 7592, 7860, ... the same in every run)
  while dumps of those ticks were identical. Found by hashing twice (the state did not change while hashed) and
  writing the live canonical words of tick 7580 (one word of 207,900 differed). Wine's MEM_TOP_DOWN then gave
  0x3ddd0000 and below (small positive floats: one tick, 9537, still differed), and Wine reports the upper 2 GB as
  one reservation of its own while it allocates there on request, so the search tries each place. Also a test
  switch, DW2_CANONTEST=in,out (the host's canonical words of a dump), and a log line for each allocation of 1 MB
  or more.
- Found: a run of the Windows program under Wine at a relocated base (0x00120000) ran correctly for 9,800 ticks
  (the base relocations work); the digest there differed only by game numbers taken for pointers (above).
- Found (the float maths, left for main): glibc's i386 `sinf` and `powf` are not `(float)sin(double)` /
  `(float)pow(...)` (1.4 % and 0.06 % of 4 million inputs differ), MinGW's are; msvcrt's `acos` and `tan` (Wine's
  here, Microsoft's on Windows) differ from glibc's in the last bits of the double. `atanf`, `fmodf`, `asin`,
  `atan2`, `log` agree on the inputs tried, and after rounding to float (mathfix.c's acosf, tanf, asinf, logf)
  acos, tan, asin and log agree on 4 million inputs. A Linux build with double-based `sinf`/`powf` gives the
  baseline's digest and frames in Free Mode and the opening (55 of 55): they do not show in these runs. Still, the
  Windows program takes sin, acos and tan from msvcrt (Wine's here, Microsoft's on Windows): for bit-identical
  results on any Windows the port should own these functions in both programs (fdlibm-style, mathfix.c), a change
  to the Linux program's results only where glibc's `sinf`/`powf` round otherwise: main's decision.
- Open (left): the opening's frames 2700 and 2800 under Wine differ from the Linux baseline by 1 (some 2, at most
  7) in red or green over 10 to 20 % of the pixels, in the blurred background (the digest is equal at every tick,
  the other 53 frames identical). Not the C library's sinf/powf (the Linux variant above is identical there) nor
  acosf/tanf/asinf/logf (equal after rounding). Candidates: the x87 code of MinGW's own sqrt/atan2/log against
  glibc's, a difference of codegen between the two GCC 14 builds in the blur's float code, or the order of the
  opening's texture copies on the drawing thread. Next step: DW2_SENDHASH on both programs around tick 2700 (the
  drawing thread's commands hashed as queued) says whether the commands or the GPU differ.
- Found (DW2_CRASHTEST=200 under Wine): `[host] crash: exception c0000005 at ... (the game thread)`, `writing
  address 00000004`, the registers, the backtrace by frame pointers (vblank_tick, dw2_vblank_poll, ..., TITLE_Main,
  main, _game_thread@4) and the code addresses on the stack, then `crash log <date>.txt` and exit code 4.
