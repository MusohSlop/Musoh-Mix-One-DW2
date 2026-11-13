/* libgcc2.c (gcc 2.9-ee-991111, ../../src/gcc/libgcc2.c): types and helpers shared by the
 * libgcc2 translation units (296..304, 376, 377: one TU per L_<name> object of libgcc.a).
 * MIN_UNITS_PER_WORD is 4 for the library build (the DI routines are __muldi3 etc.), so
 * Wtype is SImode and DImode values are DIunion { low, high } (little endian). */
#ifndef LIBGCC2_H
#define LIBGCC2_H

typedef int QItype __attribute__ ((mode (QI)));
typedef unsigned int UQItype __attribute__ ((mode (QI)));
typedef int SItype __attribute__ ((mode (SI)));
typedef unsigned int USItype __attribute__ ((mode (SI)));
typedef int DItype __attribute__ ((mode (DI)));
typedef unsigned int UDItype __attribute__ ((mode (DI)));
typedef float SFtype __attribute__ ((mode (SF)));
typedef float DFtype __attribute__ ((mode (DF)));
typedef int word_type __attribute__ ((mode (__word__)));

#define W_TYPE_SIZE (4 * 8)
#define Wtype	SItype
#define UWtype	USItype
#define HWtype	SItype
#define UHWtype	USItype
#define DWtype	DItype
#define UDWtype	UDItype
#define BITS_PER_UNIT 8

struct DWstruct {Wtype low, high;};
typedef union
{
  struct DWstruct s;
  DWtype ll;
} DWunion;

/* longlong.h without the MIPS umul_ppmm asm: the plain widening multiply gives the same
 * umulsidi3 insn (multu; mflo; mfhi). */
#define __umulsidi3(u, v) ((UDWtype) (UWtype) (u) * (UWtype) (v))

#endif
