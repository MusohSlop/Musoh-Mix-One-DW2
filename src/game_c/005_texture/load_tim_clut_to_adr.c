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
s32 LoadClut0ToAdr(); /* extern */
u64 LoadPixelToAdr();                  /* extern */

u64 load_tim_clut_to_adr(void *arg0, s32 arg1, s64 *arg2) {
    M2C_UNK var_s3;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a1;
    s32 temp_s1;
    s32 temp_v0_3;
    s32 var_a0;
    s32 var_a1_2;
    s32 var_a2;
    s32 var_a3;
    s32 var_s4;
    s32 var_v0;
    s64 temp_a4;
    s64 temp_a5;
    s64 var_a0_2;
    s64 var_a1;
    u32 temp_v0_2;
    u64 temp_v0;
    void *temp_a0;

    temp_a0 = arg0 + 4;
    var_s4 = 0;
    temp_a1 = M2C_FIELD(arg0, s32 *, 4);
    temp_s1 = temp_a1 & 8;
    var_a0 = temp_a0 + 4;
    if (temp_s1 != 0) {
        var_s4 = var_a0;
        var_a0 = var_s4 + (((u32) M2C_FIELD(temp_a0, u32 *, 4) >> 2) * 4);
    }
    temp_v0 = LoadPixelToAdr(var_a0, temp_a1, arg1);
    temp_a5 = (s64) (((temp_v0 >> 0x14) & 0x3F) << 0x20) >> 0x20;
    var_a0_2 = (s64) (((temp_v0 >> 0x1A) & 0xF) << 0x20) >> 0x20;
    var_a1 = (s64) (((temp_v0 >> 0x1E) & 0xF) << 0x20) >> 0x20;
    var_a3 = 1;
    if (var_a0_2 > 0) {
        do {
            var_a0_2 -= 1;
            var_a3 = (var_a3 * 2) & 0xFFFF;
        } while (var_a0_2 > 0);
    }
    var_a2 = 1;
    if (var_a1 > 0) {
        do {
            var_a1 -= 1;
            var_a2 = (var_a2 * 2) & 0xFFFF;
        } while (var_a1 > 0);
    }
    var_a1_2 = 0;
    switch (temp_a5) {
    case 0x0:
    case 0x1:
    case 0x30:
    case 0x31:
        var_v0 = var_a3 * var_a2;
block_13:
        var_a1_2 = var_v0;
        break;
    case 0x2:
    case 0xA:
    case 0x32:
    case 0x3A:
        temp_v0_2 = var_a3 * var_a2;
        var_v0 = (s32) (temp_v0_2 + (temp_v0_2 >> 0x1F)) >> 1;
        goto block_13;
    case 0x13:
        temp_a0_2 = var_a3 * var_a2;
        var_v0 = (s32) ((temp_a0_2 > -1) ? temp_a0_2 : (temp_a0_2 + 3)) >> 2;
        goto block_13;
    case 0x14:
        temp_a0_3 = var_a3 * var_a2;
        var_v0 = (s32) ((temp_a0_3 > -1) ? temp_a0_3 : (temp_a0_3 + 7)) >> 3;
        goto block_13;
    }
    temp_a4 = ((temp_v0 & 0x3FFF) << 6) + var_a1_2;
    if (temp_s1 != 0) {
        temp_v0_3 = (temp_v0 >> 0x14) & 0x3F;
        if (temp_v0_3 == 0x13) {
            var_s3 = 1;
        } else {
            var_s3 = ((temp_v0_3 ^ 0x14) == 0) ? 0 : 0;
        }
        return (temp_v0 & (-1U >> 0x1B)) | (LoadClut0ToAdr(var_s4, var_s3, 0, temp_a4, 2, arg2, temp_s1) & (-0x20 << 0x20));
    }
    if (arg2 != NULL) {
        *arg2 = temp_a4;
    }
    return temp_v0;
}
