/* dw2_carve.h: a record carved from one of the field heaps, for the 64-bit program's tick digest (native plan
   Step 9, 64-bit; port/src/digest64.c).

   The field heaps (cobj, gobj, fobj, line, unit line) are one malloc each, records carved from it in order by
   bumping a pointer. On x86-64 each kind of record is larger by its own amount, so a pointer into the heap is not
   at an offset in proportion to the 32-bit program's. The 64-bit branch of a carver tells the digest the record's
   two sizes, and the digest maps a pointer into it to the 32-bit program's word for the same record:

       DW2_CARVE(p, size64, size32)    the record at p, size64 bytes here, size32 in the 32-bit program

   Included by game units under `#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8` only:
   the 32-bit objects do not change. The game does not read what it records. */
#ifndef DW2_CARVE_H
#define DW2_CARVE_H

void dw2_carve64(const void *piece, unsigned int size64, unsigned int size32);
#define DW2_CARVE(p, size64, size32) dw2_carve64((p), (unsigned int)(size64), (unsigned int)(size32))

#endif
