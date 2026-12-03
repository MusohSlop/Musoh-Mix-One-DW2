# Lane native-m64-data: 64-bit, the data units' pointer words and the file-backed structures

Read first: docs/pc_port/native/lanes/README.md, docs/pc_port/native/HANDOFF.md ("The task" and "Tools"),
NATIVE_PLAN.md sections 1, 13 (Step 9, "64-bit") and 15 and its Progress status block, AGENTS.md's last section,
BUILD_PLAN.md section 5.1, docs/pc_port/native/memory/README.md, [data64.md](../memory/data64.md),
[files.md](../memory/files.md), and the "file offset made a pointer" and "pointer kept in an integer" rows of
[pointers64.md](../memory/pointers64.md).

## Where things stand (main e300363f, 2026-12-03)

Steps 1-8 and 10.1-10.3 are done; Step 9 items 1-5 are merged (native-map); main finishes items 6-7 (the renderer
names by whole addresses, the game thread on the host's stack, the data and heap at any address, ps2mem.c deleted)
and then switches the build to `-m64` (pc_link.py, build.sh, the hosts, pc_model.py, abi_shims.py). Daniel decided
64-bit goes with Step 9 (NATIVE_PLAN 16, decision 5). This lane and lane native-m64-types do the game-side work
the `-m64` build needs, so that main's switch finds the sources ready. The 32-bit build must stay exactly as it is
while you work: every change keeps the 32-bit PC build's bytes and behaviour (a pointer is 4 bytes there).

## Goal

1. **The data units' pointer words** (data64.md: 644 lines, 1280 words, 32 files). Each `u_int` table that holds
   `(u_int)symbol` words gets a type: an array of pointers, or a structure with pointer members, under the PC guard,
   so the words are real pointers on x86-64. The PS2 text stays in the `#else` branch, byte for byte. Prefer
   extending the drafting tool (`tools/data_units.py` writes the drafts from the inventory's owners: BUILD_PLAN.md
   phase 1 step 3) or a small generator of your own over hand edits; every consumer that reads such a table by
   word offset (`*(u_int *)(table + n)`, `tbl[k*4+2]`) must agree with the new type: find the readers (the
   inventory's xrefs, grep) and give them the typed view under the PC guard too. Tables that are DMA packets (GIF/VIF
   words) are gone with Step 6: check, and delete what no PC unit reads.
2. **The file-backed structures** (files.md: 15 loaders). The field stays 32 bits and keeps the file offset; a
   macro `DW2_FILE_PTR(base, field)` (the field itself on the PS2, `(T *)((char *)base + field)` on the PC) is used
   where it is read, and the relocating loop leaves the field alone under the PC guard; a size assertion for each
   structure (the form in `init_vertex_anim`). `maindata.w3e30` (an int read as a pointer): an index or the pointer
   kept beside it, keeping maindata's layout (it is hashed by the tick digest and viewed by offset in many units).
   `movie.c:331` (`(u32)path < 0x00100000`) is main's: leave it.
3. **Test** after every commit: build the US PC image 32-bit and run the lockstep Free Mode A/B against main's
   baseline (digest identical, frames 30/30; a pure pointer move proved by `DW2_DIGESTDUMP` dumps, every differing
   word by the same amount); `verify5.sh` for every edited game unit (each still matches the PS2 in every release
   where it matched at the parent); and the 64-bit compile check: `m64_audit.py casts` / the x86-64 compile of each
   edited unit must show no diagnostic left for the rows you closed. Run the soak and the opening and the other four
   releases' Free Mode (`standing5.sh`) before handing back.
4. Regenerate data64.md, files.md and pointers64.md (memory_report.py) at the end: their rows for this lane all
   closed, or listed with why not.

## Files

**native-m64-data owns** the data units (`src/**/_data.c`) and their consumers' PC branches where they read those
tables, the loaders and structures of files.md, `tools/data_units.py` (the drafting tool; a new generator beside it
is fine), and data64.md / files.md. Shared with native-m64-types: `include/*.h` (small separate hunks; the other
lane owns structure definitions that several units view), `memory_report.py`, `m64_audit.py`. Must not edit:
`port/` (main's: Step 9 runs there now; describe a port change you need in the hand-back), `pc_link.py`, the hosts.

## Hand-back

Commits on `native-m64-data` (merge main before the final A/B), this file's State, a Progress entry in
NATIVE_PLAN.md on the branch, and a final message: what is typed, what remains for the `-m64` switch, the tests.

## State

- 2026-12-03: lane opened by main from e300363f (branch `native-m64-data`, worktree `..\worktrees\native-m64-data`).
- 2026-12-03, handed back (main 9c82a1b9 merged in):
  - **Goal 1 done.** Every pointer word of the data units is typed under the PC guard (155 tables in 31 units;
    `tools/pc_port/data64.py plan|apply|check`); `data64.py check` compiles all 113 game data units for the PC in all
    five releases at -m32 and -m64 with no error and no pointer/integer conversion; data64.md has 0 rows. The
    32-bit image's non-debug sections were byte-identical to the parent's. No reader needed a typed view (they
    declare pointer types already) except InitSnd's MovieId (the sector number written over the name). The data units
    hold no DMA packet table with a pointer word.
  - **Goal 2, done** (memory/files.md "State after lane native-m64-data"): include/dw2_fileptr.h; MotionEntry.param
    (three loaders, set_motion), the model header (four relocators in the two release groups, two readers), the
    free-object files (stage, item models, briefing objects and stage; include/020_stage.h), the texture animations,
    the texture loaders' and WriteFrameBuffer's integer addresses, set_vu1_part_data's offsetof.
  - **Goal 2, open**: the vertex animations (Stg_vanip: its 0x0c word holds a game object's address, which needs an
    index or a side table, and the vertex list's per-part offsets), the water (slot_A419), CClothData::Create
    (slot_D298, with native-m64-types' C++ object definitions), maindata 0x3e30 (shared with native-m64-types:
    proposal in files.md). MotionData207 is native-m64-types' (an in-memory C++ view, not a file).
  - Next for whoever continues: init_vertex_anim's family first (readers listed in files.md), then the water.
- 2026-12-03: second run opened by main from 09ee46519. Goal: the vertex animations (link_van_with_gob's 0x0c word,
  the vertex list's per-part offsets), the water (slot_A419), CClothData::Create (slot_D298, loader side), maindata
  0x3e30 (decided by main: the offset from unit_group behind one accessor; maindata is this lane's this run), Group /
  group_info's pointer fields (the suspend block's layout kept); then files.md, data64.md, pointers64.md regenerated.
- 2026-12-03, second run handed back (main 478f74ce merged in). **Done:**
  - maindata 0x3e30 (0de196da): the offset from unit_group on the PC, `DW2_MAIN_UNIT`; 29 units and 3 headers.
  - Group / group_info and algo_buff (6fbf75ff): the Def (0x4c) and the scenario row (0x3c) are `DW2_REL32`,
    4-byte offsets into the static data on x86-64, pointers on the 32-bit PC (objects unchanged); the suspend
    block's layout is the same in both builds and a save loads in either (`tools/pc_port/m64_rel32.py`).
  - The vertex animations and the water (9214b566): the stage file's words stay offsets on the PC, the vertex list
    rebased to the animation, the game object's word an offset in the object block (`DW2_VAN_GOBJ`).
  - CClothData::Create, the loader side (9214b566, and the CreateFromSDF/CreateFromData wrappers' return type at
    the hand-back): `DW2_REL32` words, offsets from the record on x86-64. **The readers are lane
    native-m64-types'** (files.md's row says which).
  - Found and done: the data units' zero-filled globals sized for x86-64 (801f5c18, `m64_extern_sizes.py`): 110
    variables a release were declared larger than defined on x86-64; four are left, each so in 32-bit too.
  - The two "file offset made a pointer"-kind rows left outside files.md's loaders: set_effects'
    effect_bone_matrix and get_rand_army's leader_appearance keep the address in an integer as wide as a pointer.
- **Left, and for whom:**
  - native-m64-types: the cloth classes' views of CClothData (DW2_REL_FROM / DW2_REL_SET_FROM, files.md);
    the game-object views (`Obj` in slot_A49/A52/A376 with its `next` pointer, 020_stage.h's StageModel padding
    over it) must agree in 64-bit; init_comalgo's AdvanceRecord keeps a pointer in an unsigned int; slot_A49 and
    slot_A56 step through unit_group by 5344 bytes and read the unit's word at 0x74 by address (the unit is 0x16a0
    bytes on x86-64).
  - native-m64-port (the digest across widths): group_info's word at 0x4c of each group is an offset on x86-64
    where the 32-bit build holds a data pointer (canonicalise it as the Def's offset from group_def_data);
    maindata 0x3e30 is outside the hashed 0x3e00 bytes. After the views change, run `m64_extern_sizes.py` again:
    a data unit whose zero-filled structure grew past its room shows there.
  - main: four globals are declared larger than defined in 32-bit too (situation_data, main_gulClutData in
    EU/FR/DE, icon_sys, dir_to_block; Log).
- 2026-12-03: second run merged into main (0b1a0149). **The lane is done**: its native-m64-types items went into
  that lane's third run, the digest item to native-m64-port, the four globals to main.

## Log

- Decided (agent): a generator of its own (`tools/pc_port/data64.py`) instead of extending tools/data_units.py: the
  data units were merged over five releases by data_regions.py and edited since; data64.py transforms the existing
  text (the PS2 text untouched in each #else) and re-checks it, where redrafting would risk the PS2 text.
- Decided (agent): a table's row is found from its words in every release (the shortest repeat whose columns are all
  pointers/zeros or all numbers); where the words cannot show it (sMovieInfo's all-zero second column) the row comes
  from the readers (data64.py ROWS). Vtables take cxx_virtual.py's `struct __dw2_vte`.
- Decided (agent): g_seLocation/g_bgmLocation are sector numbers whose PS2 first value is a name's address that
  nothing reads (InitSnd sets them first): 0 on x86-64 only, the 32-bit PC build keeps the PS2 text, so its bytes
  stay the same.
- Decided (agent): data units are proved against the PS2 with tools/data_check_all.py in five releases (verify5.sh
  checks functions; a data unit has none).
- Decided (agent): on the PC an offset is kept from the base its readers already hold (the table, the list, the
  header, or the entry itself for MotionEntry.param, whose motion sets lie in three different loaded files), as a
  signed 32-bit offset; all those buffers come from the game heap.
- Decided (agent): SelectModelItem's size assertion only with 4-byte pointers: it is the model's item array in
  memory (pMemAlign), not file layout; its readers' one definition is native-m64-types'.
- Decided (agent): MotionData207 left to native-m64-types (a view of an in-memory C++ object), maindata 0x3e30
  proposed, not changed (maindata's one definition is that lane's; the fix touches about 15 views).
- 2026-12-03, the model header: the first Free Mode run crashed at character select; init_draw_model (slot_A177)
  also reads the header's bone table, and JP/US link slot_A173's init_stage_model, not 024_ddinit's (EU/FR/DE):
  every relocator and reader must be found in all five releases' link (pc_link.link_items).
- Tests at hand-back (merged with main 9c82a1b9, against main's e300363f baselines): Free Mode digest PASS (12787
  ticks compared, 0 differing), 30/30 frames; soak PASS (29926 ticks, 0 differing), 30/30 frames; opening PASS
  (12936 ticks, 0 differing), 55/55 frames; the other four releases' Free Mode against main 9c82a1b9 built here
  (lockstep, side by side): JP, EU, FR, DE digest PASS (13016, 10077, 10695, 12131 ticks compared, 0 differing),
  30/30 frames each, no crash.
- Second run, 2026-12-03 (from main 09ee46519):
  - maindata 0x3e30 (main's decision): on the PC the word keeps the player's unit as its byte offset from
    unit_group, in both PC builds; `DW2_MAIN_UNIT(T, word)` reads it, `DW2_MAIN_UNIT_OFF(p)` makes it
    (include/dw2_fileptr.h). Every view that named it as a pointer (found from the -m32 debug information of every
    unit of the five releases' links, tools/pc_port/m64_vars.py) names it `int dw2_player_off` on the PC, so a use
    left as a pointer does not compile: 29 units and the views in 042_maindata.h, 046_situmes.h, 071_gagedisp.h.
    Writers: init_comalgo, load_comalgo, set_army_data; no reader tests it for null.
  - Decided (agent): unit_group is reached under a name of its own (`dw2_unit_group`, an asm label for
    `unit_group`, as pc_link's own stubs name symbols): the units declare it with types of their own or not at
    all. The tick digest hashes maindata up to 0x3e00 only, so the word's new value does not reach it.
  - Decided (agent): the Free Mode A/B for a change that moves the image's data compares with DW2_DIGESTREL=1. The
    default canonical words count a data pointer from __executable_start, so code that grows (488 bytes here) moves
    every pointer into the data (group_info's Def pointers) and the default digest differs from the battle's start
    on, tick for tick (seen: ticks 5039-12301), with the same frames.
  - Group / group_info and algo_buff (the suspend block's records): on x86-64 their pointer words stay 4 bytes,
    so the army table keeps 0x50 bytes a group and algo_buff 0x50, as saved (the group's Def at 0x4c, algo_buff's
    scenario row at 0x3c). `DW2_REL32(T) name;` declares such a member: `T *` on the 32-bit PC (its objects stay
    the same), on x86-64 a packed 4-byte structure holding the target's offset from the game's static data
    (group_info's address; the targets are group_def_data and scenario_data). `DW2_REL(x->name)` reads it,
    `DW2_REL_SET` writes it, `DW2_REL_AT(T, addr)` reads one by address (slot_A49, slot_A56: `*(u8 **)(p + 76)`).
    tools/pc_port/m64_rel32.py found the 90 declarations (-m32 debug information of every unit of the five
    releases' links: structures of 0x50 bytes with a pointer at 0x4c or 0x3c, and the variables' own types),
    rewrote them, compiled every unit for x86-64 and rewrote the 400 uses the compiler refused; 16 by hand (the
    writes in init_comalgo, load_comalgo, set_army_data, slot_C128; three names the tool wrapped wrongly).
  - Decided (agent): the group's Def and algo_buff's scenario keep a pointer on the 32-bit PC and an offset only on
    x86-64 (unlike maindata 0x3e30): group_info is hashed by the tick digest, and a new value there would make
    every tick differ from main's baselines; a save made by either build loads in the other because
    load_comalgo and set_army_data set every Def and the scenario again after copying the block back.
  - Decided (agent): an offset into the game's static data, not an index: the uses stay one expression each, and
    the record layout and the PS2 text are untouched; the views that pad over the word need nothing.
  - For main's -m64 digest: group_info's word at 0x4c of every group holds a small offset on x86-64 where the
    32-bit build holds a pointer into the data; canonicalise it (as the Def's offset from group_def_data) to
    compare a 32-bit and a 64-bit run.
  - The vertex animations (Stg_vanip): on the PC init_vertex_anim leaves the list's words (offsets from the list)
    and the animation's data and vertex-list words (offsets from the animation) as read, and makes each word of
    the vertex list, which the file keeps from its part, an offset from the animation: one base for
    anim_move_vertex_main. The record's word at 0x0c, the game object, keeps the object's offset in the game
    object block plus one (`DW2_VAN_GOBJ`, `DW2_VAN_GOBJ_WORD`). Readers changed: anim_move_vertex_main,
    draw_vertex_anim_object_one, draw_event_flag (020_stage.h's VertexAnimObject), vertex_anim_object_clip2,
    slot_A49 (link_van_with_gob), slot_A52, slot_A376, slot_A110, slot_A77, slot_B_event_init (event_flag_off).
  - Decided (agent): the game object's word keeps an offset in the object block, not an index or a side table:
    every game object comes from the one block OpenGobjectFile allocates (pGobjHeapHead; NewGobject), so the
    offset is bounded and needs no new global; plus one so that 0 stays "none".
  - The water (slot_A419, init_water_object): the records' pointers and objects and each {uv, count} pair's uv
    stay the file's offsets from Stg_wtrp; renew_water_anim (slot_B_water_pointer) and draw_water_object_one
    (slot_A97) add the base. water_object_clip2, anim_move_water (slot_A111) and every_stage_anim_renew read
    only numbers. (init_pointer2elements in slot_B_water_pointer views a 4-byte list word as a pointer, but no
    unit calls it.)
  - CClothData::Create (slot_D298), the loader side: the record's seven words (0x2c-0x44) and each packet's data
    word are declared `DW2_REL32`; on x86-64 they keep the target's byte offset from the record itself
    (`DW2_REL_FROM(rec, rec->m)`, `DW2_REL_SET_FROM`, `DW2_REL_WORD`), so the record keeps its 0x48 bytes and
    the packet 16. The 32-bit objects are the same as before. For lane native-m64-types: the cloth classes'
    views of CClothData (CalcNormalVector's m_flags 0x2c, m_quads 0x30; CreateFlagData's 0x2c-0x44 and
    SClothChunk.packet; slot_A283's data 0x40) read these words with DW2_REL_FROM(record, ...) on x86-64, and
    CreateFlagData, which builds a record in memory, stores them with DW2_REL_SET_FROM.
  - Decided (agent): the cloth record's words keep offsets from the record on x86-64 only, like the army table's,
    because their readers are the other lane's views this run: the 32-bit build stays exactly as it is and the
    readers change once, together with their views.
  - Found this run: the data units define as `u_int x[1] = {0}` the many globals the game keeps pointers in at
    run time (Stg_vanip, pGobjHeapHead, unit_group, the scene managers' pointers, ...), and as `u_int x[N]` the
    zero-filled structures whose views hold pointers (the C++ scene arrays, gModelData, Mc2Data, ...). The first
    run typed only tables whose words are pointers in the image; on x86-64 these are 4 bytes where the game
    writes 8, or smaller than their 64-bit views. tools/pc_port/m64_extern_sizes.py compares, from the x86-64
    debug information of every unit of a release's link, each global's definition with the declarations the units
    use: 110 variables in US (108-110 per release) declared larger than defined. `--fix` gives each zero-filled
    one, under `#if <PC> && __SIZEOF_POINTER__ == 8`, `u_int name[W] __attribute__((aligned(16)))`: W the 64-bit
    size where it is exactly twice the PS2 size (pointers), else room to spare (twice plus 16 bytes, or the
    largest view); gHorseInfo/gHorseInfoBack and Mc2Data (region-dependent definitions) by hand. The 32-bit
    build compiles the PS2 text.
  - Decided (agent): room to spare for a zero-filled structure (twice its PS2 size plus 16 bytes) rather than the
    largest 64-bit view measured today: lane native-m64-types is still giving the views their 64-bit layouts, and
    a definition larger than every view costs only memory. Rerun m64_extern_sizes.py after their changes.
  - Declared larger in 32-bit too, so not a 64-bit matter (main's to judge; the 32-bit build keeps them as they
    are, and on x86-64 the zero-filled ones among them got room like the rest: maindata, Fog_inf, g_gsDBuff,
    m_modelArray; icon_sys and dir_to_block hold values, situation_data's and main_gulClutData's definitions
    depend on the release, and none of the four grows with 8-byte pointers): situation_data
    (2296 defined, 2576 viewed), _13CSceneManager$m_modelArray (2060 defined, a CPtrArray<CModelData, 4096> of
    16388 viewed in 131_StageRender), gHorseInfo in US (24576 defined, 32768 viewed by slot_B_smallnext),
    main_gulClutData in EU/FR/DE (19456, viewed with the US size 23040 by slot_A59), maindata (init_comalgo's view
    is 4 bytes longer), icon_sys (+4), dir_to_block (+4), Fog_inf (+8), g_gsDBuff (+16).
- Second run, hand-back tests (branch with main 478f74ce merged, guest, against main's tip built beside it,
  lockstep with DW2_DIGESTREL=1, runs side by side):
  - US Free Mode PASS (12067 ticks compared, 0 differing), 30/30 frames; soak PASS (21204, 0), 30/30 frames;
    opening PASS twice (9389 and 9466 ticks, 0 differing), frames 52/55 and 53/55: frames 1000, 2700 and 2800 differ
    between main's own two runs as well.
  - JP, EU, FR, DE Free Mode PASS (7160, 9557, 9649, 9014 ticks, 0 differing), 30/30 frames each, no crash.
  - The final tree's 32-bit US objects (2070) identical to those of the build the runs used.
  - verify5 over every unit edited this run or including an edited header (151 wave units, 49 legacy): all match
    where they match at main 478f74ce (__8CGrayOutii.c's two functions in eu/fr/de, and four legacy claims there,
    fail at main as well).
  - pointers64.md regenerated (memory_report.py on the merged tree): no "file offset made a pointer" row; "pointer
    kept in an integer" 31 -> 27; data64.md still has no row. layouts64.md and the other generated docs were left
    to their owners (they changed with main's port and the other lane's views).
  - Decided (agent): the default digest is not the measure for a change that moves the image's data (it counts a
    data pointer from the image's start); every A/B of this run compared with DW2_DIGESTREL=1 against the parent
    built beside it, as the run's instructions asked, and not against the stored baselines.
