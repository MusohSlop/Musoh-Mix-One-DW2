/* dw2_listobj.h: the effect lists' objects on x86-64 (native plan Step 9, 64-bit; lane native-m64-types).

   getList (src/game_c/043_miyalist/getList.c) hands out the objects of seven pools; each starts with the list node
   {u16 active, index, type, pad; next; prev} (0x10 bytes on the PS2) and ends with its callbacks, which
   set_List_control and draw_List_control call for every object of a list whatever its kind. On x86-64 the node is
   0x18 bytes and the object's own data starts 16-aligned at 0x20 (the PS2's 0x10 plus 0x10: the views' vectors at
   0x20, 0x30, ... stay 16-aligned); a pool's callbacks then sit at one offset for every kind of object in it, after
   the kind with the most pointers before them, and its element is the object rounded up to 16:

       pool (getList kind)                 PS2: callbacks, element      x86-64: callbacks, element
       sheet (0), effect (2), light (7)    0x260/0x264, 0x270           0x270/0x278, 0x280
       vu1 part (3)                        0xb58/0xb5c, 0xb60           0xb68/0xb70, 0xb80
       cont (4), event cont (6)            0x64, 0x70                   0x80, 0x90
       event robot (5)                     0x280/0x284, 0x290           0x2d0/0x2d8, 0x2e0

   A sheet-pool object's last 16 bytes of data before its callbacks (0x250-0x25f) are 0x260-0x26f (a splash
   sheet's ship part pointer at 0x250 takes 8 of them and its 4 unused bytes at 0x254 are not kept); a cont-pool
   object's two words at 0x5c and 0x60 are 0x70 and 0x78 when they are pointers (the event scheduler, the fog
   stage, the ship object), else 0x6c and 0x70 with the room up to the callback padding; an event robot's model
   at 0x10 is the battle unit (0x250 bytes; 0x290 on x86-64: unit_algo_one.c's Unit) at 0x20, its parameters
   at 0x260 are at 0x2b0.

   Included under `#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1` only; in the 32-bit build every marker and pad
   is empty, so the layouts are the PS2's. */
#ifndef DW2_LISTOBJ_H
#define DW2_LISTOBJ_H

/* a zero-length member that aligns the object's data (the PS2's 0x10) to 16 in 64-bit only */
#define DW2_LIST_A10 char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)))
/* n bytes in 64-bit only (no bytes in 32-bit): the room a kind leaves before its pool's callbacks */
#define DW2_LIST_PAD(name, n) char name[__SIZEOF_POINTER__ == 8 ? (n) : 0]

/* each pool's element (getList, AllocListBuff, clearList) */
#define DW2_LIST_SHEET_BYTES (__SIZEOF_POINTER__ == 8 ? 0x280 : 0x270)
#define DW2_LIST_VU1_BYTES (__SIZEOF_POINTER__ == 8 ? 0xb80 : 0xb60)
#define DW2_LIST_CONT_BYTES (__SIZEOF_POINTER__ == 8 ? 0x90 : 0x70)
#define DW2_LIST_EVROB_BYTES (__SIZEOF_POINTER__ == 8 ? 0x2e0 : 0x290)

#endif
