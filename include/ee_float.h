/* ee_float.h: what the game relies on from the EE's FPU, said in C where it matters (the PC build;
   docs/pc_port/NATIVE_PLAN.md, Step 10.1). On the PS2 each is the plain operation.

   The EE's FPU has no Inf or NaN: a bit pattern with an all-ones exponent is an ordinary number of the largest
   magnitude (a float field that holds an integer, -19 = 0xffffffed, compares as a huge negative number), and the
   square root of a negative number is the root of its magnitude. On the PC these are what port/src/eefpu.c's trap
   handler gives; written here, the instruction never traps. */
#ifndef EE_FLOAT_H
#define EE_FLOAT_H

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#ifdef __cplusplus
extern "C" float sqrtf(float);
#else
float sqrtf(float);
#endif
/* x as the EE reads it in a comparison: an all-ones exponent is the largest finite value of its sign */
static __inline__ float ee_number(float x)
{
    unsigned int u;
    __builtin_memcpy(&u, &x, 4);
    if ((u & 0x7f800000u) == 0x7f800000u) {
        u = (u & 0x80000000u) | 0x7f7fffffu;
        __builtin_memcpy(&x, &u, 4);
    }
    return x;
}
/* the EE's SQRT.S: the root of the magnitude (of a negative number: zeros, flushed denormals and all-ones
   exponents go to the instruction as before) */
static __inline__ float ee_sqrtf(float x)
{
    unsigned int u;
    __builtin_memcpy(&u, &x, 4);
    if ((u & 0x80000000u) && (u & 0x7f800000u) && (u & 0x7f800000u) != 0x7f800000u) {
        u &= 0x7fffffffu;
        __builtin_memcpy(&x, &u, 4);
    }
    return sqrtf(x);
}
/* the EE's ADD.S: a sum beyond the finite range is the largest finite value of its sign */
static __inline__ float ee_fadd(float a, float b)
{
    double r;
    a = ee_number(a);
    b = ee_number(b);
    r = (double)a + (double)b;
    if (r > 3.4028234663852886e38)
        return ee_number(__builtin_inff());
    if (r < -3.4028234663852886e38)
        return ee_number(-__builtin_inff());
    return a + b;
}
#define EE_NUMBER(x) ee_number(x)
#define EE_SQRTF(x) ee_sqrtf(x)
#define EE_FADD(a, b) ee_fadd(a, b)
#else
#define EE_NUMBER(x) (x)
#define EE_SQRTF(x) sqrtf(x)
#define EE_FADD(a, b) ((a) + (b))
#endif

#endif
