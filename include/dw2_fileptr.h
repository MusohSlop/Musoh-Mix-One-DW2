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

#endif
