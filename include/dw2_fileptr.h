/* dw2_fileptr.h: a pointer kept in a file's layout (native plan Step 9, 64-bit; docs/pc_port/native/memory/files.md).

   The game loads files whose words hold offsets and turns them into pointers in place (`*entry += (u32)file`), or
   keeps a pointer in a word of a record shaped like the file. That needs a pointer to be 4 bytes. On the PC such a
   word keeps a 32-bit offset instead, and the code that reads it as a pointer adds the base:

       DW2_FILE_PTR(T, base, off)   the T * at byte offset `off` from `base`

   Included by game units under `#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1` only (the PS2 text keeps its own
   pointer arithmetic). Each use says which base its offsets are kept from. */
#ifndef DW2_FILEPTR_H
#define DW2_FILEPTR_H

#define DW2_FILE_PTR(T, base, off) ((T *)((char *)(base) + (int)(off)))
/* the offset of p from base, for a word that keeps it (the inverse of DW2_FILE_PTR; signed: a base may lie after
   what it reaches, as with an entry that keeps its target's offset from itself) */
#define DW2_FILE_OFF(base, p) ((int)((char *)(p) - (char *)(base)))

/* maindata's word at 0x3e30, the player's unit (`&unit_group[144]`: init_comalgo, load_comalgo, set_army_data).
   The bytes after it are used (0x3e34-0x3e36), and maindata is saved whole into the suspend block, so the word
   stays 4 bytes: on the PC it keeps the unit's byte offset from unit_group, and is written and read only through
   these two. Every view names it `dw2_player_off` on the PC, so a use the PS2 text makes of it as a pointer does
   not compile. (unit_group under a name of its own: the units declare it with types of their own, or not at all.) */
extern char *dw2_unit_group __asm__("unit_group");
#define DW2_MAIN_UNIT(T, word) DW2_FILE_PTR(T, dw2_unit_group, word)
#define DW2_MAIN_UNIT_OFF(p) DW2_FILE_OFF(dw2_unit_group, p)

/* The stage's vertex animations (Stg_vanip, init_vertex_anim): on the PC the list keeps each animation's offset
   from Stg_vanip, an animation its part data's (0x04) and its vertex list's (0x08) offsets from itself, and the
   vertex list's words, which the file keeps from each part, are made offsets from the animation (one base). The
   record's word at 0x0c is the game object the animation moves with (link_van_with_gob, slot_A49); game objects
   come from one block (pGobjHeapHead: OpenGobjectFile, NewGobject), so on the PC the word keeps the object's
   offset in that block plus one (0: none). */
extern unsigned char *dw2_gobj_heap_head __asm__("pGobjHeapHead");
#define DW2_VAN_GOBJ(T, word) ((word) ? (T *)(dw2_gobj_heap_head + (word) - 1) : (T *)0)
#define DW2_VAN_GOBJ_WORD(p) ((p) ? (unsigned int)((unsigned char *)(p) - dw2_gobj_heap_head) + 1u : 0u)

/* gPlayerData+0x1c is both a four-byte target reference and an integer cleared by
   action and init_player. Every Unit Drawn allocates unit_group separately, possibly
   more than 4 GiB from the heap in either direction. Use the active field itself as
   the base. Reserve zero for no target, so its first unit is representable too. */
#if __SIZEOF_POINTER__ == 8
extern unsigned int dw2_field_bytes;                 /* port/src/field_slots.c, zero outside a battle */
static __inline__ unsigned int dw2_unit_word(const void *ptr, unsigned int size)
{
    __UINTPTR_TYPE__ off = (__UINTPTR_TYPE__)ptr - (__UINTPTR_TYPE__)dw2_unit_group;
    if (!ptr || !dw2_unit_group || size > dw2_field_bytes || off > dw2_field_bytes - size) return 0;
    return (unsigned int)off + 1u;
}
static __inline__ void *dw2_unit_at(unsigned int word, unsigned int size)
{
    unsigned int off = word - 1u;
    if (!word || !dw2_unit_group || size > dw2_field_bytes || off > dw2_field_bytes - size) return 0;
    return dw2_unit_group + off;
}
#define DW2_UNIT_AT(T, word) ((T *)dw2_unit_at((word), sizeof(T)))
#define DW2_UNIT_WORD(p) dw2_unit_word((p), sizeof(*(p)))
#define DW2_UNIT32(T) struct __attribute__((packed)) { unsigned int dw2_unit_off; T *dw2_t[0]; }
#else
#define DW2_UNIT_AT(T, word) ((T *)(word))
#define DW2_UNIT_WORD(p) (p)
#define DW2_UNIT32(T) T *
#endif

/* A pointer word of a record that is saved whole or hashed by the tick digest, and that every view steps through
   by its PS2 size: the army table's group (group_info, 0x50 bytes: its Def at 0x4c) and algo_buff (0x50 bytes: its
   scenario row at 0x3c), both copied into the suspend block by save_comalgo. On x86-64 the member keeps a 32-bit
   offset into the game's static data (where every such target lies: group_def_data, scenario_data), so the record
   keeps its size and layout; on the 32-bit PC build it is the plain pointer (the same objects as before).

       DW2_REL32(T) name;          the member's declaration (`T *name` on the PS2; one name a declaration)
       DW2_REL(x->name)            its value, a T *
       DW2_REL_SET(x->name, p)     stores p
       DW2_REL_AT(T, addr)         the value of such a word read by its address (`*(T **)(p + 76)`)

   A record that a file is loaded into and whose words the loader turns into pointers in place, while C++
   objects keep a pointer to the record (CClothData: SCENE.SDF's cloth, slot_D298), declares the members the same
   way and keeps on x86-64 each target's byte offset from the record itself:

       DW2_REL_FROM(rec, rec->name)        its value
       DW2_REL_SET_FROM(rec, rec->name, p) stores p
       DW2_REL_WORD(rec->name)             the 32-bit word as it is (the file's own offset, before the loader)

   On x86-64 the member is a packed 4-byte structure, so a use that the PS2 text makes of it as a pointer does not
   compile. 0 stands for a null pointer. tools/pc_port/m64_rel32.py finds the declarations and rewrites the uses. */
#if __SIZEOF_POINTER__ == 8
extern char dw2_rel32_base[] __asm__("group_info");    /* any symbol of the game's static data would do */
#define DW2_REL32(T) struct __attribute__((packed)) { int dw2_off; T *dw2_t[0]; }
#define DW2_REL(e) ((__typeof__((e).dw2_t[0]))((e).dw2_off ? dw2_rel32_base + (e).dw2_off : (char *)0))
#define DW2_REL_SET(e, p) ((e).dw2_off = (p) ? (int)((char *)(p) - dw2_rel32_base) : 0)
#define DW2_REL_AT(T, addr) (*(int *)(addr) ? (T *)(dw2_rel32_base + *(int *)(addr)) : (T *)0)
#define DW2_REL_FROM(base, e) ((__typeof__((e).dw2_t[0]))((char *)(base) + (e).dw2_off))
#define DW2_REL_SET_FROM(base, e, p) ((e).dw2_off = (int)((char *)(p) - (char *)(base)))
#define DW2_REL_WORD(e) ((unsigned int)(e).dw2_off)
#else
#define DW2_REL32(T) T *
#define DW2_REL(e) (e)
#define DW2_REL_SET(e, p) ((e) = (p))
#define DW2_REL_AT(T, addr) (*(T **)(addr))
#define DW2_REL_FROM(base, e) (e)
#define DW2_REL_SET_FROM(base, e, p) ((e) = (p))
#define DW2_REL_WORD(e) ((unsigned int)(e))
#endif

/* The C++ views of such a record (the cloth classes' views of CClothData) declare the member

       DW2_REL32_IN(T, OFF) name;  a member OFF bytes into the record whose target's offset it keeps

   On x86-64 that is a 4-byte word that reads, converts and stores like the T * it is on the PS2 (so the function
   bodies keep the PS2 text): its value is the record's address (the member's own address less OFF) plus the word,
   0 being a null pointer. A packet whose word keeps its target's offset from the packet itself (the cloth
   record's texture packets) names it with OFF 0. On the 32-bit PC build it is the plain T *. */
#ifdef __cplusplus
#if __SIZEOF_POINTER__ == 8
template <class T, int OFF> struct __attribute__((packed)) dw2_rel32_in {
    int dw2_off;
    char *dw2_base() const { return (char *)this - OFF; }
    operator T *() const { return dw2_off ? (T *)(dw2_base() + dw2_off) : (T *)0; }
    T *operator->() const { return *this; }
    dw2_rel32_in &operator=(T *p) { dw2_off = p ? (int)((char *)p - dw2_base()) : 0; return *this; }
};
#define DW2_REL32_IN(T, OFF) dw2_rel32_in<T, OFF>
#else
#define DW2_REL32_IN(T, OFF) T *
#endif
#endif

#endif
