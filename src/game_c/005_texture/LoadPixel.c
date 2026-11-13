/* m2c draft (wave 2, n6c): raw field offsets, not yet cleaned up. */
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
s32 pMalloc();                              /* extern */
M2C_UNK sceGsExecLoadImage();         /* extern */
M2C_UNK sceGsSetDefLoadImage(); /* extern */
extern s8 LoadImageEnv[];
extern s32 gulTexData;

s32 LoadPixel(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 sp0;
    s16 temp_a4;
    s16 temp_a4_2;
    s16 temp_s8;
    s16 var_s3;
    s16 var_v1;
    s16 var_v1_2;
    s32 temp_a1;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 var_a0;
    s32 var_a0_2;
    s64 var_s5;
    void *temp_s4;

    temp_a1 = arg1 & 7;
    temp_v0 = M2C_FIELD(((arg4 << 5) + gulTexData), s32 *, 8);
    temp_s4 = arg0 + 8;
    temp_s8 = M2C_FIELD(temp_s4, s16 *, 2);
    temp_v1 = temp_v0 + 0x3F;
    var_s3 = M2C_FIELD(arg0, s16 *, 8);
    sp0 = ((s32) ((temp_v1 > -1) ? temp_v1 : (temp_v0 + 0x7E)) >> 6) & 0xFFFF;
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
    temp_v0_2 = pMalloc(temp_s0, temp_a1);
    memcpy(temp_v0_2, temp_s4 + 4, temp_s0);
    sceGsSetDefLoadImage(LoadImageEnv, (s16) (((u64) *(s32 *)(temp_s1 + gulTexData) >> 6) & 0xFFFF), (s16) sp0, var_s5, (s16) (arg2 & 0xFFFF), (s16) (arg3 & 0xFFFF), var_s3, temp_s8);
    FlushCache(0);
    SetDraw(0);
    sceGsExecLoadImage(LoadImageEnv, temp_v0_2);
    WaitLoadImage();
    SetDraw(1);
    free(temp_v0_2);
    var_a0 = 1;
    temp_a4 = M2C_FIELD((temp_s1 + gulTexData), s16 *, 8);
    var_v1 = 0;
    if (temp_a4 > 1) {
loop_8:
        var_v1 += 1;
        var_a0 *= 2;
        if (var_v1 < 0xA) {
            if (var_a0 < temp_a4) {
                goto loop_8;
            }
        }
    }
    var_a0_2 = 1;
    temp_a4_2 = M2C_FIELD((temp_s1 + gulTexData), s16 *, 0xC);
    var_v1_2 = 0;
    if (temp_a4_2 > 1) {
        var_v1_2 = 1;
loop_12:
        var_a0_2 *= 2;
        if (var_v1_2 < 0xA) {
            if (var_a0_2 < temp_a4_2) {
                var_v1_2 += 1;
                goto loop_12;
            }
        }
    }
    return ((u64) *(s32 *)(temp_s1 + gulTexData) >> 6) | (0x8000 << 0x13) | (((s64) ((s64) var_v1 << 0x30) >> 0x16) | ((u64) (var_s5 << 0x30) >> 0x1C)) | (((sp0 & 0xFFFF) << 0xE) | ((s64) ((s64) var_v1_2 << 0x30) >> 0x12));
}
