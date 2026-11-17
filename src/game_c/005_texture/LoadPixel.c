/* m2c draft: preserves64-bit texture descriptors/TCC and uses a pointer
   allocator result. Capped exponent helper; remaining register matching work. */
#define NULL 0
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef unsigned int s128 __attribute__((mode(TI)));
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

M2C_UNK FlushCache();                        /* extern */
M2C_UNK SetDraw();                           /* extern */
M2C_UNK WaitLoadImage();                            /* extern */
M2C_UNK free();                                  /* extern */
M2C_UNK memcpy();                   /* extern */
void *pMalloc();                              /* extern */
M2C_UNK sceGsExecLoadImage();         /* extern */
M2C_UNK sceGsSetDefLoadImage(); /* extern */
extern s8 LoadImageEnv[];
extern unsigned char *gulTexData;

static __inline__ s16 pixel_exponent(s16 dimension)
{
    int exponent = 0, size = 1;
    if (size < dimension) {
        do {
            exponent++;
            size *= 2;
        } while (exponent < 10 && size < dimension);
    }
    return exponent;
}

u64 LoadPixel(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 sp0;
    s16 temp_a4;
    s16 temp_a4_2;
    s16 temp_s8;
    s16 var_s3;
    s16 var_v1;
    s16 var_v1_2;
    u64 temp_a1;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_v0;
    void *temp_v0_2;
    s32 temp_v1;
    s32 var_a0;
    s32 var_a0_2;
    s64 var_s5;
    void *temp_s4;

    temp_a1 = arg1 & 7;
    temp_v0 = M2C_FIELD(((arg4 << 5) + gulTexData), s32 *, 8);
    temp_s4 = arg0;
    temp_s8 = M2C_FIELD(temp_s4, s16 *, 10);
    temp_v1 = temp_v0 + 0x3F;
    var_s3 = M2C_FIELD(arg0, s16 *, 8);
    sp0 = ((temp_v0 + 63) / 64) & 0xFFFF;
    switch (temp_a1) {                              /* irregular */
    default:
        var_s5 = 1;
        var_s3 = (s16) ((s32) (var_s3 * 2) / 3);
        break;
    case 0:
        var_s5 = 0x14;
        var_s3 *= 4;
        break;
    case 1:
        var_s5 = 0x13;
        var_s3 *= 2;
        break;
    case 2:
        var_s5 = 2;
        break;
    }
    temp_s0 = M2C_FIELD(arg0, s32 *, 0) - 0xC;
    temp_s1 = arg4 << 5;
    temp_v0_2 = pMalloc(temp_s0);
    memcpy(temp_v0_2, temp_s4 + 12, temp_s0);
    sceGsSetDefLoadImage(LoadImageEnv, (s16) ((*(u64 *)(temp_s1 + gulTexData) >> 6) & 0xFFFF), (s16) sp0, var_s5, (s16) (arg2 & 0xFFFF), (s16) (arg3 & 0xFFFF), var_s3, temp_s8);
    FlushCache(0);
    SetDraw(0);
    sceGsExecLoadImage(LoadImageEnv, temp_v0_2);
    WaitLoadImage();
    SetDraw(1);
    free(temp_v0_2);
    var_v1 = pixel_exponent(M2C_FIELD(temp_s1 + gulTexData, s16 *, 8));
    var_v1_2 = pixel_exponent(M2C_FIELD(temp_s1 + gulTexData, s16 *, 12));
    return (*(u64 *)(temp_s1 + gulTexData) >> 6) | (0x8000ULL << 0x13) | (((s64) ((s64) var_v1 << 0x30) >> 0x16) | ((u64) (var_s5 << 0x30) >> 0x1C)) | (((sp0 & 0xFFFF) << 0xE) | ((s64) ((s64) var_v1_2 << 0x30) >> 0x12));
}
