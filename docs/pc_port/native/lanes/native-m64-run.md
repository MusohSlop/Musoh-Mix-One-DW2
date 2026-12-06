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
- 2026-12-03, commit 1: `pc_link.py --m64` links **without `--keep-going`**: stage 2b is empty on System V and
  Microsoft x64 (149 -> 0 calls; abi_report_port.json empty), every US unit compiles. The 64-bit US program runs
  Free Mode headless (DW2_NOHOST, the wide map) to tick 1593 (was 40) with every tick's wide digest equal to the
  32-bit run's, then faults in the character select (set_draw_model: the display model's views disagree on
  x86-64). Next: the display model (native-m64-types' "Left": canonical layout, m64_split over its ~34 views, the
  raw `+0x3b0`/`+0x1270`/`+0x2140` offsets), then run again; see the Log for the tools and how to run.
- 2026-12-03, commit 2: canonical x86-64 layouts for the display model, the battle unit with its frame and
  GsCoord, the horse, the event robot and the character select; the raw-offset (m2c) units remapped. The 64-bit
  US program runs Free Mode headless through the character select and the briefing into the battle load (tick
  5038), the wide digest equal to the 32-bit run's to tick 2555 (the briefing; from there group_info's DW2_REL32
  words, which the map did not know: the digest's map learns them next). It faults in OpenULineFile (the field
  objects' heaps: records carved at their PS2 sizes from a file-sized block, fieldObj's 32-byte cells). Next: the
  field objects (fieldObj cells, the fobj/line/uline/gobj/cobj heaps and their records' views), then run again.
- 2026-12-04, commit 3: the field objects, the horse as a frame, the pads, the event manager, the weapon loci, the
  cobj and line collision records, the arrows, the digest's DW2_REL32 words and arena-range numbers. The 64-bit
  US program runs Free Mode headless to the end of the script (41150 ticks, no crash) with the wide digest equal
  to the 32-bit headless run's (ab/ref32, 35132 ticks) through tick 8675. At 8676 only the rand word differs
  (a rand() call more or less in 64-bit; not yet found). Next: the rand difference at 8676 (rt.sh: the rand
  trace with the calling functions), then on through Free Mode; then the soak and the opening (the C++ units
  with raw offsets, slot_A02-A05, A15, A23, ...), the other releases, wine64.
- 2026-12-04, commit 4: **Free Mode headless is digest-equal**: the 64-bit US program's wide digest equals the 32-bit
  headless run's on all 35132 ticks of the reference (run 41125 ticks, no crash). Fixed: set_conv_goal's view of a
  vu1 particle (the charge converge restarted every frame: 256 rand() calls more), the weather sheet's views (the
  snow never started), and the 64-bit digest's pointers into blocks the game has freed. The soak (us_soak.txt, 700
  s): 41234 ticks, no crash, equal to tick 6456. The opening (PAD=/dev/null): crashes at tick 978 in InitScene
  (slot_E29's view of a GCC 2.9 vtable: 16-byte entries on x86-64); 88 C units view the opening's C++ objects by
  32-bit offsets (cxxc list in the Log). Next: the soak at 6457, the opening's C views.

- 2026-12-04, commit 5 (the opening's C++ objects): the 64-bit US opening (PAD=/dev/null) runs 11787 ticks (was
  978) with the wide digest equal to the 32-bit headless run's through tick 9760, then faults in
  Update__9CHumanObj (Scene01 again: an attached object's table pointer is null). The C views of the opening's
  C++ objects (GCC 2.9 vtables, the scenes, the actors, the models, the effects, the cloth, the horse) take the
  x86-64 offsets of the C++ model (cxx_virtual.py); new tools/pc_port/m64_dwarf.py checks the views against each
  other from the objects' DWARF. Free Mode stays digest-equal (PASS); the soak is equal to tick 6733 (was 6456).
  Next: the opening at 9761 (the units' frame motion pointers 0x180 apart: a stale pointer mapped through a later
  allocation, or a block whose content moved: the two allocation logs agree record for record), the crash at
  11787, the soak at 6734.
- 2026-12-04, commit 6 (the digest across widths, the attached object): the opening runs to its end (22058 ticks,
  no crash; was 11787) equal to tick 16698; the soak equal to tick 21236 (was 6733); Free Mode equal on all 41125
  ticks. The crash was CHumanObj's attached-object word (4 bytes zeroed of an 8-byte pointer). The rest were the
  digest's: a stale pointer mapped through a later block, records of the field heaps at offsets not in proportion,
  padding bytes and a freed unit block that each program filled with its own earlier data. Digest runs across
  widths now set DW2_DIGESTHEAP=1 in both programs (heap.c). Next: the opening at 16699, the soak at 21237.
- 2026-12-04, first run handed back (main d2a4c8278 merged in at e656973f2): the 64-bit US program, headless,
  against the 32-bit one with DW2_DIGESTHEAP=1 in both: Free Mode equal on all 41125 ticks (PASS); the soak 41234
  ticks, no crash, equal to tick 21236; the opening 22057 ticks, no crash, equal to tick 16698. The 32-bit program
  is main's (lockstep A/B PASS). Left: the soak from tick 21237 and the opening from tick 16699 (not looked at yet);
  carve hooks for the gobj, fobj, line and unit-line heaps when a digest word points there; the hosted runs
  (shot_compare); goal 2 (jp, eu, fr, de Free Mode in 64-bit); goal 3 (the 64-bit Windows program under wine64).
- 2026-12-04, second run, commit 7 (the robot position, the bow lock, raw offsets): the opening is equal through
  tick 19487 (was 16698; run 22053 ticks, no crash): slot_E225 (the linked SetEvSandSmoke0) tested the event
  robot's view volume at 480, not 496 (the unit at 0x20, its frame at +0x50, the pivot at frame+0x180), so the
  64-bit program skipped _SetEvSandSmoke0Sub's rand() calls. BowPlayer's lock (gPlayerData+0x1c, an int to
  action.c and init_player) is a heap-arena offset plus one on x86-64 (dw2_fileptr.h DW2_HEAP_AT/WORD/HEAP32;
  the digest's seg kind `h`). Raw 32-bit frame offsets mapped in slot_C (RenewItemResult: the input word),
  slot_A122 (disp_shadows), slot_A113 (set_minimap), slot_A17 (IMES_MoveInfo); platform.c's DW2_UNITLOG takes
  named offsets per width. The soak is still equal only to tick 21236. 32-bit US: 2071 of 2071 objects identical to
  main's. verify5: the 8 wave units match in all five releases; the 5 legacy units match in jp/us, and in eu/fr/de
  all but slot_E225 (which fails there at the parent commit too: a jp/us-only unit).
- 2026-12-04, second run, commit 8: **the soak and the opening are digest-equal to their ends** (US, headless,
  DW2_DIGESTHEAP=1 in both): the soak 41231 ticks, all 41227 common ticks equal (PASS); the opening 22056 ticks,
  all 22037 equal (PASS); Free Mode 41127 ticks, all 41121 equal (PASS). The soak's 21237 was the SDK-assisted
  shift_move_90_same_dir (shift_same_lifetimes.c): its view of the rider's horse read the motion at 0x3c, which is
  0x58 on x86-64, so the 64-bit program took the rand() branch (a PC_SDK_PATCH pair in pc_syntax.py). The opening's
  19488 went with it. 32-bit US: 2071 of 2071 objects identical to main's.
- 2026-12-04, second run, commit 9 (the other releases): **eu, fr and de Free Mode are digest-equal in 64-bit**
  (headless, DW2_DIGESTHEAP=1 in both, each against its own 32-bit run): eu 41156 ticks all equal, fr 41152, de
  41154 (PASS). jp runs 40579 ticks with no crash, equal to tick 20835 (was 9169). The other releases link wave
  or other legacy units where the US takes a legacy unit with a 64-bit view; those views are copied over (see the
  Log; new tools/pc_port/m64_globals.py). Mc2Data keeps its PS2 offsets on x86-64 (the work pointer past the
  object). US 64-bit still equal to the ends: the soak 41227 ticks, the opening 22037, Free Mode 41112 (PASS).
  32-bit objects identical to the branch point's: us 2071/2071, eu/fr/de 2084/2084, jp 2039/2039.
- 2026-12-04, second run, commit 10 (jp, the kanji context): jp 64-bit Free Mode equal to tick 21662 (was 20835; run
  40585 ticks, no crash): 044_kanji.h's JP kc view had an 8-byte sub_table on x86-64 (the event's timing went
  through the kanji context). At 21663 one unit's and its group's movement byte differ (2 in the 32-bit run, 1 in
  the 64-bit: unit_algo_one's `unit->item && (unit->item->flags & 8)`), not yet followed. jp 32-bit objects
  2039/2039 identical.
- 2026-12-04, second run, commit 11 (the 64-bit Windows program, the hosted runs): **the 64-bit Windows US program
  runs under Wine in lockstep with the 64-bit Linux program**: hosted Free Mode, 52788 ticks, no crash, the digest
  equal on all 40672 common ticks (PASS), 30 of 30 frames identical. It hung at start-up (the C runtime's
  argument copies allocate from the port's heap before host_first, and mmap logged through a lock not yet made),
  then numbered its heap blocks two ahead of the Linux programs (those two allocations): the log lock is made on
  first use and host_first renumbers the heap (64-bit Windows only). Hosted US runs of the 64-bit Linux program
  against the 32-bit one: the soak 39295 ticks all equal (PASS), 18 of 30 frames identical; Free Mode 39609
  compared, ticks 13320-14641 differ (headless they do not), 23 of 30 frames; the opening 3592 ticks in 420 s
  (the 32-bit run 20004), all equal, 6 of 30 frames. The frames differ because the 64-bit program does not draw
  the skinned models (native_model.c, native-byname's file; see the Log).
- 2026-12-04, second run, commit 12 (goal 5): new tools/pc_port/m64_check.sh runs the 64-bit checks of one commit in
  one command (both links and Linux programs, the maps, headless and hosted runs in pairs, the Windows program
  under Wine). US "free hfree win": free PASS, win PASS (30/30 frames), hfree FAIL (the models).
- 2026-12-04, second run, commit 13: the 64-bit program draws the skinned models (native_model.c read the Model's
  count and items at their 32-bit places); hosted Free Mode frames still 23 of 30 identical: stage geometry and
  the character select's background differ (native_stage.c, for native-byname), and ticks 13320-14641 (hosted).
- 2026-12-04, second run, hand-back: **the 64-bit Windows programs of eu, fr, de and jp run Free Mode under Wine equal
  to their 32-bit and 64-bit Linux runs** on every tick they reached in 700 s (eu 18545, fr 18539, de 20025, jp 13760),
  run as the headless Linux runs are (region_run.sh's Windows mode, with its 16:10 picture, leaves the headless
  runs at the battle's start). Left: jp from tick 21663 (Linux, the item flag); the 64-bit program's stage geometry
  and character select background (native_stage.c); hosted Free Mode's ticks 13320-14641 and the hosted opening's
  speed; the hosted soak and opening frames again with the models drawn.
- 2026-12-05, third run, commit 14 (the user's crash): the 64-bit program run as a player runs it (no
  DW2_DIGESTHEAP, the heap anywhere) no longer dies in draw_stage_by_link_base_main: slot_A183's view of a type-2
  link's fix object read its packets and count at their 32-bit places (56, 64), where x86-64 keeps the maximum's
  floats and the low half of the blocks pointer; a positive low half (most player runs) made a count of millions.
  heap.c's new DW2_HEAPFILL (64-bit) and m64_check.sh's new "user" test (DW2_HEAPAT high, every block filled with
  0xa5) run the program as a player does.
- 2026-12-05, third run, commit 15 (views): the character select's fog phases (frames 1600-2000 now identical),
  CHumanObj's cloth count, the horse frame's motion kind, the unit's ground flags (jp Free Mode equal to its end,
  41213 ticks), the ending's work area on x86-64 (all its views, 9416/3856 bytes), the minimap's unit markers,
  the item timers (hosted Free Mode's ticks 13320-14641), the opening's texture environments (the hosted opening
  as fast as the 32-bit one: 17637 ticks in 420 s against 13070). New `m64_dwarf.py cross`.
- 2026-12-05, third run, commit 16 (the opening's frames, the hosted checks): the opening's title (slot_F142's view of
  CTexture's register environment), the cloths of the opening's third cut (CScene03::Update's reset flag at 0x10104;
  slot_E36's and slot_F288's views of the cloth parent's active word at 0x154), the hosted soak's minimap (the HUD
  side table's 64-bit sizes, render_gpu.c), the material's layout (dw2_render.h). New sendhash_compare.py; the
  hosted tests of m64_check.sh judge frames by the renderer's commands (Decided, Log); new test `w32`.
- 2026-12-05, third run, commit 17: the stage's vertex-animated objects (vertex_anim_object_clip2's VaInfo read the
  game object's attr at its 32-bit place: the flags on the opening's wall were never drawn) and the box shadows
  (Object_shadow's three views: 0x380-byte boxes, the Shadow at 16, the model position at 0x30). The hosted opening:
  commands equal on all but 6 single ticks of 6022, frames 26/55 identical and the other 29 from equal commands.
- 2026-12-05, third run, commits 18-20: the battle particles' corners (C342_viewing, PC_SDK_PATCH), the landing smoke
  (slot_A155), the item messages (IMES_InfoMan): the US hosted Free Mode and soak with every command equal.
- 2026-12-06, third run resumed after the split (native-m64-rel took jp/eu/fr/de and wine64 for five releases):
  **the full US m64_check of commit 20 passes, 11 of 11** (build, ident 2071/2071, free, soak, open, hfree, hsoak,
  hopen, user, win, w32; the Log has the numbers; the summary in the guest's ~/wt/native-m64-run-keep/m64us.txt).
  **The 64-bit CPU measurement** (cpu_threads.sh, US Free Mode 180 s, hosted, alternated 64 32 64 32): the game's
  threads 92.1 and 107.3 s in 64-bit against 113.3 and 108.6 s in 32-bit; the process 342.9 and 413.2 s against 454.3
  and 428.8 s: no worse. cpu_threads.sh now measures its own run (the process in its folder), not the newest
  `./dw2-us` on the shared guest. Lane done; base-* kept on the guest for native-m64-rel.

## How to run (guest)

    sh tools/pc_port/m64_check.sh [REGIONS] [TESTS]        # the 64-bit checks of this commit in one command
    sh tools/pc_port/guest.sh native-m64-run 'python3 tools/pc_port/pc_link.py --m64 --out $OUT/pc64-us --evidence /tmp/regions/link-us --region us --jobs 6'
    sh port/host_linux/build.sh $OUT/lin64 $OUT/pc64-us us
    # the 32-bit run with DW2_ALLOCLOG (once; the 32-bit objects do not change), the map, the 64-bit run: as
    # native-m64-port's brief, "How to build and run the 64-bit program"
    # both runs of a digest comparison with DW2_DIGESTHEAP=1 (heap.c: zeroed blocks, the freed unit block kept)
    python3 tools/pc_port/m64_audit.py casts --out $OUT/audit      # pointer/integer casts that truncate
    python3 tools/pc_port/m64_extern_sizes.py --region us jp eu fr de > LIST; ... --fix LIST   # globals' room
    python3 tools/pc_port/m64_size_decls.py [--write DIR]          # the C library's size_t declarations

## Log

- 2026-12-03, commit 1 (stage 2b, the frame packets, the globals' room):
  - **`widen` (96 calls)**: new `tools/pc_port/m64_size_decls.py` finds every declaration of a C library function
    that takes a size_t (memset, memcpy, memmove, qsort, strncpy, ...) in the game's units and the headers they
    include, and gives the PC compile `__SIZE_TYPE__` there (PS2 line in the #else; in place inside a PC branch):
    101 declarations in 95 files (the 96 calls of the US report and the other releases' units alike); the five
    SDK-assisted units (A400, C344, E440-E442) through PC_SDK_PATCH pairs.
  - **`pointer` (54 calls)**, each toward what the value is: the frame parity an int (set_List_control,
    draw_vu1_part, OptionScreenAdjustCommonPut, KPutsHdSet's font kind, init_LensFlare_Hex, GetHeightFobj's mode,
    DetectULineBlock's cells, OpenFobjectData's stage), a pointer where a pointer is passed (get_height2's ground,
    RideHorse's horse, init_env_packet's matrix, set_situation_minimap, SetArrow, search_around_ud_target's
    index/history, init_object_packet, CRYSTAL_Init's texture info, sec_read's result, KPutsLoop/g_kPutsLoop's
    text, init_splash_ship_table's table, kept as a pointer in the ship object), pointer-sized integers where the
    PS2 kept a pointer in an int (SetActuator's "duration", SetItem's unit, the items' ItemData and actor words);
    the pillar of slot_D12 is slot_E230's FireCommand (its lifetime the int), not a list object; the movie
    callbacks are pointers (msPlayMovie, slot_E133, slot_E83: koeiPlayMovie's abort_cb/frame_cb).
  - The casts the program met: E430_normaloffset (PC_SDK_PATCH), fobjdata_address and Bri_draw (sums in
    `__UINTPTR_TYPE__`).
  - **The frame packets**: gPacket's views are four pointers (32 bytes a packet on x86-64; the data unit 64 bytes;
    main_callback reads `.base`, slot_A135 steps by 32); gVif1Packet keeps a 32-byte stride on x86-64 (the views
    with pointers: Vif1Packet, the headers' sceVif1Packet and 230_libvifpk.h's, 32 bytes there).
  - **The globals' room**: `m64_extern_sizes.py` now counts a data unit's statics (pc_statics.py makes them the
    game's globals) and `--fix` grows them (and statics with zeros); run on all five releases: 32 data units
    fixed (brbuf, csel_buff, ocp, ecp, the stage-clear buffers, movie callbacks, _sMotEveData, kc's KanjiFont,
    ...); by hand: 043_miyalist's list pointers and ZsortEffectObj (8 bytes, 6400), kc (+0x1400) and tmpno,
    bankData and gInitMotTblData laid out for x86-64, gItemBuf (64 x 0x3f0). Left as they are (32-bit
    mismatches too, not 64-bit: the views are larger in both widths): dir_to_block, icon_sys, bf_stageXY,
    GdEnTexInfo, situation_data, EU main_gulClutData.
  - The items' views agree on x86-64 (ItemData at 0x60, holder 0x68, the shadow at 0x78, 0x3f0 an item: 049_item.h,
    SetItem.c, slot_C166).
  - Tests: 32-bit US objects identical to the branch point's (obj_compare.py: 2072 of 2072, debug stripped);
    verify5 for 376 game units and 69 legacy units: the same as at the parent commit in every release (jp 421/421,
    us 443/443, eu/fr/de 440/443 with set_unit_kind.c and __8CGrayOutii.c failing at the parent too; legacy jp 170,
    us 161 (9 failed claims), eu/fr/de 153 (14), as at the parent); data_check.py for the 28 edited data units in
    five releases: 140 of 140 MATCH, as at the parent; the 64-bit link: stage 2b empty, no `--keep-going`; the
    64-bit US Free Mode run (headless, wide map): 1593 ticks, digest equal to the 32-bit run's on all of them.
- Decided (agent): the `widen` class is fixed by a tool over every game source and header, not only the units of
  the US report (the other releases' units have the same declarations). Reason: one rule, every release.
- Decided (agent): a call that passes a pointer where the definition takes an int (or the reverse) is fixed toward
  what the value is: a definition whose parameter is really a frame number takes an int and its callers keep
  theirs; one whose value is really a pointer takes a pointer; where the PS2 kept a pointer in an int field
  (an item's ItemData and dropping unit, the pad's "duration") the PC keeps a pointer-sized integer
  (`__INTPTR_TYPE__`), so the 32-bit objects stay the same.
- Decided (agent): the frame packets keep a 32-byte stride on x86-64 (gVif1Packet's two packets at +0 and +32;
  the port uses three pointers of a packet): most of its ~60 views are 32-byte arrays; the few typed views with
  pointers are made 32 bytes on x86-64. gPacket's two packets are 32 bytes each on x86-64 (four pointers), its
  two 16-byte views (slot_A135, slot_E142) step by 32 there.
- 2026-12-03, commit 2 (canonical layouts, the m2c units):
  - **The display model** (0x21e0 -> 0x2250 on x86-64): its six pointers at 0x08-0x1c, the two sides 16-aligned
    (0x3b0 -> 0x3d0, the side 0xec0 -> 0xed0 with its range and model pointers at +0xeb0/+0xeb8, the second side at
    0x1270 -> 0x12a0), the faces at 0x2140 -> 0x2180 (a face 0x28, its data a pointer), 0x21c0/0x21c4 8-aligned.
    m64_split over its views (32 files) and by hand (008_mdlview.h MdlSide, InitDispBuffer, set_disp_model's
    faces, SetWeaponLocus, slot_D31, disp_unit's weapon offsets, 055_weapon.h).
  - **GsCoord** 0x90 -> 0xa0 (16-aligned; workm at 0x80, parent 0x90, dirty 0x98), and with it the **battle
    unit's frame** (frame+0x40 the GsCoord, its pointers at 0xc0-0xc8 -> 0xe0-0xf0, 0x1e8 -> 0x230) and the
    **battle unit**, 0x250 -> 0x290 (the group 0x14e0 -> 0x1730): runs A-E of m64_split over the frame, horse,
    unit-record, event-motion, frame-prefix and coordinate views (MotionBone, CuMotion, DrawMotion, IvMotion,
    EffectBone, Part, ...), hand splits where a view names a non-pointer over a pointer (calc_unit_matrix's hwork,
    battle_algo_unit_range1_attack, AppearUnitItem, check_hit, CheckHitBrokenObject, 028_attack.h), the size
    checks (unit_algo_one.c, DW2_GROUP_BYTES), the event robot element 0x290 -> 0x2e0 (dw2_listobj.h).
  - **HorseInfo** (pointers at 0x20-0x34, 0xc0-0xc8, 0x1f0; 0x40 and 0xd0 16-aligned), the **character select**
    (CselModel; csel_buff's 28 models at CSEL_VEC_OFS + 28 * 0x40 on x86-64), Model 0x20 -> 0x30, Motion 0x10 ->
    0x20, ModelData 48, HorseModel, gInitMotTblData laid out for x86-64.
  - **The m2c units** that address by raw offsets (draw_model_vu1, set_effects, BowAiming): a PC macro maps each
    32-bit offset to the canonical 64-bit one (`DW2_DMV1`, `DW2_EFX`, `DW2_BOW`; identity on 32-bit) and
    M2C_FIELD is redefined through it; lines whose base differs get a `__SIZEOF_POINTER__` choice.
  - Allocations by `sizeof` (slot_A177's coordinates, slot_B_fragments_v2); draw_charsel passes the fog phases'
    address itself on x86-64 (the PS2 carried it in an int).
  - **The briefing**: brbuf's three (JP four) event pointers sit between 4-byte words the alphas use; on x86-64
    they are kept beside the buffer (Bri_init's `dw2_bri_event_data`, set_jr_moji reads them there), so the
    buffer's layout stays the PS2's; set_jr_moji's address sum in `__INTPTR_TYPE__`.
  - Tests: 32-bit US objects identical to the branch point's (obj_compare.py: 2072 of 2072); verify5 for the 226
    game units edited or including an edited header and 49 legacy units: jp 231/231, us 236/236, eu/fr/de
    233/236 (PushHorseInfo, horse_action, init_horse fail at the parent too), legacy jp 68 exact (0 failed
    claims), us 67 (1), eu 64 (4), fr/de 63 (5), as at the parent; data_check.py for 025_dispunit/_data.c: MATCH
    in all five releases; the 64-bit US Free Mode run: 5038 ticks, digest equal to tick 2555.
- Decided (agent): the display model, the GsCoord, the battle unit's frame and the battle unit take canonical
  x86-64 layouts (every pointer 8 bytes, the 16-byte vectors 16-aligned), and every view and raw offset is moved
  to them; the battle unit grows to 0x290 and its group to 0x1730. Reason: the frame's GsCoord pointers must be 8
  bytes, and one layout for all views is the only one the ~200 views can agree on.
- Decided (agent): m2c units with raw offsets get a per-unit PC macro mapping each 32-bit offset to the canonical
  one (identity on 32-bit), not a rewrite: the PS2 text stays as it is and the 32-bit objects do not change.
- Decided (agent): brbuf's event pointers live beside the buffer on x86-64 (one global), not inside it: the
  4-byte slots are followed by words other units read at fixed offsets, so widening them would move every later
  offset of ~38 units.
- 2026-12-04, commit 3 (field objects, the horse, collisions, arrows, the digest):
  - **The field objects**: the fobj/line/uline/gobj/cobj heaps carved at their 64-bit record sizes (twice the PS2
    block where the file size bounds them), fieldObj's cells hold 8-byte pointers, Mobj's three cobj pointers,
    LineRef/LineHeader (032_fobcon.h) and the cobj Polygon (040_cobcon.h, stride 0x30) with every view of them:
    CamPolygon carries the same two extra words, LineData and LineSelection (036_collisionf.h) and
    CheckInLineBox (slot_C211) read the line run at its 64-bit offsets, CheckInBox (slot_A285) the cobj box at
    0x60.
  - **The horse is a Frame** (the frame's 0x38 pointer, 0x50 on x86-64): RideMount on the 0xa0 coordinate nodes
    (021_frame.h), the horse's motion at 0x58 (slot_B_reachpos, stop_cavarly, 026_unitalgo.h Mount with the
    heading at 0x64), renew_frame_horse, normal_action, the horse tables sized exactly (034_horse/_data.c).
  - The pads' info 0x58 per port (bInitPad, slot_D462); the event manager's views at MotEveData's 64-bit offsets
    (pc_syntax `_m64_event`, 0x7e8; _SetEvScheduler, playback_camera); revise_motion_final's Unit pad 0x64; the
    fragment record 80 bytes; the display list's entries 16 bytes (displist_refcount's field_88 an
    `__INTPTR_TYPE__`, so the 32-bit object stays the same); the weapon loci (TraceData) at 0x3d0 and 0x12a0
    (slot_B_setdispmodel, slot_B_dispweapon: the weapon slot was overwritten at tick 5414); Arrow and ArrowMove
    16-aligned (0x50 records: CheckArrowHitUnit walked them at 0x48).
  - **The digest**: digest_map's 'r' kind (DW2_REL32 words, group_info laid out as GroupInfo records); the 64-bit
    digest maps every word in the 32-bit arena's range the way dw2_canon_word does in the 32-bit program, numbers
    included (heap.c `dw2_heap_size32`); m64_audit `--all-regions`; new tools/pc_port/m64_roots.py (which
    globals reach a differing word).
  - Tests: 32-bit US objects identical to the branch point's (obj_compare.py: 2072 of 2072); verify5 for the 168
    game units edited or including an edited header: jp 167/167, us 168/168, eu/fr/de 165/168 (PushHorseInfo,
    horse_action, init_horse fail at the parent too); verify5 for the 71 legacy units: jp 131 exact (0 failed
    claims), us 128 (3), eu/fr/de 126 (5), the same as at the parent ae1828c5c; displist_refcount exact in all
    five; data_check.py for 034_horse/_data.c: MATCH (7/7) in all five releases; the 64-bit US Free Mode run:
    41150 ticks, no crash, digest equal to the 32-bit reference (35132 ticks) through tick 8675; at 8676 only
    the rand word differs.
- Decided (agent): the field heaps get twice the PS2 block on x86-64 (records carved at their 64-bit sizes); a
  file-sized block cannot hold the wider records and nothing reads the heap's bytes by offset.
- Decided (agent): fieldObj's cells hold 8-byte pointers and Mobj keeps its three cobj pointers as pointers: the
  canonical layout, as for the battle unit.
- Decided (agent): the headless reference is the 32-bit headless run (ab/ref32), not a hosted one: same script,
  same pads, tick for tick.
- Decided (agent): the digest map gets an 'r' kind for DW2_REL32 words (32-bit offsets on both programs) rather
  than treating them as pointers or as numbers.
- Decided (agent): the 64-bit digest maps every word that falls in the 32-bit arena's range as the 32-bit
  program's dw2_canon_word does (it cannot tell numbers from pointers either); otherwise a float or count that
  happens to lie in 0xa4000000.. differs for no reason.
- Decided (agent): the horse is treated as a Frame (it is one: the same views read it), with the frame's
  canonical layout; RideMount works on the 0xa0 coordinate nodes.
- Decided (agent): the horse tables in 034_horse/_data.c are sized exactly (as the PS2 data) in the PC branch so
  the x86-64 data does not run over; data_check keeps the PS2 bytes.
- Decided (agent): the pad info is 0x58 per port on x86-64 (its two pointers 8 bytes), the event manager's views
  use MotEveData's 64-bit offsets (0x7e8) through PC_SDK_PATCH, the fragment record is 80 bytes and the display
  list's entries 16 bytes, all by the canonical layout.
- Decided (agent): the weapon loci sit 16-aligned at 0x3d0 and 0x12a0 (the display model's canonical layout of
  commit 2); the two InitTraceData calls take a `__SIZEOF_POINTER__` choice.
- Decided (agent): the cobj Polygon has stride 0x30 on x86-64 and CamPolygon, its view, carries the same two
  extra words; the line run's offsets (LineSelection, CheckInLineBox) and the cobj box (CheckInBox) follow.
- Decided (agent): Arrow and ArrowMove are 16-aligned on x86-64 (0x50 records), as SetArrow2's view with its
  16-byte vectors already lays them out.
- Decided (agent): BowPlayer's lock is left for later: its pointer sits in a 4-byte slot that action.c also uses
  as an int (aiming), and Free Mode does not reach it before the current divergence.
- Decided (agent): m64_audit compiles each source in every release (`--all-regions`), so a view used only by one
  release is not missed; m64_roots.py added to name the globals that reach a differing word.
- 2026-12-04, commit 4 (Free Mode equal):
  - set_conv_goal (035_particle): its ConvPart view of a vu1 particle gets the x86-64 offsets (goal 0xb20, state
    0xb54): it wrote the goal over the particle's life and rate, so the charge converge ended at once and was made
    again every frame (rand trace: 256 calls of set_vu1_part_data's rand() at tick 8675 in 64-bit only).
  - The weather sheet (`_psSheetObj`, a sheet-list object): its views in slot_E216 (_ChangeWeather), E174, E192,
    E215, E217, D52, D47, _SetAllSnowObjDir and (PC_SDK_PATCH) E440_snowhelper, E441_rain, E442_heavyorder name
    the list node's pointers and start the data at 0x20, as g_InitStageEffectWeather already did (_ChangeWeather
    read the sheet's state at the PS2 offset and never started the snow: tick 10308).
  - digest64.c: a pointer into a block the game has freed (the units' model pointers after the stage's models go:
    tick 19474) is mapped through the latest allocation seen at that place, as the 32-bit program's
    dw2_canon_word maps any address.
  - Tests: 32-bit US objects identical to the branch point's (obj_compare.py: 2072 of 2072); verify5 for
    set_conv_goal.c and _SetAllSnowObjDir.c: 2/2 in all five releases; for the 7 legacy units: 8 exact functions,
    0 failed claims in all five releases; the 64-bit US Free Mode run: 41125 ticks, digest equal to the 32-bit
    headless run on all 35132 (PASS); the soak 41234 ticks, equal to tick 6456; the opening crashes at tick 978.
- Decided (agent): the weather sheet's views shift by the list node's growth (+0x10 from 0x10 on), its floats at
  0x250-0x258 included (0x260-0x268): the weather sheet has no target pointer there, and g_InitStageEffectWeather
  (native-m64-types) already reads its fog range at 0x264.
- Decided (agent): the digest maps a pointer into a freed block by the latest allocation seen holding that address,
  not as "unknown": the 32-bit digest hashes such a pointer by its address, and the game keeps them (harmless) in
  units of a finished stage.
- Decided (agent): a 32-bit headless run is made once per test (pad script) with DW2_ALLOCLOG for that test's map
  (alloc_soak32.bin, alloc_open32.bin): the allocation order is the test's own.
- 2026-12-04, commit 5 (the opening's C++ objects):
  - **GCC 2.9 vtables** viewed from C (slot_E29's InitScene and the scenes' calls through the table): 16-byte
    entries on x86-64 (the delta word and the function pointer); the scene globals sized from the class sizes
    (`sizeof` of the x86-64 class, 168_SceneManager.h, the scenes' _data.c), CGrayOut's image a pointer
    (154_GrayOut, RunOpening's last word 8 bytes).
  - **The models**: SPrimData 16-byte records whose packet words are self-relative (DW2_REL32_IN, F43/F44/F45,
    177_ModelObj.h, Create__10CModelDatai, F47/F48, ModifyVertex), the envelope's vertex references
    self-relative (InitEnvelope of CModelData and CLightModelObj, F244's inner_lifetime), the texture image
    words as quadword offsets (182_TextureManager), the skeleton nodes 0xa0 (CModelData's skeleton at 16, the
    horse's node view 155_HorseObj.h), the motion frame words self-relative (SetLightMotion, the horse's
    HorseMotionData), the cloth data's words through DW2_REL32_IN (F37/F41, CreateFixedNormalInteraction,
    F179/F173), CVector3N::MulAdd's count after its two pointers (ee_macros_native.h, in place in the PC macro).
  - **The actors and scenes**: every C view of CBaseObj / CBaseModelObj / CLightModelObj / CHumanObj / CHorseObj
    at the C++ model's offsets (CBaseObj 0x70 with its table pointer at 0x60, CBaseModelObj 0x160,
    CLightModelObj 0x190, CHumanObj 0x510: motion2 0x190, the weapons 0x1b0/0x340, horse 0x4d0, cloth 0x4d8,
    count 0x4f8): the scenes' Init/Update views (108-129), D243-D288, D586-D588, E123, A61/A83/A85/A109/A117/
    A124/A158/A168/A271-A275, F53/F59/F70, slot_E30's human, the Scene03/04/08 actor tails (48 bytes to 0x190),
    D250/D258's secondary motion, slot_G02's smoke model, 095_plane's owner and effect; the views marked
    16-aligned where the class is (a `dw2_a0[0]` marker).
  - **The effects and managers**: CEffect3D's index at 0x70 (spark34's view wrote over it), the sprite manager's
    sprites at 0x8010 (D245, Scene06), CPtrArray clears by `sizeof` (F142/F174/F74), the locus owner at 712
    (096_locus), Scene05's six model pointers and Scene03's saved model pointer widened in their data units
    (pModelData 48 bytes, 16-aligned; pModelData.1632/1635 8 bytes), Scene10's actor array stepped by 8.
  - The C views of C++ objects in raw offsets (cxxc list) moved to the views64 offsets; OptionAdviceStandard's
    draw_evrob; native_stage.c's dw2_scene_load (one 64-bit hunk in native-byname's file: SPrimData's packet
    word read as a self-relative offset on x86-64, described in the hand-back).
  - New **tools/pc_port/m64_dwarf.py**: `layout OBJ [NAMES]` prints a struct's size and member offsets as the
    compiler laid them out (objdump --dwarf=info, the units build with -g); `agree DIR [--min N]` lists every
    struct name whose same-named member sits at different offsets in different objects of a link. Over the
    64-bit US objects: 232 reports, mostly per-file names for different things; the real ones (Scene08's
    Actor251, D250/D258, Scene03's Part, Scene04) are fixed.
  - Tests: 32-bit US objects identical to the branch point's (obj_compare.py: 2072 of 2072, debug stripped);
    verify5 for the 51 game units edited or including an edited header: 56/56 functions MATCH in all five
    releases; for the 114 legacy units: jp 377 exact (0 failed claims), us 374 (2), eu/fr/de 355 (19), the same
    as at the parent 31536e93d (verify5 there: jp 377 (0), us 374 (2), eu/fr/de 355 (19)); data_check.py for the 4
    edited data units (112_Scene03, 118_Scene05, 131_StageRender, 135_OpeningManager _data.c): MATCH in all five
    releases (20 of 20); the 64-bit US runs (headless, wide map): Free Mode 18971 ticks in 330 s, digest equal on
    all (PASS); the soak 41234 ticks, no crash, equal to tick 6733; the opening 11787 ticks, equal to tick 9760,
    then a fault in Update__9CHumanObj.
- Decided (agent): a GCC 2.9 vtable viewed from C has 16-byte entries on x86-64 (a delta and a function pointer,
  as the x86-64 compiler lays out the table); the C views index it by `2 * sizeof(void *)`.
- Decided (agent): the scene globals (the scene objects the opening manager keeps in data units) are sized from
  the x86-64 class sizes, not grown by a fixed factor: one rule, the compiler's.
- Decided (agent): the locus owner pointer sits at 712 on x86-64 (the owner's canonical layout); CGrayOut's image
  is a pointer (8 bytes), and RunOpening's last word holds it.
- Decided (agent): texture image words stay 4-byte quadword offsets on x86-64 (the file's layout), read as offsets
  from the texture header, not widened to pointers.
- Decided (agent): the C views of C++ objects in raw 32-bit offsets are moved to the views64 offsets (the C++
  model's), and views of a 16-aligned class carry a zero-size aligned marker so their size and offsets follow.
- Decided (agent): SPrimData stays a 16-byte record on x86-64 with self-relative packet words (DW2_REL32_IN), as the
  file holds it; the motion frame words (the horse's included), the cloth data's words and the envelope's vertex
  references are self-relative words too, so the loaded files keep their PS2 layout.
- Decided (agent): the actor views take the C++ model's offsets (CLightModelObj 0x190, CHumanObj 0x510) and are
  checked with m64_dwarf.py `agree`; a tail that reaches 0x190 is 48 bytes after the 0x160 base.
- Decided (agent): CPtrArray clears use `sizeof` of the array (the PS2 constant was the 32-bit size); the sprite
  manager's sprites sit at 0x8010 (CPtrArray 0x8008, padded to 8).
- Decided (agent): Scene05's pModelData and Scene03's pModelData.1632/1635 are widened in their data units (the
  statics hold pointers); data_check keeps the PS2 bytes.
- Decided (agent): the skeleton node is 0xa0 bytes on x86-64 (its three trailing pointers), in the horse's view as
  in CModelData's.
- Decided (agent): CVector3N::MulAdd reads its count after the two pointers (`2 * sizeof(void *)`), in place in
  ee_macros_native.h's PC macro (the macro has no PS2 text).
- 2026-12-04, commit 6 (the digest across widths, the attached object):
  - **CHumanObj's attached object** (0x4d0 on x86-64, `field3d0` in 158_HumanObj.h and Scene00's copy): a pointer
    on x86-64, so the constructor zeroes all 8 bytes. With an int only the low half was zeroed; in the opening's
    second Scene01 the high half held an earlier block's bytes, and Update__9CHumanObj called through it (tick
    11787).
  - **digest64.c, unchanged words**: a pointer word whose raw value has not changed keeps its canonical word when a
    later block now covers the address, as the 32-bit word does. The opening's units kept frame motion pointers
    into a freed block. At tick 9761 the next scene's arena covered the place, and the "latest allocation" rule
    moved the canonical words by 0x180.
  - **digest64.c, carved records** (new include/dw2_carve.h, `dw2_carve64`): the 64-bit branches of the cobj
    heap's carvers report each record's two sizes: NewCobject 128/96, SetCobjPoly's polygons 0x30/0x20 and vertex
    lists, NewMobjList 0x80/0x60 and NewBobjList 0x20/0x10 in 058_mobcon and slot_D33. A pointer into a carved
    record maps to the 32-bit sizes of the records before it. At soak tick 6734 a unit's ground pointer into the
    cobj heap had been scaled in proportion and was 0xb0a0 off. The gobj, fobj, line and unit-line heaps have no
    hook yet: add one when a digest word points there.
  - **heap.c, DW2_DIGESTHEAP=1** (digest runs across widths, both programs):
    - Every block is given out zeroed. A unit's padding bytes, never written by the game, held each program's
      earlier data in the opening's second demo battle (tick 16261).
    - The unit groups' block is kept after end_comalgo frees it, until the game points unit_group elsewhere. The
      digest hashes unit_group's memory every tick.
    - Without the variable nothing changes. heap.o differs from the branch point's; the lockstep A/B below shows
      the 32-bit program unchanged.
  - Tests:
    - 32-bit US objects: 2071 of 2072 identical to the branch point's (debug stripped); heap.o differs (the
      DW2_DIGESTHEAP code).
    - 32-bit lockstep A/B, the branch point's program against this one without the variable: Free Mode 18967 ticks
      and the opening 22049 ticks, every tick's digest equal (PASS).
    - verify5 for SetupObjects__8CScene00, __9CHumanObj (158), SetCobjPoly, NewBobjList and NewMobjList: 5/5 MATCH
      in jp, us, eu, fr and de. slot_D33 and slot_B_cobject_alloc: 2 exact functions, 0 failed claims in all five.
    - 64-bit US headless with new 32-bit references (DW2_DIGESTHEAP=1 in both):
      - Free Mode 41125 ticks, equal on all (PASS).
      - The soak 41233 ticks, no crash, equal to tick 21236.
      - The opening 22058 ticks, no crash, equal to tick 16698.
- Decided (agent): the 64-bit digest keeps a pointer word's canonical word while its raw value is unchanged and a
  later block covers the address. The 32-bit digest maps an address the same way whatever lies there now, so an
  unchanged word must stay unchanged.
- Decided (agent): records carved from the field heaps report their two sizes through a 64-bit-only hook
  (dw2_carve.h) and are not inferred: a heap mixes record kinds of different growth, and only the carver knows
  which kind it cuts. The cobj heap is done because the units' ground pointer reaches it; the other heaps are left
  until a digest word needs them.
- Decided (agent): digest runs across widths set DW2_DIGESTHEAP=1 in both programs (zeroed blocks; the unit
  groups' block held after its free). The digest reads bytes the game never wrote and memory the game freed, and
  neither can be reproduced across widths. The variable gate keeps the 32-bit program's behaviour unchanged,
  shown by the lockstep A/B, not by object identity: heap.o changes.
- Decided (agent): CHumanObj's `field3d0` (the attached object) is a pointer on x86-64. CHumanObj::Update reads a
  pointer at 0x4d0, and the constructor's `= 0` must clear all of it.
- 2026-12-04, hand-back (merge e656973f2 of main d2a4c8278):
  - Conflicts: InitEnvelope__14CLightModelObj.cpp (this branch's 64-bit vertices, then main's PC packets),
    AddTextureFromDIB.cpp (main's `#if !PC` tag and register words around this branch's 64-bit quadword offset),
    slot_F47/F48 (a 64-bit `ref_prim` taking the self-relative word, main's 32-bit `ref_prim` in the PC branch).
    native_stage.c merged on its own; the 64-bit dw2_scene_load hunk is unchanged.
  - Memory docs regenerated from this tree (cache, layouts64, pointers64, registers, scratchpad). Regenerated at
    main's tree they already differed from main's committed copies (port/ has no casts left: 41 rows, not 150);
    on this branch pointers64 has 15 rows ("now (64-bit)" 26 -> 7) and layouts64 593 types moved, 181 with
    several views (main's tree: 560 and 182).
  - Tests:
    - 32-bit US objects: 2070 of 2071 identical to main's (debug stripped); heap.o differs (DW2_DIGESTHEAP).
    - 32-bit lockstep A/B, main's program against this one without the variable: Free Mode 18963 ticks and the
      opening 22040 ticks, every tick's digest equal (PASS).
    - 64-bit US link: 2042 of 2042 units compiled, 0 failed.
    - 64-bit US headless, new 32-bit references, DW2_DIGESTHEAP=1 in both: Free Mode 41125 ticks equal (PASS);
      the soak 41234 ticks (32-bit 41228), no crash, equal to tick 21236; the opening 22057 ticks (32-bit
      22051), no crash, equal to tick 16698.
    - verify5, every game unit this branch edits or whose header it edits (601 wave units, 272 legacy ids):
      jp 645/645, us 670/670, eu/fr/de 664/670 functions; the six that fail (set_unit_kind, PushHorseInfo,
      horse_action, init_horse, two in __8CGrayOutii) fail the same at main's tree. Legacy: jp 643 exact and 0
      failed claims, us 628/14, eu 600/39, fr and de 599/40, the same numbers at main's tree.
    - data_check, the 33 data units this branch edits: 165/165 MATCH (five releases).
- 2026-12-04, second run:
  - Decided (agent): BowPlayer's lock stays in its 4-byte slot at gPlayerData+0x1c on x86-64, as the target's
    heap-arena offset plus one (dw2_fileptr.h DW2_HEAP_AT / DW2_HEAP_WORD; heap.c exports the arena start on
    64-bit only). action.c (`aiming = 0`) and init_player (`state = 0`) use the same word as an int, so moving the
    pointer elsewhere would split one value in two. PlayerData declares it DW2_HEAP32(void); digest_map.py turns
    such a member into seg kind `h`, which digest64.c maps through the arena like a pointer.
  - Decided (agent): platform.c's DW2_UNITLOG takes named offsets per width (UL_* macros: the display model 0x2250,
    its sides at 0x3d0); on 64-bit it skips the packet dump (no PS2 packet layout to read).
  - Decided (agent): the event robot's view-volume position is 496 on x86-64 in slot_E225 and SetEvSandSmoke0.c
    (504 = 496 + 8 for g_InitEvBlast's EvRobot pad); the wave unit's views copy slot_E225's, the one linked.
  - Decided (agent): raw 32-bit offsets in linked legacy units are fixed per unit in their PC branch (a
    `__SIZEOF_POINTER__ == 8 ? 64 : 32` choice or a small offset map such as slot_A122's DW2_SHF). Leads come from
    a scan of the linked legacy units for `*(T *)(p + N)` outside pointer-size conditionals (kept in the scratch
    tools, not committed: most hits are packet or data buffers whose layout is the same in both widths).
  - Checked, nothing to do: ZsortEffectObj (6400 bytes on x86-64) and _sMotEveData (1028 words) were sized in the
    first run (the data units); CCamera, CLightManager, CSprite, CFixModelObj, CWinDib and the packet buffers in
    A53, A22, G06, F06, F103, A123, A96, C25 and D27 have the same offsets in both widths.
  - The opening's 16699 divergence: only the rand word. A rand trace (services.c rand() with the caller, patched
    in a scratch tree only) showed _SetEvSandSmoke0Sub's random_size calls in the 32-bit program only:
    bInViewVolume was given the robot at +480.
  - The soak's 21237 divergence: only the rand word. The rand trace put an extra rand() in shift_move_90_same_dir
    at tick 21236 in the 64-bit program; a trace of its call sites (scratch tree only) showed both programs calling
    it from move_to_target_org, so the difference was inside: the SDK-assisted body's `Mount` view (the rider's
    horse, a frame) had the motion at 0x3c in both widths. No other SDK-assisted source declares a horse view.
- 2026-12-04, second run, commit 9 (the other releases' units):
  - The other releases link wave units, or other legacy units (slot_B_horse*, slot_B_kc, ...), where the US link
    takes a legacy unit that has a 64-bit PC branch. Their views kept the PS2 offsets on x86-64. Two class tools
    find them:
    - tools/pc_port/m64_globals.py (new) pairs the members of every view of one global (or of what a global
      pointer points to) in the 32-bit and 64-bit objects' DWARF, and reports a view whose shift falls below
      another view's at a lower offset. US: 4 globals disagree (Mc2Data; CSceneManager's arrays and gEventMotion
      are benign: arrays of ints seen as one struct). EU: 5 (adds _sMotEveData, benign likewise).
    - A scratch scan (relviews, not committed) lists the functions a release links from another source than the
      US link, where the US source has a PC branch and the release's has none. Its EU list gave
      Update__9CEffect2D_2.c (slot_A50), SetFlash__9CEffect2D_2.c (slot_A's accessor table),
      __8CGrayOutii.c (slot_E06), InitScene (slot_E29) and Init__8CGrayOut.c (slot_E09). The C++ units it also
      listed (AddFrameBuffEffect*, AddChunkFrameBuffSpr, g_SetActiveBuffForEffect) use the class members and need
      nothing; TDSP_MoveNum and morale_auto_inclease differ from the US by mods only; ExecSplashFallsSmokeRise
      uses 061_eveffect.h's SplashSheet, which has the 64-bit layout.
    - The digest dumps (DW2_DIGESTDUMP=N, both widths, at the first differing tick) found the rest: EU 7971 the
      bow vector (unit+0x230: bow_action.c had no PC view, slot_A198 has one), JP 9170 the jump-attack status
      (check_jump_attack.c's PC view kept the 32-bit pad before the 16-aligned members).
  - Decided (agent): the non-US units take the US legacy units' 64-bit views, copied under the same guard into
    the wave unit (`#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8`), the PS2 text in
    the #else. Verbatim matches were copied by a scratch script; region-specific bodies (SetFlash's EU alpha) keep
    their region conditional inside the PC branch.
  - Decided (agent): Mc2Data (050_memcard.h) keeps every member at its PS2 offset on x86-64, with `work` (the
    only pointer, at 0xac) moved past the object's 0xb0 bytes through an anonymous union. 62 memcard units and
    C294 view it by PS2 offsets; moving one pointer is cheaper than giving all of them a second layout.
  - Decided (agent): KPutsStbSet's second parameter is an int on x86-64 (KWindowMCol.c's JP body and
    slot_B_kc): its callers pass 0 and 11 and KPutsMain uses it as the first glyph cell, not as a pointer. The
    four callers stay as they are.
  - Decided (agent): cd_read's second parameter is declared `void *` in the PC branch of KPutsInit.c and
    KPutsTexPalInit.c (where the size goes, 0 for none: slot_A333), as everywhere else in the port.
  - Decided (agent): the dw2_carve.h hooks for the gobj, fobj, line and unit-line heaps are not added: no digest
    word pointed into those heaps in any run (US soak, opening and Free Mode, jp/eu/fr/de Free Mode all equal).
  - Decided (agent): digest_map.py --win64 makes the 64-bit Windows program's map from its own symbols
    (x86_64-w64-mingw32-nm) with the 64-bit Linux program's sizes; digest64.c's symbol offsets are from the image's
    __executable_start (pc_win.py defines it), so the same code serves both.
  - Tests (commit 9):
    - 32-bit objects identical to the branch point's (debug stripped): us 2071/2071, eu, fr and de 2084/2084, jp
      2039/2039.
    - 64-bit US headless: the soak 41231 ticks, 41227 compared, 0 differ; the opening 22057 ticks, 22037 compared,
      0 differ; Free Mode 41112 ticks, 0 differ (PASS each).
    - 64-bit Free Mode headless, each release against its own 32-bit run: eu 41156 compared, fr 41152, de 41154, 0
      differ (PASS); jp 40579 ticks, no crash, ticks 20836 to the end differ (was 9170).
    - verify5 for the 71 wave units edited or including 050_memcard.h and slot_B_horseaction, slot_B_horseback,
      slot_B_kc: jp 164/164 and 13 exact, 0 failed claims; us 180/185, eu/fr/de 178/185; legacy us 0 exact / 9
      failed claims, eu/fr/de 2 / 7. The same check at the parent commit (HEAD's versions of the 18 files) gives
      the same numbers and the same failing functions: check_jump_attack (JP-only unit), KWindowMCol's four
      (JP body), __8CGrayOutii's two in eu/fr/de; the three legacy units match in jp only, at the parent too.
- 2026-12-04, second run, commit 10 (jp):
  - jp's 20836: the AI's unit batch (unit_algo_one: `(kind + index) % 8 == maindata.time % 8`) stopped moving in
    the 64-bit program at tick 20835: gGameMode had 0x10 (an event's fade), so move_comalgo did not count the
    time. A trace (scratch tree only: start_event, the event scheduler, move_comalgo) put set_message's event
    (mode 13) at tick 20833 in the 64-bit program and 20881 in the 32-bit one: the situation message's timing
    reads the kanji context, and 044_kanji.h's JP kc view had `void *sub_table` at 0x12e28, 8 bytes on x86-64,
    so every member after it (the loop, the seats, the entries, the sprites) was 4 bytes later than in the
    units that declare it as a word (KWindowMCol, slot_B_kc). m64_globals.py found it ("kc: 64 views; 45
    disagree"; none after the fix).
  - Decided (agent): kc.sub_table is a 4-byte word on x86-64 in every view (044_kanji.h's JP layout as well as
    KWindowMCol and slot_B_kc), matching KPutsStbSet's int.
  - Tests (commit 10): jp 32-bit objects 2039/2039 identical; jp 64-bit Free Mode 40585 ticks, no crash, equal to
    tick 21662; m64_globals over jp: kc agrees (was 45 of 64 views apart); verify5 for the 29 units that include
    044_kanji.h: jp 25/25, us 28/28, eu/fr/de 29/29 (the same at the parent).
  - jp 21663 (not followed yet): only group_info's movement byte of one side-1 group (+0x36: 2 against 1) and its
    leader's unit+0x4c (movement) differ. unit_algo_one sets movement to 2 when the unit's item word (+0x1fc, a
    pointer) is set and the item's flags (+0x16) have bit 8. Leads: what the unit's item points to in JP (the
    049_item records) and its views; JP-only region branches in shared sources (the JP link takes the same objects
    as the US one but four SDK copies, fdiff in the scratch tools).
- 2026-12-04, second run, commit 11 (the 64-bit Windows program; the hosted runs):
  - The 64-bit Windows program (port/host_windows/build.sh from the --m64 link; its map by digest_map.py
    --win64) hung under Wine before its first log line: Wine's backtrace put it in host_log's
    EnterCriticalSection on log_lock, called from mmap (posix.c, "memory: ... KB at") from heap_arena from
    malloc from the MinGW start-up's duplicate_ppstrings, which copies the arguments before any constructor
    runs, so before host_first's log_open made the lock.
    The 32-bit Windows program is left as it is. Fixed under `#ifdef _WIN64` in host_main.c: log_lock_init()
    makes the lock once, from host_log or log_open, whichever comes first.
  - Then the Windows program's digest left the Linux one's at tick 5039 (the battle load, the first heap
    pointers hashed): digest dumps of both (DW2_DIGESTDUMP) had every heap pointer of the units marked 0xdead;
    the allocation logs of both (DW2_ALLOCLOG) differ only by two allocations at the start of the Windows one
    (those same argument copies), so every later block's number was two ahead of the 32-bit run's log that
    DW2_ALLOCMAP pairs it with. New heap.c dw2_heap_renumber() (64-bit only): the blocks so far get no number,
    numbering starts again at 1 and the log's held records are dropped; host_first calls it first thing (Windows
    64-bit only). After it the two logs have 1910 records alike, and tick 5039 dumps alike.
  - Decided (agent): the start-up allocations are dropped by renumbering in the Windows host rather than by
    keeping the C runtime off the port's heap: the heap is the one malloc of the program (heap.c), and the
    Linux programs, whose logs pair, are left as they are.
  - The hosted runs (scratch hosted.sh: tick_ab.sh with the host under xvfb, the frames at pads/ticks.txt, the
    64-bit run mapped through the hosted 32-bit run's allocation log): the frames that differ have the
    characters missing in the 64-bit program. Its dw2.log says "native models: NOT DRAWN: (to the vector unit) a
    model of another shape" (383 times in Free Mode): native_model.c's model_shape() reads the model's packet
    header and references as nheader/nref with 8-byte `refs` and `data` pointers, where the loaded model file
    keeps its PS2 16-byte records (4-byte words) on x86-64 too, so no batch passes the shape test. Some stage
    geometry is missing too. The fix belongs to native-byname (its file): read those words as the 64-bit
    program keeps them (as native_stage.c's dw2_scene_load does for SPrimData). The hosted 64-bit opening is
    also slow (3592 ticks in 420 s against the 32-bit run's 20004; 17.3 million scene outputs drawn against
    50.6 million in the same time), and hosted Free Mode differs at ticks 13320-14641 only (headless runs are
    equal there): both left with the drawing.
  - Tests (commit 11):
    - 64-bit Windows US under Wine, hosted Free Mode (region_run.sh WIN=, 900 s): 52788 ticks, no crash; against
      the 64-bit Linux hosted run 40672 compared, 0 differ (PASS); 30 of 30 frames identical. Headless, both
      64-bit programs with dumps at 5039: 11175 ticks compared, 0 differ; allocation logs 1910 records alike.
    - Hosted, 64-bit Linux against 32-bit Linux (US, DW2_DIGESTHEAP=1 in both): the soak 39295 compared, 0
      differ (PASS), 18/30 frames identical; Free Mode 39609 compared, 13320-14641 differ, 23/30 frames; the
      opening 3592 compared (all the 64-bit run reached), 0 differ, 6/30 frames.
    - 32-bit US objects 2071 of 2071 identical to the branch point's (debug stripped): heap.c's change is 64-bit only,
      host_main.c's Windows 64-bit only.
- 2026-12-04, second run, commit 12 (goal 5, one command):
  - New `tools/pc_port/m64_check.sh [REGIONS] [TESTS]` (on the guest, in a checkout): per release both links
    (pc_link.py and --m64), both Linux programs, the wide map, then each test in both widths in pairs (the 32-bit
    runs first, with DW2_ALLOCLOG; the 64-bit ones through it), digest_compare.py, and for the hosted tests and
    the Windows one shot_compare.py. Tests: free, soak, open (headless), hfree, hsoak, hopen (with the host,
    frames), win (the 64-bit Windows program under Wine, hosted Free Mode, against the 64-bit Linux hosted run;
    US). BASE32=DIR adds the 32-bit object identity (obj_compare.py). Prints PASS/FAIL/SKIP per release and
    test; exit 0 only when all ran and passed.
  - Decided (agent): the Windows check compares with the 64-bit Linux program's hosted run (both hash in the
    32-bit layout through their own maps), so one Linux run serves the two 64-bit programs and the Wine run needs
    no 32-bit Windows program.
  - Tests (commit 12): `OUT=/tmp/native-m64-run/m64c GF=/tmp/maingf FREE_SECS=300 sh tools/pc_port/m64_check.sh
    us "free hfree win"`: build PASS; free PASS (17169 compared, 0 differ); hfree FAIL (16532 compared, 13320-14641
    differ, 23/30 frames: the models, see commit 11); win PASS (16337 compared, 0 differ, 30/30 frames); "3
    passed, 1 failed". Its 32-bit link: 2071 of 2071 objects identical to the branch point's.
- 2026-12-04, second run, commit 13 (the skinned models in 64-bit):
  - native_model.c's model header is the game's Model (draw_model_vu1 passes the draw's model; slot_A63's
    setup_model makes its items, which are the references): on x86-64 the Model's third member, the model file's
    pointer, is 8 bytes, so the count is at 16 and the items at 24, where nheader (and dw2_native_weapon's view
    of a weapon's Model) read them at 12 and 16. Every skinned model failed model_shape ("a model of another
    shape") and was not drawn. Both views take the Model's 64-bit layout under `#if __SIZEOF_POINTER__ == 8`
    (the 32-bit text as it was, in the #else).
  - Decided (agent): the fix is made here, in native-byname's file, as two 64-bit-only typedefs (the
    32-bit objects do not change), rather than waiting for that lane: the hosted 64-bit runs cannot be compared
    frame by frame without the characters.
  - Left in the frames (64-bit hosted Free Mode against the 32-bit one, 23 of 30 identical): stage geometry
    (frame 5400: a hillside missing, the far terrain), the character select's background (frames 1800/2000, low
    differences over the whole picture) and small ones at 1600, 2200, 2400 and 4600; and the digest at ticks
    13320-14641 (hosted only). Left for native-byname / the next run (native_stage.c's 64-bit reads).
  - Tests (commit 13): 64-bit US hosted Free Mode (450 s, a separate guest tree): 23917 ticks, 0 "NOT DRAWN"
    lines (were 383), every model natively ("to the vector unit: 0 (shape), 0 (range)"); digest against the
    hosted 32-bit run: 23917 compared, 13320-14641 differ (as before); frames 23 of 30 identical against the 32-bit
    run (the characters drawn now: frames 1600, 1800, 2000 and 5400 changed against the run before this fix).
    32-bit US objects 2071 of 2071 identical to the branch point's.
- 2026-12-04, second run, hand-back (the other releases' 64-bit Windows programs; main 7c4e796f0 merged, docs only):
  - eu, fr, de and jp: each release's 64-bit Windows program built from its --m64 link (port/host_windows/build.sh,
    digest_map.py --win64) and run under Wine, Free Mode, against that release's headless 32-bit and 64-bit Linux
    runs. Run through region_run.sh's Windows mode, each left the 32-bit run at the battle's start (eu, fr, de at
    5225, jp at 6103) and ran on with no crash (37305-40317 ticks). Run as the Linux headless runs are made (no
    DW2_ASPECT=16:10, no DW2_RESOLUTION, no frames: scratch wq.sh), the same programs are equal on every tick they
    reached in 700 s: eu 18545, fr 18539, de 20025, jp 13760 (PASS each, against both the 32-bit and the 64-bit
    Linux run; Wine without a picture size is slower). The digest dumps at eu's 5225 (allocation logs alike, 1909
    records) agree; what region_run's Windows settings change was not split further (the 16:10 view is the
    likely one: the game's own view decides what it sees).
  - Decided (agent): the Windows programs of the other releases are compared with the headless Linux runs under
    the headless runs' settings; the US check (m64_check.sh win) compares hosted with hosted, where both programs
    have the 16:10 picture.
  - The guest's /tmp (a 16 GB tmpfs) filled up during these runs (each Wine prefix takes 1.4 GB there): de's and
    jp's first runs could not start. The lane's prefixes are made per run and deleted after it.
- 2026-12-05, third run, commit 14 (the crash main found):
  - Main's hosted 64-bit US run without DW2_DIGESTHEAP died with SIGSEGV, fault address 0 (a non-canonical address:
    #GP) in draw_stage_by_link_base_main (slot_A183.c, d2_reserve inlined) after about 200000 stage batches. The
    lane's runs never did: a digest run puts the arena at 0xa4000000 (heap.c), so every pointer's low half has bit
    31 set. Run with the arena high (DW2_HEAPAT=7f0010000000) the old program crashed the same way (r13
    0x3f800000459c4000: two floats taken for a pointer).
  - Cause: slot_A183's Cell view reads a type-2 link's object, a fix object (032_fobcon.h FobjHeader), with its
    packets at 56 and their count at 64, the 32-bit places. On x86-64 OpenFobjectData keeps them at 0x50 and 0x58;
    56 and 64 are the maximum's floats and the low half of the blocks pointer. With the arena at 0xa4.. that "count"
    was negative and the fix objects were skipped (a hillside missing in the hosted frames, frame 5400); with the
    arena anywhere else it was millions and the loop ran off the packets. The view takes FobjHeader's x86-64
    offsets under `__SIZEOF_POINTER__ == 8`.
  - New heap.c DW2_HEAPFILL=N (64-bit only; not with DW2_DIGESTHEAP): every block given out and every block freed
    filled with byte N, so a pointer written as an int or a block read after its free shows. Old program, hosted
    Free Mode with DW2_HEAPFILL=0xa5: no crash in 28570 ticks (lockstep) and 300 s (real time): nothing else depends
    on zeroed or reused blocks in what Free Mode reaches.
  - New m64_check.sh test "user" (in every release's defaults): hosted Free Mode, 64-bit, DW2_HEAPAT=7f0010000000
    DW2_HEAPFILL=0xa5, no DW2_DIGESTHEAP; PASS when it runs FREE_SECS with no crash past tick USER_TICKS (10000);
    its frames against the 32-bit hfree run are reported.
  - Decided (agent): the user-like test puts the arena at a fixed high address rather than leaving it to ASLR, so
    a run repeats; 0x7f0010000000 gives the positive low halves most player runs have.
  - Decided (agent): DW2_HEAPFILL is 64-bit only (the 32-bit program's heap.c object stays identical) and is a
    check, not a default: the program the player runs leaves blocks as the C library gives them.
- 2026-12-05, third run, commit 15 (views found by the frames, the JP run and a new DWARF check):
  - New `m64_dwarf.py cross DIR32 DIR64`: members (by struct and member name, anonymous structs by their typedef)
    at one offset in two units' 32-bit objects but at different offsets in the same two units' 64-bit objects.
    US: CharSelectWork.fog_phase (draw_charsel against init_charsel), Ending.anime/line/page (the ending's views),
    Human.count (slot_B_resetcloth_for), Motion.kind (slot_B_slaveform_v6), Entry.flags/Model.entries (slot_A96's
    draw_free_object_VU1, which nothing calls: left). After the fixes only the last two are listed (us, jp).
  - draw_charsel: CharSelectWork put the fog phases after the whole CselBuff, which x86-64 pads to 16 bytes, 12
    bytes past where init_charsel keeps them (after `side`); the character select's clouds were drawn with zero
    phases (frames 1600, 1800, 2000). slot_B_resetcloth_for: CHumanObj's cloth pointers at 0x4d8 and count 0x4f8.
    slot_B_slaveform_v6: the horse frame's motion kind at 0x58.
  - jp from tick 21663: unit_algo_one's UnitItem (the unit's ground, a Cobject: 040_cobcon.h) read its flags at
    22, inside a pointer on x86-64 (0x2a); 026_unitalgo.h's UnitExtra (the same object, player_algo_manual) too.
    jp 64-bit Free Mode is equal to its 32-bit run to its end (41213 ticks).
  - Hosted Free Mode's ticks 13320-14641 (hosted only because only the hosted run's player picks up that item): a
    digest dump at 13320 of both widths differed in one unit's item flags and item timers. slot_C11's
    ItemResultSET_STATUS wrote them at 0x1e8 and 0x240; on x86-64 the unit keeps them at 0x218 and 0x280 (where
    049_item.h and draw_model_vu1 read them).
  - The hosted soak's frames 4800-6000: the minimap's unit markers were missing; set_minimap_unit_unit's
    MiniUnitInfo read the unit's angle and reference position at 0x94/0x1a0 (x86-64: 0xb4/0x1d0).
  - The hosted opening's speed (3592 ticks in 420 s against 20004; profile: tn_texels, block_of, tn_colour, the
    texture decoder) and its wrong weapon textures: WriteFrameBufferImmediate.cpp wrote the textures' GS base and
    palette into its own view of CTexture's register environments at 0x48/0xb8, where x86-64 keeps them at
    0x20/0xa0 (16-aligned, as slot_A29 and WriteFrameBuffer.cpp have them): every model texture of the opening was
    drawn from GS address 0, decoded again on every draw. After: 17637 ticks in 420 s (the 32-bit run 13070 beside
    it), the textures' "under another format's load" decodes 116 (were 6458).
  - The ending (no test reaches it): EnidingInit allocated the PS2's 9376 bytes (JP 3808) while include/053_ending.h's
    EndingWork is larger on x86-64 (eight still pointers, two text pointers), and the views disagreed (still_anime_set
    0xb68, StillControl 0xb88). All views (EnidingInit, MojiControl, still_anime_set, ending_funccall, the JP
    Soukatsu/Gi/Go/Shoku message makers, slot_E127) now take EndingWork's x86-64 layout; the area is sizeof (9416,
    JP 3856 bytes).
  - Decided (agent): the ending keeps EndingWork's natural x86-64 layout (views padded to it, the allocation by
    size) rather than the PS2 offsets with the pointers moved past the end (as Mc2Data): only views change, no use
    site, and StillControl and EnidingEnd already had that layout.
  - Decided (agent): draw_charsel's CharSelectWork gives the fog phases init_charsel's place (offset of `side` + 4)
    instead of the whole CselBuff, so the DWARF check sees one place.
- 2026-12-05, third run, commit 16 (the opening's frames, the hosted checks):
  - The opening's title (frames 990-1012) was missing in 64-bit: slot_F142's SetupOpeningTexture read CTexture's
    register environment 16 bytes early (0x10; x86-64 keeps it at 0x20, WriteFrameBuffer.cpp's RegEnv), so the
    loading picture's texture word was the environment's tag.
  - The hosted soak's minimap (frames 4800-6000): render_gpu.c's HUD side table (g_hud_side) gave the minimap's
    globals their 32-bit sizes; the data units give them twice the room in 64-bit (UnitBuff, GroupBuff and
    PlayerGroup hold a pointer), so unit_buff's last markers stayed where 4:3 has them in the wide picture. The 64-bit
    sizes (nm -S of the US link) under `__SIZEOF_POINTER__ == 8`. dw2_render.h's r_material keeps `sampler` at the
    32-bit program's offset (packed, 4-aligned) in 64-bit, so a material is the same bytes in both programs and
    DW2_SENDHASH compares commands across widths.
  - The opening's feathers from tick 2002 (frame 2100: 3931 pixels): CScene03::Update's view of the actor's cloth
    (`Model {char pad[0x80b0]; bool active;}`) set the reset flag at its 32-bit place, inside the cloth's second
    primitive list on x86-64 (m_reset is at 0x10104), so the cloths of the third cut were not reset and Activate
    moved them through the world matrix instead of to their rest positions. Found by logging CClothObj::Update and
    InitClothActivity in both widths (a temporary build: the reset flag differed before the stage-5
    InitClothActivity). slot_E36's and slot_F288's views of the cloth's parent read its active word at 0x11c (x86-64:
    0x154, 177_ModelObj.h activeFlag); fixed too (they skipped cloths whose model word at 0x11c was zero).
  - A scan for large views that are the same in both widths (structs of 0x8000 bytes or more with every member at
    its 32-bit offset in the 64-bit object) listed only pointer-free game data and Scene03's Model; at 0x110 bytes
    and more it lists 638 structs, almost all pointer-free records (MainData, save blocks, packets); not followed
    one by one.
  - New tools/pc_port/sendhash_compare.py: two runs' DW2_SENDHASH lines tick for tick, and with --frames each frame
    that differs marked by whether the commands of every tick up to it were the same. m64_check.sh's hosted runs set
    DW2_SENDHASH and their verdict is the digests, the commands and the frames (below). New test `w32` (the 32-bit
    Windows program under Wine against the 32-bit Linux hosted run); `win` for any release when asked; BASE32 may
    hold %r (one base folder per release).
  - Decided (agent): the hosted tests across widths judge the frames by the commands: PASS when the renderer gets the
    same commands at every tick (DW2_SENDHASH) and each frame is identical or drawn from the same commands. The
    guest's 32-bit programs draw with Debian's i386 lavapipe (Wine 10's old wow64 too), the 64-bit ones with the
    amd64 lavapipe; from the same commands their pictures differ by one level in a few pixels and more where a
    feedback effect carries it (Free Mode's stage title, tick 2400: 208 pixels). GALLIUM_OVERRIDE_CPU_CAPS (sse2,
    sse3, sse4.1, avx) and LP_NATIVE_VECTOR_WIDTH=128 set equal in both programs make tick 2200 identical but not
    2400 (the i386 build's own C code). No setting of the guest makes the two rasterizers equal, so a
    pixel-for-pixel rule across widths would always fail there; the commands are the program's part of the picture.
    win (64-bit, amd64 lavapipe on both sides) and w32 (32-bit, i386 on both) still need identical frames.
  - Decided (agent): the HUD sizes in render_gpu.c and the material's layout in dw2_render.h (native-byname's files)
    are small 64-bit-only hunks, as the brief allows; the 32-bit objects of both are unchanged.
- 2026-12-05, third run, commit 17 (the stage's flags and box shadows, found by the opening's commands):
  - The opening's last frames (from tick 5803, the attract stage at Hu Lao Gate): the flags on the wall were not drawn
    in 64-bit. A backtrace of the block's reference in the 32-bit run (draw_stage -> stage_clip_and_draw ->
    draw_stage_by_link_object -> draw_vertex_anim_object_one) led to vertex_anim_object_clip2, whose VaInfo read the
    game object's attr at 28; GobjBody has it at 0x28 in 64-bit (the list and pobj pointers), so the
    vertex-animated objects never went on the draw list.
  - From tick 5898 one 10-vertex fan differed (every vertex at one point in 64-bit): disp_boxpot_shadow (slot_A162).
    The box shadows' array (Object_shadow, 32 boxes) had three views: init_object_shadows steps 0x380 with the
    Shadow at 16, draw_general_object_one's StageShadowBox was 0x388 bytes in 64-bit (a pointer and 0x37c), and
    slot_A162's Box 0x388 with the Shadow at 20; the model's position was read at +32 (GobjBody pos: 0x30 in 64-bit).
    All three now keep 0x380 bytes with the Shadow at 16 in 64-bit; the position at 0x30.
  - The hosted opening against the 32-bit run after these: commands equal on all but 6 of 6022 ticks, each a single
    tick; frames 26 of 55 identical, the other 29 drawn from equal commands (at most 818 pixels, a level or two).
  - Two runs of one program differ in their commands at a few single ticks (two 32-bit hosted openings: 5 of about
    6000 ticks: 1796, 2133, 2674, 2757, 2763; another pair of 64-bit runs at 2809). The detail at 2674 (DW2_SENDHASH=
    2674 in both widths) has every command equal: a reference read when the drawing thread plays it (render.c) sees
    the game's data as far as the game has got by then.
  - Decided (agent): sendhash_compare.py passes the commands when no more than 3 ticks in a row differ (the run-to-run
    single ticks pass, a missing or changed object differs on every tick it is drawn and fails), and judges each
    frame by the commands of its own tick. Not looked at further: where the play-time reads come from (render.c's
    references, native-byname's file).
- 2026-12-05, third run, commit 18 (the battle particles' corners): m64_check over the US (BASE32 main's tree, FREE_SECS
  900) passed free, soak, open, user, win and w32 but failed hfree, hsoak and hopen on their commands: stretches of
  about 30 ticks in every battle (Free Mode 1651 ticks from 7703, the soak 746 from 4912, the opening 2293 from 2133).
  The first (Free Mode 7703, DW2_SENDHASH=7703): eight 160-vertex draws differing in x and y only. A temporary trace
  (render.c's r_draw logging the return addresses as offsets from itself, resolved with nm: backtrace_symbols does
  not reach the game's static functions) put them in native_stage.c's particle_run, whose billboard comes from the
  Part's matrix0 + 16 (slot_B_particlesend_v2). CreateViewingMatrix (the SDK-assisted C342_viewing) wrote the corners
  at 0xa00, the 32-bit place; x86-64 has the list node's pointers first (0x20), so 0xa10. A PC_SDK_PATCH pair gives
  its ViewPart342 the list head (`prefix[8]` + `_M64_HEAD` + 0x9f0). 32-bit US objects 2071/2071 identical.
- 2026-12-05, third run, commit 19 (the landing smoke): the stretches left (Free Mode 454 ticks from 8256, the opening
  469, the soak 581) were five 4-vertex sheet draws differing in alpha only (0x5f against 0x2f). Traced through
  draw_sheet (temporary, its state words and update function): set_ef_smoke sheets made with opacity 48 in 64-bit, 96
  in 32-bit. slot_A155's set_smoke_bound picks 48 or 96 by the display model's depth, read at 8480 + 16 (0x2130);
  021_frame.h's RideInfo has it at 0x2170 on x86-64. Fixed under the PC guard. Free Mode 8256, the soak 4912 and
  the opening 6277 then had every command equal.
  - The hosted opening's tick 3513 differs in single ticks run after run: the uploads of a picture the game fetched
    from the frame buffer (render_gpu.c g_store, the opening's picture that turns grey): the fetched pixels are the
    rasterizer's (the two lavapipes), not the program's. A single tick passes the stretch rule.
  - Wine's 16:10 picture and the simulation: **the 32-bit program does the same.** The 32-bit US Free Mode run headless
    and the same program hosted under xvfb's 1280x800 screen (16:10 picture) differ from tick 5225 (the battle's
    start) to the end; the 32-bit program hosted with DW2_ASPECT=4:3 equals the headless run on all 6625 ticks it ran.
    So the wider view changes what the game simulates (in both widths, Linux and Windows alike); it is not a 64-bit
    matter. For main (the widescreen settings): whether the game's view decisions should keep the 4:3 view's
    culling when the picture is wider.
- 2026-12-05, third run, commit 20 (the item messages): with commits 18 and 19 the US hosted Free Mode and soak have
  every command equal (50593 and 39406 ticks, 0 differ); the opening had one stretch left (9140-9146, 37 commands
  fewer in 64-bit): IMES_DrawInfo's pop-up over a unit that picked up an item was not drawn. Its view (ImesInfo) keeps
  the position 16-aligned at 0x20 (48 bytes an info on x86-64), slot_A16's and slot_A17's Info (IMES_SetInfo,
  IMES_MoveInfo) had it at 24 (40 bytes), so the 64-bit draw read the position two floats late and clipped the
  pop-up. Their Info gets the alignment under the PC guard, and IMES_InitInfo's view (wave and slot_F95) steps 48
  bytes in 64-bit (it cleared 0, 32 and 64: two infos' active words were never cleared there).
- 2026-12-06, third run resumed after the split (lane native-m64-rel opened from 04229db12 for jp, eu, fr, de and the
  five 64-bit Windows programs under wine64; this lane kept the US check and the CPU measurement):
  - m64_check.sh us "free soak open hfree hsoak hopen win w32 user" at commit 20 (OUT=/tmp/native-m64-run,
    BASE32=~/wt/native-m64-run-keep/base-%r, started 02:10, done 03:47 guest time): **11 passed, 0 failed.** build
    PASS; ident 2071 of 2071 32-bit objects identical; free 41124 ticks compared, 0 differ; soak 41228, 0; open
    22040, 0; hfree 37061, 0, commands 37030 ticks 0 differ, frames 26/30 identical and 4 from equal commands (2400:
    3657 pixels, the stage title's feedback); hsoak 31566, 0, commands 31527 ticks 0 differ, frames 21/30 + 9; hopen
    12541, 0, commands 12401 ticks 16 single ticks differ (longest stretch 1), frames 26/55 + 29; user (heap high,
    filled with 0xa5) 37883 ticks, no crash, frames 26/30 identical to 32_hfree's; win (the 64-bit Windows program
    under wine64 against the 64-bit Linux hosted run) 27241 ticks equal, 30/30 frames identical; w32 (32-bit) 24505
    ticks equal, 30/30 frames identical. The summary stays at /tmp/native-m64-run/m64us.txt and
    ~/wt/native-m64-run-keep/m64us.txt (native-m64-rel reads US's win from it).
  - The CPU measurement after Step 9, 64-bit: tools/pc_port/cpu_threads.sh (US Free Mode, 180 s real time under the
    lock, hosted with the guest's lavapipe) on the US programs of commit 20, alternated, each started when the
    guest's 1-minute load fell under 6 (the other lane and main's 32-bit audit at nice 10 ran meanwhile; the load
    after each run includes the run itself, about 2.5):

        run      start (load 1/5/15)   end (load 1/5/15)    game threads   process
        64-bit   03:52  5.90 13.03 16.13  03:55  8.80 11.39 14.94     92.1 s     342.9 s
        32-bit   04:11  5.95 10.47 12.87  04:14 12.36 12.00 13.07    113.3 s     454.3 s
        64-bit   04:16  5.60  9.73 12.12  04:19 12.27 11.31 12.33    107.3 s     413.2 s
        32-bit   04:22  5.00  8.40 10.97  04:26 12.61  9.61 10.95    108.6 s     428.8 s

    The 64-bit program's game threads (92.1, 107.3 s) are no more than the 32-bit one's (113.3, 108.6 s; main's
    32-bit measurement of 2026-12-05: 112.7 and 104.9); the process (most of it llvmpipe's fourteen threads, the
    guest's software rasterizer) 342.9 and 413.2 s against 454.3 and 428.8 s. Within the shared guest's spread:
    no worse.
  - cpu_threads.sh took the newest `./dw2-REGION` process on the guest (pgrep -n) and killed it at the end; with
    other lanes' lockstep runs (which do not take the lock) of the same program it could measure, and kill, another
    lane's run. It now takes the process whose working folder is its own program folder.
  - Decided (agent): the CPU runs wait (up to 30 minutes each) for the guest's 1-minute load to fall under 6 before
    they start, rather than stopping anyone's work: the guest is shared and the brief asks for the lowest load, not
    an idle guest; the load before and after each run is in the table.
  - Decided (agent): no further fixes this run: every test of the US check passed. Nothing in the game sources
    changed, so no verify5 run (the game units of commits 19 and 20 were verified in five releases with those
    commits; commit 18 is a PC_SDK_PATCH pair).
