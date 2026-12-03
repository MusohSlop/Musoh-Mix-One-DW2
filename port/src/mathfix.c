/* port/src/mathfix.c: the C maths functions the game and the port call, the same in the Linux and Windows programs
   (PC build only).

   On the PS2 these are newlib's single-precision functions running on the EE FPU. The port owns them
   (newlib_libm.c: newlib's own text, compiled into both programs with the same flags), so the Linux program
   (glibc's libm) and the Windows one (msvcrt's, Wine's or Microsoft's) compute the same bits, and the bits of the
   PS2's library wherever the PC's float unit computes as the EE's does. Every name the game's and the port's
   objects take from the C library's maths is defined here (tools/pc_port/libm_agree.sh checks the list for each
   release); the definitions come before libm and msvcrt in both links (port objects first).

   The EE FPU never produces NaN or Inf: an operation that would (0/0, sqrt of a negative, a domain error) gives a
   finite value instead, while the library would return NaN, and a NaN in a camera angle or a light vector spreads
   through every matrix the frame uses. So the results stay finite: inputs outside the domain are clamped to it
   (acosf, asinf), square roots read |x|, a NaN input of a function of one argument counts as 0, and anything left
   non-finite becomes the largest finite value with its sign (or 0 for a NaN). */
float dw2_nl_ieee754_sqrtf(float);
float dw2_nl_ieee754_acosf(float);
float dw2_nl_ieee754_asinf(float);
float dw2_nl_ieee754_fmodf(float, float);
float dw2_nl_ieee754_powf(float, float);
float dw2_nl_sinf(float);
float dw2_nl_cosf(float);
float dw2_nl_tanf(float);
float dw2_nl_atanf(float);

#define F_MAX 3.40282346638528859812e+38f

static float finite_or(float r)
{
    if (r != r)
        return 0.0f;
    if (r > F_MAX)
        return F_MAX;
    if (r < -F_MAX)
        return -F_MAX;
    return r;
}

static float clamp1(float x)
{
    if (x != x)
        return 0.0f;
    return x > 1.0f ? 1.0f : x < -1.0f ? -1.0f : x;
}

static float num(float x) { return x != x ? 0.0f : x; }

float acosf(float x) { return dw2_nl_ieee754_acosf(clamp1(x)); }
float asinf(float x) { return dw2_nl_ieee754_asinf(clamp1(x)); }
float sqrtf(float x) { return finite_or(dw2_nl_ieee754_sqrtf(x < 0.0f ? -x : x)); }
float sinf(float x) { return finite_or(dw2_nl_sinf(num(x))); }
float cosf(float x) { return finite_or(dw2_nl_cosf(num(x))); }
float tanf(float x) { return finite_or(dw2_nl_tanf(num(x))); }
float atanf(float x) { return finite_or(dw2_nl_atanf(num(x))); }
float powf(float x, float y) { return finite_or(dw2_nl_ieee754_powf(x, y)); }
float fmodf(float x, float y) { return finite_or(dw2_nl_ieee754_fmodf(x, y)); }

/* GCC makes one sincosf call of a sinf and a cosf of the same argument where the C library has sincosf (glibc):
   the same results as the two calls. (Not written as sinf(x) and cosf(x): GCC would make those a sincosf call.) */
void sincosf(float x, float *s, float *c)
{
    *s = finite_or(dw2_nl_sinf(num(x)));
    *c = finite_or(dw2_nl_cosf(num(x)));
}
