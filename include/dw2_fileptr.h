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

/* A pointer word of a record that is saved whole or hashed by the tick digest, and that every view steps through
   by its PS2 size: the army table's group (group_info, 0x50 bytes: its Def at 0x4c) and algo_buff (0x50 bytes: its
   scenario row at 0x3c), both copied into the suspend block by save_comalgo. On x86-64 the member keeps a 32-bit
   offset into the game's static data (where every such target lies: group_def_data, scenario_data), so the record
   keeps its size and layout; on the 32-bit PC build it is the plain pointer (the same objects as before).

       DW2_REL32(T) name;          the member's declaration (`T *name` on the PS2)
       DW2_REL(x->name)            its value, a T *
       DW2_REL_SET(x->name, p)     stores p
       DW2_REL_AT(T, addr)         the value of such a word read by its address (`*(T **)(p + 76)`)

   On x86-64 the member is a packed 4-byte structure, so a use that the PS2 text makes of it as a pointer does not
   compile. 0 stands for a null pointer. tools/pc_port/m64_rel32.py finds the declarations and rewrites the uses. */
#if __SIZEOF_POINTER__ == 8
extern char dw2_rel32_base[] __asm__("group_info");    /* any symbol of the game's static data would do */
#define DW2_REL32(T) struct __attribute__((packed)) { int dw2_off; T *dw2_t[0]; }
#define DW2_REL(e) ((__typeof__((e).dw2_t[0]))((e).dw2_off ? dw2_rel32_base + (e).dw2_off : (char *)0))
#define DW2_REL_SET(e, p) ((e).dw2_off = (p) ? (int)((char *)(p) - dw2_rel32_base) : 0)
#define DW2_REL_AT(T, addr) (*(int *)(addr) ? (T *)(dw2_rel32_base + *(int *)(addr)) : (T *)0)
#else
#define DW2_REL32(T) T *
#define DW2_REL(e) (e)
#define DW2_REL_SET(e, p) ((e) = (p))
#define DW2_REL_AT(T, addr) (*(T **)(addr))
#endif

#endif
