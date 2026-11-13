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
M2C_UNK get_buff_w();             /* extern */
M2C_UNK memcpy();                   /* extern */
s32 pMalloc();                              /* extern */
M2C_UNK sceGsExecLoadImage();         /* extern */
M2C_UNK sceGsSetDefLoadImage(); /* extern */
extern s8 LoadImageEnv[];

s32 LoadPixelToAdr(void *arg0, s32 arg1, u64 arg2) {
    u16 sp[8] __attribute__((aligned(16)));
    s16 temp_s7;
    s16 var_s3;
    s16 var_v1;
    s16 var_v1_2;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_v0;
    s32 var_a1;
    s32 var_a4;
    s64 var_s5;
    u32 temp_s6;
    u64 temp_s2;
    void *temp_s4;

    temp_a1 = arg1 & 7;
    temp_s1 = M2C_FIELD(arg0, s32 *, 0);
    temp_s4 = arg0 + 8;
    temp_s7 = M2C_FIELD(temp_s4, s16 *, 2);
    var_s3 = M2C_FIELD(arg0, s16 *, 8);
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
    sp[0] = (u16) var_s3;
    sp[1] = temp_s7 & 0xFFFF;
    get_buff_w(var_s5, sp, &sp[1]);
    temp_s1_2 = temp_s1 - 0xC;
    temp_s2 = arg2 >> 6;
    temp_a1_2 = sp[0] + 0x3F;
    temp_s6 = (u32) ((temp_a1_2 > -1) ? temp_a1_2 : (sp[0] + 0x7E)) >> 6;
    temp_v0 = pMalloc(temp_s1_2, temp_a1_2);
    memcpy(temp_v0, temp_s4 + 4, temp_s1_2);
    sceGsSetDefLoadImage(LoadImageEnv, (s16) (temp_s2 & 0xFFFF), temp_s6, var_s5, 0, 0, (u16) var_s3, temp_s7);
    FlushCache(0);
    SetDraw(0);
    sceGsExecLoadImage(LoadImageEnv, temp_v0);
    WaitLoadImage();
    SetDraw(1);
    free(temp_v0);
    var_a1 = 1;
    var_v1 = 0;
    if ((s16) sp[0] > 1) {
        var_v1 = 1;
loop_9:
        var_a1 *= 2;
        if (var_v1 < 0xA) {
            if (var_a1 < (s16) sp[0]) {
                var_v1 += 1;
                goto loop_9;
            }
        }
    }
    var_a4 = 1;
    var_v1_2 = 0;
    if ((s16) sp[1] > 1) {
        var_v1_2 = 1;
loop_15:
        var_a4 *= 2;
        if (var_v1_2 < 0xA) {
            if (var_a4 < (s16) sp[1]) {
                var_v1_2 += 1;
                goto loop_15;
            }
        }
    }
    return temp_s2 | (0x8000 << 0x13) | (((s64) ((s64) var_v1 << 0x30) >> 0x16) | ((u64) (var_s5 << 0x30) >> 0x1C)) | (((temp_s6 & 0xFFFF) << 0xE) | ((s64) ((s64) var_v1_2 << 0x30) >> 0x12));
}
