#ifndef DW2_068_STGCLEAR_H
#define DW2_068_STGCLEAR_H
/* Shared declarations for /home/asuzuki/act3/sc/stgclear.c (TU 068). */

/* volatile: written asynchronously by main_callback (0x200c40), the VBlank handler installed
 * with AddIntcHandler(2, main_callback, 0) at 0x201188 (as in include/081_title.h). */
extern volatile unsigned long pad_data, pad_tr;

#endif
