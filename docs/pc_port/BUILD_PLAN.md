# DW2 PC port: build plan

Status: plan written 2026-11-27; phases 0-8 done. Since 2026-11-30 the work follows [NATIVE_PLAN.md](NATIVE_PLAN.md),
which replaced the emulated hardware this plan's phase 5 built.

**The program as it now is (2026-12-06).** One native program per release, for Linux (`dw2-us` ... `dw2-de`,
`port/host_linux`, started by `start.sh`) and for Windows (`dw2-us.exe` ... `dw2-de.exe`, `port/host_windows`, with
`dw2.exe` and the launcher `dw2-launcher.exe`): the game's units and `port/src` compiled for x86 and linked with the
host. Each builds as a 32-bit (i386) and a 64-bit (x86-64, `pc_link.py --m64`) program from the same sources; the
two simulate tick for tick the same (`tools/pc_port/m64_check.sh`, NATIVE_PLAN section 13). The game draws through the Vulkan 1.3 renderer by name (runs, stage programs, textures; no GS, VIF or GIF
words built or read: NATIVE_PLAN section 1); VU0 maths is native and bit-identical; the SPU's mixer and reverb are
the port's; the float maths is newlib's (`port/src/newlib_libm.c`). Nothing emulated is left: no software GS, no VU
interpreter, no PS2 address range, no `dw2host.dll` or ELF loader, no `renderer=`/`DW2_RENDERER`/`DW2_GDI`
setting. How to build, run and set the program up: `port/host_linux/README.txt` and `port/host_windows/README.md`;
the settings in `dw2.ini` are those two files' tables. The sections below are the plan as it was carried out, with
its log: where they name the software GS, `ps2mem.c`, `dw2host.dll`, the `.elf` images, GDI or `renderer`, they
describe a step on the way that NATIVE_PLAN later removed.
Numbers marked *measured* come from the ledger, the link reports, the cheat inventory or the
data-sizing pass. Effort figures marked *guess* are guesses.

Related documents: [LINKING.md](../LINKING.md) (what is linked from source today),
[cheat_inventory.md](cheat_inventory.md) and [cheat_inventory.json](cheat_inventory.json) (474 PCSX2
cheats mapped to named US functions), `docs/local/handoff_main.md` (state of the matching project).

## 1. Goal and ground rules

**Goal.** A native Windows build of Dynasty Warriors 2 from the matched source, drawing with
Vulkan (Daniel, 2026-11-26), that plays the same as the PS2 game and adds PC options: any
resolution and aspect ratio, high refresh rates, remappable input, and the community cheats as
menu options. Linux should fall out of the same code because every dependency below is portable.

**Required features (Daniel, 2026-11-27).**

1. Vulkan renderer.
2. A game files folder: the user drops their own copy of the game there and the port takes every
   resource other than code from it. Nothing from the game ships with the port (section 4,
   phase 4).
3. Native widescreen as an option, and selectable resolutions (section 6.3).
4. Text language and audio language chosen separately, from the regions whose files are in the
   folder. English is the default for both (section 9.1).
5. Frame rate choices: locked 30, 60, 120, 240, and unlocked (section 7).
6. The inventoried cheats in two in-game menus, **Gameplay Options** and **Cheats**, built from
   the game's own menu code and art so they look like part of the original (section 10).
7. Ready for Musou Mix: adding characters from other games later must not break anything, and
   the character select must work whether they join the existing screen or a new one
   (section 12.6).

**Long-term goal.** "Musou Mix": one PC program in which characters from several Warriors games
(later: HW:DE, FEW, OP PW3, WO4U and others) fight on each other's stages while each character
keeps the look and feel of its source game. Section 12 says what that requires of the DW2 port.
The standing rule from the HW:DE inventory applies: a visiting character keeps its own shaders
and is lit by the host stage.

**Ground rules.**

1. *Until 2026-11-29:* the PS2 build stays byte-exact in all five regions; every change to `src/` or
   `include/` made for the port must vanish in the PS2 build and is re-proved before it merges.
   *From 2026-11-29 (Daniel):* this is a native PC port, not an emulator, and it must run every
   release; the game's code may be changed freely where the port needs it, as long as a clean copy
   of the decompiled sources of all five releases is kept. That copy is the tag
   `clean-decomp-2026-11-29` (every release rebuilt and compared that day: all five SHA-identical),
   with a bundle of the repository and an archive of the tagged tree in `..\backups\`. Where a
   change keeps the PS2 bytes for free (a `DW2_PLATFORM` guard, a proven source swap), it still does,
   and the five-region proof stays the check for such changes; it is no longer a condition.
2. One source tree. Game code is shared between the PS2 build and the PC build. PC-only code lives
   in a new top-level `port/` directory that the PS2 tools never compile.
3. No game data in the repository. The PC program reads the user's own disc image (or a folder
   extracted from it). This matches the existing rule in `AGENTS.md`.
4. Local commits only, no push, no model names in files or commits.
5. Each phase below has an exit test. A phase is not finished until its test passes.

**Approvals this plan needs from Daniel before the step that uses them** (`AGENTS.md` still
forbids these for the matching work):

* Installing a PC toolchain and running the first PC builds (phase 3).
* Extracting and inspecting more disc files than the executables (phase 0).
* Emulator work, used as the reference for comparison tests (section 11).

## 2. Where the project stands (measured)

| Item | State |
|---|---|
| Functions | JP 3,704 and US/EU/FR/DE 3,737, all exact, all five executables link SHA-identical |
| Code split (JP) | game C 1,854 functions / 813 KB, game C++ 730 / 188 KB, library 1,120 / 182 KB |
| How functions matched | 3,040 plain C/C++, 459 with reviewed macros, 205 original assembly |
| The 205 assembly functions | 135 `klib` (EE kernel calls), 35 `libvu0` (vector maths), 18 `mpc` (MPEG colour conversion), 9 libc string/memory, 3 `crt0`, 1 `sifcmd`, and 4 game C++ (3 `CoreShader`, 1 `NdimGeometry`) |
| Header-inline copies | 332 (JP/US) or 336 (EU/FR/DE), all from source |
| Data | still copied from the originals: `.data` 489 KB (only 40.7 KB non-zero), `.rodata` 78 KB, `.lit4` 6.6 KB, `.sdata` 5.8 KB, `.bss` 752 KB (JP). About 1,700 pointer words in `.data` and pointer tables in `.rodata` need typed definitions |
| Already emitted by matched objects | 28.5 KB of `.rodata`, all of `.lit4`, 9.5 KB of `.data`, 442 B of `.sdata` (checked, not yet used by the link) |
| VU microcode | `.vutext` 16.2 KB + `.vudata` 7.7 KB, byte-identical in all five regions, copied |
| Region timing | Europe stores 60 Hz frame counts as n*5/6 and per-frame speeds as x*1.2: `DW2_FRAMES` 19 uses, `PAL_SCALE` 70 uses, in 17 files (`include/region.h`) |
| Cheats | 474 entries, about 150 distinct effects, nearly all code patches with a named function |

What "100% matched" does not give us: the data as source, a whole-program link, anything from the
IOP side (sound driver modules on the disc are separate programs and are not decompiled), the VU1
microcode as readable code, or a single line that runs on a PC.

## 3. What a PC port has to replace

The game code calls a fixed boundary of PS2 services. The port replaces everything below that
boundary and keeps everything above it.

| PS2 piece | Where it is in the tree | PC replacement |
|---|---|---|
| Start-up, threads, interrupts, semaphores, vblank | `000_crt0`, `klib`, `thread`, `intr`, `003_system` | `port/platform`: normal `main`, a frame loop, and stubs or host threads |
| Disc reading | `eecdvd`, `006_cdlib`, the file table in `.data` (US 0x36d584) | `port/vfs`: reads by file name from a disc image or folder; LBA table becomes a lookup |
| GS, GIF, VIF, DMA, VU1 | `graphdev` (21 units), `libdma`, `libgifpk`, `libvifpk`, `devvu1`, `devvif1`, game side `009_gsfunc`, `069_setprim`, `185_PacketUtils`, `166_CoreShader`, `draw_model_vu1` | `port/gfx`: Vulkan renderer, section 6 |
| VU0 vector maths | `libvu0`, `031_vu0lib`, inline COP2 in game code (`config/cop2_census.json`) | `port/vu0`: C implementations, section 5.4 |
| Sound | `kessound`, `koeiads`, `045_msnd`, `sifrpc`/`sifcmd`, plus the IOP sound modules on disc | `port/audio`: SPU2-style mixer and stream player, section 8 |
| Movies | `mpeg`, `libipu`, `ipuinit`, `playmov`, `videodec`, `audiodec`, `mpc`, `csc`, `057_movie` | `port/movie`: MPEG-2 decoder library drawing to a texture |
| Pad | `libpad`, `013_padfunc`, `189_KzPad` | SDL gamepad and keyboard, pressure and rumble mapped |
| Memory card | `libmc`, `050_memcard` | save files in the user profile folder; import of PS2 saves |
| C library | newlib units (`malloc`, `printf`, maths, string) | host C library, with `rand` kept bit-identical (section 5.5) |

Rule of thumb: the whole `library` group (1,120 functions) is **not compiled** on PC. Its public
functions are re-implemented in `port/` with the same names and signatures, so game code does not
change. This is the single most important scoping decision; it removes 201 of the 205 assembly
functions from the problem at once.

## 4. Phases

Each phase lists what to do, in order, and the test that ends it. Phases 1 and 2 can overlap with
phase 0. Phases 6 to 8 can run in parallel once phase 5 passes.

### Phase 0. Inventories (reading only)

1. **Disc inventory.** List every file on the US disc with size and type: archives, models,
   textures, motions, stage data, sound banks, streams, movies, IOP modules (`.IRX`). Record the
   container formats. Output `docs/pc_port/disc_inventory.md`. (`tools/extract_disc.py` exists.)
2. **SDK boundary.** From the JP link map, list every library function that game code calls
   directly, grouped by service (table in section 3). That list is the exact API `port/` must
   provide. Expect a few hundred of the 1,120. Output `docs/pc_port/sdk_boundary.md`.
3. **COP2 census.** Extend `config/cop2_census.json` into a list of every VU0 macro instruction
   form used in game code and how many times. That fixes the size of `port/vu0`.
4. **VU1 programs.** Split `.vutext` into its microprograms, find which draw routine uploads and
   calls each, and write one paragraph per program on what it does (transform, lighting, fog,
   clipping, output primitive type). Output `docs/pc_port/vu1_programs.md`.
5. **Hardware touch list.** Grep game code for direct hardware access that bypasses the
   libraries: fixed addresses (0x10000000 timers, 0x12000000 GS privileged registers, scratchpad
   0x70000000), `DI`/`EI`, cache flushes, `lq`/`sq` 128-bit moves, `long` used as 64-bit.
6. **Global data list.** For each data address the cheat inventory touches, and each pointer
   table, record the owning unit. This seeds phase 1.

Exit test: the five documents exist and every cheat-inventory "data 0x..." address has an owner.

**Phase 0 result (2026-11-27): exit test passed.** Documents: [disc_inventory.md](disc_inventory.md),
[sdk_boundary.md](sdk_boundary.md), [cop2_forms.md](cop2_forms.md) (the step 3 census, kept beside the
matching census instead of extending it), [vu1_programs.md](vu1_programs.md),
[hardware_touch.md](hardware_touch.md), [data_owners.md](data_owners.md). Tools: `tools/pc_port/phase0_scan.py`,
`disc_inventory.py`, `vu1_programs.py`. All US-based, *measured*. What changes the plan:

* **Boundary:** 215 of the 1,120 library functions are reached from game code (graphics 50, VU0 maths 36,
  Koei sound 29, newlib 15, compiler runtime 13, movies 13, pad 12, SIF 12, memory card 12, disc 9, libm 8,
  kernel 6), plus 4 library globals. The Koei sound libraries (`kessound`, `koeiads`) are library units,
  so section 8's boundary moves to their 29 public functions.
* **Sound (section 8 step 5 answered):** no sequence data on the disc. Music is 19 streamed SPU ADPCM tracks
  in `BGM.BNS`; effects and voices are Sony HD/BD banks in `LINKDATA.BNS`, played through `kesSndHSyn*`.
  The port needs an HD/BD bank player and an ADPCM stream player, no IOP sequencer.
* **Disc:** `LINKDATA.BNS` has no index; the executable addresses it by sector tables (78.6% of sectors in
  named tables, the rest from code constants still to list). Textures are TIM; models use a `"PS2 "`
  container; the opening scenes use `SCENE.SDF` (TMD/TOD/FTX).
* **Languages (section 9.1):** voice banks come in four languages (JP, English = US/EU, FR, DE).
* **VU:** 17 programs: 16 VU1 plus one VU0 program of sin/cos/atan2 and rotation matrices, called 439 times
  by `vcallms` from game C. Those must be reproduced exactly, not with libm. Several VU1 programs share
  address 0 and are re-sent every frame, so the packet interpreter keys programs by source address.
* **COP2:** 7,349 instructions in 83 forms (56 mnemonics) in game code.
* **Hardware:** game code touches the scratchpad (101 functions), GS privileged registers (9) and timers (5)
  directly; `long` appears 551 times in 60 game units, `asm` 16 times in 7.
* **Data:** all 246 cheat data addresses have an owner (2 in `.sbss` are nearest-symbol owners). The initialised
  data has 2,684 real pointer words (1,665 `.data`, 975 `.rodata`, 44 `.sdata`) plus 2,866 switch jump-table words.

### Phase 1. Data sections as source

This is the job sized on 2026-11-27 at 6 to 10 sessions for all five regions (*measured basis,
estimated effort*). The port needs it for JP and US only; the other regions can follow.

1. Switch the link stage from "link code fragments into the original layout" to a real
   whole-program link in which every unit contributes its own `.data`, `.rodata`, `.sdata`,
   `.lit4`, `.bss` in original order. This is the largest single cost.
2. Define the zero-filled globals and `.bss`/`.sbss` in order (easy: about 448 KB of `.data` is
   zero).
3. Type the roughly 1,700 pointer words in `.data` and the `.rodata` pointer tables as structs
   and arrays with real symbol references. Do the tables named by the cheat inventory first
   (bodyguard table 0x368d48, motion table 0x359160, CPU inventory 0x341e94, event tables
   0x36eb84, unlock flags 0x3a78c4, pad map 0x3a5ba8, clip constants 0x3503c8).
4. Strings: Shift-JIS in JP, translated text in the others. Keep them as byte-exact escaped
   strings in source; a readable comment beside each is enough.
5. Leave `.mdebug`/`.stab`/`.symtab` copied. The port does not need them.
6. Leave `.vutext`/`.vudata` copied. The port re-implements VU1 (section 6) and never runs it.

Exit test: `SLPM_620.05` and `SLUS_200.79` link SHA-identical with `.data`, `.rodata`, `.sdata`
and `.lit4` coming from source, and the link report shows 0 retained bytes in those sections.

**Phase 1 result (2026-11-27): exit test passed for JP and US.** [phase1_data.md](phase1_data.md).
`link_build.py --data` links 180 data units from one region-guarded source set, proven per symbol (JP 1,741
symbols, run `link-20261127-172446-71d04c74`; US 1,752, run `link-20261127-171712-fe1f6768`), together with the function objects' owned data.
Both executables rebuild SHA-identical, and `.data`, `.rodata`, `.sdata` and `.lit4` keep only zero alignment
padding from the originals. Left for later: typing (step 3), 29 pointer words still written as numbers, and EU/FR/DE.

Why the port waits for this: on a PC every global must have a C definition with a type, and a
pointer stored in data must be a real pointer the linker fills in. A copied blob cannot provide
that on a 64-bit machine.

### Phase 2. Make the source portable (PS2 build unchanged)

Work entirely in headers and macros so the PS2 bytes do not move. Run the full proof after each
header change, as today.

1. **Platform switch.** One macro, `DW2_PLATFORM` (`PS2` default, `PC`), set by the build. All
   port conditionals test it. No `#ifdef _WIN32` in game code.
2. **Types.** A `ps2types.h` for PC that defines the SDK's fixed-size types exactly:
   `u_long`/`long` as 64-bit (EE `long` is 64-bit; Windows `long` is 32-bit, so every `long` in
   game code must go through a typedef), `u_long128` as a 16-byte aligned struct, `sceVu0FVECTOR`
   as 16-byte aligned `float[4]`.
3. **Compiler.** Use clang for the PC build (clang-cl on Windows). The source uses GNU C
   extensions and 1999-era C++ that MSVC will not accept. Flags: `-fno-strict-aliasing -fwrapv
   -fno-delete-null-pointer-checks -fsigned-char`, because the original compiler was forgiving
   about all four and the matched source was written to reproduce its output, not to be clean.
4. **Matching macros.** The 459 macro-matched functions and the `FAKEMATCH` tricks need a PC
   definition of each macro that keeps the meaning and drops the trick. Empty-template
   `__asm__("" : ...)` barriers become nothing. List them all first (`grep` for `asm(` and the
   macro headers), then give each a PC branch.
5. **The four game assembly functions** (3 in `166_CoreShader`, 1 in `165_NdimGeometry`) need a C
   equivalent used only on PC. Write each from the assembly and test it against the original with
   random inputs (section 11).
6. **Pointer size.** See section 5.1. Add `static_assert(sizeof(T) == N)` for every struct that
   is read from a disc file or laid over a byte buffer, with N taken from the PS2 build.

Exit test: the full five-region proof still passes, and a syntax-only PC compile
(`clang -fsyntax-only`) of every game unit reports no errors.

**Phase 2 result (2026-11-27): exit test passed** ([phase2_portable.md](phase2_portable.md)). Every built
game unit and data unit compiles with `-fsyntax-only` for 32-bit x86 (guest GCC 14) in all five regions, and all
five regions still rebuild SHA-identical. Changes: `include/platform.h`; `-D TI=V4SI` for the EE 128-bit type;
60 zero stores written `(u128){0}` (same EE code); three `'
'` constants in `053_ending.h`. Then `include/ee_macros.h` got a PC branch:
`port/include/dw2_vu0.h`, a C model of the VU0/EE state, plus `port/include/ee_macros_pc.h`, generated by
`tools/pc_port/ee_macros_pc.py`, which replays every primitive's instructions in order. The four whole-function
assembly sources got hand-written PC branches. Every built unit now compiles to real 32-bit x86 objects in all five
regions, and the five-region PS2 proof still passes. The data model is reproduced as well:
`tools/pc_port/pc_model.py` handles 64-bit `long`, 8-aligned 8-byte members, GCC 2.9's alignment-attribute rules and
4-byte C++ `bool`. The layout audit then finds equal size and alignment for every struct/union/class in all units,
except 5 polymorphic C++ classes (vtable pointer placement). Open before phase 3: the C++ ABI and link naming,
member-offset checks, and the VU0 runtime (`dw2_vu0_callms`).

### Phase 3. First PC build, no graphics or sound

1. `port/CMakeLists.txt` builds all `src/game_c` and `src/game_cpp` units plus `port/` into
   `dw2.exe`. Nothing from `src/library`.
2. Implement the SDK boundary from phase 0 step 2 as stubs that log once and return success.
3. Implement `port/platform` (entry, frame loop, timing), `port/vfs` and the C library pieces.
4. Run headless: boot, load the title screen's files, enter a battle from a scripted pad
   recording, run 60 seconds of game logic, exit.
5. Run the same under AddressSanitizer and UndefinedBehaviorSanitizer and fix what they report in
   PC-only branches (never by changing PS2 bytes).

Exit test: the scripted run finishes with no crash and no sanitizer report, and the unit count,
positions and HP after N frames are logged (they become the baseline for section 11).

### Phase 4. Assets from the user's disc

0. **The game files folder.** A folder named `gamefiles` beside the program, one subfolder per
   region the user owns (`gamefiles/us`, `gamefiles/jp`, `gamefiles/eu`, `gamefiles/fr`,
   `gamefiles/de`). Each may hold a disc image or the files copied off the disc. On start the
   port scans the folder, identifies each region by the hash of its executable, and reports
   what it found. With nothing in the folder it shows one screen saying what to put where.
   US is required for the first release; the others add languages (section 9.1).
   Text and fonts that live inside the game's executable are also read from the user's copy at
   run time, not compiled into the port (section 9.1).
1. `port/vfs` mounts each `.iso`/`.bin` image or extracted folder found there.
   Support the 2048-byte and raw 2352-byte sector layouts.
2. Replace the LBA/size table lookups with name lookups, keeping the original table as the index
   so region differences stay data.
3. Check the image by hashing the executable inside it against the five known SHA-256 values in
   `LINKING.md` and refuse unknown discs with a clear message.
4. Loaded files that contain 32-bit offsets or pointers are fixed up by the game's own loaders;
   confirm each loader against the `static_assert` list from phase 2.

Exit test: every file the game opens during a full battle and the menus is served from the image.

### Phase 5. Picture: first playable

Section 6 has the design. Order of bring-up: 2D sprites and text (title, menus), then stage
geometry, then units, then effects, shadows and fog, then post effects (feedback blur, fades).
Add the pad (SDL) and saves at the same time so the game can be played.

Exit test: Yellow Turban Rebellion can be played from character select to the results screen at
640x448 with correct picture, compared by eye and by screenshot against the emulator.

**Phase 5 progress (2026-11-27, US, headless, scripted pad).** Stage A runs as a software reference renderer
on the build guest (`port/src/gs.c` software GS on its own thread, `port/src/vu.c` VU0/VU1 interpreter and VIF
front ends; frames dumped with `DW2_FRAMES`). Verified by eye from dumps: title screen, PUSH START, the 3D
crystal mode menu, Musou Mode, the briefing for the Yellow Turban Rebellion (3D map, army markers, story
text, menu), and the first battle with its full HUD (morale, minimap, messages, portrait, K.O. count).
Float semantics: the EE FPU and the VUs never produce Inf or NaN (x/0 is the largest finite value, sqrt reads
|x|, overflow clamps, float-to-int saturates). The PC build reproduces this: the game's source says it where it matters
(`include/ee_float.h`, native plan Step 10.1; until then `port/src/eefpu.c` trapped the instruction); `vu0lib.c` and `mathfix.c` keep
libvu0 and libm results finite. Without it a zero light vector or 320/tan(0) put NaN into every matrix
(character select black, battle geometry collapsed). `DW2_FPESITES=file` lists any that still would.
**3D models (2026-11-28).** Character select draws its officers lit and textured. Four separate causes, each
found by measurement rather than by reading the renderer:

* *x87 stack leak.* i386 returns a float on the x87 register stack. `043_miyalist.h` declares
  `sheetRotTransPers` void; the function returns float. On the EE that is harmless. On the PC each call left a
  register in use, and after eight every float return in the program read back as the default NaN
  (0xffc00000): rotation angles, the field of view, light vectors. `abi_shims.py` now shims any call pair
  where exactly one side returns a float (one pair in the game). `DW2_X87=1` reports the x87 depth at every
  VCALLMS; `DW2_NANSTEP`/`DW2_NANSTEP_FN` single-step the game thread and name the instruction that first
  leaves a NaN in a register.
* *VU divide flags.* The resident VU0 `ATAN2` tests the status register's I and D bits after its DIV to return
  0 for atan2(0, 0). The interpreter did not set them, so it returned 2.67e38, and `SIN`/`COS` reduce their
  argument by 2 pi in a loop that never ends on such a value. DIV, SQRT and RSQRT now set I and D (with Q, after
  the latency) in micro and macro mode. `DW2_VU0TEST=1` runs the resident routines against libm.
* *VU1 registers in VU0's address space.* VU0 data addresses 0x4000-0x43ff are VU1's registers. The game
  turns fog off for the model program by storing (0, 0, 255, 0) to quadword 1054 (VU1's VF30) from the EE
  (`SetFogOff`, `init_charsel`). The store wrapped into VU0's 4 KB, so every model was drawn as the fog colour.
* *Sound status.* `kesSndHSynGetChStat` was a stub that returned success without filling the status, so
  character select waited for ever for the officer's voice line (it reads the first status byte).

Speed, same scene (nine skinned models): about 1 frame a second before, 33 after. The decoded-texture cache
keys an entry by the CLUT entries it reads instead of emptying itself at every CLUT change; the thread
hand-offs spin before they sleep; the VU interpreter runs FMAC operations on four lanes with SSE and works
flags out only when a program reads them. The frame log's `times:` line shows where a frame's time goes;
VU1 is what limits this scene now (23 ms a frame). Frame captures are taken when the game turns its drawing
to the other display buffer, so they show a finished frame.

**First battle (2026-11-28).** The scripted run plays the Yellow Turban Rebellion: the world, officers,
soldiers, effects and HUD are drawn, the pad moves and attacks. What stood in the way after the models:

* *Numbers drafted as pointers.* `tools/data_units.py` wrote every data word whose value lies in the program's
  address range as `(u_int)symbol + offset`. 59 such words in nine units are packed table data, not
  addresses (unit statistics, attack data, scenario data, the sprite layouts of stage select, the briefing
  and the results screen). The PS2 build is exact either way; on the PC the symbol is elsewhere, so an enemy
  captain had model 40 (no such model) and panels were laid out wrongly. `tools/pc_port/data_false_pointers.py`
  finds them from the two regions' original executables (the same value under different names, or inside a
  function, or symbol + offset in a game table) and writes the literal. Units re-proved with `data_check.py`
  (JP, US) and the region links.
* *Forwarded argument registers.* A function can pass its own incoming `$a0..` to a callee without naming
  them. `abi_shims.forward_map` reads them from the calling function's frame where other units declare that
  function with more parameters than its definition takes (ten call pairs; the charge camera crashed on a
  null pointer, the pause menu's briefing got mode 0). Game units are compiled with frame pointers for this.
* *Stale stack words.* Game code reads variables it never set (the height of a vector that `check_move` hands
  to `CollisionDetectCobjUnit`). On the PS2 a stale word is usually a PS2 address, about 1e-38 as a float; the
  host's stack addresses (0xff......) are NaN patterns, the largest negative number to the EE. The game's
  thread now runs on a stack inside the emulated RAM (0x01e00000-0x01f00000; `-Wl,--wrap=main`).

*VU1 speed.* In a battle about 1600 of a frame's 1900 VU1 program starts are one routine, the model program's
vertex loop (`DRAW_POLY` of `MPG_Start`: two weighted normals to a colour, two weighted positions to the
screen, fog, the clip flag). `vu.c` has it natively (`hle_draw_poly`): the same arithmetic in the same order,
the same registers and memory afterwards, used only when the loaded program's code hash matches, and handing a
batch back to the interpreter when a value leaves the finite range. `DW2_VUCHECK=1` runs both and compares
every register, flag and memory word. With pair predecoding and UNPACK by quadword, VIF1 time at character
select went from 29 ms a frame to 5.5; `DW2_VUHLE=0` turns the native routine off.

*(Since 2026-12-03, NATIVE_PLAN Step 14.4, the Windows program is native: one PE executable per release,
`dw2-us.exe` ... `dw2-de.exe`, compiled by MinGW-w64 from the same sources, with `dw2.exe` starting the one for the
disc found. There is no `dw2host.dll`, `dw2win.elf`, ELF loader, Linux C library layer (`linux_abi.c`) or signal
emulation (`signals.c`) any more, and no PS2 address range held free. The paragraph below describes the first
Windows build, as it was.)*

**Windows (2026-11-28).** `port/host_windows` (see its README.md) runs the same image on Windows: `dw2.exe`
holds the PS2 address range free at process creation, `dw2host.dll` maps it, loads `dw2win.elf`, gives its ~65
Linux C library imports Linux behaviour, delivers the vertical blank asynchronously into the game thread, maps CPU
exceptions to the port's Linux signal handlers, and draws into a window (GDI) with XInput and keyboard input.
Checked on Windows 11: title, mode menu, Musou Mode character select, the Yellow Turban Rebellion briefing and the
attract demo battle. What came up on the way:

* *Heap.* The battle ran out of heap: the PC heap was 24 MB against the PS2's 27.1 MB (US). The code, the
  dynamic linking tables and the unwind tables are now linked outside the RAM window (0x13000000,
  `pc_link.py link_script`), the VU programs moved to 0x1f50000 + (EE address - 0x320000), and the game stack
  (256 KB) sits between `.vutext` and `.vudata`: heap 27.4 MB. `DW2_HEAPLOG=N` lists large allocations with their
  game callers.
* *Library waits counted in iterations.* `sceGsPutDrawEnv` and `sceGsExecLoadImage` poll 0x1000000 times (half a
  second on a PS2, milliseconds on a PC) and then dropped the draw environment. `port/src/gslib.c` waits in real
  time.
* *Memory card* (`port/src/memcard.c`): saves/card1 holds the card's files. Option > Memory Card finds it; a save
  and load round trip is not checked yet.
* *Music* (`port/src/audio.c`): BGM.BNS tracks stream through `koeiAds*` (16-byte channel interleave, 44.1 kHz,
  resampled to 48 kHz) to the host's waveOut. `DW2_WAV` writes the output headless. `koeiAdsLock` must report the
  disc free (status bit 0x40), or a battle waits at NOW LOADING for ever.
* *Sound effects and voices* (`port/src/audio.c`): the kesSnd* batch words (format from 045_msnd's encoders) drive
  a synthesizer over the HD/BD banks the game loads into emulated IOP and SPU memory. No ADSR or reverb yet.
  `LoadBankData` had been dropped by the PC compiler (a `static` ledger function unused in its own file): pc_link
  now keeps such functions and makes them global.
* *Speed* (Windows, Ryzen 7 7700X): a battle keeps 99.5% of the vertical blanks (worst 292 of 300; it was about
  77%). In order of effect: per-pixel debug counters shared by the eight raster threads (`gs.c` PX, now only with
  DW2_FRAMES) cost a third of each raster thread; a render-target area that never expired sent 1.4 million
  primitives a second to the GS thread (`tc_note_area`); the stage shader `Stage_base_code3` runs natively
  (`vu.c hle_third`, checked identical by DW2_VUCHECK); the display conversion keeps its address tables. Still
  interpreted: DRAW_POLY batches that overlap their output (5%), `Stage_base_code1`/`2` (the clipping shaders)
  and the C++ scene engines (`DW2_VUSTATS`).

* *Parity pass, 2026-11-28* (against what the PS2 shows; found on screenshots from play on Windows):
  * *Order of DMA starts* (`dmac.c dw2_dma_order`, `gslib.c`). `main_callback` sends the draw environment (the
    turn to the other buffer and its clear, `sceGsPutDrawEnv`) and then the scene (`sceDmaSend`). The DMA thread
    numbered a start when it noticed it, so the scene usually ran first: drawn into the buffer just put on
    display, the turn and clear after it. Now the frame is drawn into the back buffer and shown at the next
    blank; pictures reach the window evenly (600 in 10 s in a battle, none repeated; they came 6 to 12 ms after
    a blank, two in one field time and none in the next several times a second, which flickered); and the
    title's crystals, which copy the buffer being drawn, are translucent with their mode labels.
  * *64-bit returns through `int`* (`passthrough.c init_model_texture`, `pc_link.py PORT_RETURNS`). The game's
    `int init_model_texture` returns `load_tim`'s TEX0; on the EE that is the whole register, on i386 half of it:
    no texture height, no CLUT. Weapons, horses and the options model drew nothing. `abi_report.json` lists
    every such pair (kind `ret`, definition narrower than the caller reads); this was the only one that loses
    bits.
  * *VU flag latency* (`vu.c flags_note`/`flags_read`). MAC and status flags arrive four pairs after their
    instruction. `DRAW_POLY_NW` (weapons, rigid models) and `DRAW_ARROW` test a compare with an `fmand` four
    pairs later, past other arithmetic; reading the newest result's flags clipped every weapon vertex. Every
    flag read in the game's programs is exactly four pairs after its instruction; no `fcand` is within three
    pairs of a `clipw`, so clip flags stay immediate.
  * *Exact flat triangles* (`gs.c draw_triangle`). Depth, colour, alpha, fog and texture coordinates are stepped
    from the first vertex by differences. 2D art is layered at one depth with a greater-or-equal test; weights
    summing to a hair under 1 dropped scattered pixels (menu highlight bars, text over its shadow) and made a
    flat 0x80 alpha 0x7f.
  * *Deinterlacing* (`gs.c frame_out`). The two newest fields are woven; what changed since the previous field
    of either parity, and around it, gets a vertical 1 2 1 filter. A still picture is the exact weave in every
    field (checked with `DW2_PRESENTDUMP`: the title's copyright line is identical in every picture).
    `DW2_DEINTERLACE=blend|weave|adaptive`, `DW2_BOB=1`.
  * Diagnostics added: `DW2_UNITLOG` (display slots, a weapon packet), `DW2_PRESENTLOG`, `DW2_PRESENTDUMP`,
    `DW2_TIMELINE` (blanks against buffer turns), `DW2_VRAMDUMP=low,high` (a whole TEX0 with its CLUT), the GS
    log with texture coordinates and TEX1, `DW2_VU1DUMP` with the program's output.

  * *Triangle coverage* (`gs.c draw_triangle`). Exact edge functions in the vertices' 1/16-pixel integers with
    the top-left rule: two triangles sharing an edge draw its pixels once. Drawing them twice put a line through
    every translucent seam (the briefing's banner and bottom shade, the character's shadow, the minimap).
* *Movies* (`port/src/mpeg2.c`, `port/src/movie.c`). `koeiPlayMovie` plays the PSS files from the disc image:
  an MPEG-2 decoder written for these streams (640 x 480, 30 a second, interlaced frame pictures with field and
  frame motion and DCT, alternate scan, table B-15; no library), the SPU ADPCM track (32-byte channel
  interleave, 44.1 kHz) through the mixer, frames shown at their time through the host's present, the game's
  abort callback for the skip button. The game calls it with the file's start sector and size (it looks the
  names in `sMovieInfo` up once at start-up and overwrites them), not with the name. Frames whose fields differ
  get a comb filter. Checked: both logos (150 frames in 4.97 s each), the opening, START skipping it; the sound
  is decoded and queued but was not listened to. `DW2_NOMOVIE=1` skips all movies.

* *Vulkan renderer, internal resolution and frame rates, 2026-11-28* (Windows host; sections 6 and 7 as built so
  far, which is less than they plan: no SDL, volk or allocator library, and the GS is still the packet interpreter).
  * **Host** (`port/host_windows/vk.c`, `gs.vert`, `gs.frag`): Vulkan 1.3 through `vulkan-1.dll` loaded at run
    time (dynamic rendering, dynamic depth state, dual-source blending), a swapchain on the game window, and
    `dw2_gpu_api` (`dw2_host.h`, host API version 3): render targets, decoded textures, draws of triangles with the
    GS's state, reads and writes of a target at the GS's resolution, showing a target. The software GS's and the
    movie player's RGB pictures go through the same swapchain. Without a Vulkan 1.3 device (or with `DW2_GDI`) the
    host falls back to GDI and the software GS. The build guest needs `libvulkan-dev` and `glslang-tools`
    (`build.sh` compiles the two shaders to SPIR-V arrays).
  * **GS** (`port/src/gs_gpu.h`, a part of `gs.c`): with the renderer chosen, primitives become triangles for the
    host instead of being rasterised. GS memory stays the reference: textures are decoded from it as before; a
    target the GPU drew to is read back when something reads its memory (the title's screen copies, a frame dump,
    the software renderer taking over), and memory written under a target (an image loaded into the frame) is
    sent up before the next draw. Which blocks belong to a target is kept exactly, because the game stores
    textures in the unused rows of its frame buffers' last pages. The shader does the GS's wrap modes, bilinear
    filter, TFX, fog and alpha test in the GS's integers; the 81 blend equations map to blend states with the
    coefficient as the second colour output. `DW2_GSCENSUS=1` lists what a run of the game used (two colour
    buffers and one depth buffer, five blend equations, no destination-alpha test, strips, lists, fans, sprites).
  * **Resolution**: targets are 1 to 6 times the GS's size (640x448 to 3840x2688), invisible to the GS. A window
    coordinate x is picture column x * scale + 0.5, so the first column of each of the GS's pixels is the GS's own
    sample point and a sprite covers exactly its pixels' columns. Interlace is gone here: a buffer the game uses as
    a field is a target of twice the rows drawn without the half-line offset, so every tick is a whole picture.
  * **Frame rate**: the game's 60 ticks do not change. 30 shows every second picture. 120 draws a picture between
    two ticks: the tick's primitives again with each vertex halfway from where the previous tick had it, shown at
    the tick, and the tick's own picture half a tick later. What a run of primitives is comes from where VIF1's
    data came from (`dw2_gs_source`: the address of the `ref` tag's block; a unit's own block is kept twice and
    used in turn, and the twins are learned), so stage pieces and unit parts pair by name, not by guess; the 2D
    layer pairs by kind and place within a few pixels; what has no partner is drawn where the tick has it. The
    stage clipper's fans are paired through the corners they share with their cell, and fillers behind everything
    cover the tick where a cut changes shape. Ticks that rewrite a texture already drawn with (the title's
    crystals) get no in-between picture.
  * **Settings**: `dw2.ini` beside the program (`renderer`, `resolution`, `fps`, `vsync`, later `window`), `DW2_RENDERER`,
    `DW2_RESOLUTION`, `DW2_FPS`, `DW2_VSYNC`, and F5/F6 (resolution), F7 (frame rate), F8 (renderer) while the
    game runs. Tests: `DW2_SHOTS=SEC,SEC:KEY,...`, `DW2_SHOTBURST`, `DW2_SHOWLOG`, `DW2_GPUSTATS`,
    `DW2_BETWEENTINT`, `DW2_DMATAGS`.
  * Measured on the attract demo's battle (RTX 4080 SUPER): x6 at 120 holds 119.9 pictures a second with the game
    at full speed; 60 and 30 likewise. Checked on screenshots: title and mode menu, character select, briefing,
    the demo battle, movies; switching resolution, renderer, frame rate and full screen while it runs. 166
    consecutive pictures at 120 compared with their neighbours show no picture with something neither neighbour
    has. Not checked: a hand-played battle, the pause and options menus, loading screens between scenes.
* *Picture settings on the option screen, 2026-11-29* (section 10's first rows; the Display page it plans needs a
  ninth page and the table has eight, all used, so the rows are on GAME OPTIONS for now).
  * **Rows** (`port/include/pc_option_rows.h`, included by `047_option/OptionInit.c` in the PC build): RESOLUTION
    (640X448 to 3840X2688), FRAME RATE (30, 60, 120), SCREEN MODE (WINDOW, FULL SCREEN, BORDERLESS) and VSYNC
    (OFF, ON) are ordinary rows of the option table `ost` between DIFFICULTY and DEFAULT, so the game's own code
    draws, fades and moves them, puts the cursor, the arrows and the shadow on them, plays its sounds and shows
    their help line. The table is changed in memory when the screen opens (labels and choices in the game's
    fonts: the label font has no hyphen, hence VSYNC). The settings are the host's: a row's choice is written to
    `gstatus` only while the page is on the screen (the memory card saves `gstatus`), follows the host every
    frame (F5 to F8 and F11 change it under the page), and a change by the pad goes to the host
    (`dw2_host_api.setting` / `set_setting`, host API version 4). DEFAULT also resets the four.
  * **Room for them**: a text of the table is message 97 + n with n below 76, and the 173 message lists were all
    used. The PC build has 192 (`OC_LISTS` in `047_option.h`; `OC_OFS` moves the pool behind the lists and what
    follows it), and the 27 functions that wrote 173 write `OC_LISTS`. The 640 glyphs of the message pool have
    108 to spare in the US build, fewer than all the choices need, so only the choice a row shows has glyphs.
    `OptionCsr1Put` took any text number from 76 on as the table's end; in the PC build only 76 is. The six
    functions of the unit the US image still takes from `src/legacy` use nothing behind the lists. The PS2 bytes
    do not move: all 105 functions of the unit (106 in Europe, France and Germany) match in the five regions.
  * **Host** (`video.c`, `vk.c`): `window=window|fullscreen|borderless` in `dw2.ini` (`DW2_WINDOW`); F11 and
    Alt+Enter go between a window and the last of the other two. Full screen asks for
    `VK_EXT_full_screen_exclusive` (application controlled) and, refused, lets the driver decide (allowed);
    borderless is the same window with exclusive access disallowed, and a full screen game is minimised when
    another program comes to the front. Vsync and the window mode change while the game runs (the swapchain is
    made again).
  * Checked on screenshots with scripted pad input (US image, RTX 4080 SUPER): every row changed with the pad,
    F6 under the open page, DEFAULT, the other pages, leaving the option screen and opening it again; and on the
    host without Vulkan (`DW2_GDI`), where RESOLUTION has the one choice and FRAME RATE two. On this machine the
    driver refuses exclusive access (`VK_ERROR_INITIALIZATION_FAILED`), so full screen was seen only in its
    fallback. Not checked: a save made with the page open, Japan and the European images (they are not built for
    the PC yet; their sources pass the compiler).

* *Variable arguments, 2026-11-29*: `KPrintf` (`044_kanji`) and `dprint` (`012_moji`) walked their arguments with
  `newlib.h`'s `va_start` and `va_arg`, the EE's (8-byte slots, `__builtin_args_info`, which the PC link stubbed):
  every `%s` and number they formatted was read from the wrong place, and Records > POINT crashed on a null
  string. In the PC build the two files use the compiler's own (`__builtin_va_start` and the rest); no caller
  passes a 64-bit argument. Seen on screenshots: the three records tables with their ten rows, and back. `dprint`
  is not seen (nothing in a normal run calls it). PS2 bytes: both functions match in the five regions.

* *Screen copies at the internal resolution, 2026-11-29* (the mode menu's crystals). A local copy of a rectangle of
  a colour target into a texture the host already has is also made on the GPU (`dw2_gpu_api.texture_copy`, host
  API version 5): the texture gets a second image with scale (x 2 for a field buffer) pixels a texel, the
  rectangle is drawn into it with the GS shader (which turns the frame buffer's alpha into the texture format's:
  TA0, TA1, AEM), and draws with it sample that image (`F_HIRES` in `gs.frag`: the wrap modes on the texel,
  bilinear between the pixels). GS memory still gets the copy as before. The crystals' V coordinates are lines of
  the field as the PS2 draws it, half a line lower in every second one; with the half line taken out of the
  geometry (the progressive picture) the V of a screen copy gets it back (`gstate.thalf`), or what a crystal shows
  jumps a line up and down from tick to tick. Seen: the crystals at x5 show the logo behind them as sharp as it is
  outside, 59.9 pictures a second; six consecutive pictures differ steadily.

* *Wide pictures, 2026-11-29* (16:9 and 21:9; section 6.3's aspect, without its mesh path).
  * **Targets** (`vk.c`): a target's image has `pad` more columns of the GS's pixels on each side (107 for 16:9,
    240 for 21:9: 854 and 1120 columns at the 4:3 picture's pixel shape). Every coordinate of the GPU API stays
    the GS's: draws, reads, writes and screen copies add the pad, the window shows the whole image in its shape.
    A scissor at the target's own edge is the wide picture's edge for draws marked `DW2_GPU_WIDE`.
  * **Game** (PC guards): the projection does not change, so nothing is squeezed. What decides what is drawn at
    all is as wide as the picture: the clip and camera volumes of `SetView`, the far-plane corners and the view
    volume of the stage clipper (`037_stageclp`: `calc_wview_clip_corner` and its inline copy,
    `make_stage_clip_matrix`). `dw2_pc_wide()` (`services.c`) gives the columns.
  * **GS** (`gs_gpu.h` `g_emit`): the scene (what is depth tested behind the nearest depth, or not flat) is drawn
    over the whole width. Flat pieces in front of everything (text, menus) stay inside the 640, where the PS2's
    screen edge hides what waits beside it. An untextured flat piece over the whole 640 (a clear, a fade, an
    event's bars, a menu's gradients) is drawn over the whole width. A background picture (the large opaque flat
    pictures a tick starts with) keeps its 4:3 shape in the middle, with black beside it (Daniel, 2026-11-29: no
    stretching, no cropping). The battle HUD moves to the corners: its groups are drawn from packets of their own
    (`GdPlPkt`, `GdEnPkt`, `GdMrPkt`, `KCntPkt`, the minimap's buffers), which VIF1 takes by reference, so
    `g_source` knows them by address and shifts each by the pad to its side.
  * **Setting**: `aspect=4:3|16:9|21:9` (`DW2_ASPECT`), and the ASPECT RATIO row on GAME OPTIONS (the rows of
    `pc_option_rows.h` are now a table by page; a page's labels have glyphs only while it is up, and gstatus gets
    back what it held under a row when the page goes).
  * Seen on screenshots (US image): the attract demo's battle at 16:9 and 21:9 (stage, units and sky to both
    edges, HUD in the corners, messages in the middle, event bars over the whole width), the title and the mode
    menu (4:3 with black beside), the option pages. PS2 bytes: 124 functions of `004_view/SetView`,
    `037_stageclp` and `047_option` match in the five regions (125 in eu, fr, de). Not checked: other stages,
    events with their own cameras, the software renderer under a wide setting (it shows the 4:3 middle), unit
    name tags near the picture's edges, the item and time displays (they stay in the middle).

* *Right-stick camera, 2026-11-29* (`port/src/camera.c`). The right stick turns the battle camera about the player
  (left and right) and tilts it (up and down), on by default (`camera_stick=1` in `dw2.ini`,
  `DW2_CAMERA_STICK`, the CAMERA STICK row on Options > CONTROLLER). The game's chase camera stays in charge: it
  keeps the camera's place relative to the player from frame to frame, so turning is moving that place about the
  player before the chase camera runs (`set_camera_player`, PC guard), and the tilt is an offset its level
  control aims for (`LevelContOfView`, PC guard). Seen with a scripted stick in the attract demo (`DW2_PAD` names
  `rsleft`, `rsright`, `rsup`, `rsdown`): the view goes round the player and up and down. Not checked: with a
  real controller, on a horse and in events, the directions against a player's expectation. PS2 bytes: both
  functions match in the five regions.
  * **Reworked the same day** (Daniel: it "doesn't feel right", diagonals and up and down hardly move; test it in
    a Musou battle, not the demo with its own inputs; then a speed setting for each axis on CONTROLLER).
    Measured in a Musou battle (Zhao Yun, Ying Chuan) with a scripted analog stick (`DW2_STICKS`, below) and a
    camera trace (`DW2_CAMLOG=1`: a line a tick with the stick, the camera's place from the player, its pitch
    and yaw). Before: turning was fine (142 degrees in 60 ticks), but the view went no more than 7 degrees up,
    and up and down lagged and drifted on after the stick was let go, because the tilt only moved the height the
    game's level control aims for, and that closes a thirty-fifth of what is left each tick. Each axis also had
    its own dead zone, so a diagonal inside one axis' zone lost that axis.
  * What it does now (`port/src/camera.c`): one round dead zone for both axes (0.20 of the stick's travel), a
    curve that makes small movements fine (half the stick is a quarter of the speed), and a short ease in and
    out. While the stick tilts, the level control closes in 5 ticks' share rather than 35 and eases back to the
    game's own after (`dw2_pc_camera_frames`, `LevelContOfView`). The camera cannot go under the ground: from
    where it is as low as it goes, looking further up lifts the point the view aims at over the player instead
    (`dw2_pc_camera_aim`, on the chase camera's own copy of its target in `set_camera_player`). Range: about
    17 degrees over level to 41 under; full stick turns 154 degrees in 60 ticks at the middle speed.
  * **CAMERA SPEED X and CAMERA SPEED Y** on Options > CONTROLLER (`DW2_OPT_CAMSPEED_X`, `_Y`, host interface
    version 8; `camera_speed_x`, `camera_speed_y` in `dw2.ini`, `DW2_CAMERA_SPEED_X`, `_Y`): 0 to 15, 7 as it
    comes, a factor of 0.3 to 1.8 on the turn and on the tilt. The rows are bars made of SOUND's volume bars'
    own parts (a row's `bar` in `pc_option_rows.h`; rows with no choice texts go last in the table, the message
    numbers end at `OC_LISTS`). CONTROLLER has three rows of the port's with them, and the game's EDIT screen
    has room for none beside its pad and list: while EDIT is up the page is shown as the PS2 has it and as the
    PC build has it again after (`PcOptionEditOpen`, `PcOptionEditClose`, called in `OptionEditLoop`: that unit
    is built from the region-aware source in all five ledgers, `OptionSpecialCommand` is not).
  * Seen (US image, scripted input): full stick each way and diagonals in the battle, the two speeds at 0 and
    15, the bars moving with left and right, EDIT clear of the rows and the page back after START. The three
    game units edited match in the five regions. Not checked: by hand with a real controller, on a horse, in
    events, other stages.

* *Button remap, 2026-11-29*. Each of the pad's sixteen buttons has one key and one controller button
  (`input.c`: `key_bind`, `pad_bind`; the `keys=` and `buttons=` lines of `dw2.ini`; the left stick's W A S D
  are fixed, and Space is no longer a second cross). Options > CONTROLLER > BUTTON REMAP is a screen of its own
  over the page (`PcoRemapLoop` in `pc_option_rows.h`), made like the records tables from lines of the text
  windows: the buttons in two columns with what is bound to each; confirm takes the next key or controller
  button pressed as the chosen button's (`dw2_host_api.bind`, host API version 6: names, capture, poll, reset;
  the pad reports nothing while a capture waits, Escape keeps the old binding, and the button that had the new
  one gets the old, so no two share). The page's DEFAULT resets them. `OptionMainInput` lets a PC row with a
  screen of its own end the frame like the game's. Seen with scripted input and a simulated key
  (`DW2_BINDTEST=VK`): the list, choosing, the capture, the changed line and the ini lines, back to the page.
  Not checked: a real key or controller button pressed, a controller unplugged. PS2 bytes: 047_option matches
  in the five regions.

* *The UNDUB mod, 2026-11-29* (`Dynasty Warriors 2 (U) UNDUB v1.4`, an xdelta3 patch against the US disc's data
  track).
  * **What it is** (the patch applied to a scratch copy and compared with the US and Japanese discs). It turns the
    disc into Japanese voices under the US game: (1) `LINKDATA.BNS`: all 28 player banks, all 8 `msFa` banks, 22
    of the 24 briefing banks, 3 of the 6 menu banks and 1 of the 4 common banks are other banks, larger; the
    ambience banks and the music are the same. (2) The eleven `ADDMOV` movies: the Japanese disc's sound, byte for
    byte, under a re-encoded picture with English subtitles burned in (seen on decoded frames; the other six
    movies are the US disc's). (3) The executable: 563 bytes, all in the twelve `ms*File` tables (each bank's
    sector and size). No code, no text.
  * **Not the Japanese disc's banks.** Sample by sample (the HD's `Vagi` chunk): of the changed banks' 971 samples,
    234 are the Japanese disc's sample of the same number, 633 are Japanese samples of another number or another
    bank (the US game has its lines in another order), and the 104 of the briefing narration are on no disc (the
    US game has 24 briefing banks of 4 to 6 samples where the Japanese has 12 of 2 or 3; the mod's author cut the
    Japanese narration anew). Sixteen player banks are the Japanese disc's whole. So serving the Japanese disc's
    banks to a US-family game does not do what the UNDUB does: Japanese voices over another region's game need
    these banks.
  * **Needs the US disc to apply.** 403 MB of the result are copied from the US disc, and nearly every changed
    bank has bytes from it that are not zero (a 960-byte header: 76 bytes in the patch, 884 from the disc), so
    neither the result nor its banks can be made from the patch alone, whatever disc the user plays.
  * **Support.** `tools/pc_port/apply_xdelta.py PATCH SOURCE OUT` (VCDIFF with xdelta3's LZMA sections and window
    checksums, in Python) makes `gamefiles/us/undub.iso` from the user's own US image. The host sees it
    (`DW2_MODFILES`, `DW2_OPT_MOD`) and the port opens it as a second disc (`cdvd.c`, "a mod disc"). The game runs
    from the user's disc as before; two settings take things from the mod disc, and the SOUND page of the option
    screen has a row for each while the mod disc is there:
    VOICE (ENGLISH, JAPANESE; `voice=` in `dw2.ini`, `DW2_VOICE`): the mod's twelve tables are read from its
    executable and put in place of the game's, and while they are there the sound driver reads banks from the mod
    disc's `LINKDATA` (`kesSndLoadToMem`, `kesSndLoadVoice`). The game lays its sound memory out from the tables
    at every change of scene, so the choice holds from the next scene on, without a restart.
    MOVIES (ORIGINAL, SUBTITLED; `movies=`, `DW2_MOVIES`): the movie player reads an `ADDMOV` movie from the mod
    disc.
  * **Regions** (Daniel, 2026-11-29: the port must run from any one region's disc with that region's text and
    audio, everything else the same; and the UNDUB must serve every region). The mechanism is by disc, not by
    region: a mod disc beside the game's disc, tables from the mod's executable. (Settled the same day, see
    *Every release* below: the five executables' table addresses are in `dw2_regions.h`; the European, French
    and German tables have the US shape, the Japanese do not.)
  * Seen (US image): the patch applied by the tool, every window's checksum right; the two rows and their
    choices; ADDMOV01 played by the game's movie player from the mod disc with its subtitles and from the disc
    without (`DW2_MOVIETEST`); the attract demo's battle with the mod's tables in place, no fault. Not checked:
    the sound itself (it cannot be listened to here), a voice change in the middle of a long session, the row
    DEFAULT on the SOUND page. PS2 bytes: 047_option matches in the five regions.

* *Sound driver audit, 2026-11-29* (`port/src/audio.c`, after Daniel heard voices too high in the demo). The
  port's stand-in for KESSOUND's hardware synthesizer was checked against the banks of the disc and against every
  command the game sends (`045_msnd`):
  * **Pitch.** A split's transpose was left out. The banks use it everywhere: a program of voice lines has one
    split a line on the notes 60, 61, 62, ... with transposes 0, -1, -2, ..., every sample with base note 60; the
    common voice bank gives a line five notes (0, -5, -10, ... to -30). 1075 of the 1649 sample mappings of the US
    disc have their base note outside the split's range, so two thirds of the samples played too high, by up to
    30 semitones. Now note + split transpose + program transpose against the base note. (Detunes are 0 in every
    bank.) Traced in the attract demo's battle (`DW2_TRACE=snd`): of 615 notes, the voice ports now start every
    line at 0, or within the common bank's own 2 semitones up or down; before, 31 notes of that run were 6 to 29
    semitones high and 70 more 1 to 3.
  * **Level.** The split's volume (55 to 128 in the banks, the lines' balance) was left out; program, split and
    sample volume now count with 128 as 1. A tag's volume command replaced the whole level instead of the channel
    volume's part.
  * **Volumes the game sets.** `msSeSetVolume`'s batch word (type 1 with 0x01000000: the port's volume, the SE
    VOLUME setting) was taken for "all sound off": the setting did nothing and every call cut what was sounding.
    Port 8's volume (`kesSndHSynSetVolume`) and the master volume (`kSndWrapSetMasterVolume`: core 1's MVOL through
    `kesSndSdProcBatch`, 0 while the sound is set up and 0x3fff after) were not applied. The voice-line channel's
    volume, which the game passes through an unsigned char (255 at full), counted as 255 of 127: twice the level.
    The SPEAKER setting's mono did not reach the effects (`kesSndHSynSetOutputMode`). A note on with velocity 0 is
    that note off.
  * **Envelopes and reverb** (were listed as open). Every sample of the five discs has the same envelope (at once
    to full level, held, a release of a few milliseconds): the 20 ms fade of a released voice is all there is to
    model. The game selects a reverb (studio B, depth 20000) but its SPU set-up mixes both cores' voices dry
    (MMIX 0xf00 and 0xf0c: no voice goes to the effect), so the PS2 has no reverb to hear either.
  * Measured (`DW2_AUDIOSTAT=1`: peak, RMS and limited samples of every five seconds): the demo's battle runs at 14
    to 19% RMS with the master volume full; at its loudest the mix goes beyond full scale for up to 0.2% of the
    samples, where it is limited as the SPU limits. Not checked: by ear (the levels' scale against the PS2's, a
    velocity curve), the SE VOLUME and SPEAKER settings changed in the menu.

* *Every release, 2026-11-29* (Daniel: "if all I have is the German version, then I will still be able to play
  the full port but only have access to the text and audio it provides. It all needs to perform the same
  regardless of region"). What is decided, built and measured:
  * **One game image per release**, each built from that release's source (`pc_link.py --region R`, the port's own
    sources with the same `DW2_REGION`): `dw2-jp.elf`, `dw2-us.elf`, `dw2-eu.elf`, `dw2-fr.elf`, `dw2-de.elf`. The host finds every disc image under `gamefiles\`, tells its release by the boot executable in the
    root directory (not by the folder), and loads that release's image; `game=` in `dw2.ini` (`DW2_GAME`) chooses
    among several, `auto` taking the first of US, Europe, Japan, France, Germany. The image says which release it
    is (`dw2_image_region`) and the host refuses a wrong pair. `port/include/dw2_regions.h` has the names and the
    sound-bank table addresses of the five executables.
  * **Japan runs** (`dw2-jp.elf` from the Japanese disc alone): title, mode menu, the attract demo's battle with
    its Japanese messages, the option screen with the PC rows. Two things were in the way. `pc_link.py` read
    Japan's functions from a file only the other releases have (`function_rows`). And 196 Japanese functions were
    built from the first matching sources (`src/legacy`), which know nothing of the PC build: 24 of them are the
    option screen's and lay its work area out as the PS2 has it, where the PC build has more message lists (the
    labels did not draw). The region-aware sources of the same functions (`src/game_c/...`, the ones the US build
    uses) compile to the Japanese code byte for byte (168 units, 252 functions, `verify_all.py`), so Japan's ledger
    now names them, and the Japanese executable still rebuilds SHA-identical with them and all its data
    (`link_build.py --data`). Five Japanese functions stay on their first sources (the US ledger has no
    region-aware source for them).
  * **Europe, France and Germany: their assets, the US game's timing** (Daniel, the same day, on seeing the
    European image run as the PAL game: "I want baseline performance of the game to match the US version. For
    example, the German version should still be able to run at higher framerates and game logic runs the same as
    the US version. I just want other regions to have their assets supported"). Where that stands:
    * *They run on the US game's 60 ticks* (`dw2-eu.elf`, `dw2-fr.elf`, `dw2-de.elf`, each from its own disc
      alone): FRAME RATE reads 30/60/120 as in the US game, the tick is 16.683 ms, and over the first minute the
      attract demo's battle shows its stage title and its three battle messages at the same seconds as the US
      image (German and European images beside the US one, pictures at 40, 46, 52 and 58 s). Their picture stays
      the release's 512 lines, shown 4:3 (RESOLUTION reads x512 there): the release's art is drawn for it.
    * *What separates them from the US game* (measured). Their discs are not the US disc with other text: 12% of
      `LINKDATA.BNS` is new, every movie is re-encoded (and a `PALLOGO.PSS` added), 11 of 39 character textures
      and all the motion packs are other files, 30 of 39 face motions and 6 of 25 attack files differ by a few
      bytes; models and movement files are the same. Their code differs from the US code in 438 conditionals:
      50 Hz rescaling, the 512-line screen, disc sectors, text, and code shaped by any of these.
    * *Their motions are the US game's, re-keyed.* Of the 3,317 motions of the 25 weapon packs
      (`motion_file_sec`), 3,312 run exactly as many frames on the European disc as on the US disc (355 with the
      same keys, the rest with 5% fewer keys in all); the frame counts themselves are in the movement files, which
      are the US disc's byte for byte. Europe steps a motion 1.2 frames a tick (`MOTION_FRAME_STEP`), so at one
      frame a tick, 60 ticks a second, the same files play as the US game plays its own. The European event
      cameras are keyed in 50ths (`_SetEvScheduler`), a file format: the keys stay the release's, the step is the
      tick's.
    * *The switch.* `DW2_PAL` (`include/region.h`) is "this build runs 50 ticks with rescaled times": on the PS2
      the three European releases, so a conditional moved from `DW2_REGION >= DW2_REGION_EU` to `DW2_PAL` cannot
      move a PS2 byte; a PC build has it 0 whatever the release and so takes the US side of every such
      conditional (`pc_link.py --pal` builds the release as it ran on the PS2, 50 ticks, to compare). On the
      switch now: `DW2_FRAMES`, `PAL_SCALE`, the 61 conditionals that define a rescaling macro, 52 read one by
      one, 8 split by hand where a time shared its conditional with a screen row or a file format, and four
      files moved whole, 19 conditionals (the PC build compiles their US text: `set_motion_effect.c`, `021_frame/normal_action.c`,
      `check_move.c`, `set_motion_effect_horse.c`). The motion code itself (`010_motion`) keeps Europe's form:
      its step goes through `MOTION_STEP_MUL`, which is the US arithmetic at one frame a tick.
    * *The data.* `tools/pc_port/pal_data.py` compares every data symbol of the same size with the US one, value
      by value. Six tables are the US table at 5/6 or 6/5 and nothing else, and `data_regions.py` writes their
      European side under `DW2_PAL` (`config/pal_data.json`): the walking and running speeds of
      `gCharaParam` (78 words), the three debris spin tables of `058_mobcon`, `gItemResultTime`, and
      `gMaxDispUnitGame` (24 units drawn where the US draws 20, the 50 Hz frame being a fifth longer). Left with
      the release: tables whose other differences are text, sectors or screen rows.
    * *What is left of Europe in a 60-tick build* (`tools/pc_port/pal_residue.py`): 1,033 lines in 213 files
      (France 1,204, Germany 1,230), none of which reads as a time any more. Read through unit by unit: text and
      its layout, sectors, the 512-line screen, the memory card, and a few changes of behaviour that are neither
      (no game-mode check before a save, clamped values on a loaded game, 64 horse slots for the US 48, an 8-frame
      music fade before the save question). Those stay Europe's.
    * *Open.* (1) (done 2026-11-30: the attract opening plays on European discs, with its own 50-step timing; its
      entry below.) (2) Six attack files and thirty face motions differ from the US disc's by a few
      bytes; not looked into. (3) A time written by hand in restructured code, with no rescaling factor to see,
      would have escaped the reading. (4) The movies are the PAL discs' 25 pictures a second.
  * **Their data is source now.** `tools/data_regions.py` drafts each data unit from all five executables and
    merges the drafts along the release chain (Japan, US, Europe, then France and Germany as siblings); words that
    only look like addresses are numbers by `data_false_pointers.py`'s rules over all five (the same 59). Japan
    and the US get exactly the lines their proven sources gave the compiler (180 of 180 units). Per symbol
    (`data_check_all.py`): Japan 1,741, US 1,752, Europe, France and Germany 1,751 each, all exact, the
    unreferenced literals included (166 pieces each, `config/regions/<r>/data_anonymous.json`). 86 units have
    conditionals now.
  * **Text and voice language, chosen apart** (first a LANGUAGE screen, since the same day rows of SOUND and
    GAME OPTIONS: see *The option screen's PC rows, put in order*; Daniel: "select text and audio
    language separately from the decompiled regions we have").
    * *One row, a screen of its own.* The SOUND page has six rows of the game's and the table holds eight, so
      TEXT, VOICE and MOVIES cannot each be a row there: LANGUAGE is the one row, and it opens a screen made like
      BUTTON REMAP's with a line for each of the three that has a choice (`PcoLanguageLoop`,
      `port/include/pc_option_rows.h`). The VOICE and MOVIES rows of before are those lines now. Japan's text
      windows have full-width capitals only: there the chosen line is marked by its colour alone and the hints are
      short capitals (`PCO_ASCII`; BUTTON REMAP's screen got the same).
    * *Text is the release.* The host offers the releases whose disc is under `gamefiles\` and whose image is
      beside the program (`DW2_OPT_TEXT_HAVE`); choosing one writes `game=` and, when the option screen is left
      (`OptionEnd` calls `PcOptionLeave`), the host starts the program again and exits (`host_restart`: what the
      run put into the environment for itself is cleared first, so the new run reads the game files and `dw2.ini`
      afresh).
    * *Voices are a disc's sound banks.* What the UNDUB code did for one mod disc is done for a list
      (`port/src/cdvd.c`): the host names, in the environment, one disc for each language whose banks the running
      game can play (`DW2_VOICE_COUNT`, `DW2_VOICE_k = "<language>|<path>"`), the game image reads each one's twelve
      tables from its executable (by that release's addresses, `dw2_regions.h`) and puts the chosen disc's in
      place of its own; the sound driver then reads the banks from that disc's `LINKDATA.BNS`. `voice=` in
      `dw2.ini` is the disc's key (`disc`, `us`, `eu`, `fr`, `de`, `undub`).
    * *Which discs fit* (measured, every bank's programs and the notes their splits answer to, US against France
      and against Germany): the 28 player banks, the 24 briefing banks and the 8 ambience banks answer to the same
      notes; the 8 `msFa` banks and the fourth common bank have every US split and one more for each program (an
      eighth line the French and German games have); three menu banks answer to note 60 alone where the US ones
      take any note. So a US or European game finds all its lines in a French or German disc; a French or German
      game with US, European or UNDUB voices has no sound for that eighth line. Europe's banks are the US disc's
      byte for byte. Japan has 12 briefing banks for the others' 24: no lending either way, and the UNDUB (US
      layout) gives a Japanese game its movies only.
    * Seen: the screen in the US, German and Japanese games; VOICE set to FRENCH in the US game (`voice=fr`
      written, the French disc's tables in place); FRENCH text chosen in the US game and the options left: the US
      game exits and the French release starts; the attract demo's battle for a minute with French voices under
      the US game (the sound meter as with its own voices), and with English and with the UNDUB's voices under the
      German game. Not checked: any of it by ear (the right line for the right event, the menu banks' note), a
      voice change in a long session, the movies of another disc (MOVIES is the UNDUB's only; a release's own
      movies stay its own whatever VOICE says).
  * The rebuild-and-compare of that day (`link_build.py --data`, each release from source with all its data):
    `e78b7c84`, `bf00877b`, `189d8b47`, `1749ca34`, `a28e41c5` (Japan, US, Europe, France, Germany), all five
    SHA-identical: at the tag, again with Japan's ledger change, again with the five-region data sources, and
    again with the conditionals moved to `DW2_PAL`.
  * Seen: the five images each from its own disc alone (title, mode menu, option screen in the release's own
    language: SPIELOPTIONEN, OPTIONS DE JEU; the attract demo's battle for Japan, Europe and Germany, the last
    two on 60 ticks beside the US image). Not checked: any of them by hand, a battle played, saves, movies and
    sound of the four new releases. The PC rows' labels and help texts
    are English in every release.
  * The build machine: its disk has 1,040,384 file slots and they ran out during these runs (a link run makes
    12,000 files); link runs now go to `/tmp` (memory) there. `dw2.exe` is linked without a time stamp, so an
    unchanged launcher is the same file (Microsoft Defender removed a fresh one from the run folder once more).

* *The option screen's PC rows, put in order, 2026-11-29* (Daniel: the display options in a GRAPHICS entry of
  the main option menu, and the new menus to "look and transition exactly how the existing menu options and their
  sub-options work"). `port/include/pc_option_rows.h`.
  * **The table is full**: the main menu has eight rows, one for each of the table's other seven pages and EXIT,
    and a page holds eight rows. So GRAPHICS takes the sixth row and page, SCREEN ADJUST's in the PS2 game: that
    screen moves the GS's display position on a television, and the port's window does not use it (nothing
    moved). The row's label and the page's title are the same message, as for every page (`omenu[6]`, now
    GRAPHICS), so the game's own change of page does the rest: the label rises and grows into the title, the
    rows come in. The page is the display rows, then DEFAULT and EXIT copied from GAME OPTIONS
    (`PcoGraphicsPage`). `OptionAdviceStandard` no longer puts the advice bar higher on page 6 (PC guard). The
    game's SCREEN ADJUST code is never entered.
  * **No screen of its own for languages.** With the display rows gone from GAME OPTIONS, everything is a row:
    TEXT and VOICE on SOUND (eight rows there now, the page's limit), MOVIES on GAME OPTIONS. TEXT's and VOICE's
    choices are found when the screen opens (`PcoDynamic`); a row with fewer than two is not shown. The LANGUAGE
    screen is gone.
  * **BUTTON REMAP as the game does RECORDS > POINT** (`OptionRecordsInit`, `OptionRecordEnd`): the row's label
    moves to the title's place and grows (`OCommandMsgSetAnime` mode 4, back with 3), the other rows fade
    (`OptionSetAnimeCommandFade`), the lines slide in and out one after the other (`KPutsPlAnimeSet` 1, 2, 3) on
    RECORDS' band, the game's PUSH () TO EXIT message stands below and the advice bar says what to do. The chosen
    line is green, as on the EDIT screen; no marker, no title or hint lines of the port's own.
  * **The EDIT screen's list** (`OptionEditSubWindow`) stands below the page's long labels on the PS2; the PC
    page has two rows more, so the list is as much further down (`PcOptionPageShift`).
  * EDIT and BUTTON REMAP are different things: EDIT gives the game's eight commands (ATTACK, CHARGE, SPECIAL,
    JUMP, SHIFT, BOW, MAP, NAME) to the pad's eight action buttons; BUTTON REMAP says which key and which
    controller button is each of the pad's sixteen buttons (the directions, START, SELECT and the stick clicks
    among them, and the keyboard at all).
  * **BUTTON REMAP is gone from the menu** (Daniel, the same day, on seeing the two side by side: remove it).
    The game's EDIT stays the one place for the controls in the option screen; which key and which controller
    button is each pad button remains a setting of the host's, the `keys=` and `buttons=` lines of `dw2.ini`
    (their comment there says what the numbers are). The host's binding interface (`dw2_host_api.bind`) is still
    there, unused by the game image. CONTROLLER has one row of the port's now, CAMERA STICK.
  * Seen (US image, scripted input, bursts of pictures across the changes): GRAPHICS in the main menu and its
    page coming in like CONTROLLER's; its rows changed; SOUND with TEXT and VOICE, GAME OPTIONS with MOVIES;
    BUTTON REMAP opening and closing beside RECORDS > POINT; EDIT with its list clear of the rows. The five
    option units edited match in the five regions. Not checked: DEFAULT on GRAPHICS by hand, a memory card saved
    with the GRAPHICS page open, OPENING EDIT's row when it is unlocked.

* *Feedback on the menus, 2026-11-29* (Daniel, with two pictures of a 16:9 window: the option screen and the
  character select).
  * **The option screen's background picture stands at the right edge of a wide picture.** It is one picture, 640
    wide, that fades out to the left over the colour that fills the whole width; in the middle 640 its right edge
    was a hard line short of the screen's. The game's PC code marks the block it is drawn from
    (`dw2_gpu_wide_mark`, `port/src/gs_gpu.h`; `PcOptionDraw`, called by `OptionVifTrans`, with which every loop
    of the option screen draws: marked only in the main loop at first, the picture stood in its 4:3 place while
    the screen faded in, and Daniel saw it jump), and the renderer moves a marked block out with
    its side of the picture as it does the battle HUD's groups, which it knows by their addresses. A mark holds
    for five ticks: the game builds its packets in two buffers in turn and they are drawn two ticks later.
  * **The help line runs across the whole picture**, in at its right edge and out at its left, wherever the
    game runs one (the option screen, the character and stage select, ...). The line's way is 640 and the
    picture's columns on both sides (`KPutsLoopPlConvert`, `KPutsSPControlLoop`: `LOOP_SPAN`), and its glyphs
    are marked so the renderer does not cut them at the 640 (side 2: where it is, uncut). A line keeps the width
    it started with; the option screen starts its line again when the aspect ratio changes.
  * **The mist of the character and stage select fills a wide picture.** Each of its three layers is two tiles
    side by side, 640 each, that move right by up to 640 and start over: enough for 640, and in a wide picture
    a black gap opened at one side and closed again. A layer's other two tiles are a row above the screen that
    never shows (the mist does not move up or down); in the PC build they are one more tile at each end of the
    row (`kiri_move`).
  * **Cancel leaves the character select and the stage select for the mode menu** (circle in the US and
    European games, which is B on an Xbox controller; cross in Japan's). The PS2 game has a way back only from
    the character select to the stage select in Free Mode. `pad_charsel` answers "back" in the other modes too
    and `charsel_main` takes that as START and SELECT's way out; `pad_stagesel` closes the screen as for a stage
    chosen and sets `dw2_pc_ssel_cancel`, which `charsel_main` sees (`stagesel_main_loop` is built from another
    source in three ledgers and is left alone).
  * A PC guard needs `platform.h`: without it `DW2_PLATFORM_PC` is not defined, the test reads 1 == 0 in the PC
    build (the branch is silently left out) and 0 == 0 in a PS2 build. The six units edited here did not
    include it; they do now.
  * **ANTI-ALIASING on GRAPHICS** (OFF, 2X, 4X; `antialiasing=` in `dw2.ini`, `DW2_AA`, `DW2_OPT_AA`, host
    interface version 9). The jagged edges were plain aliasing: at `auto` the game is drawn at about the
    window's own size, one sample a pixel. The setting draws it larger, 1.5 or 2 times each way (`draw_scale`
    in `video.c`; the renderer's scale goes to 12), and the picture is scaled to the window with the linear
    filter it always had, so 4X is the average of four samples a pixel. It smooths texture and cut-out edges
    as well as the models' outlines, and needs nothing new in the GS translation. Measured on the RTX 4080
    SUPER at 3840x2160, 16:9, in a battle: 4X draws 8540x4480 and holds 59.9 pictures a second. A row's texts
    are now numbered 77 + 7 x its place (`PCO_STRIDE`), which makes room for the twelfth row.
  * **TEXT changes at once, in place.** A text language is a release: its own program image and disc, with its
    own code and layouts (the European family's text system is another size than the US one, Japan's another
    again), so one running game cannot change into another. The host starts the chosen release in this one's
    place and hides the seam (`host_restart`, `resume_begin`, `host_resume_done` in `host_main.c`):
    * The new run opens straight into the option screen on the TEXT row (`main`: no logos; `PcOptionResume`,
      as the game itself comes back to a page from OPENING EDIT), with this run's settings and game in hand:
      `gstatus` and `gstatus2` go through `dw2-resume.tmp` beside the program (`carry` in the host interface;
      between the US, European, French and German games, whose layouts are the same; not to or from Japan's).
    * Its window is made hidden, where the old one stands, and shown when the option screen says it is up
      (`DW2_OPT_RESUME` set to 0; after 12 s at the latest). The old run waits with its last picture on the
      screen and its sound off, and ends then (an event named in `DW2_RESUME`; after 20 s at the latest).
    * The choice has to rest 45 ticks on a language before that starts (`PcOptionFrame`), so going through the
      list starts nothing.
    * The voices stay in the language they were: the old run's own disc is written to `voice=` by name, and
      `host_voice_index` finds a disc of that release's language in the new run.
    Measured: US to French, the new page is up about 1000 ms after the new run starts (US to French and back, US to Japanese, and in a borderless window).
  * **VOICE holds at once.** The sound tables were the chosen disc's from the next bank load on, but the menus'
    banks stay in sound memory from the title to the next battle, so the character select still spoke the old
    language. Leaving the option screen with another voice disc chosen loads them again (`PcOptionLeave`:
    `InitSound(0, 0, 0)`, as the game does coming back from a battle).
  * **VOICE offers English and Japanese** (the request, the European releases having the English recordings).
    Europe's disc has: its twelve sound tables name banks byte for byte the US disc's. The French and German
    discs have not: 22 of 24 briefing banks, all 28 officer banks and all 8 of the other voice set differ from
    the US disc's and from each other's, in size and in sample rate (33000 Hz on the US disc, 44100 Hz on
    both); the first seconds of one briefing bank of each, decoded, went to `voice-check\` beside the project
    for a listen. Told so, Daniel's word was "English and Japanese only". So the French and German discs lend
    their voices to no other game (`find_languages`), and a French or German game is given an English disc's
    voices when one is under `gamefiles\` (`host_voice_default`: what `voice=disc` and DEFAULT mean there) and
    speaks with its own disc only when none is; its own disc is then also what the row shows beside Japanese
    (`dw2_voice_choices`). With borrowed English voices such a game misses the one line of each officer's set
    that only its own discs have (as before, for any borrowed voices).
  * Seen (scripted input, 16:9): the option background at the right edge and the help line edge to edge; the
    mist over the whole width through a full cycle; circle out of the character select to the mode menu; 4X in
    a battle; TEXT from ENGLISH US to FRENCH and the French SON page on the TEXT row. The eight game units
    edited match in the five regions. Not checked: the stage select's cancel and mist by picture, the handover
    in exclusive full screen, a game in hand carried across (`gstatus2`), other GPUs under 4X.

* *A Linux version, for a Steam Deck too, 2026-11-29* (Daniel: a Linux version folder; it will likely be played
  on Steam Decks: support that with controllers, resolution and its aspect ratio. Asked how to build and test it,
  he chose a native program tested in the build VM, with the test libraries downloaded there).
  * **What it is.** On Linux the game image is an ordinary program (`pc_link.py`'s `DIR/dw2`), so the host is
    linked into it and there is no loader: `port/host_linux/host_linux.c` and the Windows host's renderer,
    `port/host_windows/vk.c`, built for Linux through `linux_shim.h` (the two dozen things it takes from Windows:
    memory, a lock, the clock, the log, a screenshot's file, the window's size, the Vulkan library, a surface).
    `port/host_linux/build.sh OUT LINK REGION` makes `dw2-REGION`. The window, controllers and sound are SDL2's,
    loaded by name when the program starts (nothing of SDL is needed to build): the program is 32-bit, so its
    SDL2 and Vulkan driver must be.
  * **Start-up.** A constructor numbered 100 (before the port's own, 101 and up: `cdvd.c`'s 110 reads the game's
    VU programs from the disc, and found none when the disc was looked for after it: every VU0 call "did not
    end" and the demo was black) finds the folder, `dw2.ini`, the disc and so the release; when the release is
    another program's, it becomes it (`execv`). A later constructor opens the window and the renderer on a
    thread of their own and gives the game `dw2_host`. The host's threads block the signals the game's
    interrupts are, and so does the thread SDL makes for the sound.
  * **The game's own C library must stay the game's.** The image has its own `malloc` (the PS2's 27 MB:
    `ps2mem.c`), `rand` and float functions. Exported from the program, they were what the shared libraries got
    too: the software Vulkan driver's compiler crashed in `operator new` on the PS2's heap. So nothing is
    exported (no `-rdynamic`), the names a library of the link refers to are kept local with a version script
    (`hide.map`, made by `build.sh` from what the program and libc, libm, libstdc++ both define), the host's own
    code is compiled to call `__libc_malloc` and its kin, and `operator delete` is the game's `free` here.
  * **The same file and keys**: `dw2.ini` as on Windows (`gamefiles=`, `game=`, `fps=unlocked`, ...), `game
    files`, `save folder`, the same option screen. One program for each release (`dw2-us` ...), and a start
    script. Another text language is `execv` of that release's program with the carry file (the window closes
    and opens: no handover as on Windows). No launcher window on Linux.
  * **Steam Deck**: `aspect=auto` (the default here) takes the nearest of 4:3, 16:10, 16:9, 21:9 to the screen,
    so 16:10 on its 1280x800; a screen no taller than 800 lines starts full screen; resolution `auto` is x2
    there. Its controls reach the game through Steam as an SDL game controller (A cross, B circle, X square, Y
    triangle), as an Xbox or PlayStation pad does on any Linux.
  * **For older systems**: `atoi` is the host's own (the C library's became a call only a 2023 C library has),
    which leaves glibc 2.34 as the newest thing asked for.
  * **Tested** in the build VM (Debian 13, an X server without a screen at 1280x800, the software Vulkan driver;
    135 MB of packages downloaded for it: 32-bit SDL2, the Vulkan loader, Mesa's drivers, Xvfb): the title; the
    attract demo's battle in 16:10 with the HUD at the corners; the option screen and a setting saved to
    `dw2.ini`; sound through SDL's dummy device; the US program becoming the French one when asked for French;
    the French program starting in carry-on mode on SON > TEXTE; the packed folder unpacked and started by its
    script. All five programs build. **Not tested**: on a Steam Deck or any real graphics card under Linux;
    with a real controller; real sound output; full screen under a window manager; the text switch from the
    option screen by hand (scripted input was too slow under the software renderer to steer the menus).
  * The folder: `Downloads\Dynasty Warriors 2 Linux` and `Dynasty-Warriors-2-Linux.tar.gz` beside it (the
    archive keeps the files runnable; a copy through Windows does not).

* *PlayStation controllers, an unlocked frame rate, 16:10, and the program's name, 2026-11-29* (Daniel).
  * **The name is the game's**: the window says "Dynasty Warriors 2" and nothing of the renderer, resolution or
    rate; so do the launcher's window and both programs' descriptions (`launcher.rc`, `settings.rc`).
  * **PlayStation controllers** (`input.c`): a DUALSHOCK 4 (054c:05c4, 09cc, the 0ba0 adapter) or a DualSense
    (0ce6, 0df2) is a plain HID device to Windows, not an XInput one. One thread, started with the host, looks
    for them every two seconds and reads their input reports (overlapped), and `ps_parse` puts a report into
    XInput's form, so bindings and sticks go on as they were: the reports 01 and 11 of the DUALSHOCK 4, 01 by
    USB and 31 by Bluetooth of the DualSense, and the DualSense's short Bluetooth form. `pad_get` gives the
    port-th controller, XInput's first (a place with none is asked again only every two seconds: asking is
    slow). Checked: `ps_parse` against six made-up reports (both pads, USB and Bluetooth: signs, hat,
    shoulders, triggers, sticks). **Not checked: with a real controller**; none is connected to this PC.
  * **FRAME RATE: UNLOCKED** (`fps=unlocked`, the setting's value 1000). A tick's pictures were one in-between
    picture, halfway, and the tick's own; `gs_gpu.h` now makes n - 1 in-between pictures at k/n of the way
    (`g_frac`, `g_half`), each into its own target (`g_ic_ids`), and shows them a tick's n-th apart
    (`g_pend[]`). The host says how many: 240 a second (n = 4) without vsync, and with vsync as many whole
    pictures a tick as the display's rate has room for (`video_option`, `display_hz`). Measured in a battle
    at 3200x2240, 16:9, no vsync: 240 pictures a second, the game at its 60 ticks. Their spacing is uneven
    (the pending pictures are shown between pieces of the next tick's drawing): not checked by eye on a fast
    display.
  * **ASPECT RATIO: 16:10** (64 columns each side, 768 wide): a Steam Deck's 1280x800. The setting's value 3,
    shown second in the row.

* *The port's rows in each release's language, 2026-11-29* (Daniel: the new menu options and their scrolling
  text translated properly to their respective language). Every text of `pc_option_rows.h` is a `PCT_*` string
  of `port/include/pc_option_text.h`, which `tools/pc_port/option_text.py` writes from one table (English,
  French, German, Japanese), because each release shows text its own way:
  * France: labels and choices in capitals without accents, as its own are (DIFFICULTE, CARTE MEMOIRE); help
    lines with accents as the game's own bytes (b2 e-acute, b3 e-grave, b1 a-grave, b4, b6, b7, b9, ba, bc
    the circumflexes and the diaeresis). Germany: `[ ] ^` are the capital umlauts in labels (LAUTST[RKE), `{ | }`
    the small ones in help lines. Found by reading each disc's own option texts (`omenu`, `advice_msg`).
  * Japan: labels and choices stay English, as the game's own are; the help lines are Japanese (they were
    English put in full-width capitals before). Its text font holds only the 1252 characters the game uses
    (`knjfont`); one it lacks is drawn as a gap (the katakana da of "borderless" was, on the first try), so
    every line was checked against that table and six were reworded.
  * Seen (16:9, scripted input): the main menu's GRAPHISMES and GRAFIK; every row of the GRAPHICS page with its
    help line in French, German and Japanese; MANETTE with the three camera rows; German SOUND with TEXT and
    STIMMEN. Not checked by picture: MOVIES (GAME OPTIONS), the French SOUND page, the wording by a native
    speaker.

* *A folder to carry, and a launcher, 2026-11-29* (Daniel: a portable folder in Downloads, with a basic launcher
  to choose the graphic and audio settings ahead of time and to select where the game files are, showing which
  are supported or necessary; by default they are in a folder `game files` in it).
  * `settings.c` is the launcher (`DW2 Launcher.exe`; `dw2-launcher.exe` from `build.sh`): one window, plain
    Win32, no game data. Game files: the folder, Browse and Default, and a list of the five releases and the
    UNDUB disc, each FOUND or not found with what it is for, and whether the port's own file for a disc found is
    there. Graphics: resolution, frame rate, screen mode, aspect ratio, anti-aliasing, V-Sync (a renderer box until 2026-12-03). Sound
    and language: text (among the releases found), voices and movies (Japanese and subtitled only with the
    UNDUB disc and a game it serves), volume. Controls: the camera stick and its two speeds. Save, and Play
    (saves, starts `dw2.exe`, closes; off while no release is found).
  * It writes `dw2.ini`, the game's own file, keeping every line it does not know (the bindings). It finds the
    discs exactly as the host does: `disc_id.h` (the host's `image_region`, moved there) and the same folders.
  * Two settings of the host's came with it. `gamefiles=`: the folder the discs are looked for in; empty is
    `game files` beside the program, or `gamefiles` when only that is there (`gamefiles_dir`,
    `host_main.c`). `volume=` (`DW2_VOLUME`): 0 to 100 percent of everything the host plays (`audio.c scale`).
  * The folder: `Downloads\Dynasty Warriors 2 PC` with the launcher, `dw2.exe`, `dw2host.dll`, the five
    images, a `README.txt`, an empty `game files` and an empty `save folder`. No disc image, no saves, no
    settings file. (Since Step 14.4, 2026-12-03: the launcher, `dw2.exe` and the five `dw2-<r>.exe` in place of
    `dw2host.dll` and the images; the folder is refreshed only when Daniel says so.)
  * **`save folder`** (Daniel, after: a folder for the save file as well, titled the save folder). The memory
    card is the folder `save folder` beside the program (`find_saves` in `host_main.c` names it to
    `port/src/memcard.c` through `DW2_SAVES` and makes it); a folder with `saves\card1`, where the card was
    first kept, and no `save folder` goes on with that. The launcher says which. Seen: Options > MEMORY CARD
    > SAVE from the folder in Downloads, the card's four files in `save folder` after.
  * Seen (the launcher's own window captured, its controls set by messages to it): the list with all six found
    and with none; settings saved to `dw2.ini` as chosen; Play starting the game from the folder with the
    discs of another folder named in `gamefiles=`. Not checked: the folder dialog of Browse by hand, the
    volume by ear, the launcher on another PC or at another display scale than 300%.

* *A beep after every sound, 2026-11-29* (Daniel: a beep when moving between the modes of the main menu, and
  high-pitched sounds in battle). Not new: it came with the sound. Almost every wave of the game's banks plays
  once: its last block has the end flag without the repeat flag, where the SPU mutes the voice. The mixer
  (`port/src/audio.c mix_voices`) took that as a key off and played on while it faded for 20 ms. What follows a
  wave in sound memory is a filler block (`00 07 07 07 ...`, flagged end, repeat and loop start), which decodes
  to full-scale steps at half the wave's rate and loops on itself: 8 kHz for the 16 kHz waves most effects are.
  * Now a voice stops with its wave's last block. Key off plays the envelope's release as the SPU does, from
    the sample's ADSR2 (`Smpl` + 20: rate and curve; the banks have rates 0, 5, 7 and 11, all exponential). The
    rest of the envelope is not played and need not be: every sample of every bank has 80ff for ADSR1, full
    level at once and held (`hd_adsr.py` in the session's notes listed them).
  * Measured on the game's own output (`DW2_WAVOUT=file` writes what the host plays, 48 kHz stereo): in the
    mode menu, a 10 to 20 ms burst at 7 to 8 kHz about 0.3 s after START and after each of five moves, at the
    end of each cursor sound; after the change none. 25 s of a battle with attacks: none. Not checked: by ear,
    a battle before the change, looped ambience across a key off.

* *The Modifications, 2026-11-30* (Daniel: the cheats and mods of the cheat file `SLUS-20079_5B665C0B DW2.pnach`
  selectable in a MODIFICATIONS option of the main option menu, native, in the option screen's own style,
  assets and animations; no restart; for every release and in its language; a text file crediting them to
  Michaelmusou). This replaces the two menus of section 10 (Gameplay Options and Cheats): one menu, five pages.
  * **The menu.** OPTION has a row MODIFICATIONS before EXIT in every release (`pc_option_rows.h`: page 0 is
    full, so its table is a nine-row copy, `pc_ost0`, and the option screen's own functions take a page's rows
    by `OC_PAGE_PTR` and `OC_PAGE_ROWS`; with OPENING EDIT unlocked the menu has nine rows, seen). The screen
    (`port/include/pc_mods_menu.h`) is built as RECORDS is: the title flies in, the rows are the game's text
    windows (`KPuts`), the cursor, arrows, sounds and help line are the option screen's. A category line on top
    (VISUALS, GAMEPLAY, DIFFICULTY, CPU FEATURES, EXTRAS; left/right or L1/R1), nine rows of a page at a time,
    up and down scroll; left/right or confirm change a value, L2/R2 step ten in a list; cancel leaves and saves.
  * **65 modifications**, every individual code of the file and the four selectors (weather: the six usable;
    play as: the 226 characters by the game's own names; bodyguard model 39, weapon 24). The table of all of
    them is `tools/pc_port/mods_table.py` (labels and help in English, French, German; Japanese in
    `mods_jp.py`, every sign one the Japanese font has), which writes `pc_mods.h`, `pc_mods_text.h` and
    `pc_mods_data.h`. The values are `dw2_mods[]` (`port/src/mods.c`), kept as `name=value` lines in
    `modifications.ini` in the save folder; WIDESCREEN is the host's ASPECT RATIO setting.
  * **How each works.** A code of the file is words written over the program in memory; here each is a
    condition the game's own code asks at that place (`include/mods.h`: `MOD_ON`, `MOD_PICK`, `MOD_IF`,
    `MOD_AI_TYPE`; on the PS2 they are the game's own expression), in the unit each release's link uses
    (several functions are legacy units in some releases and wave units in others: both are edited). Every
    edited unit matches the PS2 in five regions. Codes that write the game's data (the units drawn, the
    officers' items, He Jin's meeting, the bodyguard table, the pad's L2 and R3, the arrow damage of Very Hard,
    the movies' skip key, the far fog of Draw Distance) are held by `dw2_mods_tick` at every vertical blank,
    as the PS2 cheat engine does, and the game's own values come back when one is switched off. Draw
    Distance's own condition, a word of the heap that reads as it does while an event's controller runs, is
    `TopOfEvContObj` here. One AI place, `battle_algo_unit_archer`, is in a unit whose source is not in the
    repository: the PC compile's copy of it gets the change (`PC_SDK_PATCH`, `pc_syntax.py`).
  * Seen: the menu and screen in the US, Japanese, French and German releases (texts, accents and umlauts,
    full-width Japanese, cursor and arrows); a Free Mode battle with the visual modifications (draw distance,
    field of view, camera, health bars, officers on the map), with the weather set to thunderstorm and to
    rain, playing as a non-playable officer with No HUD and CPU stats, and a seven-minute battle with all but
    five on at once, to its result screen; all five releases build for Windows and Linux with the same stubs
    as before. Not checked: each modification's effect by eye one by one (the AI and difficulty ones above
    all), against the cheat file on a PS2 or an emulator, the European and Japanese battles with them on.
  * Saving (Daniel, 2026-11-30: save as usual): records and unlocks are saved as the game always does, whatever
    modifications are on. This replaces the 2026-11-27 decision of section 10 that an active cheat blocks them.

* *The opening at its pace and at any resolution, 2026-11-30* (Daniel: it must play at the intended speed, scale
  to any resolution, and show everything right; then look for what else is broken). The opening is 3,600 steps,
  one a vertical blank, as long as its music (60 s). It took 160 s on the GPU path and 205 s on the software GS,
  because a picture took 43 ms and the loop waits for the next blank after each. Now: 60.1 s, the renderer of the
  settings draws it at the internal resolution, 4:3 with black beside it in a wide window, and 99.5 % of the steps
  have their picture on this machine (i9, RTX 4080).
  * **Where the time went** (per step, before and after): the VIF and VU1 thread 23.5 ms, now 3.9; the GS thread
    20 ms, now 6.4; the game's own thread 6 ms as before.
    * `gs_start` read five environment variables for every packet before it looked whether it had started: 700 ns
      a packet, 5,000 packets a step, half of the VIF thread's time, and the same in every battle. The test comes
      first now.
    * **VU1 programs are compiled ahead** (`tools/pc_port/vu_compile.py`, new; `port/src/vu.c`, "compiled
      programs"). The 16 programs of the executable (2,449 instruction pairs) are fixed data, so the link writes
      each out as a C function in which a pair is a call of the interpreter's own pair routine with the pair's
      two words as constants; the compiler folds the decoding away. The generator adds the control flow and
      works out which results' MAC flags nothing can read (970 of 1,003), the one thing the interpreter cannot
      know. 12 ns a pair became 2 to 3. A function is used only while program memory holds exactly its words.
      `DW2_VUC=check` runs every program both ways (20 million runs of the opening and a battle: no difference);
      `DW2_VUC=0` turns them off. The output is derived from game code and stays in the build directory.
    * **UNPACK in any format** is decoded where the words lie (`DW2_VIFCHECK=1` also decodes word by word and
      compares: 16 million stretches, none different). The opening's models are V3-32, V4-8, V2-16; only V4-32
      had a short way.
    * **Textures by content** (`gs_gpu.h`, "Textures by content"). The opening streams forty textures through
      two places in GS memory every frame. A decoded texture is now also known by a hash of the bytes it was
      decoded from, and put aside under it when its place is written anew: 29 decodes a frame became under 2.
    * **A buffer used as a texture** (the save, defocus and after-image passes of `CEffect2D`) is copied on the
      host, target to texture, at the internal resolution; it was read back, decoded at 640 x 224 and sent again,
      two or three times a frame.
    * Two clock readings around each of 6,000 program starts a step are taken only when something reports them.
  * **The pace is kept on any machine** (`RunOpening`, PC guard). For each vertical blank a picture overran, one
    step is taken without its picture: the scene is updated and its display list built, but not sent, and
    nothing waits. The software GS (`DW2_OPENING_SOFT=1`) draws a picture in three and is in time with the music
    too.
  * **The picture that turns grey** (scene 8) was fetched from GS memory, greyed in main memory and loaded back:
    640 x 224, shown ten times a second. The host keeps the picture as it drew it and draws it through the same
    arithmetic in its shader (`DW2_GPU_GRAY`, host interface 10; `gs_gpu.h`, `g_gray`), every step. No game code
    is involved: the fetch of a whole frame buffer and the loads that follow are recognised in the port.
  * When the opening has ended, the host textures it leaves (up to 512 kept by content, the copies of its
    buffers at the internal resolution, the grey picture: a few hundred megabytes at 5x) are freed.
  * A fade over a 4:3 background (the title coming out of white) no longer lights the black beside it;
    `sceGsExecStoreImage` first brings back what the GPU drew; a `DW2_PAD` script may be longer than 512
    characters; `DW2_HOSTPROFILE` gives host time to the image function that called; `DW2_OPENINGLOG=1` says for
    each step without a picture what the picture before it took.
  * Checked: the opening on both renderers at the same seconds, side by side (the scenes differ by chance: time of
    day, weather, who fights); the title and its mode crystals; Musou Mode to a battle with attacks; the demo.
    `RunOpening` matches the PS2 in five regions. Not checked: by eye against a PS2; a slower GPU.

* *The bow; four cores at 100 %, 2026-11-30* (Daniel: the bow crashed the game; one user saw 100 % CPU use, which
  a PS2 game should not need).
  * **The bow.** The crash log named it: `BowLockOn+0x19`, called from `BowAiming`, following a pointer that
    was a float. `BowAiming` ends in `BowLockOn();` with no argument, through a declaration without a prototype:
    the matched source's way of writing the original's tail call, in which the player is still in `$a0`. On the
    PC an argument is a stack word somebody has to write, nobody did, and `BowLockOn` took what lay there for
    its player: the first time the bow is aimed with the stick at rest. The PC build passes the player
    (`BowAiming.c`, PC guard).
  * **Every call of that kind.** The link's argument shims compare a caller's prototype with the definition; a
    call without a prototype has none and was only listed when the definition takes a float or a 64-bit
    argument. `pc_link.py` (stage 2b) now counts the arguments of every unprototyped call in the unit's source
    against the definition (537 calls in the US link) and stops when one passes fewer: the bow's was the only
    one in any release. The prototyped calls that pass fewer (18; the shim passes 0 or hands on the calling
    function's own) were read one by one against the PS2 code:
    * `scenario_apear_army(0, g->army)` at the end of `set_army_data` (the briefing's set-up of the armies)
      leaves out which groups are to appear. On the PS2 the third register holds 2 there, in all five
      releases: the constant of the comparison just before it (`li a2,2; bne v0,a2`), and 2 is what
      `init_comalgo` passes in the same place. The PC passed 0, so when the player's own group is one that
      appears later, the wrong groups of the army were made to appear and counted on the map. The PC build
      passes 2 (`set_army_data.c`, PC guard).
    * The rest change nothing: copies of functions the link does not use (two legacy units), a parameter the
      US definition ignores (`KPutsReStart`), a function nobody calls (`Optionsec_read`), a third parameter
      the callee never reads (`CClothData::CreateFromSDF`).
  * **The processors.** Measured on Windows, each thread's time over five seconds: four threads at 95 to 100 %
    of a core each, all the time, the title screen included. On four cores that is the whole machine.
    * The game's thread was in `wait_vsync`: `while (!gbMainRun) {}`, the game's wait for its vertical-blank
      handler. The PS2 has one processor and nothing else to give it to. Under a PC guard the loop calls
      `dw2_pc_idle` (`port/src/platform.c`): the thread sleeps until the handler has run, or a fifth of a
      millisecond. `RunOpening`'s wait on its counter, the same. A sleeping game thread gets its tick at once
      and in order; stopping the thread and redirecting it is now the exception (17 of 6,600 ticks in a run).
      The handler's own wait for the GS's FIELD bit (`main_callback`, up to 1.4 ms a tick) is left as it is.
    * The DMA thread, the GS thread and the clock thread nap 20 to 100 microseconds while they have nothing to
      do. The Windows host gave a nap under a millisecond as a loop of `SwitchToThread` until its time was up,
      which never sleeps (`port/host_windows/signals.c`, `sig_wait_us`). It is a wait on a high-resolution
      timer now, half a millisecond at the least.
    * A wait spins before it naps (the other side is usually microseconds away): 30,000 turns, a millisecond
      of a whole core every time a thread's work ended. 3,000 now, and the naps grow while nothing happens, to
      half a millisecond (`gs.c`, `dmac.c`): on Linux, where a 20 microsecond nap really is 70, an idle thread
      woke fourteen thousand times a second.
    * The clock thread looked at the time ten thousand times a second to turn the GS's FIELD bit, which
      changes once a field at a known moment. It sleeps until then.
  * Measured after (the whole process, in % of one core; before: 370 to 400 everywhere): the title 35 to 45,
    menus and the briefing 18 to 26, the movies 20, a battle 60 to 85, the opening 70 to 105. A battle still
    draws 300 frames in 300 vertical blanks with none missed; the opening runs 60.1 s with 97 of its 3,599
    steps without their picture, as before. With the software renderer a battle takes 3.3 cores: that is the
    drawing itself, on its worker threads.
  * Checked: the bow in a scripted battle (drawn, held with nothing pressed, shot, aimed aside, shot again: 20
    arrows to 15, the view locking on); the units edited match the PS2 in five regions (`BowAiming`,
    `set_army_data`, `RunOpening`; `wait_vsync` is a legacy unit: exact in five regions, checked by itself). The Linux program in the
    build VM: the game's own threads from 47, 35 and 35 % to 20, 18 and 27 (the rest there is the VM's software
    Vulkan). Not checked: on a machine with four cores or fewer; the user's machine.

* *The Linux program's heap, 2026-11-30* (seen in its log while the destructors were checked; Daniel: fix it).
  The game's heap is what is left of the PS2 RAM window after the program's data: on the PS2 27,716 KB for the US
  disc. The Windows image has a little more than that. The Linux program had 27,264 KB, 452 KB less than the
  PS2: its host is linked into the same program (`host_linux.c`, `vk.c`), and the host's own data, 525 KB, nearly
  all of it tables that start as zeros, lay in the window after the game's. Nothing had run out in the runs
  made so far; a battle that needs the last half megabyte would have, on Linux only.
  * **The host's data out of the window** (`port/host_linux/host.ld`, new; `build.sh`; `pc_link.py`,
    `link_script`). The host's two objects are made one with their data in sections of their own names, and the
    program's link script puts those after the code at 0x13000000, where the code already is. The game never
    hands host memory to DMA, as it cannot on Windows either, where the host is a DLL of its own.
    Linux now: 27,780 KB for the US disc (the PS2: 27,716), Japan 28,124 (28,077), Europe
    27,576 (27,512), France 27,520 (27,455), Germany 27,516 (27,450).
  * **The check knows the release** (`port/src/ps2mem.c`, `heap_check`). It compared every release with the US
    PS2's heap, so the European Windows images, which have more heap than their own PS2 programs leave (those
    are larger: 27,512 KB for Europe), said "smaller than the PS2's" at every start. It compares with the
    release's own figure and names both.
  * Checked in the build VM, US: the opening (60.3 s, everything freed), the demo after it, a Musou battle by
    script; no heap line in any log. The package made from it starts. The other four Linux programs: by
    their layout (the VM has the US disc only). Windows: every release starts with no heap line.
    Not checked: a real Linux machine or Steam Deck, as before.

* *The opening frees what it allocates, 2026-11-30* (Daniel: the opening must be cleaned up properly, by the
  game's own code working as intended, not by something standing in for it). Since the night before, the heap
  itself had given back what the opening left (1.58 MB each time: the entry "The attract loop ran out of
  memory" below). That is gone. The opening's own destructors free everything now, as on the PS2.
  * **The cause.** The opening ends in `CBaseScene::Clear` and `CSceneManager::Clear`, which `delete` every
    model object through a `CBaseObj *`, every cloth through a `CClothObj *`, a cloth's interactions through
    `CEulerInteraction *`. The destructors are virtual; GCC 2.9 calls the destructor entry of the object's own
    table with 3 (destroy, then free). The PC build's rewrite of `virtual` (`tools/pc_port/cxx_virtual.py`)
    left a destructor's keyword out and nothing in its place, so a `delete` ran the destructor of the pointer's
    type: `~CBaseObj` for a `CHumanObj`. The object's own block was freed, and what `~CBaseModelObj`,
    `~CLightModelObj` and `~CEulerClothObj` free (matrices, envelopes, the cloth's interactions) never was.
  * **`delete` through the table** (`cxx_virtual.py`, DELETE). Every class whose table has a destructor gets a
    member that calls that entry with the entry's `this` adjustment and 3, and every `delete EXPR` of a
    rewritten unit becomes a call that uses the member where the pointer's class has one and is a plain
    `delete` otherwise. The compiler chooses by type, so the one template `DeleteAll<T, N>` does both: model
    data (no table) and scene objects. 16 `delete` expressions in the 88 rewritten units; 252 class views, all
    with the destructor in entry 1, which is where all 39 tables of the program have it (checked from the
    linked program).
  * **Every destructor frees when asked** (`pc_link.py`, stage 2). A GCC 2.9 destructor's second argument says
    "and free the object". The hand-written ones read it; the six a modern compiler compiles had a wrapper for
    it; the fifteen instantiated from templates (`CU::CPtrArray<T, N>`, `_CVector<T>`) ignored it, and
    `_$_9CVector3N(p, 3)` hands its argument on to one of those. They have the wrapper too now.
  * **No exception tables** (`pc_syntax.py`: `-fno-exceptions`, as the game's C++ was built). With exceptions on,
    two constructors had a clean-up path that named three destructors no unit defines (`CClothRoot`'s and two
    `CPtrArray2`'s: stubs in the link since the opening first ran). Nothing throws; the paths and the stubs are
    gone.
  * **A table under its real name.** A class in a namespace has the namespace in its table's name: `FU::CFile`'s
    is `_vt$Q22FU5CFile`. The rewrite said `_vt$5CFile`, which nothing defines, so the two file objects carried
    the address of a stub as their table. (They are globals and never destroyed through it.)
  * **The heap no longer helps** (`port/src/ps2mem.c`, `dw2_heap_span`). It still marks what is allocated while
    the opening runs, and when `RunOpening` returns it counts what is left of that: a check. Nothing is freed
    there. A line in the log appears only if something is left; `DW2_HEAPSPAN=1` lists it by who asked, or says
    that nothing was.
  * The link's function stubs are 21, from 25: `Trace` (19 copies of the opening's empty debug print) and two
    names only a replaced library function uses.
  * No game source was changed (the rewrite, the link and the port's heap), so the PS2 match is untouched.
  * Checked, each with `DW2_HEAPSPAN=1` and `DW2_HEAPCHECK=1` (the whole heap verified at every allocator call):
    the opening to its end on all five releases, "returned with everything it allocated freed", no damage;
    START pressed in the middle of a scene and while it loads, the same. OPENING EDIT's PLAY, the
    same. Nine and a half minutes of the attract loop with the check alone: two openings and two demo battles,
    the third opening under way, no line about anything left and no crash (without the heap's help this run
    used to end at 3:30). A Musou battle after it. The Linux program in the build VM: its opening, the same.
    Not checked: by eye against a PS2.

* *The link's stubs read through; OPENING EDIT; the long runs, 2026-11-30.* The second half of Daniel's request
  (look for what else is broken), after the opening itself.
  * **The stubs of the link** (what nothing defines and the link fills in). Functions: `Trace` (19 copies, the
    opening's debug print; the only ones ever called, once each), `VSync` and `VSync2` (only the library's
    `sceGsSyncV` names them and the port's own replaces it), the three destructors and the `CFile` vtable of the
    open list. Data: 39 `__ti` records (type information; the sources have no dynamic_cast and no typeid) and
    one that mattered:
  * **`_ctype_` was 257 zero bytes** (`port/src/runtime.c`). It is the C library's character table; newlib's
    `toupper` and `isdigit` are macros over it, so the game's own code indexes it. With zeros `dprint`
    (012_moji, the debug camera's read-out) knew no `%d` and no digit, and `cd_read_buf` and its two siblings
    did not upper-case a disc path (harmless only because the port's disc lookup does that itself). The port
    defines the table now, as newlib has it.
  * **OPENING EDIT** had never been seen in the port: its row in the option screen is there only when
    `gstatus.opening` is set, which a save does after Musou Mode. `DW2_POKE=name+HEX=HEX` (new,
    `port/src/platform.c`, for tests: a word written into a named global at every vertical blank) sets it:
    `DW2_POKE=gstatus+1e20=1`. Seen: the row between GRAPHICS and EXIT, its page (EDIT, PLAY, PLAY TYPE, REPEAT,
    EXIT), the editor with its seven scenes and the faces, and PLAY: the whole opening from inside the option
    screen (`OptionPlayLoop`, `StartOpening(0, 7)`, the same `RunOpening` with everything of 2026-11-30 in it)
    in 60.1 s, back on the page, the heap given back. Not reached by script: the editor's own PLAY box
    (`OptionEditPlayLoop`, `StartOpening(0, 6)`); the BGM test row of SOUND (`gstatus+1e1c`).
  * **Long runs on the final build.** 21 minutes left alone with the movies on: the logos, the movie, four
    openings (60.0 to 60.2 s each), the demos between them, no crash, the heap given back each time. The same
    loop on the software renderer for four minutes (the opening in 60.9 s, one picture in three). Every release
    through its opening once more (jp 60.1 s, us 60.0 s, eu, fr and de 61.0 s).
    Free Mode by script: stage select to Hu Lao Gate, character select to Xiahou Dun, the briefing, five
    minutes of the battle (on the horse, the pause screen with its map and back, the gate and its guards).
  * Looked at and left: `rand` is the PS2 library's own sequence already (services.c); `qsort` is the host's and
    has one caller, the opening's smoke sorted by depth, where the order of equal depths cannot be seen; an
    integer division by zero stops the game with a crash log that names the place (the EE would go on with a
    result nobody defined); the opening's scenes still leave their objects to the heap's sweep, the destructors
    of the open list not written (done the same day: "The opening frees what it allocates" above).

* *The thin line beside a sprite, 2026-11-30.* Character select showed a line one picture pixel wide left of the
  portrait and above the left arrows; it stood in the open list as "flipped sprites show a column of the
  neighbouring texel". The sprites are not flipped. `DW2_SPRITELOG=N` (new; `gs_gpu.h`, `g_emit`: from vertical
  blank N on, every textured sprite once, with its corners and texture coordinates) gave the portrait as x 228
  to 260, u 512 to 544 of a 1024 x 256 page: whole numbers. So the sprite's first column of picture pixels
  samples exactly on the edge between texel 511 and texel 512, and the GPU's interpolation arrives a hair short
  of 512 there; at the internal resolution that is one column of the neighbour. The GS has no such column: its
  u runs in sixteenths and it takes the texel at or after the edge. The nearest-texel path of the shader
  (`port/host_windows/gs.frag`) now asks 1/256 of a texel further on. That is far less than a sixteenth, the
  finest step the GS knows, so nothing that samples inside a texel moves.
  * Checked: character select (the line beside the portrait and the one over the arrow are gone; names, bars and
    the kingdom's seal as before), the title, the briefing's text, the battle's HUD and messages. Not checked:
    every screen of the game for a texture that relied on the old rounding.

* *The European opening, 2026-11-30.* It plays on the European, French and German discs now (it was left out
  there on 2026-11-29 as "made for 50 steps, reads past its camera path"). Three things, none of them the timing:
  * **A result read wider than it was returned** (`tools/pc_port/pc_link.py`, `abi_stage`, "Narrow returns").
    `bool CScene05::Update()` says whether the scene goes on; `RunOpening` calls it through the scene's vtable
    and reads an int. On the EE a function extends a bool, char or short result to the whole register; on i386
    it sets one byte and leaves the rest. The scene's "false" had other bits set, the scene never ended, its
    actor's motion started over, and the camera ran off the end of its path. The shims of 2026-11-27 widen such
    a result for the calls made by name; a call through a vtable or a function pointer has no name. So every
    function with a narrow result that one unit defines (18 in the US link, 20 in the European) is renamed in
    its object, and the name everybody uses is a wrapper that calls it and returns the value extended, for
    every caller. Among them: the cloth's `CollideWithParticle` (virtual), `CModelData::Create`, both
    `InitEnvelope`, `CheckInBox` and its two siblings of the battle's collision.
  * **A class that was a word short** (`Update__8CScene05.cpp`, PC guard). The unit declares the scene's bases
    without their virtual functions; GCC 2.9 gives the empty bases a word anyway and `m_pActor` lies at 4, a
    modern compiler gives them none and it lay at 0, on the vtable pointer. Only the European link builds this
    source (the others have the legacy copy with plain offsets), and `layout_audit.py --region eu` names
    exactly this class; it had only been run for Japan and the US.
  * **The camera path's last frame** (`slot_F53.cpp`, PC guard). `SetCameraMotion` takes a frame's pointer from
    the path's table and follows it; a path that has no such frame gives null, which the PS2 can read. It
    returns there now, the camera where it was (met while the scene overran; kept as the cheaper fault).
  * **Its timing is its own.** The European disc's motions and camera paths have 5/6 of the frames, so the
    opening's code (the `game_cpp` group) is built with `DW2_PAL` in a European link, as it is on the PS2, and
    `RunOpening` (PC guard) makes every fifth step wait a second vertical blank: 50 steps a second on the PC's
    60 blanks (the catch-up counts in fifths of a blank, a European step being six). 3,042 steps in 61.0 s,
    the music playing to the end. Everything else of a European release stays on the US timing, as before.
  * Checked: the European disc from the title through the opening to the title again (20 pictures), music
    level through all of it; France and Germany the same run (3,042 steps in 61.0 s each); Japan and the US
    as before (3,602 steps, 60.2 s). `layout_audit.py` for Europe, France and Germany: nothing but the option
    structures. `RunOpening` and `Update__8CScene05` match the PS2 in five regions; the US and European links
    verified whole (`verify_all.py`, for `slot_F53`). Not checked: by eye against a PAL PS2.
  * The virtual calls as a whole (`cxx_virtual.py` writes a wrapper for each in every unit that makes one):
    67 functions, four of them declared with another result type in some unit (void where the result is not
    used), none with other arguments.

* *The attract loop ran out of memory, 2026-11-30* (found by leaving it running: the first thing the survey
  asked of the port). After the second opening the demo's battle could not allocate 323,584 bytes and the game
  stopped with a crash, three and a half minutes after the title first appeared. The opening left 1.58 MB
  allocated each time it played (6,423 blocks): 811 KB of model data, 635 KB of `CLightModelObj` envelopes, the
  cloth's connections and stresses. Its objects are deleted through pointers to their base classes, which on the
  PC runs the base's destructor only (the `virtual` is taken out by `cxx_virtual.py`; noted as open on
  2026-11-29), and `CClothRoot`'s and two `CPtrArray2` destructors are not in the build (stubs). The objects
  go, what they owned stays. Now the heap marks every block allocated while the opening runs
  (`port/src/ps2mem.c`, `dw2_heap_span`) and gives back what is left of them when `RunOpening` returns: on the
  PS2 it returns with everything freed, so the rest is exactly that debt. `DW2_HEAPSPAN=1` lists it by who
  asked. Checked: nine minutes of the attract loop, three openings and the demos between them (before: a crash
  at 3:30). Open: the destructors themselves (a `delete` that goes through the vtable). (Done the same day,
  and the heap's giving back taken out again: "The opening frees what it allocates" above.)

* *Vibration, 2026-11-30.* Found on the way through the port's services: `scePadInfoAct` said the pad has no
  actuators, so the game's own vibration (013_padfunc, the VIBRATION option) never did anything. The pad is a
  DualShock 2 now, with its small motor (on or off) and its large one (0 to 255), and `scePadSetActDirect` goes
  to the host (`rumble`, host interface 10): XInput controllers, a DUALSHOCK 4 or DualSense by USB (their output
  reports with only the motors marked; by Bluetooth the reports need a checksum and are not sent), SDL's rumble
  on Linux. The motors stop when the window is left or the program ends. **Not checked with a controller**: none
  is connected to this PC.

* *The attract opening, 2026-11-29* (Daniel: can we restore the attract opening?). It plays: from the title's wait,
  the loading screen, the caption and all ten scenes with their music, the grey-out at the end, back to the
  title and on to the demo; START during it opens the title's mode menu. USA and Japan. `port/src/opening_stub.c`
  is gone. The opening is a C++ engine of its own (all of `src/game_cpp`: scenes, models, motions, cloth, effects)
  that had never run on the PC, and nine separate things stood in its way:
  * **The object model** (`tools/pc_port/cxx_virtual.py`, new; `docs/pc_port/cxx_abi.md`). Instead of rewriting the
    sources that say `virtual` by hand (option A there), each such unit is rewritten after preprocessing: the
    vtable pointer becomes a member where GCC 2.9 has it, a virtual call becomes an inline call through the
    `_vt$` table's entry, constructors and destructors store the table. The sources are untouched; the layout
    audit (`layout_audit.py`, now with this rewrite) finds no size difference in any class.
  * **Destructors.** GCC 2.9's take a second argument (bit 0: free the object). Calls from modern code passed
    nothing: `CTexture`'s member destructor freed half of the texture it was part of and the heap's free list
    became a ring. `pc_link.py` now routes such calls through shims that pass 0 and wraps the destructors the
    modern compiler owns. `operator new` is pinned to `__builtin_new` (it had been paired with placement new).
  * **Statics that are one object on the PS2** (`tools/pc_port/pc_statics.py`, new). `static int bUseTexture[58]`
    in one unit and `extern int bUseTexture[]` in another are the same storage there; on the PC the opening's
    loader marked one copy and read the other, and loaded nothing. The link evidence says which statics these
    are; they become declarations bound to the shared object. This also covers `gItemBuf` and four more of the
    main game (049_item kept five private copies of the item table).
  * **Start-up functions.** The PS2 runs thirteen before `main`. A unit a modern compiler compiled runs its own,
    but eight of them are the function itself, written out by hand (`_GLOBAL_$I$g_sprite` ...), and nothing
    called them: the loading sprite kept an empty GIF tag, and the GS read the rest of every frame as garbage.
    `pc_link.py` calls them in the PS2's order. One object (`s_flagDefs`) lost its constant fields to the data
    unit's zeros; they are stored at start-up on the PC (PC guard).
  * **The interrupt chain** (`port/src/platform.c`). `AddIntcHandler(.., 0)` puts a handler in front and a
    handler that returns -1 ends the chain; the opening's does both, which rests the main game's per-frame
    drawing while it runs. Every handler used to be called.
  * **Floats handed to VU0 macros** (`tools/pc_port/ee_macros_pc.py`). A float in a general-register operand is
    its bit pattern on the PS2; the PC translation converted the value (0.3 became 0). The cloth simulation
    divided by zero from the first collision on and flew apart.
  * **Tick delivery on Windows** (`port/host_windows/signals.c`). The opening waits for the vertical blank in a
    loop of game code, so the tick is delivered by redirecting the thread, thousands of times. A redirect now
    and then does not take (the thread was entering a float trap), and the fault handler's counter crossed with
    the timer's writes: no further tick, a frozen picture. The fault handler has its own counter, the timer
    reads the flags only once the thread has really stopped, and a redirect that did not take is given again.
  * **The picture.** The scenes are built on the frame buffer as a texture and on destination alpha, which the
    GPU path does not do right yet (fragments on black). While the opening runs the software GS draws, at the
    PS2's resolution, each field shown alone with interpolated lines; the window and its scaling stay the
    Vulkan host's, and the native versions of the battle's VU1 programs are off meanwhile (the opening's own
    programs sit at their addresses). `sceGsExecStoreImage` reads GS memory (the grey-out fetches the last
    picture so).
  * **European discs.** Their opening is made for 50 steps a second (motions and camera paths with 5/6 of the
    frames); on the US timing the fifth scene read past the end of its camera path. It is left out there
    (`RunOpening`, PC guard: "could not start", the demo follows), as before.
  * Checked: USA from the title to the demo after it, 16:9 window, default settings (25 pictures over 240 s);
    START at 45 s; Japan to its end; Europe goes to the demo; a battle and the logo and intro movies after all
    of it; the Linux program in the build VM to the third scene. `RunOpening`, `main` and the `s_flagDefs` unit
    match the PS2 in five regions. Not checked: by eye against a PS2, sound against picture over the whole
    length, the France and Germany images beyond their build, a second opening in one run (memory given back),
    a real Steam Deck.
  * Open: the opening at the internal resolution and in widescreen (the GPU path's frame-buffer textures and
    destination alpha); European discs (their 50-step data on the 60-tick build); `delete` through a base
    pointer runs the static type's destructor (cxx_virtual.py, DELETE), and a template's destructor ignores
    the free flag. (All four done on 2026-11-30, their entries above.)

* *Crash logs, 2026-11-29* (Daniel: whenever the game crashes it should leave a crash log in its folder).
  `crash log <date> <time>.txt` beside the program, on Windows and Linux: what happened, `dw2.ini`, and that run's
  `dw2.log`, which by then holds where it happened (registers, the game's code addresses on the stack with their
  names, the callers' arguments). Written for a fault in game code (the game's own report), a fault outside it
  (the host's last-chance filter), `abort`, and a fatal renderer error once the game runs; a start-up problem
  (no disc image, no Vulkan) is not a crash and writes none. Windows shows a box naming the file
  (`DW2_NOCRASHBOX=1`: none). Tried with `DW2_CRASHTEST=N` (a fault at vertical blank N) and `DW2_CRASHTEST=N,jump`
  (a jump to nowhere) on Windows and in the build VM. `DW2_HEAPCHECK=1` is new beside it: every allocator call
  walks the heap and reports the first damaged header or a free of what is no block, with who allocated the
  block before it.

* *Reverb, 2026-11-29* (Daniel: is reverb supposed to be in but not?). Yes. The sound code's own note said the
  SPU mixed its voices dry; that was a misreading of the MMIX words (0xf00 is the voices dry *and* through the
  effect unit). What the PS2 does, read from the game's list and from the disc's driver, synthesizer and SPU
  library (KESSOUND, MODHSYN, LIBSD):
  * `InitSnd` sets core 0's effect unit to mode 3, "studio B", and core 1's to off. The synthesizer enables the
    unit and sets its return volume to 0xfff of 0x8000 (an eighth); the 20000 the game also passes is the mode's
    depth, which that replaces.
  * A sample is sent to the unit when its SPU attribute (`Smpl` + 41) says so: all but six samples of a US disc.
    It is heard through it when its voice is one of core 0's: the synthesizer takes a voice from the core with
    more free ones, core 0 when equal, and core 1 has two fewer to give (the music's), so the first three sounds
    at a time have the room on them and further ones alternate. The music has none.
  * `port/src/audio.c` now does the same: a voice gets its core at note on by that rule, core 0's voices feed
    the unit, and the unit is the SPU2's (one channel a sample in turn, the 39-tap filter down and up, the
    preset's 32 words; they are the documented PlayStation preset and equal the disc's LIBSD table).
  * Measured (`DW2_REVERB=only` plays the unit's output alone, `DW2_REVERB=off` none): in the mode menu each
    of three cursor sounds is followed by a tail that falls to nothing in about 0.7 s, peak 6 % of full scale;
    nothing between sounds, nothing that grows. Not checked: by ear against a PS2, a battle's level with many
    voices.

* *The window maximised with VSYNC on, 2026-11-29* (Daniel: a box "vulkan: made failed (-2)" on clicking the
  window's maximise button). `vkCreateSwapchainKHR` returned VK_ERROR_OUT_OF_DEVICE_MEMORY for every swapchain
  after the first whenever VSYNC was on (NVIDIA RTX 4080 SUPER, this 32-bit program, Windows 11): at any size,
  in any present mode, with or without the old swapchain, on a new surface for the window, from either thread;
  3.6 of 16 GB of the card and 1.1 GB of address space in use. With VSYNC off it never happened. What decides it
  is the window's *first* swapchain: when that one waits for the refresh (FIFO), all later ones are refused;
  when it does not (mailbox), later ones are accepted, FIFO ones too, and FIFO after FIFO. Why the driver does
  this is not known.
  * So a swapchain that waits for the refresh is never made with nothing to take over from
    (`port/host_windows/vk.c swapchain_make`): one that does not wait is made first and the waiting one in its
    place at the next picture. A refused swapchain no longer ends the program either: the old one is dropped,
    it is asked for once more, and failing that nothing is shown until a later picture's attempt succeeds (as
    when the window is minimised).
  * Seen: with VSYNC on, maximise, restore, minimise and back, several times round, a new swapchain each time
    (1920x1440, 3840x1949); borderless and exclusive full screen with VSYNC on; the same rounds with VSYNC off.
    Not checked: other GPUs and drivers.

* *The attract sequence, 2026-11-29* (Daniel: the demo did "not act as usual", as if the test input were still
  applied). No test input was: two things of the port made it look so.
  * **The title opened on its mode menu by itself.** After the title's wait the game runs the opening
    (`StartOpening`) and takes every result but 0 as the player's START, opening the title on the mode menu
    (`TITLE_Main`: `state = skip != 0`). The opening is not in the PC build; its stand-in reports -1, "could not
    start", so the three cubes came up with no button pressed, and the demo only after that menu's own wait.
    `main()` (PC guard, the three releases' forms) now takes -1 as "nothing was shown" and goes on to what follows
    the opening, the demo: title, PUSH START, demo, as on the PS2 less the opening itself.
  * **The demo was always the same battle, played the same way.** The game seeds `rand()` from EE timer 1's count
    (`0x10000800`; `set_main_callback` starts timers 0 and 1 at the bus clock / 256): for the demo's stage and
    officer (`get_can_use_demo`) and for the officers' behaviour in every battle (`init_comalgo`, `load_comalgo`).
    The port's EE registers are plain memory, the count stayed 0, the seed was 0 every time: Zhang Fei at Hu Lao
    Gate in every run, and every battle of the game from the same numbers. The port's clock thread now keeps both
    counts running with real time (`port/src/platform.c dw2_timers_update`; `DW2_FIXED_SEED=1` holds them at 0 for
    runs that must repeat). The drive's clock (`sceCdReadClock`, the seed before the opening) is the real time
    too, where it was all zeros.
  * Seen: three runs with no input, pictures every eight seconds: PUSH START, then the demo with no menu
    between, and three different demos (Zhao Yun and Zhang Fei at Ying Chuan, Xu Zhu at Hu Lao Gate). The unit
    of `main` matches in the five regions. Not checked: the demo against the PS2's by eye, the cycle beyond the
    first demo (the title's movie after it, the logos again).

Open: the software renderer's picture is
one field of 224 lines woven with the last, without the GS's dither (the game turns DTHE on in battle); in the
Vulkan renderer the title's screen copies still read the target back for GS memory (18 readbacks a frame there),
and nothing draws at 120 between ticks whose runs have no names (effects from the frame's own packets step at 60).
Headless test input: `DW2_PAD="900:start,..."`
(vertical blank: button; a script by blank count drifts with loading times; from the title, `start`, `down`,
`cross` opens OPTIONS and `start`, `cross` MUSOU MODE), and `DW2_STICKS="tick:rx,ry,lx,ly;..."` for the analog
sticks (0 to 255 each, 128 the middle; `port/src/services.c`). Diagnostics: `DW2_TRACE=cd,snd`, `DW2_PROFILE`,
`DW2_BACKTRACE_AT`, `DW2_PEEK`, `DW2_WATCHDOG` (`DW2_X87`, `DW2_VU0TEST` and `DW2_VU0CHECK` went with the VU0
interpreter, native plan Step 7.2; `DW2_TRACE`'s `dma` and `vu`, `DW2_GSLOG`, `DW2_VU1DUMP` and `DW2_NANSTEP` with the
graphics hardware and the instruction stepper, Step 6).

### Phase 6. Sound and movies

Section 8. Exit test: music, effects, voices and all movies play in the right places with no
drift over a 30-minute battle.

### Phase 7. PC features

Sections 7, 9 and 10: resolution and widescreen, high refresh rates by interpolation, the
options menu, the cheat system, key rebinding, save import.

Exit test: every entry of the Gameplay Options and Cheats menus works from the in-game menu, both
language settings and all five frame rate settings work, and
a battle at 16:9, 1440p, 144 Hz looks and plays right.

### Phase 8. Clean-up for the long term

64-bit build if phase 3 started 32-bit (section 5.1), a native mesh path in the renderer
(section 6.3), and the module seams for Musou Mix (section 12).

Rough effort (*guess*, in the same "sessions" used for the data estimate): phase 0 one, phase 1
six to ten, phase 2 three to five, phase 3 three to five, phase 4 one or two, phase 5 eight to
fifteen, phase 6 four to eight, phase 7 four to six, phase 8 open-ended. The renderer and the
sound driver carry the most risk.

## 5. Portability problems and how to handle each

### 5.1 32-bit pointers

The game assumes 4-byte pointers: in struct layouts, in files with embedded pointers, in
pointer-sized integer casts, and in packet words that hold addresses.

**Recommendation: build 32-bit x86 first, 64-bit later.** A 32-bit Windows build keeps every
struct layout and every file format valid, so phases 3 to 7 need no data-layout work. Vulkan,
SDL and the movie decoder all exist for 32-bit Windows. The 64-bit conversion is then a bounded
clean-up (phase 8) done on a game that already runs, using the `static_assert` list to find every
layout that changed.

64-bit is required before Musou Mix, because later game modules come from 64-bit platforms and
must share one process. The 64-bit conversion converts stored pointers in file-backed structs to
32-bit offsets behind accessor macros that are the plain pointer on PS2.

### 5.2 Integer and float behaviour

* `long` is 64-bit on EE: typedef it (phase 2).
* The EE float unit is not IEEE: no NaN, infinity or denormals; overflow clamps; divide by zero
  gives the largest value. Most code never notices. Where it matters (normalising a zero vector,
  dividing by a zero distance) the PC build gets NaN and the game does not. Add PC-only guarded
  helpers at the places sanitizer or play-testing finds, and set flush-to-zero/denormals-are-zero
  at start-up.
* Float-to-int conversion and `min`/`max` on EE clamp; x86 returns 0x80000000 on overflow. Wrap
  conversions in the VU0 layer; watch for it in gameplay code.

### 5.3 Undefined behaviour the old compiler tolerated

Uninitialised locals, reads one past an array, signed overflow, and type-punning are all
"working" in the matched source because the bytes say so. The flags in phase 2 remove most of the
danger. For the rest, sanitizer runs in phase 3 find them; fix with PC-only initialisers.

### 5.4 VU0 (COP2) code in game source

Game code uses VU0 macro instructions inline. Provide `port/vu0/vu0.h` with a register file
(`vf[32]` as four floats, `vi[16]`, `ACC`, `Q`, `I`) and one inline C function per instruction
form in the phase 0 census, honouring the destination mask (`.xyzw` subsets). The existing
macros in the source that emit COP2 get a PC branch that calls these. `libvu0`'s 35 functions
(`sceVu0MulMatrix` and friends) are re-written in plain C in the same directory.

Test each instruction form and each `sceVu0*` function against the emulator with random inputs.

### 5.5 Randomness

Keep `rand`/`srand` bit-identical to the PS2 library (re-use the matched C from the newlib
unit). Identical random numbers make comparison testing possible and keep AI behaviour the same.

### 5.6 Scratchpad and fixed addresses

The scratchpad (0x70000000) becomes a static 16 KB buffer; a macro maps the address. Timer and GS
privileged registers become variables in `port/platform`, fed by the frame loop.

## 6. Renderer (Vulkan)

### 6.1 Choice of boundary

Two ways to get pictures:

* **A. Interpret the packets.** Let the game build its DMA/VIF/GIF packets exactly as on PS2 and
  write a small interpreter in `port/gfx` that walks the chain, runs a C++ re-implementation of
  whichever VU1 microprogram the packet calls, and turns the resulting GS primitives and register
  writes into Vulkan draws.
* **B. Replace the draw routines.** Rewrite each game routine that builds packets so it calls a
  mesh-level renderer instead.

**Recommendation: A first, then move selected paths to B.** A is guaranteed to show exactly what
the game draws with no knowledge of each draw routine, so the first picture arrives early and
every later mismatch is a bug in one small, testable interpreter. B is needed only where A
cannot give a PC-quality result (section 6.3).

### 6.2 Stage A design

1. **Packet walker.** DMA tags (`cnt`, `next`, `ref`, `call`, `ret`, `end`), VIF codes (`UNPACK`
   with all formats and masks, `STCYCL`, `MSCAL`, `MSCNT`, `FLUSH`, `DIRECT`, `MPG`, `ITOP`,
   `BASE`, `OFFSET`), GIF tags (`PACKED`, `REGLIST`, `IMAGE`). The `libdma`/`libgifpk`/`libvifpk`
   sources in the tree document every form the game uses.
2. **VU1 programs as C++.** One function per microprogram from phase 0 step 4, reading the same
   VU memory layout the packets fill. On `MPG` upload, hash the microcode and select the matching
   C++ function; an unknown hash is a hard error. (The microcode is identical in all regions, so
   one set covers everything.)
3. **GS state to Vulkan.** Map the GS registers the game sets: `PRIM`, `RGBAQ`, `ST`/`UV`,
   `XYZ2/3`, `XYZF`, `TEX0/1/2`, `CLAMP`, `ALPHA` (blend equations, including the ones that need
   dual-source or a destination-alpha workaround), `TEST` (alpha test, destination alpha test,
   depth test), `FOGCOL`, `SCISSOR`, `FRAME`, `ZBUF`, `FBA`, `PABE`. Pipelines are created on
   demand from a hashed state key and cached.
4. **Textures.** Decode PSMCT32/24/16, PSMT8/4 with CLUT (and CSM1 swizzle) at upload time into
   RGBA8 Vulkan images, keyed by address and format. Track writes into GS memory so render-to-
   texture effects (the feedback blur used by the stage intro, shadows) read the right image.
5. **Depth.** GS depth is 24-bit or 32-bit integer with "greater-equal" tests. Use a reversed
   float depth buffer and keep the game's ordering.
6. **Frame.** Field rendering and half-pixel offsets are dropped: always render full progressive
   frames (this is the "No Interlacing" cheat by construction).

### 6.3 Stage B: where to go native

* **Internal resolution and aspect.** Scale GS coordinates at the XYZ stage (the 2048,2048
  offset and 4-bit fraction are known), so any resolution works under stage A. Widescreen
  changes the projection in `SetView` and the clip tests (`stage_clip_and_draw`, `bInViewVolume*`,
  `CheckDispUnit`), exactly where the widescreen cheat patches.
* **2D layout.** HUD and menus are placed in 640x448 space. In widescreen, anchor HUD groups to
  screen edges and keep full-screen backgrounds stretched or pillar-boxed (option).
* **Models.** For interpolation (section 7) and for Musou Mix the renderer needs unit transforms
  and skeleton poses as data, not as packets. Add a mesh path for stage geometry and unit models
  that takes vertex/index buffers plus matrices, with the VU1 lighting re-written as a GLSL
  vertex shader. Keep stage A for everything else.

### 6.4 Libraries

SDL3 (window, input, audio device), Vulkan through `volk`, Vulkan Memory Allocator, shaders in
GLSL compiled to SPIR-V at build time, Dear ImGui for the developer overlay and the first version
of the options and cheat menus. All are permissively licensed.

## 7. Frame rate

Facts: NTSC logic runs one tick per 1/60 s (item lifetime is 1,200 ticks for 20 s). Europe runs
50 ticks per second and Koei converted 89 constants by hand (x5/6 timers, x1.2 speeds), some
rounded by hand. Those 89 sites are a map of where time constants live, but they are only the
ones Koei chose to convert, so they are not a complete list.

**Recommendation: keep a fixed 60 Hz simulation and interpolate the picture.**

1. The PC build always uses the NTSC constants (`DW2_REGION` JP or US), never the PAL ones.
2. The frame loop accumulates real time and runs zero, one or more 60 Hz ticks per displayed
   frame (cap at 4 to avoid a spiral after a stall).
3. For display rates above 60, the renderer keeps the previous and current tick's camera, unit
   root transforms and bone matrices, particle positions and 2D sprite positions, and draws a
   blend between them. Camera cuts, teleports and newly spawned objects set a "snap" flag so they
   do not smear. This needs the mesh path of section 6.3 for models; packets from stage A can be
   interpolated only for the camera, which is already a large improvement.
4. The menu offers the five required choices. The simulation is 60 ticks per second in all of
   them, so the game plays the same at every setting:

   | Setting | What is displayed |
   |---|---|
   | Locked 30 | every second tick (logic still 60, so speed and inputs are unchanged) |
   | Locked 60 | every tick, no interpolation: identical to the PS2 game |
   | Locked 120, 240 | interpolated frames between ticks, paced by a frame limiter |
   | Unlocked | interpolated frames as fast as the machine draws them; v-sync is a separate switch |

   Until the mesh path exists, 120/240/unlocked interpolate the camera only; units still move in
   60 Hz steps. That limit is removed in section 6.3's stage B.

A true variable time step is **not recommended**: cloth (`ClothObj`, `EulerClothObj` use fixed
step integration), hit detection per tick, AI timers and the random number sequence all assume one
tick, and a fixed tick keeps replays, comparison tests and any future netplay possible. If a
native 120 Hz simulation is ever wanted, the route is to generalise `DW2_FRAMES`/`PAL_SCALE` into
run-time scale factors and audit every per-tick constant, with the PAL build as a worked example.

## 8. Sound and movies

**Sound.** On PS2 the EE-side libraries (`kessound`, `koeiads`, `045_msnd`) send commands by
SIF RPC to driver modules running on the IOP, which program the SPU2. The IOP modules are on the
disc and are not part of the decomp.

1. Phase 0 identifies the modules, the RPC numbers and the command layouts (the EE side is fully
   matched, so the commands are known).
2. Re-implement at the RPC boundary: `port/audio` receives the same command buffers and acts on
   them. This keeps all game sound code unchanged.
3. Mixer: 48 kHz, 48 voices, VAG ADPCM decode, SPU2 ADSR envelopes, pitch, per-voice volume and
   pan, and reverb (start without reverb, add it after everything else is right).
4. Streams (music, voice): decode the disc's ADPCM/PCM stream format from the VFS on a worker
   thread with the same looping points.
5. If music is sequenced on the IOP rather than streamed, the sequencer must be understood from
   the driver module (read as assembly, non-matching). Phase 0 answers this; it is the main
   unknown in the sound work.

**Movies.** The game's MPEG path (`mpeg`, `libipu`, `playmov`, `videodec`, `audiodec`, `mpc`)
is replaced whole. `port/movie` demuxes the `.PSS` stream, decodes MPEG-2 video with a library
(FFmpeg's libavcodec, LGPL, or libmpeg2) into a texture and plays the audio track through
`port/audio`. `057_movie`'s control flow (start, skip, end callback) stays.

## 9. Input and saves

* **Pad.** SDL gamepad mapped to the DualShock 2 layout the game reads, including analog sticks,
  rumble, and pressure-sensitive buttons reported as full pressure. Keyboard and mouse get a
  default map. Rebinding lives in the port's own settings, below `get_pad_data`.
* **Saves.** `libmc` calls become file operations in `%APPDATA%\dw2port\saves\<region>\`. The
  save payload format stays byte-identical, so an importer for PS2 save exports (`.psu`, `.max`,
  PCSX2 `.ps2` cards) is a small tool. `050_memcard`'s screens stay, with waits shortened.
* **Settings.** One `dw2port.toml` holds video, audio, language, input, gameplay options and
  cheats. Every setting in it is also reachable from the in-game menus.

### 9.1 Text language and audio language

Two separate settings, each listing only the languages whose region files are in the game files
folder. English is the default for both. Expected sources (confirm in phase 0): text in Japanese
(JP), English (US or EU), French (FR), German (DE); voices in Japanese (JP) and English (US/EU),
and whatever the FR and DE discs carry.

* **Audio language** is the simpler one: voices and voiced movies are disc files, so the VFS
  serves them from the chosen region's mount. Phase 0 must check that voice file layout and
  timing tables agree between regions; where they differ the table comes from the audio region.
* **Text language** is harder, because the regions differ in code as well as in strings: the
  text, message and font units (`044_kanji`, `046_situmes`, `047_option`, `060_briefing`,
  `053_ending`, `050_memcard`, `051`, `068` hold most region differences) are guarded with
  `#if DW2_REGION`. Plan:
  1. Game logic is built once, from the US source.
  2. The region-dependent text units are built once per language with a symbol suffix
     (`_jp`, `_us`, `_fr`, `_de`), and the port calls them through a small table indexed by the
     text language. Phase 0 lists exactly which units differ; the port's cost grows with that
     list, so it is measured before this design is fixed.
  3. String tables, fonts and glyph data are read at run time from the chosen region's
     executable and disc files in the game files folder, at offsets known from the decomp.
     The port's own binary carries no game text.
  4. Changing text language takes effect from the title screen (a reload), not mid-battle.
* The data-section work (phase 1) is therefore needed for every region whose text is offered,
  at least for the text units. JP and US come first; FR and DE follow.

## 10. Options, modifiers and cheats

The cheat inventory already names the function for nearly every effect. Each becomes a field in
one `PortConfig` struct and a conditional at the named site.

**How to write them without moving PS2 bytes.** Three macros, defined in a port header:

* `PC_TUNE(original, field)`: the original constant on PS2, `g_cfg.field` on PC. Example: item
  lifetime in `AppearUnitItem` and `BobjCont` becomes `PC_TUNE(1200, item_life_ticks)`.
* `PC_ORIG_UNLESS(field, expr)`: plain `expr` on PS2; on PC, `expr` unless `g_cfg.field` is set.
  This covers the many cheats that replace a load with a constant or skip one statement.
* Anything larger is a PC-only block under `#if DW2_PLATFORM == DW2_PLATFORM_PC`, which the PS2
  compiler never sees.

Every such edit is proved exact for all five regions before it merges, like any header change.

**Done as one menu, 2026-11-30:** OPTION > MODIFICATIONS (Daniel: one "Modifications" option of the main option menu; see the entry "The Modifications, 2026-11-30" in section 4). What follows is the earlier plan.

**Two in-game menus (Daniel, 2026-11-27).** Both sit in the game's own Options screen and in
the pause menu, as new pages beside the original ones.

* **Gameplay Options**: changes to how the game plays (aggressive enemies, no musou pause).
  In the table below this is the "Options" rows that affect play plus all "Modifiers" rows.
* **Cheats**: things that remove the challenge or unlock content (unlimited health, unlock all
  characters).
* Pure presentation settings (widescreen, resolution, frame rate, draw distance, HUD, camera,
  languages) go on a **Display** page and a **Language** page of the same Options screen, not
  in either menu above.

**Making the menus look original.** No overlay UI in the shipped game (Dear ImGui is for
development only).

1. Build the pages with the option screen's own code in `047_option`: the same window frames,
   cursor, highlight, fonts, scroll arrows and sounds, drawn through the same sprite and text
   calls. A page is a table of rows (label, kind: on/off, list, number; pointer to the
   `PortConfig` field), so adding an entry is one table line.
2. Long lists (226 non-playable characters, 39 bodyguard models) use the game's list scrolling
   as in the existing name lists; phase 0 picks the closest existing screen to copy.
3. Labels are drawn with the game's own font. English labels work with the US font as is.
   Japanese, French and German labels are limited to the glyphs each region's font has; phase 0
   lists the available glyphs, and any label that cannot be written falls back to English.
4. Options that are unsafe together are greyed out with the game's disabled-row colour, using
   the exclusions below.
5. Risk warnings from the cheat authors ("only if the unit exists in the stage") appear in the
   help line at the bottom of the screen, where the original shows option help.

The working tiers used in the table (Options / Modifiers / Cheats) map onto these menus as said
above. While any cheat is active, unlock progress and records are not saved (confirmed; replaced 2026-11-30:
the Modifications menu saves as usual, whatever is on).

**Classified now (clear cases).** Numbers are the `#` in the inventory.

| Tier | Effects |
|---|---|
| Options | Widescreen/FOV (8, 9; one aspect + one FOV setting), draw distance (4), max units drawn (5), no distance-based model removal (6), no black bars in events (7), higher camera angle (10), stage intro blur fix (11), no HUD (12), health-bar style (13), Name/Life always on (14), L1 camera centre while fighting (17), skip logos and events (22), no idle demo timer (23), hit sparks for CPU (25), no item glow (27), officers on minimap (28), allied health bars (33), disable meet/defeat events (31), restore He Jin meet event (32), "Defeated" message and CPU-only messages (60, 61), anti-air bug fix (46), skip movies (378). No Interlacing (3) is always on by design |
| Modifiers | Aggressive AI v2 (36), higher AI level (37), AI full musou (38), scaling override (39), scaling as if Musou cleared (40), Very Hard (41), AI attacks instead of walking (44), officers get more KOs (45), better archers (47), AI full strings (53), the old "more offensive / defensive / frenzy / super challenge" set (364, 370, 379-381, 473), enemy troops use musou on any difficulty (393), bodyguards get horses (389) |
| Cheats | Infinite health and infinite musou (all 64 per-stage codes become two switches, player and optionally allies), musou any time (371), musou stays full (450), infinite arrows (429), enemies don't attack (384), idiot AI (397), deactivate troops (377), forced health drops (382, 383, 385, 386, 390-392, 394), alter button attacks (369), image and fighting-style swaps (372, 375), all special troop events (366), moon jump (466), "game thinks you're an AI" (395) |
| Dropped | Master code (467), unconverted "Infinite Health" (432), weather 6 and 7 (author marks unusable), duplicates |

Mutual exclusions from the inventory carry over: CPU juggle vs player juggle; Aggressive AI v2
contains 37, 39, 53, 47 and 46.

**Decided by Daniel, 2026-11-27 15:09Z.** The bracketed tier of each item below is confirmed
([option] and [modifier] both mean the Gameplay Options menu, [cheat] the Cheats menu), and an
active cheat blocks saving of records and unlocks. These were the unclear cases.

1. Disable turnlock (15) [modifier]
2. Disable musou pause (16) [option]
3. Ride through inaccessible areas on horse (18) [cheat]
4. Pick up items while mounted (19) [option]
5. Infinite time limit (20) [modifier]
6. No knockdown damage, prevents KO steal (21) [option]
7. Items last 60 seconds (24) [option]
8. CPU juggle / player juggle for everyone (29, 30) [modifier]
9. No item use after standing up (35) and rebalanced CPU inventory (34) [modifier]
10. Army advance (48), officers and guards do not retreat (42, 49) [modifier]
11. Reveal hidden units from the start (50) [modifier]
12. Gates never stop / everyone resurrects from gates (51, 52) [modifier]
13. Disable guard breaking (43) [modifier]
14. The "CPU features" group for the player: AI walk (54), CPU guards (55, 367), bodyguard
    formation (56), walk through gates (57), some CPU features (58), player can be knocked down
    (59), CPU stats (62) [56 and 59 modifiers, the rest cheats]
15. Play as non-playable characters (226 choices), bodyguard customiser (model 39, motion 24),
    weather changer (6 usable) [an "Extras" menu treated as modifiers, with the save warning
    removed by never writing the override into the save]
16. Character select and stage select unlocks (373, 396, 470) [cheats]

## 11. Testing the port against the original

The PS2 build is exact, so an emulator running the original disc is the reference.

1. **Unit comparisons.** For pure functions (VU0 instruction forms, `sceVu0*`, the four game
   assembly functions, VU1 programs, texture decode), run random inputs through both and compare
   results bit for bit.
2. **Replay comparison.** Record pad input per tick from a fixed start (same save, same stage,
   same seed). Run it in the PC build and in the emulator and compare a per-tick digest of unit
   positions, HP, the random seed and the KO count, read from the emulator through its memory
   interface. Float differences will make long runs drift; use windows of a few hundred ticks.
3. **Screenshot comparison.** At 640x448 with enhancements off, compare frames against emulator
   software-renderer output with a tolerance.
4. **Soak.** Unattended battles with scripted input under sanitizers.
5. The five-region proof keeps running on every shared-source change.

## 12. Musou Mix: what the DW2 port must do now

The requirement "each character keeps the look and feel of its source game" decides the
architecture: a visiting character is not converted into the host game's systems. It runs **its
own game's code** for movement, attacks, animation, cloth and effects, and is drawn with **its
own game's materials**, inside a world the host game provides.

### 12.1 Shape

* **Mix host** (shared, built once): process, window, Vulkan device and frame graph, audio
  device and mixer, input, VFS with one mount per game, settings, saves, the options/modifier/
  cheat framework. Everything in `port/` except the PS2 service re-implementations.
* **Game module** (one per game, built from that game's decomp): its simulation tick, its unit
  and character code, its asset loaders, its material shaders. DW2 is the first module.
* **Two roles a module can play.** *Stage provider*: geometry, collision, lights, fog, weather,
  enemy population, objectives, camera rules. *Character provider*: one playable or AI character
  given a world to stand in.

### 12.2 The seam between a character and its world

A character's code asks its world a small set of questions and tells it a small set of things:

* asks: ground height and walls at a position, targets in range, pad or AI command, light and
  fog environment, time step
* tells: pose and draw items, effect draw items, sound events, attack volumes with damage
  descriptors, its own hurt volumes, camera hints
* receives: hit results (damage, reaction class, launch vector), status changes, KO

In DW2 the code on the character side of this seam is mostly `010_motion`, `026_unitalgo`,
`028_attack`, `029_effect`, `033_locus`, `034_horse`, `055_weapon`; the world side is
`019_stage2`/`020_stage`, `036_collisionf`, `016_comalgo`, `027_grpalgo`, `004_view`,
`025_dispunit`. **Action for the DW2 port:** during phases 3 to 7, do not add PC code that
reaches across this line directly, and write down each cross-line call found (phase 0 can list
them from the link map). Do not refactor yet; just keep the line visible.

### 12.3 Translation tables between games

* **Space.** A unit-length factor per game (DW2 world units to metres) and axis convention.
* **Time.** Each module keeps its own fixed tick (DW2 60 Hz). The host steps each module by
  accumulator and interpolates for display (section 7 is therefore a Mix requirement too).
* **Damage and health.** A per-game mapping from native attack power and HP to a common scale
  and back, so a DW2 character's hits mean something to a HW:DE enemy.
* **Hit reactions.** A common list (flinch, stagger, launch, knockdown, guard break, grab) with
  each game mapping its own reactions in and out.
* **Light.** The host stage publishes a light/fog/shadow block. Each game's materials consume it:
  DW2's lighting (the VU1 programs re-written as shaders, section 6.3) takes the host's
  directional lights and ambient; later games' translated shaders take the same block.

### 12.4 Technical requirements this places on the DW2 port

1. **64-bit** before any second module (section 5.1).
2. **Symbol isolation.** Each game module is its own DLL (`dw2.dll`), so two games' globals and
   function names cannot collide and each keeps its singletons.
3. **A renderer API that is not PS2-shaped.** By phase 8 the host accepts mesh + material + pose
   draw items; the GS packet interpreter becomes a DW2-private back end for 2D and effects.
4. **Host-owned services.** Window, audio device, input and files are never opened by a module.
5. **Per-module registration** of options, modifiers and cheats with the host menu.

### 12.5 Later games and prior-art tools

Later Koei Tecmo games share engine formats (G1M models, G1T textures, G1A/G2A animations,
archive containers), so tooling written for one helps the next. The three tools named for this
project are format references and offline inspectors (roles as understood today; confirm each
when that work starts):

* **fdata_dump**: unpacks the large archive containers of recent titles.
* **Cethleann**: a library and tool set for the engine's formats (models, textures, audio,
  archives).
* **Project-G1M**: a model/animation importer for G1M-family files.

Use them to inspect assets and to check our understanding; at run time each module should load
assets with its own game's loaders from its decomp wherever those exist, because that is what
keeps "look and feel". Titles whose only decomp target is a stripped PC executable (OP PW3,
WO4U) are a much harder matching problem and need their own plan; nothing in the DW2 port
depends on them.

### 12.6 Roster and character select

Whether guest characters join the existing character select or get a new screen is undecided,
so the port must allow both. What makes that safe:

1. **A roster list instead of fixed numbers.** Today a character is one byte (0x00-0x1b
   playable, up to 0xfd for everyone; the selection is saved at offset 16016). The port adds a
   host-side roster: each entry has a source game, that game's own character number, a display
   name, a portrait and a provider. DW2's 28 characters are the first entries. `054_charsel`
   reads its grid from the roster on PC and from the original table on PS2.
2. **Both menu choices are the same data.** "Add to the existing screen" means the DW2 grid
   shows extra roster pages; "new menu" means a separate screen lists the same roster filtered
   by game. Nothing below the menu changes.
3. **Guests never enter DW2's own numbering or saves.** A guest is identified by (game,
   number) in a separate Mix save file. DW2's save keeps only real DW2 values, so removing a
   guest game can never corrupt a save, and a DW2 save stays valid on a PS2.
4. **One spawn path.** `set_player_num` and the unit set-up it feeds get a single PC hook where
   "which character" is resolved through the roster. It is the same hook the "play as
   non-playable character" option uses, so that option is the first test of the mechanism.
5. **Missing games are harmless.** Roster entries whose game files are not in the game files
   folder are hidden.

With only DW2 installed all of this is invisible; it costs one indirection in character select
and spawn.

Legal position for the whole project: no game code output or assets are distributed; every user
supplies their own copy of each game.

## 13. Open decisions

Recommended answers are stated; under the standing approval they are taken unless Daniel says
otherwise. Items marked **ask** have no clear recommendation or need an explicit yes.

| # | Decision | Recommendation |
|---|---|---|
| 1 | Base region for the PC build | Game logic from US (English default, and the cheat table addresses are US); text units built per language and audio served per region (section 9.1); never the PAL timing |
| 1a | Guest characters in the existing character select or a new menu | Daniel, undecided; the roster in section 12.6 supports both |
| 2 | 32-bit first or 64-bit from the start | 32-bit first, 64-bit in phase 8 |
| 3 | Renderer boundary | Packet interpreter first, native mesh path later |
| 4 | Frame-rate method | Fixed 60 Hz tick with interpolation |
| 5 | PC compiler | clang (clang-cl), CMake, SDL3, volk, VMA, Dear ImGui |
| 6 | Data decomp before the port | Yes, JP and US `.data`/`.rodata`/`.sdata`; debug sections stay copied |
| 7 | Where port code lives | `port/` in this repository |
| 8 | Cheat tiers for the 16 items in section 10 | Decided 2026-11-27: as bracketed |
| 9 | Approvals in section 1 (toolchain install and builds, disc extraction, emulator reference) | **ask**, each when its phase starts |
| 10 | Whether cheats block saving records | Decided 2026-11-27: yes |

## 14. First three work items

1. Phase 0 inventories (reading only; needs the disc-extraction approval for step 1).
2. Phase 1 data sections for JP, then US.
3. Phase 2 portability headers, proved exact, ending in a clean syntax-only PC compile (the first
   step that needs the toolchain approval).
