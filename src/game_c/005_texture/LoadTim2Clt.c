/* m2c draft (wave 2, n6c): raw field offsets, not yet cleaned up. */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define NULL 0
M2C_UNK FlushCache();                        /* extern */
M2C_UNK SetDraw();                           /* extern */
M2C_UNK WaitLoadImage();                            /* extern */
M2C_UNK sceGsExecLoadImage();         /* extern */
M2C_UNK sceGsSetDefLoadImage(); /* extern */
extern s8 LoadImageEnv[];
extern s32 gulClutData;

s32 LoadTim2Clt(s32 arg0, void *arg1, s32 arg2, s32 arg4) {
    M2C_UNK var_s2;
    M2C_UNK var_s3;
    s32 temp_a2;
    s32 temp_v0;
    s32 temp_v1_2;
    s32 var_s0;
    s32 var_s4;
    s64 var_a5;
    u32 var_a3;
    u32 var_s1;
    u64 temp_a1;
    u8 var_a0;
    void *temp_v0_2;
    void *temp_v1;

    var_a5 = 0;
    var_s3 = 0;
    var_s2 = 0;
    var_a3 = 0;
    var_a0 = 4;
    if (arg4 == 0) {
        var_a0 = M2C_FIELD(arg1, u8 *, 0x13);
    }
    if (var_a0 != 4) {
        var_s4 = arg2 << 5;
        if (var_a0 != 5) {

        } else {
            if (M2C_FIELD(arg1, u8 *, 0x12) & 0x80) {
                var_a5 = 1;
                var_s3 = 0x100;
                var_s2 = 1;
            } else {
                var_s3 = 0x10;
                var_s2 = 0x10;
            }
            var_a3 = (u16) M2C_FIELD(arg1, u16 *, 0xE) >> 8;
            goto block_17;
        }
    } else {
        if (M2C_FIELD(arg1, u8 *, 0x12) & 0x80) {
            var_a5 = 1;
            var_s3 = 0x10;
            var_s2 = 1;
        } else {
            var_s3 = 8;
            var_s2 = 2;
        }
        var_a3 = (u16) M2C_FIELD(arg1, u16 *, 0xE) >> 4;
block_17:
        var_s4 = arg2 << 5;
    }
    if (var_a3 != 0) {
        var_s1 = var_a3;
        var_s0 = var_s4;
        temp_v0 = gulClutData;
        do {
            temp_v0_2 = var_s0 + temp_v0;
            temp_a2 = M2C_FIELD(temp_v0_2, s32 *, 8);
            temp_a1 = M2C_FIELD(temp_v0_2, u64 *, 0);
            var_s0 += 0x20;
            temp_v1_2 = temp_a2 + 0x3F;
            var_s1 -= 1;
            sceGsSetDefLoadImage(LoadImageEnv, (s16) ((temp_a1 >> 6) & 0xFFFF), (s16) (((s32) ((temp_v1_2 > -1) ? temp_v1_2 : (temp_a2 + 0x7E)) >> 6) & 0xFFFF), M2C_FIELD(temp_v0_2, s16 *, 0x10), 0, 0, var_s3, var_s2);
            FlushCache(0);
            SetDraw(0);
            sceGsExecLoadImage(LoadImageEnv, arg0);
            WaitLoadImage();
            SetDraw(1);
        } while (var_s1 != 0);
    }
    temp_v1 = var_s4 + gulClutData;
    return (((u64) M2C_FIELD(temp_v1, u64 *, 0) >> 6) << 0x25) | (0x8000 << 0x30) | ((var_a5 << 0x37) | ((s64) M2C_FIELD(temp_v1, s32 *, 0x10) << 0x33));
}
