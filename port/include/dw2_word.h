/* dw2_word.h: an address as an integer in port/src (native plan section 13, "64-bit").

   The port was written for the 32-bit program, where an address fits an `unsigned int`. dw2_uptr is the integer
   of an address's width (the compiler's own uintptr_t: `unsigned int` on i386, so the 32-bit program compiles as
   before) and DW2_PX the printf format of one, as wide as an address. */
#ifndef DW2_WORD_H
#define DW2_WORD_H

typedef __UINTPTR_TYPE__ dw2_uptr;
#if __SIZEOF_POINTER__ == 8
#define DW2_PX "%012llx"
#define DW2_PXA(p) ((unsigned long long)(dw2_uptr)(p))
#else
#define DW2_PX "%08x"
#define DW2_PXA(p) ((unsigned int)(p))
#endif

#endif
