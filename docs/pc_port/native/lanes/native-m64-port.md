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
- 2026-12-03, commit 1 (the switch, the link's checks, port/src for 64-bit, the digest across widths): see the Log.
  `pc_link.py --m64` builds the 64-bit program (2040 of 2042 US units compile; the two of 146_EulerClothObj are
  fixed on branch native-m64-types, not yet in main) and links it with `--keep-going`; build.sh takes it from the
  link folder. Stage 2b stops the 64-bit link on 165 calls (54 a pointer passed as an int or the reverse, 95 a C
  library size passed as `unsigned int`, 16 compiler-made calls: see the Log for the list); the program then stops
  at tick 40 in TITLE_Init's call of CRYSTAL_Init, one of those 54.
- 2026-12-03, commit 2 (tests of commit 1 as committed): the compiler-made calls no longer listed (149 calls: 54
  `pointer`, 95 `widen`); the calls into port/src: 2 (koeiPlayMovie's callbacks from slot_E133/E83). The 64-bit
  Windows program links (`PC_WIN_FLAGS=--keep-going sh port/host_windows/build.sh`: PE32+, image base 0x140000000,
  high-entropy ASLR, the same DLLs as the 32-bit one); it cannot run on the guest (no wine64). 32-bit Linux and
  Windows Free Mode equal to main's baseline (numbers in the commit).
- 2026-12-03, **handed back.** Main moved during the final tests (native-m64-data and native-m64-types merged):
  merged (e63700e8), the final tests run again on the merged tree (Progress entry: all passed); then main's
  fe2941d2 (docs and final_audit.py only, nothing the tests build) merged too. After the merge every US unit
  compiles for x86-64 (2042 of 2042). (A second copy of this lane's agent, started by main's message for about five
  minutes, wrote a first version of this entry; it is kept, corrected.) **Left:**
  the game side's list below (the 64-bit lanes: 54 `pointer` calls, 96 `widen` C-library sizes, msPlayMovie's
  callbacks, SPrimData and the model header views); then
  run the 64-bit program again (`--m64` without `--keep-going` once stage 2b is empty) with the wide digest against
  a 32-bit run, the soak and the opening, and the 64-bit Windows program under wine64 (main: the guest's packages,
  Daniel's word). **For main:** regenerate pointers64.md after merging the three 64-bit lanes (the port rows are done
  here, port.md "The 64-bit rows").

## How to build and run the 64-bit program (guest)

    python3 tools/pc_port/pc_link.py --m64 [--keep-going] --out $OUT/pc64-us --evidence /tmp/regions/link-us --region us --jobs 6
    sh port/host_linux/build.sh $OUT/lin64 $OUT/pc64-us us          # (reads $OUT/pc64-us/width.txt)
    # the digest across widths: a 32-bit run of the same tree with DW2_ALLOCLOG, then the map and the 64-bit run
    LIN=$OUT/lin AB=$OUT/ab PAD=$PWD/tools/pc_port/pads/us_free.txt sh tools/pc_port/tick_ab.sh free32 330 "DW2_ALLOCLOG=$OUT/alloc32.bin"
    python3 tools/pc_port/digest_map.py --link32 $OUT/pc-us --exe32 $OUT/lin/dw2-us --link64 $OUT/pc64-us --exe64 $OUT/lin64/dw2-us --out $OUT/wide.map
    LIN=$OUT/lin64 AB=$OUT/ab PAD=$PWD/tools/pc_port/pads/us_free.txt sh tools/pc_port/tick_ab.sh free64 330 \
        "DW2_NOHOST=1 DW2_GAMEFILES=$HOME/gamefiles/us/disc.bin DW2_WIDEMAP=$OUT/wide.map DW2_ALLOCMAP=$OUT/alloc32.bin"
    python3 tools/pc_port/digest_compare.py $OUT/ab/free32/digest.txt $OUT/ab/free64/digest.txt

The guest has no 64-bit SDL2 or Vulkan driver: the 64-bit program runs without its host (DW2_NOHOST: no window, no
sound, no frames; the digest is written). A crash: `ulimit -c unlimited`, then a core file and
`python3 tools/pc_port/core_where.py core.PID ./dw2-us` (registers and the frame chain by addr2line; the guest has
no gdb).

## Log

- 2026-12-03, commit 1. **The switch** (goal 1): `pc_link.py --m64` (`march()`, `pic()`, `target_flags()` on
  every compile and link of the script, the default linker script of `gcc -m64`, the x86-64 libraries, operator
  new's x86-64 names, `width.txt` for the hosts), `port/host_linux/build.sh` and `port/host_windows/build.sh` /
  `pc_win.py` (x86_64-w64-mingw32) read the width from the link folder. The 32-bit build is the same: obj_compare.py
  (new: two pc_link folders' objects with their debug information stripped) finds 2065 of 2070 objects identical,
  the five that differ being heap.o, platform.o, render.o, native_stage.o (meant: below) and InitOpening (its
  anonymous namespace's tag hashes the checkout's path); US Free Mode lockstep against
  `~/dw2-baselines/main/bc6c9a2b9/us_free`: digest equal on all 11,789 ticks, 30 of 30 frames identical (run with
  DW2_ALLOCLOG on, which is part of what it proves).
- **The checks** (goal 2): abi_shims.py `compare(d, c, abi)` with 'sysv64' and 'win64' (see its module text),
  `LIBC64` (the C library's size_t functions); pc_link stage 2b stops the 64-bit link on a System V
  disagreement, writes the Microsoft x64 ones to abi_report_win64.json (pc_win.py refuses them), and stage 3
  checks the game's calls into port/src (abi_report_port.json). pc_model.py unchanged (Decided below).
- **port/src** (goal 3): every "port" and "port, main" row of pointers64.md for port/src (the four of native_dev.c
  and the diagnostics' casts included); port/src compiles for x86-64 with no pointer/integer warning
  (`-Wpointer-to-int-cast -Wint-to-pointer-cast`), and the Windows host (host_main.c, posix.c) for x86_64 and i686
  with no warning (`haddr`, the CONTEXT registers by `CTX_IP/SP/FP`).
- **The digest across widths** (goal 4): `digest64.c`, `digest_map.py`, heap.c `DW2_ALLOCLOG`. The 64-bit run of US
  Free Mode (DW2_NOHOST, the map and the 32-bit run's allocation log) wrote 40 ticks, all equal to the 32-bit
  run's, then crashed (below).
- **The 64-bit program** (goal 5): links (`--keep-going`); runs 40 ticks and faults in CRYSTAL_Init called by
  TITLE_Init with a pointer TITLE_Init passes and CRYSTAL_Init declares `int` (stage 2b's 'pointer' list).
- Decided (agent): the 64-bit program is position-independent (`-fpie` on every compile of pc_link, the host's
  and the generated sources'; `-pie` without `-z notext`). The 32-bit program keeps `-fno-pie` and text
  relocations. Reason: x86-64's absolute 32-bit relocations (R_X86_64_32S) cannot be relocated above 4 GB, and the
  program must stay relocatable with address randomisation (Step 9.6).
- Decided (agent): pc_model.py's rewrite is the same for both widths (`long` -> `long long`, 4-byte C++ bool, the
  aligned typedefs); "the EE data model for file-backed structures only" (BUILD_PLAN 5.1 item 3) is what the 64-bit
  lanes' DW2_FILE_PTR offsets do. Reason: m64_views.py measured the views' agreement with exactly this rewrite;
  `long` is 64-bit on Linux anyway and the rewrite is what keeps it 64-bit on Windows (LLP64); a different model
  for -m64 would move the layouts the lanes made agree. `-malign-double` stays on the command line (no effect on
  x86-64).
- Decided (agent): `--keep-going` links a 64-bit program in spite of stage 2b's list (and of units that do not
  compile, which a 64-bit link otherwise refuses: their functions would be stubs), with "NOT RUNNABLE" in the log:
  to find what else the program needs. Without it the link stops, as the 32-bit one does.
- Decided (agent): x86-64's rules in stage 2b match arguments by where they lie (register file and number, stack
  slot), so int and float arguments that interleave differently are no fault on System V (they are on Microsoft
  x64 and i386); a callee reading 8 bytes where the caller wrote 4 is `widen` (the upper half is undefined on
  x86-64, where the EE held it sign-extended), a pointer against a narrower integer `pointer`; float returns read
  as integers or not read are no fault any more (SSE registers).
- Decided (agent): port/src's definitions that the game calls with a size (malloc, dw2_big_alloc, ...) keep
  `unsigned int` (they read the low 32 bits, whatever width the caller's declaration has); port/src's own calls
  into the C library pass `__SIZE_TYPE__` (identical on i386).
- Decided (agent): the 64-bit heap arena is twice the release's PS2 heap (objects with pointers are larger, a
  block header is 32 bytes: two 8-byte links, the sizes, the allocation number and the size asked for);
  heap_check still compares with the PS2's size.
- Decided (agent): names by whole address: RC_OBJECT carries the high half of a 64-bit address in its fourth word;
  render_gpu.c names blocks by `rname` (dw2_uptr) and hashes both halves; RC_REF puts the address and its word
  in a quadword of their own after the command (64-bit only). The 32-bit commands are as they were.
- Decided (agent): the digest across widths reproduces the 32-bit program's digest itself rather than adding a mode
  to both programs: the 64-bit program converts its four objects to the 32-bit layout (digest_map.py: the unit group
  from the DWARF of unit_algo_one.c's UnitGroup, whose views agree; maindata, group_info and gPlayerData alike
  when their sizes are) and hashes each pointer as the 32-bit program's canonical word (data and code by symbol
  name; the heap by allocation number, from a 32-bit run's DW2_ALLOCLOG; offsets inside a block or symbol the
  same when the sizes are, else in proportion when exact, else marked 0xdead....). Reason: a 64-bit run then
  compares with any 32-bit run of the same pad script, main's baselines included (the log run's own digest
  equals the baseline's).
- Decided (agent): the 64-bit program runs headless on the guest (DW2_NOHOST: digest, no frames). The guest has
  no 64-bit SDL2, Vulkan driver or Wine (only `libvulkan1:amd64`); installing packages on the shared guest is
  Daniel's call. **For main:** frames of the 64-bit program need `libsdl2-2.0-0:amd64` and
  `mesa-vulkan-drivers:amd64` on the guest, the 64-bit Windows program `wine64`.
- Decided (agent): the 64-bit program installs its crash report from constructor 102 (a fault in a start-up
  function is reported); the 32-bit program's order of start-up and of its float mode is unchanged.
- Decided (agent): pointers64.md is not regenerated on this branch (memory_report.py rewrites five shared reports
  that lanes native-m64-data and native-m64-types regenerate on their own merges; port.md's "The 64-bit rows" says
  which port rows are done). Main regenerates it after merging the three lanes.
- Decided (agent): the other releases' Free Mode is checked against main's standing5 records of bc6c9a2b9 where they
  exist when the run reaches them (main was still recording fr and de); DE, which had none yet, against a build of
  the branch point (bc6c9a2b9, main's guest copy `~/wt/mainbase` copied) run the same way.
- Final tests (2026-12-03): see NATIVE_PLAN's Progress entry (US Free Mode, soak, opening; standing5 us/jp/eu/fr
  PASS; DE against the branch point: digest equal on 9,118 ticks, 30 of 30 frames). The opening's frames 2700 and
  2800 (scene 06's blur) differ between two runs of one build, the branch point's included (for main).

## For the 64-bit lanes (game units the 64-bit program needs; from `pc_link.py --m64`, US, main bc6c9a2b)

Correct the declaration (or the definition) under the PC guard, as Step 10.3 did for i386; the 64-bit link lists
them in `abi_report.json` (stage 2b) and `abi_report_port.json` (calls into port/src).

- **A pointer passed where the callee takes an int, or the reverse (54 calls, `pointer`):** the caller's
  declaration (unit: callee) legacy A/slot_A184, A82, A90: init_env_packet; A/slot_A59, B/slot_B_initcommon01,
  sdk E434_fragmentradius, 029_effect/set_effect_rambu.c, 046_situmes/start_event.c, 058_mobcon/SetFallenMobj.c,
  062_evefctt/g_SetEffectPaperSoldier.c: get_height2; B/fobjdata_address: init_object_packet; B/slot_B_display:
  init_hex_poli; B/slot_B_drawvu1: particle_matrix_send, send_myself_vu1; B/slot_B_fonthead: KPutsInitSub;
  B/slot_B_heightfobj: SearchPolyBlock; B/slot_B_openfobj: OpenFobjectData; B/slot_B_unititem_v2: SetItem;
  C/slot_C04, 047_option/Optionsec_read.c: OCommandMsgOnOff; C/slot_C06, C57, C83: set_situation_minimap;
  C/slot_C100, C104, 016_comalgo/set_unit_kind.c: RideHorse; C/slot_C120, 007_gmain/GameLoop.c,
  054_charsel/charsel_main_loop.c: set_List_control; C/slot_C201: init_LensFlare_Hex; D/slot_D12:
  _SetEffectFirePillarSheet; D/slot_D14: KPutsLoop; D/slot_D18: sec_read (returns a pointer, declared int);
  D/slot_D208: search_target_point; D/slot_D30, 053_ending/EnidingEnd.c, EnidingInit.c: KPutsHdSet; E/slot_E06:
  CClothData::Create; E/slot_E185, E/slot_E423, 054_charsel/charsel_main_loop.c, 068_stgclear/StageClear.c:
  g_kPutsLoop (takes an int that is a pointer); 016_comalgo/get_target_unit.c: search_around_ud_target;
  018_stagechk/get_height2.c: GetHeightFobj; 022_object/SetVibration.c, 047_option/OptionSpecialCommand2.c:
  SetActuator; 034_horse/run_frame_horse.c: set_interpolate_motion; 036_collisionf/CollisionDetectUnitLine.c:
  DetectULineBlock; 047_option/OptionScreenAdjustLoop.c: OptionScreenAdjustCommonPut; 049_item/GetItem.c:
  SetItemResult; 059_evefunc/g_EventShootArrowTarget.c: SetArrow; 059_evefunc/g_InitEventData.c:
  init_splash_ship_table; 079_crystal/CRYSTAL_Init.c: GSPRM_InitSprtPacket; 081_title/TITLE_Init.c: CRYSTAL_Init
  (the first the 64-bit program meets: it faults at tick 40).
- **A size passed to the C library as `unsigned int` (96 calls, `widen`: memset 61, memcpy 32, memmove 2, qsort
  1):** the units' own declarations of those functions (`__SIZE_TYPE__` for the size, the same type on i386); the
  units are listed in `abi_report.json` (75 game_c/game_cpp units, 30 legacy, 5 SDK-assisted).
- **The movie player's callbacks (port/src movie.c takes them as pointers now):** 057_movie/msPlayMovie.c and its
  legacy copies E/slot_E133, E/slot_E83 declare `koeiPlayMovie(int, void *, int, int, int, int, int, int)` and pass
  msAbortCallback/msFrameCallback as ints: `int (*)(void)` and `void (*)(int)` (and `play_movie`'s a, b).
- **Units that do not compile for x86-64:** none since main e63700e8 (146_EulerClothObj's ctor and Tick came with
  native-m64-types' second run).
- **Views the port reads (port/src) that follow the game's 64-bit layouts:** CModelData::SPrimData (include/
  177_ModelObj.h: a file record of 16 bytes whose `packet` word Create relocates in place; on x86-64 the record is 24
  bytes and the file's 16: it needs DW2_FILE_PTR as the other model headers have; port/src native_stage.c
  dw2_scene_load reads it as the game's struct, so it follows); the model header and weapon views of
  native_model.c (`nheader`/`nref`, the weapon's `{tex[2], unused, count, refs}`) have the layout of
  draw_model_vu1.c's MdlPacketHeader/MdlPacketReference in both widths (the pointer at 16, resp. 8; 24 bytes on
  x86-64): if native-m64-data keeps those words as offsets from the model block (DW2_FILE_PTR), the port's two
  readers (native_model.c `model_shape`, `native_mark`, `weapon_mark`; native_dev.c) change with them.
