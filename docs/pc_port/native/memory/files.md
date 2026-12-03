# Structures read from disc or laid over a buffer

Written by hand (lane native-memory, 2026-12-02) from the "file offset made a pointer" and "pointer kept in an
integer" rows of [pointers64.md](pointers64.md), the loaders they are in, and the x86-64 layout probe
([layouts64.md](layouts64.md)). The PS2 size is the EE compiler's (the 32-bit PC build has the same, which the
assertions prove where there is one). "Pointer fields" are the 32-bit words the loader turns from a file offset
into a pointer in place, or that hold a pointer in a file-shaped record. Proposed change for every row, per
BUILD_PLAN.md 5.1: the field stays 32 bits and keeps the offset; a macro `DW2_FILE_PTR(base, field)` (the field
itself on the PS2, `(T *)((char *)base + field)` on the PC) is used where it is read, and the relocating loop
leaves the field alone under the PC guard. None of it waits for Step 6; all of it is needed for 64-bit only (the
32-bit PC build is exact as it is).

## State after lane native-m64-data (2026-12-03)

On the PC a word of a file's layout that the PS2 code turns into a pointer keeps an offset, and its readers add the
base with `DW2_FILE_PTR(T, base, off)` (include/dw2_fileptr.h; a signed 32-bit offset). Every relocator of a
structure is changed in every release's source (JP/US and EU/FR/DE can link different units: init_stage_model is
slot_A173 in JP/US), and every reader found (grep of the PC link's units in all five releases).

Second run: where the record is saved whole or hashed by the tick digest (the army table, algo_buff), or where its
readers are another lane's views (the cloth record), the word is declared `DW2_REL32(T)`: the plain pointer on the
32-bit PC (the same objects as before), a 4-byte offset on x86-64 (include/dw2_fileptr.h).

| Row | State |
| --- | --- |
| `init_vertex_anim` | **done** (second run): items kept from Stg_vanip, data and the vertex list from the animation, and each vertex-list word, which the file keeps from its part, made an offset from the animation (one base); the record's 0x0c word, which `link_van_with_gob` (slot_A49) fills, keeps the game object's offset in the game-object block plus one (`DW2_VAN_GOBJ`: every game object comes from pGobjHeapHead's block). Readers changed: anim_move_vertex_main, draw_vertex_anim_object_one and draw_event_flag (020_stage.h's VertexAnimObject), vertex_anim_object_clip2, slot_A49/A52/A376/A110/A77, slot_B_event_init (event_flag_off). |
| `init_briefing_object` | **done** (533cfe66): groups from the file, ObjectEntry.data from its group, kept; draw_briefing_object adds them; the assertions hold under -m64. |
| `InitSelectCharaModels` | **done** (983c821e): the header's two words kept (set_draw_model, init_draw_model read them), MotionEntry.param kept as the set's offset from its entry (set_motion). SelectModelItem is not file layout (the model's item array): asserted only with 4-byte pointers. |
| `init_event_motion` | **done** (983c821e): EventMotEnt is a MotionEntry; its param the stream's offset from the entry. |
| `init_motion_data2` | **done** (983c821e): as InitSelectCharaModels (set_motion is the only reader of param). |
| `init_texture_anim` | **done** (170b5fe7): each span keeps its offset from Stg_free_objp; anim_move_texture_main adds it. |
| `init_water_object` | **done** (second run, slot_A419): a record's pointers and objects and each {uv, count} pair's uv stay the file's offsets from Stg_wtrp; renew_water_anim (slot_B_water_pointer) and draw_water_object_one (slot_A97) add it. water_object_clip2, anim_move_water (slot_A111) and every_stage_anim_renew read numbers only. (init_pointer2elements, beside renew_water_anim, views a list word as a pointer but no unit calls it.) |
| `init_all_free_object_data`, `initialize_model`, `init_free_model_data` | **done** (533cfe66): list offsets from the table, packet offsets from their list; include/020_stage.h's StageRefEntry/StageFreeObjects are offsets under the PC guard; readers draw_general_object_one, draw_model2 (the item models), draw_event_flag (free-object part), draw_briefing_stage (slot_A123). |
| `setup_model` | **done** (983c821e), with the same header relocated by init_select_model, init_stage_model (024_ddinit and slot_A173) and InitResultModel (slot_A191). The item arrays the loaders build (the model's own memory) now hold a typed pointer and are sized by their type; their readers' views (ModelItem, nheader in port/src/native_model.c) are lane native-m64-types' and main's. |
| `set_draw_model` | **done** (983c821e), and init_draw_model (slot_A177), the second reader of the header's bone table. |
| `CClothData::Create` | **loader done** (second run, slot_D298): the record's seven words (0x2c-0x44) and each packet's data word are `DW2_REL32`; on x86-64 they keep the target's byte offset from the record (`DW2_REL_FROM`, `DW2_REL_SET_FROM`), so the record keeps 0x48 bytes and a packet 16; the 32-bit objects are unchanged. **Readers: lane native-m64-types** (the cloth classes' views: CalcNormalVector, CEulerClothObj, slot_A283's SetTextureID, and CreateFlagData, which builds a record in memory and must store with DW2_REL_SET_FROM). |
| `CTexture::WriteFrameBuffer` | **done** (983c821e): `&env[context]` and char * arithmetic; not a file structure (an offset inside the object). |
| `LoadClut0`, `LoadTim2Clt`, `LoadPixel` | **done** (983c821e): char * arithmetic on the tables. |
| `MotionData207` | **not this lane's** (decided): a view of an in-memory C++ object (the scene's motion data and Motion207 inside an actor at fixed offsets), not a file; it goes with the C++ objects' one definition (native-m64-types). |
| maindata `w3e30` | **done** (second run, 0de196da): on the PC the word keeps the player's unit as its offset from unit_group (`DW2_MAIN_UNIT`, `DW2_MAIN_UNIT_OFF`); every view names it `dw2_player_off` (29 units, 042_maindata.h, 046_situmes.h, 071_gagedisp.h). The digest hashes maindata to 0x3e00 only. |
| `group_info`, `algo_buff` (save_comalgo's suspend block) | **done** (second run, 6fbf75ff): the group's Def (0x4c) and algo_buff's scenario row (0x3c) are `DW2_REL32`: the pointer on the 32-bit PC, a 4-byte offset into the game's static data on x86-64, so both records keep 0x50 bytes; 90 declarations and 400 uses (tools/pc_port/m64_rel32.py). load_comalgo and set_army_data set both again after copying the block back, so a save loads in either build. |

The table below is lane native-memory's inventory (2026-12-02), unchanged.

| Loader (file) | Structure, PS2 size | Pointer fields | Asserted |
| --- | --- | --- | --- |
| `init_vertex_anim` (019_stage2; the stage file's vertex animations, `Stg_vanip`) | AnimationList 8 (+4 per item), Animation 52, Part 48, Chunk 16 | `AnimationList.items[i]` (offset from the list), `Animation.data` (from the animation), `Animation.vertices`, and every word of the vertex list (from the part) | yes (4da2795c) |
| `init_briefing_object` (067_stage_init; the briefing's object file, `Briefing_objp`) | ObjectFile 8 (+4 per group), ObjectGroup 12 (+8 per entry), ObjectEntry 8, Primitive 48, Command 56 | `ObjectFile.groups[i]` (from the file), `ObjectEntry.data` (from the group; declared `Primitive *`) | yes (4da2795c) |
| `InitSelectCharaModels` (024_ddinit; character select models and motions) | SelectModelHeader 16, SelectModelPart 16, SelectModelItem 16, SelectMotionFile 4 (+4 per size), SelectMotionFrame 12 | `SelectModelHeader.offset4`, `.parts_offset` (from the header), `SelectModelItem.data` (declared `void *`); `MotionEntry.param` gets `&frame->set` as an int | yes (4da2795c) |
| `init_event_motion` (056_eventini; event motions) | EventMotionFile 4 (+4 per size), EventMotionStream 8, EventMotionClip 12; EventMotion 16 (in memory) | `EventMotion.data` holds `&clip->stream` as an int | yes (4da2795c) |
| `init_motion_data2` (024_ddinit; a unit's motion table) | the motion table's two-word entries | `entry[1] = (int)(frame + 4)` | no |
| `init_texture_anim` (legacy slot_A393; the stage's texture animations) | Animation 28 (+8 per reference), Reference 8 | `Reference.address` (from `Stg_free_objp`) | no |
| `init_water_object` (legacy slot_A419; the stage's water) | WaterRecord 32, WaterData | `WaterRecord.pointers` (from the stage data), the words it points at | no |
| `init_all_free_object_data`, `initialize_model`, `init_free_model_data` (legacy slot_E130, slot_E111; the stage's free objects) | the object table's words | `*entry += data`, `entry[0] = (u32)object` | no |
| `setup_model` (legacy slot_A63; the "PS2 " model container) | ModelChunk 16; Model 24 (in memory: `ModelChunk *data`, `ModelItem *items`) | `ModelChunk.a`, `.b` (from the chunk) | no |
| `set_draw_model` (025_dispunit) | the model data's second word | `model->data->word[1]` read as `unsigned int *` | no |
| `CClothData::Create` (legacy slot_D298; SCENE.SDF cloth) | the cloth record | `p->data` (from the raw record) | no |
| `CTexture::WriteFrameBuffer` (182_TextureManager) | the texture's register block | `a += (unsigned)this`: an offset inside the object made an address | no |
| `LoadClut0`, `LoadTim2Clt`, `LoadPixel` (005_texture) | Palette, ClutEntry, TexBuffData over `gulClutData` / `gulTexData` | offsets added to the buffer's address as integers | no (laid over a buffer, no pointer field) |
| `MotionData207` (include/123_Scene07.h; the opening's scene 7) | 4 | `unsigned int data` holds a `MotionHeader207 *` | no |
| maindata (include/042_maindata.h) | `w3e30` at 0x3e30 | an `int` that `army_data_calc` reads as `const PlayerCell *`; maindata is the game's main state (hashed by the tick digest), with a fixed layout that many units view by offset: 64-bit needs an index there, or the pointer kept beside it | no |

Laid over a buffer without pointer fields (unchanged by 64-bit, listed for completeness): the packet builders'
structures in docs/pc_port/native/layouts/ (they go with Step 6), the TIM headers, the sound bank headers
(port/src/audio.c reads them itself), and the memory card's save blocks (050_memcard writes and reads them as
bytes, so their sizes must stay; the audit found no pointer conversion in that unit, but a pointer kept in a
structure copied into a save block would not show as one).
