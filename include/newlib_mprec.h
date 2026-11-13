/* newlib libc/stdlib/mprec.h subset (IEEE_8087, Pack_32, 64-bit double, soft-float EE). */
#ifndef NEWLIB_MPREC_H
#define NEWLIB_MPREC_H

#include "newlib.h"

typedef int __int32_t;
typedef unsigned int __uint32_t;
typedef __int32_t Long;
typedef __uint32_t ULong;
typedef struct _Bigint _Bigint;

union double_union
{
  double d;
  __uint32_t i[2];
};

#define word0(x) (x.i[1])
#define word1(x) (x.i[0])

#define Storeinc(a,b,c) (((unsigned short *)a)[1] = (unsigned short)b, \
((unsigned short *)a)[0] = (unsigned short)c, a++)

#define Exp_shift  20
#define Exp_shift1 20
#define Exp_msk1    ((__uint32_t)0x100000L)
#define Exp_msk11   ((__uint32_t)0x100000L)
#define Exp_mask  ((__uint32_t)0x7ff00000L)
#define P 53
#define Bias 1023
#define IEEE_Arith
#define Emin (-1022)
#define Exp_1  ((__uint32_t)0x3ff00000L)
#define Exp_11 ((__uint32_t)0x3ff00000L)
#define Ebits 11
#define Frac_mask  ((__uint32_t)0xfffffL)
#define Frac_mask1 ((__uint32_t)0xfffffL)
#define Ten_pmax 22
#define Bletch 0x10
#define Bndry_mask  ((__uint32_t)0xfffffL)
#define Bndry_mask1 ((__uint32_t)0xfffffL)
#define LSB 1
#define Sign_bit ((__uint32_t)0x80000000L)
#define Log2P 1
#define Tiny0 0
#define Tiny1 1
#define Quick_max 14
#define Int_max 14
#define Infinite(x) (word0(x) == ((__uint32_t)0x7ff00000L))
#define Flt_Rounds 1
#define Rounding Flt_Rounds
#define Big0 (Frac_mask1 | Exp_msk1*(DBL_MAX_EXP+Bias-1))
#define Big1 0xffffffff
#define Pack_32
#define Kmax 15

#define Bcopy(x,y) memcpy((char *)&x->_sign, (char *)&y->_sign, y->_wds*sizeof(Long) + 2*sizeof(int))

_Bigint *_Balloc (struct _reent *, int);
void _Bfree (struct _reent *, _Bigint *);
_Bigint *_multadd (struct _reent *, _Bigint *, int, int);
_Bigint *_s2b (struct _reent *, const char *, int, int, ULong);
_Bigint *_i2b (struct _reent *, int);
_Bigint *_multiply (struct _reent *, _Bigint *, _Bigint *);
_Bigint *_pow5mult (struct _reent *, _Bigint *, int);
int _hi0bits (ULong);
int _lo0bits (ULong *);
_Bigint *_d2b (struct _reent *, double, int *, int *);
_Bigint *_lshift (struct _reent *, _Bigint *, int);
_Bigint *__mdiff (struct _reent *, _Bigint *, _Bigint *);
int __mcmp (_Bigint *, _Bigint *);
double _ulp (double);
double _b2d (_Bigint *, int *);
double _ratio (_Bigint *, _Bigint *);
double _mprec_log10 (int);
void *_calloc_r (struct _reent *, size_t, size_t);

extern _CONST double __mprec_tinytens[];
extern _CONST double __mprec_bigtens[];
extern _CONST double __mprec_tens[];

#define tens __mprec_tens
#define bigtens __mprec_bigtens
#define tinytens __mprec_tinytens

#endif
