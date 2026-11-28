/* port/src/mathfix.c: the C maths functions the game calls, with the PS2's outcomes at the edges (PC build only).

   On the PS2 these are newlib's single-precision functions running on the EE FPU, which never produces NaN or
   Inf: an operation that would (0/0, sqrt of a negative, a domain error) gives a finite value instead. The PC's
   libm returns NaN for the same inputs, and a NaN in a camera angle or a light vector spreads through every matrix
   the frame uses. These definitions take precedence over libm's (pc_link links port objects before -lm) and keep
   the results finite: inputs outside the domain are clamped to it, square roots read |x|, and anything left
   non-finite becomes the largest finite value with its sign (or 0 for a NaN). */
double acos(double);
double asin(double);
double atan2(double, double);
double tan(double);
double log(double);
double sqrt(double);

#define F_MAX 3.4028234663852886e38

static float finite_or(double r)
{
    if (r != r)
        return 0.0f;
    if (r > F_MAX)
        return (float)F_MAX;
    if (r < -F_MAX)
        return (float)-F_MAX;
    return (float)r;
}

static double clamp1(float x)
{
    if (x != x)
        return 0.0;
    return x > 1.0f ? 1.0 : x < -1.0f ? -1.0 : (double)x;
}

float acosf(float x) { return (float)acos(clamp1(x)); }
float asinf(float x) { return (float)asin(clamp1(x)); }
float sqrtf(float x) { return finite_or(sqrt(x < 0.0f ? -(double)x : (double)x)); }
float atan2f(float y, float x) { return finite_or(atan2(y != y ? 0.0 : y, x != x ? 0.0 : x)); }
float tanf(float x) { return finite_or(x != x ? 0.0 : tan(x)); }
float logf(float x) { return finite_or(log(x <= 0.0f ? 1.1754943508222875e-38 : (double)x)); }
