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
M2C_UNK free();                               /* extern */
M2C_UNK get_buff_w();             /* extern */
M2C_UNK memcpy();                /* extern */
void *pMalloc();                                 /* extern */
M2C_UNK sceGsExecLoadImage();      /* extern */
M2C_UNK sceGsSetDefLoadImage(); /* extern */
extern s8 LoadImageEnv[];

s32 LoadClut0ToAdr(void *arg0, s32 arg1, s16 arg2, u64 arg3, s64 arg4, u64 *arg5) {
    u16 sp[8] __attribute__((aligned(16)));
    u64 *sp10;
    void *sp14;
    s64 sp18;
    s32 sp20;
    u64 sp28;
    s32 sp30;
    s64 sp38;
    u64 sp40;
    s64 sp48;
    s16 temp_a4;
    s16 temp_a5_2;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a1;
    s32 temp_a5;
    s32 temp_s3;
    s32 var_a0;
    s32 var_a3;
    s32 var_s0;
    s32 var_s8;
    s32 var_v0;
    s64 temp_s0;
    s64 temp_s0_2;
    s64 temp_v0_3;
    s64 var_s1;
    u32 temp_v0_2;
    u32 var_s1_2;
    u64 var_s0_2;
    void *temp_s2;
    void *temp_v0;
    void *var_s0_3;

    temp_a1 = arg1 & 7;
    var_s8 = 0;
    temp_s3 = M2C_FIELD(arg0, s32 *, 0);
    sp20 = (s32) M2C_FIELD(arg0, s16 *, 0xA);
    sp[4] = arg4;
    sp10 = arg5;
    if (temp_a1 != 0) {
        var_s0 = temp_s3 - 0xC;
        if (temp_a1 != 1) {
            var_s1 = (s64) (arg4 << 0x20) >> 0x20;
        } else {
            var_s8 = 0x10;
            sp[0] = 0x10;
            temp_s0 = (s64) (sp[4] << 0x20) >> 0x20;
            sp[1] = 0x10;
            get_buff_w(temp_s0, sp, &sp[1]);
            var_s1 = temp_s0;
            goto block_5;
        }
    } else {
        sp[0] = 8;
        temp_s0_2 = (s64) (sp[4] << 0x20) >> 0x20;
        sp[1] = 2;
        var_s1 = temp_s0_2;
        get_buff_w(temp_s0_2, sp, &sp[1]);
        var_s8 = 1;
block_5:
        var_s0 = temp_s3 - 0xC;
    }
    temp_v0 = pMalloc(var_s0);
    sp14 = temp_v0;
    memcpy(temp_v0, arg0 + 0xC, var_s0);
    temp_s2 = pMalloc(0x20);
    var_a3 = 0;
    switch (var_s1) {
    case 0x0:
    case 0x1:
    case 0x30:
    case 0x31:
        var_v0 = sp[0] * sp[1];
block_12:
        var_a3 = var_v0;
        break;
    case 0x2:
    case 0xA:
    case 0x32:
    case 0x3A:
        temp_v0_2 = sp[0] * sp[1];
        var_v0 = (s32) (temp_v0_2 + (temp_v0_2 >> 0x1F)) >> 1;
        goto block_12;
    case 0x13:
        temp_a0 = sp[0] * sp[1];
        var_v0 = (s32) ((temp_a0 > -1) ? temp_a0 : (temp_a0 + 3)) >> 2;
        goto block_12;
    case 0x14:
        temp_a0_2 = sp[0] * sp[1];
        var_v0 = (s32) ((temp_a0_2 > -1) ? temp_a0_2 : (temp_a0_2 + 7)) >> 3;
        goto block_12;
    }
    var_s0_2 = arg3;
    temp_a0_3 = sp[0] + 0x3F;
    sp18 = (s64) var_a3;
    sp28 = (u64) ((temp_a0_3 > -1) ? temp_a0_3 : (sp[0] + 0x7E)) >> 6;
    var_a0 = 0;
    sp40 = var_s0_2 >> 6;
    sp48 = (s64) arg2 << 0x30;
    sp38 = sp[4] << 0x33;
    if (sp20 > 0) {
        sp30 = var_s8 * 2;
        do {
            var_s1_2 = 0;
            if (var_s8 != 0) {
                var_s0_3 = sp14 + (var_a0 * sp30 * 0x10);
                do {
                    M2C_FIELD(temp_s2, s64 *, 0) = (s64) M2C_FIELD(var_s0_3, s64 *, 0);
                    temp_a5 = (s32) (var_s1_2 + (var_s1_2 >> 0x1F)) >> 1;
                    M2C_FIELD(temp_s2, s64 *, 8) = (s64) M2C_FIELD(var_s0_3, s64 *, 8);
                    temp_a5_2 = temp_a5 * 2;
                    temp_a4 = (var_s1_2 - (temp_a5 * 2)) * 8;
                    M2C_FIELD(temp_s2, s64 *, 0x10) = (s64) M2C_FIELD(var_s0_3, s64 *, 0x10);
                    var_s1_2 += 1;
                    temp_v0_3 = M2C_FIELD(var_s0_3, s64 *, 0x18);
                    var_s0_3 += 0x20;
                    M2C_FIELD(temp_s2, s64 *, 0x18) = temp_v0_3;
                    sceGsSetDefLoadImage(LoadImageEnv, (s16) ((var_s0_2 >> 6) & 0xFFFF), (s16) (sp28 & 0xFFFF), (s16) (sp[4] & 0xFFFF), temp_a4, temp_a5_2, 8, 2);
                    FlushCache(0);
                    SetDraw(0);
                    sceGsExecLoadImage(LoadImageEnv, temp_s2);
                    WaitLoadImage();
                    SetDraw(1);
                } while ((s32) var_s1_2 < var_s8);
            }
            var_a0 += 1;
            var_s0_2 += sp18;
        } while (var_a0 < sp20);
    }
    free(temp_s2);
    free(sp14);
    if (sp10 != NULL) {
        *sp10 = var_s0_2;
    }
    return (sp40 << 0x25) | (0x8000 << 0x30) | ((sp48 << 8) | sp38);
}
