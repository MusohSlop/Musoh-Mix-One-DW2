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
M2C_UNK UnlinkList();                         /* extern */
M2C_UNK sceVu0ScaleVector(void *, void *, f32);     /* extern */
extern s32 g_bEventNow;

void _ControlPtclFireChipDown(void *arg0) {
    f32 temp_f1;
    s32 var_a2;
    s32 var_s2;
    s32 var_v1;
    u16 temp_v0;
    u16 temp_v1;
    u16 var_v0;
    u16 var_v0_2;
    void *var_s0;

    if (g_bEventNow == 0) {
        UnlinkList();
        return;
    }
    temp_v0 = M2C_FIELD(arg0, u16 *, 0xAF2);
    if (temp_v0 == 0) {
        UnlinkList(arg0);
        return;
    }
    var_v0 = temp_v0 - 1;
    if ((s32) M2C_FIELD(arg0, u16 *, 0xAF2) < M2C_FIELD(arg0, s32 *, 0xB40)) {
        temp_v1 = M2C_FIELD(arg0, u16 *, 0xAF0);
        var_v0_2 = 0;
        if (temp_v1 >= 9U) {
            var_v0_2 = temp_v1 - 8;
        }
        M2C_FIELD(arg0, u16 *, 0xAF0) = var_v0_2;
        var_v0 = temp_v0 - 1;
    }
    M2C_FIELD(arg0, u16 *, 0xAF2) = var_v0;
    var_a2 = 0;
    if (M2C_FIELD(arg0, u16 *, 0xAF4) != 0) {
        var_v1 = 0 * 0xE0;
        do {
            var_s2 = 3;
            var_s0 = var_v1 + arg0 + 0xE0;
loop_13:
            var_s2 -= 1;
            sceVu0ScaleVector(var_s0, var_s0, 0.95f);
            temp_f1 = M2C_FIELD(var_s0, f32 *, 4) + (M2C_FIELD(arg0, f32 *, 0xAFC) * 0.2f);
            M2C_FIELD(var_s0, f32 *, 4) = temp_f1;
            M2C_FIELD(var_s0, s32 *, 0x1C) = (s32) M2C_FIELD(arg0, u16 *, 0xAF0);
            M2C_FIELD(var_s0, f32 *, -0x10) = (f32) (M2C_FIELD(var_s0, f32 *, -0x10) + (M2C_FIELD(var_s0, f32 *, 0) * M2C_FIELD(arg0, f32 *, 0xB00)));
            M2C_FIELD(var_s0, f32 *, -0xC) = (f32) (M2C_FIELD(var_s0, f32 *, -0xC) + (temp_f1 * M2C_FIELD(arg0, f32 *, 0xB00)));
            M2C_FIELD(var_s0, f32 *, -8) = (f32) (M2C_FIELD(var_s0, f32 *, -8) + (M2C_FIELD(var_s0, f32 *, 8) * M2C_FIELD(arg0, f32 *, 0xB00)));
            var_s0 += 0x30;
            if (var_s2 >= 0) {
                goto loop_13;
            }
            var_a2 += 1;
            var_v1 = var_a2 * 0xE0;
        } while (var_a2 < (s32) M2C_FIELD(arg0, u16 *, 0xAF4));
    }
}
