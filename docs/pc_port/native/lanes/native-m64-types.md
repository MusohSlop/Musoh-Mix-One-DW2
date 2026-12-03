# Lane native-m64-types: 64-bit, one definition per object and the pointer casts in game code

Read first: docs/pc_port/native/lanes/README.md, docs/pc_port/native/HANDOFF.md ("The task" and "Tools"),
NATIVE_PLAN.md sections 1, 13 (Step 9, "64-bit"), 14.3 and 15 and its Progress status block, AGENTS.md's last
section, BUILD_PLAN.md section 5.1, docs/pc_port/native/memory/README.md, [layouts64.md](../memory/layouts64.md),
[pointers64.md](../memory/pointers64.md), docs/pc_port/native/layouts/ (lane native-layouts' typed structures) and
docs/pc_port/cxx_abi.md.

## Where things stand (main e300363f, 2026-12-03)

Steps 1-8 and 10.1-10.3 are done; Step 9 items 1-5 are merged (native-map); main finishes items 6-7 and then
switches the build to `-m64` (pc_link.py, build.sh, the hosts, pc_model.py, abi_shims.py). Daniel decided 64-bit
goes with Step 9 (NATIVE_PLAN 16, decision 5) and to leave the C++ object model (decision 6: `cxx_virtual.py` stays
unless 64-bit needs the compiler's own model; NATIVE_PLAN 14.3 item 2). This lane and lane native-m64-data do the
game-side work the `-m64` build needs. The 32-bit build must stay exactly as it is while you work.

## Goal

1. **One definition per object** (layouts64.md: 559 type names change in 64-bit, 186 have more than one EE size).
   A unit's partial view of an object pads where it does not know the members; with 8-byte pointers the views stop
   agreeing. Under the PC guard, each object that holds pointers gets one shared definition in a header (the full
   layout, from the views and the layouts lane's notes), and every view of it uses that definition or reaches the
   object through named members, not padding; a size assertion with the PS2 size for the 32-bit build (a
   `#if` on `__SIZEOF_POINTER__ == 4` keeps the assertion meaningful for 64-bit, where only the offsets of
   file-backed and digest-hashed fields must stay). Order: the types with the most views and units first (the C++
   scene/model classes: CBaseObj, CBaseModelObj, CCamera, CClothObj, CModelData, ... ; then the C units' Unit,
   UnitGroup (unit_algo_one.c's failing checks), group_info, the frame/motion structures), and the
   146_EulerClothObj pad arrays that go negative in 64-bit.
   The object model: decision 6 stands. If a class cannot get a 64-bit-correct layout under `cxx_virtual.py`'s
   rewrite, write why in the Log and propose (do not do) the smallest change for main.
2. **The pointer casts in game code** (pointers64.md, rows "now (64-bit)", the game units' part: pointer arithmetic
   in an integer, pointer compared or tested as a number, pointer kept in an integer): `uintptr_t` / `intptr_t`,
   pointer types, or `(char *)p + n`, under the PC guard. The rows of kind "file offset made a pointer" and the data
   units belong to lane native-m64-data; port/ rows are main's.
3. **Test** after every commit: build the US PC image 32-bit and run the lockstep Free Mode A/B against main's
   baseline (digest identical, frames 30/30); `verify5.sh` for every edited game unit; and the 64-bit compile
   check (`m64_audit.py layout` / `casts` on the edited units: the views now one size, the rows closed). Before
   handing back: the soak, the opening and the other four releases' Free Mode (`standing5.sh`).
4. Regenerate layouts64.md and pointers64.md (memory_report.py) at the end.

## Files

**native-m64-types owns** the game units' structure definitions and views (the `typedef struct ... ViewNNN` at the
top of units, `include/*.h` structure definitions; a new shared header per subsystem is fine, e.g.
`include/pc/objects.h`), the cast sites of goal 2, layouts64.md and pointers64.md. Shared with native-m64-data:
`include/*.h` (small separate hunks), `memory_report.py`, `m64_audit.py`. Must not edit: `port/` (main's), the
data units (`_data.c`, native-m64-data's), `pc_link.py`, `cxx_virtual.py` (describe a change you need), the hosts.

## Hand-back

Commits on `native-m64-types` (merge main before the final A/B), this file's State, a Progress entry in
NATIVE_PLAN.md on the branch, and a final message: which objects have one definition, what remains, the tests.

## State

- 2026-12-03: lane opened by main from e300363f (branch `native-m64-types`, worktree `..\worktrees\native-m64-types`).
- 2026-12-03, commit 1: tools `m64_views.py` (do the views of one object agree in 64-bit: member offsets from both
  builds' DWARF) and `m64_split.py` (give every view the object's pointers and 64-bit alignments, PS2 text in the
  `#else`). Done: the battle unit (`Unit`, 0x250: 28 of 30 views agree in all five releases; the two left are SDK
  units outside the repository), its motion frame (`Frame`, unit + 0x50: all views agree), `unit_algo_one.c`
  compiles for x86-64 (its size checks pointer-size aware: 0x250/0x280, the group 0x14e0/0x16a0).
- 2026-12-03, commit 2: the unit group (0x14e0) under its 19 type names and the unit records under 9 more (GdUnit,
  MiniPlayer, SgUnit, Soldier, Actor, ...): 33 group views and 39 unit-record views agree in all five releases.
- 2026-12-03, commit 3: the C++ scene/model classes: CBaseObj (8 views), CBaseModelObj/CLightModelObj/CModelObj
  (12-13), CModelData (4), CFixModelObj (3), CSdfReader (4), CPlaneObj2 (2) agree in all five releases; whole
  objects 16-aligned in 64-bit (`--struct-align 16`) so a derived class starts where every view says.
  CTextureManager: 7 of 8 views (one still pads the texture array's begin pointer at 0x4004; find it with
  `vjudge`-style judging of `m64_views.py --type CTextureManager CM2TexManager TextureManager` output).
- 2026-12-03: main merged (099b0fa1) for the hand-back; final tests in the Log; layouts64.md and pointers64.md
  regenerated. **Handed back** (this run ends here; the items below are for the lane's next run).
- **Left after run 1 (run 2's goal; see run 2's own list below):** the other C++ classes m64_views lists (CClothObj and the cloth
  family with 146_EulerClothObj's pad arrays that go negative in 64-bit: give `Tick__14CEulerClothObjf.cpp` and the
  ctor the CPtrArray layouts of 141_ClothObj.h; CCamera, CEffect2D/3D, CLocus, CTexture, CVector3N, the
  CPtrArray templates, CScene00-10), then the C types by units (`m64_views.py` summary, most units first: MainData
  and Main are maindata (native-m64-data's), then Sheet, Model, Gobj, Effect, Entry, FieldCell, Header, Actor,
  Display, Obj, Block, ...; name collisions are common: pick each object's views by size and by reading them), then
  goal 2, the casts of pointers64.md (rows "now (64-bit)", game units). Per object: `m64_views.py --type ...` on
  every release, `m64_split.py` (`--align`, `--struct-align 16` for C++ classes with bases), hand edits for named
  members over pointers, then the 32-bit object comparison, verify5, the A/B.

- 2026-12-03: second run opened by main from 09ee46519 (goal: the "Left" list above, then regenerate the docs).
- 2026-12-03, run 2 commit 1: `m64_views.py` compiles C++ with `-femit-class-debug-always` (a class with virtuals was
  described only in the unit of its key function, so most C++ views were missing: 119 -> 132 types disagreed at
  first) and no longer counts empty views (size 1, or a vtable pointer only) or zero-length markers. The cloth object
  agrees in all its 27 views under 13 names (CClothObj, CEulerClothObj, Cloth, Cloth01-Cloth312): 64-bit layout
  CBaseObj 0x70, m_data 0x70, m_parent 0x78, m_prim 0x80, m_prim2 0x8098, m_pos/m_normal/m_prev 0x100b0/0x100c8/
  0x100e0 (0x18 each), m_scale2 0x100f8, m_collision 0x10110, CClothObj 0x18130 (dsize 0x18128); CEulerClothObj's
  force 0x18140 (16-aligned, as the PS2's 0xc0d0 is), degree 0x18158, interactions 0x18170, calcPerFrame 0x20188,
  scale 0x2018c, size 0x20190. 146_EulerClothObj's Tick and ctor compile for x86-64 (the CPtrArray layouts of
  141_ClothObj.h). Also: CClothData (7 views), CClothObj::CClothPrim, the CPtrArray templates (`int pad[2]` ->
  pointers), CCollisionObject/CCylinderCollisionObject (data pointer 0x248, vptr 0x250, cylinder 0x258), CTexture
  (header pointer; the two GIF environments 16-aligned with their transfer/palette pointers typed: env 0x20 and
  0xa0, size 0x120), CEffect2D, CEulerGlobalInteraction, CBaseObj (every view 16-aligned), CScene00-10 (the vtable
  slot an `int unknown` in eight views). 110 types disagree (US).
- 2026-12-03, run 2 commit 2: CTextureManager (10 views, 39 units; the `int pad[2]` after a pointer array's count
  typed as the begin/end pointers in 13 more units), CModelData (the counts at 0x18-0x20 are ints, as Create has
  them), CBaseModelObj, CLightModelObj (+CEnvelopePrim), CModelObj, CHorseObj (155_HorseObj.h) agree. The model
  family's 64-bit offsets: CBaseObj 0x70; parent 0xf0, motion 0x100, previousMotion 0x118, matrices 0x130, base
  0x140, model 0x148, current 0x150, activeFlag 0x154, fog 0x158; CLightModelObj's part from 0x160 (32-bit 0x124,
  16-aligned): envPrimTable 0x170, envelope 0x178; CModelObj/CHumanObj/CHorseObj parts from 0x190 (32-bit 0x140).
  100 types disagree (US).
- 2026-12-03, run 2 commit 3 (goal 2, first pass): 54 lines in 31 game units and 166_CoreShader.h, the casts of
  pointers64.md's "pointer arithmetic in an integer" (where the sum goes back into a pointer), "pointer compared /
  tested as a number" rows: each integer cast on the line is `__UINTPTR_TYPE__` / `__INTPTR_TYPE__` under the PC guard
  (the compiler's own names for uintptr_t / intptr_t: no header needed in any unit, the same types in 32-bit). The
  casts audit (game units) went from 176 to 119 sites (game_c 76 -> 38, game_cpp 70 -> 56, legacy 26 -> 22, include
  4 -> 3). Left by hand: the sums kept in an integer (`int address = index * 192 + (int)buffer` in
  Update__9CHorseObj, the `reinterpret_cast<unsigned>` model/scene sites of 177_ModelObj, 157_HumanObj, the
  Scene01/02/10 Init position addresses, get_rand_army's `group_address`, SetPobjAddr's `no`, InitTraceData's
  offsets, MakeLocusPacket), long one-line legacy functions (result_refrection.c:20, fobjdata_address.c,
  slot_B_water_pointer.c, slot_F37.c, slot_F41.c), Scene07's `Assign` (`data = (unsigned int)m`), csel's `fog`;
  and every "pointer kept in an integer" row (a field or variable to retype).
- 2026-12-03, run 2 commit 4: the scene object's vtable slot typed in 22 more views (Scene01/205/206/207/207r/243/
  245/246/251/266/282, CScene08's SetupCut6; 10 game and 11 legacy units, two headers); Update__8CScene05's CEffect2D
  and CEffect3D 16-aligned (PAL views). C++ classes still disagreeing, all releases: CHumanObj, CEffect3D;
  CCollisionObject only by vu0LoadMatrix's vptr-less view's size (0x250 -> 0x250 against 0x258: no member moves, no
  array or `new` of that view); PAL's CScene05 only by an empty base class's one byte over the explicit vtable slot
  (no member moves). Types disagreeing: us 99, jp 96, eu/fr/de 102 (at the run's start, with the new compile flag:
  us 132).
- 2026-12-03, run 2 hand-back: main 70845be0b and bf7dd69e2 merged (the latter port/ only); layouts64.md,
  pointers64.md (and cache.md, registers.md, mirrors.md) regenerated by memory_report.py on the merged branch:
  pointers64 227 lines (284 on main with its port rows), "now (64-bit)" 82 (139 on main); layouts 583 type names moved, 189 with several views. **Handed back.**
- **Left (next run of this lane, in this order):** CHumanObj (slot_F266's flat view and packet_cursor's
  weapons[]: CModelObj elements 0x190 apart in 64-bit) and CEffect3D (its smoke/plane/lens arrays: 16-aligned vector
  data around model and owner pointers; design the canonical layout from slot_G02, AddPlanePacket and
  CheckLenzFlareDisp first); then the C types by units (`m64_views.py` summary: Sheet first: a `next` pointer at 0x08
  that 13 views cover with `header[16]`/`first`/`prefix`, the 8-byte tail at 0x268 that 0x270-sized views leave to
  alignment, and 11 of its views in units outside the repository; then Model, Gobj, Matrix, Evrob, Motion, Army,
  Vertex, Effect, Entry, FieldCell, ...; MainData/Main and Group/group_info stay native-m64-data's); then goal 2's
  rest: the sums kept in integers and the "pointer kept in an integer" rows (retype the variable or field), the long
  one-line legacy functions.
- **For main:** units of the PC link outside the repository (artifacts/sdk_assisted, main's guest copy) that hold
  Sheet views m64_split cannot edit: E410_vertices.c, E411_vertices.c, E412_splitparams.c, E413_stores.c,
  E414_natural.c, C364_lensflare.c, C368_hexpoli.c, rambuwa0_tail01.c, rambuwa1_schedule07.c, rambuwa2_family.c,
  rambuwa3_family.c, csel_poli_index.c (and the four of the first run). The vtable entries of `155_HorseObj.h`
  (`HorseVEntry {short delta, short index, void (*func)}`, read as `vtable[10]`) need cxx_virtual.py's tables to keep
  that entry layout in 64-bit (16 bytes an entry).
- **For lane native-m64-data (CClothData's loader):** CClothData in 64-bit (every view agrees): 0x00-0x2c as in the
  file (ints and floats, unchanged), then the pointers 8 bytes each from 0x30: m_flags 0x30, m_quads 0x38,
  m_basePos 0x40, m_baseNormal 0x48, m_weights 0x50, m_tex 0x58, m_collision 0x60; size 0x68. SClothTex: addr 0x00
  (8), size 0x08, pad 0x0c (6), texture 0x12; size 0x18 (32-bit: 0x10, texture 0x0e). If CreateFromSDF lays the
  file over the object, the pointer words are file offsets that it must widen into these slots.

- 2026-12-03: both 64-bit lanes' second runs merged into main (0b1a0149, f7abc34d). **Third run opened by main from
  main's merge** (native-m64-data is done as a lane; its leftovers are this run's). Goal, in this order:
  1. CHumanObj, CEffect3D (the "Left" list above).
  2. native-m64-data's hand-off: the cloth classes' views read CClothData's record words with `DW2_REL_FROM` and
     `CreateFromFlagData` stores them with `DW2_REL_SET_FROM` (include/dw2_fileptr.h; the record's words are
     offsets from the record on x86-64); the game-object views (`Obj` with its `next` pointer; `StageModel` pads
     over it) agree; `init_comalgo`'s `AdvanceRecord` keeps a pointer in an unsigned int; slot_A49 and slot_A56
     step through `unit_group` by 5344 (0x14e0) bytes where a group is 0x16a0 on x86-64 (`sizeof`, or a
     pointer-size-aware constant under the guard). Then re-run `tools/pc_port/m64_extern_sizes.py` (native-m64-data's
     tool: data units' globals sized for x86-64) and apply its `--fix` if the views changed a size.
  3. The C types by units (Sheet first, then Model, Gobj, Matrix, Evrob, Motion, Army, Vertex, Effect, Entry,
     FieldCell, ...), then goal 2's rest (the sums kept in integers, the "pointer kept in an integer" rows, the long
     one-line legacy functions).
  - **Decided (main): the SDK-assisted units stay outside the repository** (they are the matching project's own
    archive, `artifacts/sdk_assisted`, which verify_all and rebuild_sdk_assisted build from). Their PC changes are
    entries in `PC_SDK_PATCH` in `tools/pc_port/pc_syntax.py` (the existing mechanism: text replaced in the PC
    compile's copy only, each old text present exactly once or the build stops), so the PS2 match cannot move. This
    lane may edit `PC_SDK_PATCH` for the Sheet/Unit/group views of the 16 units listed above (E410-E414, C364, C368,
    rambuwa0-3, csel_poli_index, shift_same_lifetimes, set_damage_effects, player_move_pointer,
    battle_archer_direct); `m64_split.py --patch` output can be turned into such pairs.
  - **Decided (main): this lane may edit `tools/pc_port/cxx_virtual.py`** for `155_HorseObj.h`'s vtable entries
    (`HorseVEntry {short delta, short index, void (*func)}` read as `vtable[10]`: in 64-bit the tables must keep
    that entry layout, 16 bytes an entry, 32-bit output byte-identical). Lane native-m64-port owns pc_link.py,
    pc_model.py, abi_shims.py and the hosts; describe anything needed there in the hand-back.
  - Tests as in runs 1-2: the 32-bit objects byte-identical to main's (debug stripped) where only views change;
    otherwise the lockstep A/B against main's tree built beside (`DW2_DIGESTREL=1` both sides when the image's data
    moves); verify5 for every edited game unit; `m64_views.py` per release; at the end the soak, the opening and
    standing5's four other releases, and memory_report.py.
- 2026-12-03, run 3 commit 1 (2fb420d3): **CHumanObj** (the flat views name the second motion's data pointer at
  0x140: weapons at 0x1b0 on x86-64, 0x190 apart) and **CEffect3D** (0xd150; 0xd4c0 on x86-64: include/
  dw2_effect3d.h lays out the vtable pointer at 0x5c, the 40 smoke objects' models at 0x7100 with 16-aligned
  positions, the plane owners at 0xc894, the lens flare's objects at 0xcd38, the plane and indelible arrays
  16-aligned; CBaseScene::Create's view, AddPlanePacket, plane.h, slot_A261, slot_G02 use it) agree.
- run 3 commit 2 (8dd5c588), native-m64-data's hand-off: the cloth record's C++ views read and store its seven
  pointer words through `DW2_REL32_IN(T, OFF)` (include/dw2_fileptr.h: on x86-64 a 4-byte word that converts to and
  is assigned from the T *, the record being the member's address less OFF; the PS2 function bodies unchanged),
  141_ClothObj.h, CreateFlagData, CalcNormalVector, CEulerClothObj's Tick and ctor, AddChunk, slot_A283; a texture
  packet's data word is now an offset from the packet (slot_D298). The game object (0xa0; 0xb0: prev, next, pobj at
  0x00/0x08/0x10) named so in 058_mobcon.h, 059_evefunc.h, 020_stage.h's StageModel, slot_A49/A52/A376's Obj,
  slot_B_cobjothers, the GObject views (slot_E90/E91/E118/E119, start_event_fire_tent). slot_A49/A56 step through
  unit_group by 0x16a0 on x86-64 and read the leader's status at 0x78. init_comalgo's AdvanceRecord was already
  widened (run 2). m64_extern_sizes.py: nothing new (the three known variables).
- run 3 commit 3 (2567562d): **Sheet** (0x270; 0x280 on x86-64): the list node's next/prev at 0x08/0x0c named, the
  packets 16-aligned at 0x10 (0x20), draw at 0x278, the PS2's 8-byte tail only alignment; 30 views (65 units) agree,
  18 of them in SDK-assisted units through PC_SDK_PATCH pairs (pc_syntax.py; the rambuwa units' types.h inlined).
- run 3 commit 4 (ce3f99c9): the battle unit and group views of the four SDK-assisted units of run 1 (PC_SDK_PATCH).
- 155_HorseObj.h's vtable entries needed no change: `HorseVEntry {short, short, void (*)}` and cxx_virtual.py's
  `struct __dw2_vte {short, short, void *}` are both 16 bytes with the function at 8 on x86-64, and the data units
  define `_vt$9CHorseObj` as `struct __dw2_vte[11]` (native-m64-data); cxx_virtual.py is unchanged.
- run 3 commit 5: goal 2, the sums kept in integers: the matrix/packet address helpers of 155_HorseObj,
  157_HumanObj, 177_ModelObj (four AddChunk/Update units, AddChunkShadowPacket), 182_TextureManager's Create,
  the Scene01/02/10 position addresses, MakeLocusPacket, SetLightWithLocal, result_refrection keep the address in
  `__UINTPTR_TYPE__` / `__INTPTR_TYPE__` under the PC guard; 123_Scene07.h's MotionData207/Motion207 data words typed
  as pointers.
- run 3 hand-back (main fe2941d25 merged in, 986c0a91): five releases' 32-bit objects identical to main's tree
  (fe2941d25 built beside: us 2042, jp 2010, eu/fr/de 2055 units, 0 failed each; one object differs per release,
  InitOpening, only by its anonymous-namespace tag), so no lockstep run was needed; m64_views: types disagreeing
  us 99 -> 83, jp 96 -> 82, eu/fr/de 102 -> 85 (none of this run's objects among them; Gobject's one "hidden
  pointer" is general_object_clip2's union `{int number; void *address}`, no member moves); layouts64.md and
  pointers64.md regenerated (memory_report.py on the merged tree: pointers64 190 lines, "now (64-bit)" 47, 82 at
  run 2's end; 541 type names moved, 189 with several views). **Handed back.**
- **Left (next run, in this order):** the other list objects that share Sheet's list node (next/prev at 0x08/0x0c,
  data after it: `Effect` 29 views, `SplashSheet`, `Evrob`, slot_B_listcontrol's Cont/Vu/Ev, RambuEffect in
  029_effect.h, whose 0x10 holds u16 data, not packets); then the C types by units (Model, Matrix, Motion, Army,
  Entry, FieldCell, Header, Actor, Display, ...; `Unit`/`Object`/`Obj` are several objects each: pick by size);
  EventState (slot_E91's ships[] pointer array at 928); the collision object Cobj (`Gobj *link` at 0x0c); goal 2's
  rest: 82 game sites, most of them the DMA path's packet words (`p[1] = (u32)pointer`, main's with Step 6), and the
  long one-line legacy functions (fobjdata_address, slot_B_water_pointer, slot_F37, slot_F41, slot_F47/F48's
  ref_prim, slot_F61), set_effects' M2C_FIELD reads, SetPobjAddr's `no = (int)g->pobj`, InitTraceData's offsetof.
- **For main:** cache.md, mirrors.md and registers.md came out different from the branch's copies when
  memory_report.py ran on the merged tree (main's to regenerate; this lane committed only layouts64.md and
  pointers64.md). The DMA path's packet words in game C++ (AddChunk's `packet[1]`, 177_ModelObj's `p[1]`,
  166_CoreShader) truncate on x86-64 when `dw2_scene_on()` is off.
- 2026-12-03: run 3 merged into main (81e34a85). Main's checks before the merge: the 32-bit objects of main and the
  branch in five releases (guest, debug stripped): identical but InitOpening, whose disassembly with the
  `dw2_anon_` tag masked is identical; a read-only review of the diff (guards and PS2 text, every new PC_SDK_PATCH
  pair applied to its archive file, the cloth design): no rule broken, three 64-bit views missed, each confirmed by a
  second reader. **First in the next run:** (1) `Data309` in slot_D311.cpp:9 (RecoverInitialState__9CClothObj) and
  slot_D319.cpp:10 (Activate__9CClothObjb), cloth-record views with plain pointers (flags, positions, normals) where
  CClothData has `DW2_REL32_IN` words at 0x2c/0x34/0x38; (2) `Packet312` in slot_D324.cpp:3
  (AddChunkShadowPacket__9CClothObj, ShadowPC), the texture packet's view with `U *data` where the packet's word is
  an offset from the packet (slot_D298, SClothTex); (3) four game-object views in the PS2 layout: slot_E195.c:1
  (`GObj`), slot_E266.c:1 (`Object`), init_effect_data.c:14-19 (`FireGobj`), slot_B_event_init.c:3
  (`EventObject`, its flags at 0x1c, ORed in the PC branch through `DW2_VAN_GOBJ`), against prev/next/pobj at
  0x00/0x08/0x10 and the type/group byte at 0x27, flags at 0x28 on x86-64.
- 2026-12-03: **fourth run opened by main from ee79a9f51** (goal: main's three missed views above, then run 3's "Left"
  list).
- run 4 commit 1: **main's three missed views**: `Data309` (slot_D311, slot_D319) reads CClothData's words through
  `DW2_REL32_IN` at 0x2c-0x38 as 141_ClothObj.h does; `Packet312` (slot_D324) names the packet's data word
  `DW2_REL32_IN(U, 0)` (an offset from the packet), the DMA path's word `(__UINTPTR_TYPE__)(U *)` as in AddChunk;
  the four game-object views (slot_E195's GObj, slot_E266's Object with its vectors 16-aligned from 0x20,
  init_effect_data's FireGobj, slot_B_event_init's EventObject) have prev/next/pobj at 0x00/0x08/0x10. **The effect
  lists' objects** (include/dw2_listobj.h): every object getList hands out starts with the list node (0x18 bytes on
  x86-64) and its data 16-aligned at 0x20; each pool's callbacks sit at one x86-64 offset for every kind in it
  (sheet/effect/light 0x270/0x278, element 0x280; vu1 part 0xb68/0xb70, 0xb80; cont/event cont 0x80, 0x90; event
  robot 0x2c0/0x2c8, 0x2d0), and getList's element types, AllocListBuff's and clearList's sizes follow (the z-sort
  list and the event robot table cleared by `sizeof`). The event robot is the list node and the battle unit at 0x20
  (unit_algo_one.c's Unit layout; its frame is 048_event.h's EvMotion, run 1's Frame): 048_event.h, 059_evefunc.h
  (Evrob, EvrobAim, EvrobModel, EVROB_AIM/EVROB_MODEL at 0x20/0x70), _SetEvScheduler, slot_C100/C104, slot_D31,
  slot_E225/SetEvSandSmoke0 (the robot's reference position 0x1b0 at 0x1e0), slot_E229, slot_B_weapon_evrob,
  g_InitEvBlast. Views changed: the 029/035/043/048/059/061/062/063 headers, 21 game C units, 42 legacy units (5 in
  slot-B/build), and 33 SDK-assisted units through PC_SDK_PATCH pairs (their headers E423/E425/E432_types.h,
  event_vu_types.h, event_vu_extended.h, E421/E422_types.h, hit/mark_order_types.h inlined, so changed, in the PC
  copy; the game object `EventModel` of the event sheets with them). `m64_views.py --keep-all` keeps every type's
  views (to find one object under other names). **The event state** `_sMotEveData` (059_evefunc.h's MotEveData,
  0x800; 0x9f0 on x86-64): its ship pointers (0x3a0), the catapults' objects, a text cursor at 0x6b4 (slot_E165) and a
  pointer at 0x7cc (slot_D27, slot_E420) besides the event files' and work pointers, named in its 18 views under 11
  names (EventState, EventData, EventData13/27/37, MotionEventData, Mot19, Event45, MotionEvents, the anonymous views
  of slot_E265/E266/E269); g_InitEventData clears the ship pointers as pointers. **The collision object** (Cobject,
  0x60; 0x80 on x86-64: prev, next, poly, link, polygons at 0x00-0x10, its vectors 16-aligned from 0x20): Cobj
  (CheckHitBrokenObject, 058_mobcon.h, slot_B_cobjlist, slot_B_cobjothers), 036_collisionf.h's CollisionObject,
  040_cobcon.h's Object. Goal 2: SetPobjAddr's object number, InitTraceData's offsets (`__builtin_offsetof`),
  set_u_info's dead use and the crystal's GS page word read through `__INTPTR_TYPE__`.
- run 4 hand-back (main f98bbc800 merged in, 887d206d1; slot_D324's DMA-path word went back to the PS2 text, now
  inside main's PS2-only packet path): five releases' 32-bit objects identical to main's tree (this branch's diff
  against main reversed, guest, debug stripped: us 2042, jp 2010, eu/fr/de 2055 units, 0 failed each; only
  InitOpening's anonymous-namespace tag differs, its disassembly with the tag masked identical), so no lockstep run;
  verify5 (above and after the merge: CRYSTAL_MakeCubePacket, slot_D324) as in the commit; m64_views: types
  disagreeing us 83 -> 81, jp 82 -> 80, eu/fr/de 85 -> 84 (the list objects' kinds are different type names, checked
  by offset against include/dw2_listobj.h instead); memory_report.py on the merged tree: pointers64 150 lines,
  "now (64-bit)" 47 -> 25; 560 type names moved, 182 with several views (layouts64.md and pointers64.md committed).
  **Handed back.**
- **Left (next run, in this order):** the display model (0x21e0 a unit, `Display`/`DisplayModel`/`Disp`/`MdlUnit`/
  `DispModel`/... 38 views under ~25 names: pointers at 0x08-0x1c, two weapon sides at 0x3b0 and 0x1270 (stride
  0xec0, range and model pointers at +0xeb0/+0xeb4; the side's `locus` may hold more), the face motions' data pointers
  at 0x2148 + 0x20 i, Disp's screen vector 16-aligned at 0x30): design its canonical x86-64 layout first, then
  slot_D31's `model + 0x2140` (the faces) pointer-size aware; then the other C types (Model, Matrix, Motion, Army,
  Entry, FieldCell, Header, Actor, ...; one name is often several objects: pick by size and units); goal 2's rest
  (pointers64.md "now (64-bit)" 25 rows: set_effects' M2C_FIELD reads, the long one-line legacy functions,
  fobjdata_address, slot_B_water_pointer, slot_F37/F41/F47/F48/F61).
- **For main (or lane native-m64-port):** the data units' definitions behind these objects need their x86-64 room,
  and m64_extern_sizes.py does not see them (they are `static` in the data units): 043_miyalist/_data.c's list
  globals (SheetObjStack ... EndOfEvContObj, `static u_char X[4]`, are pointers: 8 bytes) and ZsortEffectObj (800
  pointers: 6400 bytes, clearList now clears `800 * sizeof(void *)`), 059_evefunc/_data.c's `_sMotEveData` (2048 ->
  at least 0x9f8: MotEveData is 0x9f0 on x86-64, one view's tail 0x9f8). cache.md differs from a regeneration on the
  merged tree only by native-initwords' moved line numbers (main's to regenerate).

## How to run the two tools (on the guest, in a `guest.sh` copy)

    python3 tools/pc_port/m64_views.py --out $OUT/v [--region r] [--type NAME ...]     # findings per type name
    python3 tools/pc_port/m64_split.py --views $OUT/v/views64.json --type 'NAME[:SIZES] ...' [--add OFF ...] \
        [--align] [--align-at OFF[:N] ...] [--struct-align 16] --write PRISTINE --patch X.diff

`m64_views.py` keeps every view only for the names given with `--type` (and for names with findings); to judge
several names as one object, merge their `distinct` views and call `m64_views.judge` on them.

One object can have several type names and one name several objects: pick the views by name and 32-bit size.
Run the split once per release's views (a region's own definitions), in place, then diff against PRISTINE and
`git apply` the diff on the Windows side. The 32-bit proof: every object of the US link identical with the debug
information stripped (objcopy --strip-debug; objdump -dr -s) before and after.

## Log

- Decided (agent), 2026-12-03: **"one definition per object" is done as views that agree, not one header per
  object.** The views name the same offsets with different names (unit_algo_one's `kind` is 0x1b, the header's
  0x16), so one shared definition would mean rewriting every function body that uses them. Instead each view gets,
  under the PC guard, every pointer of the object as a pointer member (`void *dw2_pXX` split out of its padding)
  and the 64-bit alignments the most aligned view has (`char dw2_aXX[0] __attribute__((aligned(16 in 64-bit, 1 in
  32-bit)))`), so every view gives every member the same 64-bit offset; `m64_views.py` proves it per object and
  release. The 32-bit layout is untouched (proved by identical objects). The object's pointer list is the union of
  what its views name; a pointer no view names stays unknown (the casts audit and the -m64 survey catch those).
- Decided (agent), 2026-12-03: the canonical 64-bit layout aligns where any view aligns (a VU vector read through
  that view may be loaded with an aligned SSE move); the markers only add alignment in 64-bit.
- Decided (agent), 2026-12-03: `Group` / `group_info` (the army table, 0x50 per group, saved by `save_comalgo` into
  the suspend block) and `maindata` are file-backed/saved or digest-hashed structures: lane native-m64-data's
  (its brief keeps maindata's layout). This lane leaves their pointer fields alone.
- 2026-12-03: four units of the PC link compile from `artifacts/sdk_assisted` (outside the repository, main's
  guest copy): `shift_same_lifetimes.c`, `set_damage_effects.c` (the unit), `player_move_pointer.c`,
  `battle_archer_direct.c` (the unit group); their views still pad over the unit's pointers. Main's to change (or
  to move into the repository); the pointer lists are in this file's State (unit: 0x70-0x88, 0x1fc, 0x21c,
  alignments 0x90 and 0x1a0; group: the same per 0x250 element and 0x14dc).
- Decided (agent), 2026-12-03: C++ classes are aligned to 16 as a whole in 64-bit (a zero-length marker as the
  first member, `--struct-align 16`): views disagreed on whether CBaseObj is 16-aligned (0x68 or 0x70 in 64-bit),
  and with a non-POD base a derived class's first member goes into the base's tail padding, so only a uniform
  object alignment gives every derived view the same member offsets.
- Decided (agent), 2026-12-03: a view that names a pointer slot as a number (slot_F110's `int current` set to 0,
  slot_F66's `unsigned data[12]`) gets the pointer type in its PC branch, with the same stores in the same order
  (the 32-bit objects stay identical).
- Decided (agent), 2026-12-03: the 32-bit proof per commit is object identity (all 2094 US objects byte-identical
  in code and data with the debug information stripped, against main's tree) besides the Free Mode A/B; at the
  hand-back the same object comparison runs for all five releases against main's tree at the merge, and the other
  four releases' standing Free Mode runs on this build (record mode: no main baseline exists at
  ~/dw2-baselines/native; the discs read in place from main's /tmp/maingf instead of copying 2 GB onto the tmpfs).
- 2026-12-03, hand-back tests (branch with main 099b0fa1 merged, guest):
  - 32-bit, five releases: pc_link of this branch and of main's tree, 0 failed each (us 2042, jp 2010, eu/fr/de
    2055 units); every object identical with the debug information stripped but one per release:
    InitOpening (135_OpeningManager), whose only difference is its anonymous-namespace tag `dw2_anon_<sha1 of the
    preprocessed text>` (pc_model.py), changed because 168_SceneManager.h's text changed; the code is the same.
  - US Free Mode, lockstep: against main's 620c06595 baseline PASS (9762 common ticks, 0 differing), 30/30 frames;
    against main's build of the same tree run back to back PASS (12294 ticks, 0 differing), 30/30 frames. (A first
    run taken while the audits loaded the guest showed two short windows; main's build, run twice, and this
    branch's, run again, are the same tick for tick.)
  - US soak (700 s): 30/30 frames; the digest differs from the 620c06595 baseline at ticks 16172-16185 and
    16416-16429, and **main's own build of 099b0fa1 differs from that baseline at exactly the same ticks**, while
    this branch and main's build are equal tick for tick (24536 ticks compared, 0 differing): the baseline's, not
    this lane's (main: re-record the soak baseline, or look at those windows).
  - Opening (420 s, no pad): 55/55 frames identical to e300363f's; the digest from tick 5573 on differs as main
    documented for 620c0659 (the data moved; proved by main's dumps).
  - standing5 free (record mode, this build) jp/eu/fr/de: PASS each (9018/9059/9015/9088 ticks, 30 frames, no float
    trap).
  - layouts64.md and pointers64.md regenerated (memory_report.py on the merged tree): pointers64 319 rows, "now
    (64-bit)" 175; unit_algo_one.c no longer among the units that do not compile for x86-64.
- Decided (agent), 2026-12-03 (run 2): **a member that the views name as a number where another view has a pointer
  gets the pointer type in its PC branch when nothing reads it as a number** (CVector3N's `int m_count, m_pad` over
  the end pointer: `CVector *m_end; int m_count`, the count where 141_ClothObj.h has it; CClothData's `int m_44`;
  the scenes' `int unknown` vtable slot). Where a body reads it as a number (CScene00's `state`, which Update
  switches on, against `CHumanObj *actor` in the static-init unit), the number wins and the other view gets `int`.
- Decided (agent), 2026-12-03 (run 2): **a GIF packet inside an object stays 16-aligned in 64-bit** (CTexture's two
  register environments): the port reads it qword by qword; the pointers after its tag and registers grow.
- Decided (agent), 2026-12-03 (run 2): **the cloth object's derived part starts 16-aligned** (CEulerClothObj's
  force at 0x18140): the PS2's 0xc0d0 is CClothObj's 0xc0c4 rounded to its 16-byte alignment, and the views that pad
  through those 12 bytes keep them.
- Decided (agent), 2026-12-03 (run 2): an `#if` PC block that only adds a member (a zero-length alignment marker,
  a named padding word) inside a class is used where duplicating a long class would add nothing: the PS2's
  preprocessed text is unchanged (verify5 proves the match).
- Decided (agent), 2026-12-03 (run 2): **a pointer cast is widened only where the result goes back into a pointer
  (or is compared or tested)**: `(unsigned int)p` -> `(__UINTPTR_TYPE__)p` on such lines, every integer cast on the
  line alike (an int offset widened to the pointer's size adds the same way; `sizeof(int)` is not touched). Where the
  sum is kept in an `int` variable or field, widening the cast alone would hide the truncation from the casts audit,
  so those stay for a retyping by hand.
- 2026-12-03 (run 2): verify5 failures that are the same at the parent 09ee46519: `slot_E135` (draw_stagesel,
  MISMATCH @0x24) in fr/de; `slot_D287` (Update__8CScene10,
  MISMATCH @0x230) in eu/fr/de; `SetFlash__9CEffect2D.cpp` and `Update__9CEffect2D.cpp` in eu/fr/de.
- 2026-12-03: `check_jump_attack.c` fails verify5 in us/eu/fr/de at the parent as well (the function is gone in
  those releases); the legacy picks give the same counts at the parent (jp/us 18, eu/fr 16, de 15 exact).
- Run 3, 2026-12-03: a second agent edited this worktree for a few minutes at the run's start (dw2_fileptr.h got a
  `DW2_SELF32` design, then went back to this run's text); reported to main; this run kept its own design.
- Decided (agent), run 3: **CEffect3D's smoke objects keep their positions 16-aligned in 64-bit** (0x60 an object,
  not 0x58): on the PS2 the four positions follow the model pointer and type at 0x10, the place a
  `sceVu0FVECTOR pos[4]` takes; nothing else reads them, so the safe reading costs 0x100 bytes.
- Decided (agent), run 3: **the cloth record's C++ views use a member type that converts** (`DW2_REL32_IN(T, OFF)`,
  a template under `__SIZEOF_POINTER__ == 8` in C++ only) instead of rewriting their bodies with `DW2_REL_FROM`:
  the bodies (141_ClothObj.h's inline accessors, CreateFlagData's stores, GetCurrentFixedVertex, Update's packet
  macros) then stay the PS2 text, and the 32-bit build sees the plain pointers (objects identical).
- Decided (agent), run 3: **a cloth texture packet's data word keeps its target's offset from the packet**, not from
  the record (slot_D298 changed: `DW2_REL_SET_FROM(p, ...)`): its readers (SClothTex::VertexCount, Update's packet
  macros, AddChunk) hold only the packet; the 32-bit build is unchanged.
- Decided (agent), run 3: **the game object's word at 0x08 (`pobj`) is a pointer in every view** (general_object_
  clip2's union `{number, address}` and OpenGobjectFile's view name it so): 0xb0 bytes on x86-64.
- Decided (agent), run 3: **Sheet's 64-bit layout is 0x280 bytes, the 8 bytes after draw only the PS2's
  alignment** (the views that end at draw are 0x270 on the PS2 too); 029_effect.h's `tail` and g_SetEffectFixFire's
  are `16 - 2 * sizeof(void *)` bytes, so no view needs a tail added.
- Decided (agent), run 3: the SDK-assisted units' PC_SDK_PATCH pairs are added after the table
  (`PC_SDK_PATCH.setdefault(name, []).extend(pairs)`), so units that already had a pair keep it; a unit whose
  view is in an included header (the rambuwa units' slot-B/types.h) gets the header's text inlined in place of
  its `#include` (the PC copy only).
- Decided (agent), run 3: Army656 (battle_archer_direct's group view) keeps one padding array before its leader
  pointer (0x1690 on x86-64; the view 0x16a0 like the group): only `army->leader` is read, so the judge's "hidden
  pointer" findings for it are about padding, no member moves.
- 2026-12-03 (run 3): verify5 failure that is the same at the parent d86ee5ce3: `slot_E193` (InitEventFogOne,
  MISMATCH @0x18c) in eu/fr/de.
- Decided (agent), run 4: **the effect lists' objects share one header layout and per-pool callback offsets**
  (include/dw2_listobj.h): the list node is 0x18 bytes on x86-64 and every kind's data starts 16-aligned at 0x20
  (PS2 0x10 + 0x10: the views' vectors at 0x20, 0x30, ... keep their alignment); set_List_control and
  draw_List_control call every object of a list through one callback offset, so a pool's callbacks sit after its
  kind with the most pointers (cont: 0x80, after the event scheduler's, fog stage's and ship object's two pointers
  at 0x70/0x78), and a kind with fewer pads up to them in 64-bit only. The pools' elements are those objects rounded
  to 16 (getList's element types, AllocListBuff, clearList), as many elements as on the PS2.
- Decided (agent), run 4: **a splash sheet's 4 unused bytes after its ship part (or target) pointer at 0x254 are not
  kept on x86-64** (every view pads them, none names them), so the sheet pool's callbacks stay where run 3's Sheet has
  them (0x270/0x278) instead of moving every sheet view's tail; the pointer then covers the bytes Sheet's `length`
  float has there (on the PS2 its 0x254 word did the same).
- Decided (agent), run 4: **the splash ship's word at 0x5c is a pointer's room** on x86-64 (slot_E233 stores the
  type there before the ship model's pointer, 061_eveffect.h's ShipObject, replaces it): its int in the low half of
  the 8 bytes at 0x70.
- Decided (agent), run 4: **the event robot is the list node and the battle unit**: its model at 0x10 has the unit's
  layout (pointers at 0x70-0x88, 0x1fc, 0x21c; 16-aligned from 0x90 and 0x1a0), so the robot's views take
  unit_algo_one.c's x86-64 offsets plus 0x20 (EVROB_AIM 0x20, EVROB_MODEL 0x70, the reference position 0x1e0, the
  parameters 0x2a0, the callbacks 0x2c0); tail-only views (EvrobObj, Ev, WeaponObject, EvRobot) keep one padding
  sized for each build rather than every unit pointer.
- Decided (agent), run 4: slot_E302's `Effect60` (one PS2 struct over the fire table's game objects and over the falls
  and splash ship objects) is two views in its PC branch, the function text the PS2's.
- Decided (agent), run 4: views in SDK-assisted headers are changed by inlining the header's text, changed, in place
  of its `#include` in the PC copy (run 3's rambuwa way); the inlined texts are checked equal to the archive's.
- Decided (agent), run 4: **the event state's words at 0x6b4 and 0x7cc are pointers** (slot_E165 reads its text
  cursor there, slot_D27/slot_E420 a pointer at 0x7cc), so MotEveData names them in its PC branch.
