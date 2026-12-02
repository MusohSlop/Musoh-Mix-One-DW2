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
