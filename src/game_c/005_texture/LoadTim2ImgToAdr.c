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
M2C_UNK get_buff_w();             /* extern */
M2C_UNK sceGsExecLoadImage();         /* extern */
M2C_UNK sceGsSetDefLoadImage(); /* extern */
extern s8 LoadImageEnv[];

s32 LoadTim2ImgToAdr(s32 arg0, void *arg1, u64 arg2) {
    s16 sp[8] __attribute__((aligned(16)));
    s16 temp_s2_2;
    s16 temp_s3;
    s16 var_v1;
    s16 var_v1_2;
    s32 temp_a0;
    s32 var_a1;
    s32 var_a4;
    s64 var_s1;
    u32 temp_s2;
    u64 temp_s0;
    u8 temp_v1;

    var_s1 = 0;
    temp_s2_2 = M2C_FIELD(arg1, s16 *, 0x16);
    temp_v1 = M2C_FIELD(arg1, u8 *, 0x13);
    temp_s3 = M2C_FIELD(arg1, s16 *, 0x14);
    switch (temp_v1) {
    case 1:
        var_s1 = 2;
        break;
    case 2:
        var_s1 = 1;
        break;
    case 3:
        var_s1 = 0;
        break;
    case 4:
        var_s1 = 0x14;
        break;
    case 5:
        var_s1 = 0x13;
        break;
    }
    sp[0] = temp_s3;
    sp[1] = temp_s2_2 & 0xFFFF;
    get_buff_w(var_s1, sp, &sp[1]);
    temp_s0 = arg2 >> 6;
    temp_a0 = (u16) sp[0] + 0x3F;
    temp_s2 = (u32) ((temp_a0 > -1) ? temp_a0 : ((u16) sp[0] + 0x7E)) >> 6;
    sceGsSetDefLoadImage(LoadImageEnv, (s16) (temp_s0 & 0xFFFF), temp_s2, var_s1, 0, 0, temp_s3, temp_s2_2);
    FlushCache(0);
    SetDraw(0);
    sceGsExecLoadImage(LoadImageEnv, arg0);
    WaitLoadImage();
    SetDraw(1);
    var_a1 = 1;
    var_v1 = 0;
    if (sp[0] > 1) {
        var_v1 = 1;
loop_9:
        var_a1 *= 2;
        if (var_v1 < 0xA) {
            if (var_a1 < sp[0]) {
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
    return temp_s0 | (0x8000 << 0x13) | (((s64) ((s64) var_v1 << 0x30) >> 0x16) | ((u64) (var_s1 << 0x30) >> 0x1C)) | (((temp_s2 & 0xFFFF) << 0xE) | ((s64) ((s64) var_v1_2 << 0x30) >> 0x12));
}
