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
extern s32 gGameMode;

void set_motion(s16 arg0, void *arg1, f32 fparg0) {
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f12;
    f32 var_f12_2;
    s32 *var_v0;
    s32 temp_a3;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 var_v1;
    void *temp_v0;

    var_f12 = fparg0;
    if (!(*M2C_FIELD(arg1, s32 **, 0x24) & 0x800000)) {
        M2C_FIELD(arg1, u8 *, 0x192) = (u8) (M2C_FIELD(arg1, u8 *, 0x192) | 1);
    }
    temp_a3 = M2C_FIELD(arg1, s32 *, 0x20);
    M2C_FIELD(arg1, s16 *, 0x3C) = arg0;
    M2C_FIELD(arg1, s32 **, 0x24) = (s32 *) (temp_a3 + (arg0 * 0x10));
    if (gGameMode & 6) {
        if (!(gGameMode & 0x10)) {
            var_v0 = M2C_FIELD(arg1, s32 **, 0x24);
        } else {
            goto block_6;
        }
    } else {
block_6:
        if (arg0 != 0) {
            var_v0 = M2C_FIELD(arg1, s32 **, 0x24);
        } else {
            var_v0 = (M2C_FIELD(arg1, u8 *, 0x193) * 0x10) + temp_a3;
        }
    }
    M2C_FIELD(arg1, void **, 0x30) = (void *) M2C_FIELD(var_v0, void **, 4);
    temp_v0 = M2C_FIELD(arg1, void **, 0x30);
    temp_v0_2 = M2C_FIELD(temp_v0, s32 *, 4);
    if (temp_v0_2 >= 0) {
        var_f0 = (f32) temp_v0_2;
    } else {
        var_f0 = 2.0f * (f32) ((temp_v0_2 & 1) | ((u32) temp_v0_2 >> 1));
    }
    if (var_f0 <= var_f12) {
        temp_v0_3 = M2C_FIELD(temp_v0, s32 *, 4);
        if (temp_v0_3 >= 0) {
            var_f12_2 = (f32) temp_v0_3;
        } else {
            var_f12_2 = 2.0f * (f32) ((temp_v0_3 & 1) | ((u32) temp_v0_3 >> 1));
        }
        var_f12 = var_f12_2 - 1.0f;
    }
    M2C_FIELD(arg1, s16 *, 0x3E) = 0x1FF;
    M2C_FIELD(arg1, f32 *, 0) = var_f12;
    M2C_FIELD(arg1, u8 *, 0x192) = (u8) (M2C_FIELD(arg1, u8 *, 0x192) | 2);
    if ((!(gGameMode & 6) || (gGameMode & 0x10)) && (arg0 == 0x4C)) {
        var_f0_2 = 2.5f;
    } else {
        var_f0_2 = 1.0f;
    }
    M2C_FIELD(arg1, f32 *, 8) = var_f0_2;
    temp_v0_4 = M2C_FIELD(temp_v0, s32 *, 4);
    if (temp_v0_4 >= 0) {
        var_f0_3 = (f32) temp_v0_4;
    } else {
        var_f0_3 = 2.0f * (f32) ((temp_v0_4 & 1) | ((u32) temp_v0_4 >> 1));
    }
    M2C_FIELD(arg1, f32 *, 4) = var_f0_3;
    if (arg0 >= 0x80) {
        var_v1 = (M2C_FIELD(arg1, s32 *, 0x28) + (arg0 << 5)) - 0x1000;
    } else {
        var_v1 = M2C_FIELD(arg1, s32 *, 0x28);
    }
    M2C_FIELD(arg1, s32 *, 0x2C) = var_v1;
    M2C_FIELD(arg1, u16 *, 0x198) = (u16) (M2C_FIELD(arg1, u16 *, 0x198) & 0xFFFD);
}
