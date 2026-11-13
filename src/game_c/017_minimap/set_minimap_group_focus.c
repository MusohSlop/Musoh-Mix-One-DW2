/* First draft (m2c --valid-syntax), not yet cleaned up: types are placeholders. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_SYNC() (0)
#define M2C_BREAK() (0)
#define M2C_TRAP_IF(cond) (0)
#define NULL 0
#define M2C_UNK s32
typedef long long s128;
static char sp[1024];
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_STRUCT_COPY(dst, src, size) (dst = src)
static s32 sp14[64];
static s32 sp18[64];
static s32 sp1C[64];
M2C_UNK sceVu0FTOI4Vector(); /* extern */
extern M2C_UNK focus_buff;
extern M2C_UNK mini_map_data;
extern M2C_UNK mm_data;

void set_minimap_group_focus(void *arg0, void *arg1, u16 arg2, s32 arg3) {
    u16 sp10;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 sp2C;
    s32 sp30;
    s128 sp40;
    s128 sp50;
    M2C_UNK *var_a4;
    M2C_UNK *var_a5;
    M2C_UNK *var_s1;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f8;
    s32 var_a3;
    s32 var_s3;
    s32 var_s7;
    s32 var_v1;
    u16 var_a2;
    void *temp_s0;
    void *temp_v0;

    var_a2 = arg2;
    var_a3 = arg3;
    var_a5 = &mini_map_data;
    var_a4 = &mm_data;
    var_s1 = &focus_buff;
    var_v1 = 0;
    M2C_FIELD(arg1, f32 *, 0) = (f32) (M2C_FIELD(arg1, f32 *, 0) * 0.5f);
    M2C_FIELD(arg1, f32 *, 4) = (f32) (M2C_FIELD(arg1, f32 *, 4) * 0.5f);
    do {
        sp30 = var_v1 + 1;
        var_s7 = 1;
loop_2:
        var_s3 = 2;
loop_3:
        var_s3 -= 1;
        if (M2C_FIELD(var_s1, s32 *, 0xC0) != 0) {
            temp_f8 = (f32) M2C_FIELD(var_s1, s32 *, 0xCC);
            temp_f6 = M2C_FIELD(arg1, f32 *, 0) * 8.0f;
            temp_v0 = (M2C_FIELD(var_a4, s32 *, 8) * 0x10) + var_a5;
            temp_f5 = M2C_FIELD(arg1, f32 *, 4) * 8.0f;
            sp40 = (s128) var_a4;
            sp50 = (s128) var_a5;
            temp_f6_2 = temp_f6 - ((temp_f6 * temp_f8) / 60.0f);
            temp_s0 = (*(s32 *)0x70003FFC * 0x60) + var_s1 + 0x20;
            temp_f2 = M2C_FIELD(arg0, f32 *, 0) + ((M2C_FIELD(var_s1, f32 *, 0xC4) * M2C_FIELD(temp_v0, f32 *, 0)) / 80000.0f);
            temp_f1 = M2C_FIELD(arg0, f32 *, 4) + (((80000.0f - M2C_FIELD(var_s1, f32 *, 0xC8)) * M2C_FIELD(temp_v0, f32 *, 4)) / 80000.0f);
            temp_f5_2 = temp_f5 - ((temp_f5 * temp_f8) / 60.0f);
            sp28 = temp_f2 + temp_f6_2;
            sp20 = temp_f2 - temp_f6_2;
            sp2C = temp_f1 - temp_f5_2;
            sp24 = temp_f1 + temp_f5_2;
            sceVu0FTOI4Vector(&sp10, &sp20, var_a2, var_a3, var_a4, (s128) var_a5, temp_f2, temp_f1);
            M2C_FIELD(temp_s0, s32 *, 0x24) = 0xFFFF;
            var_a3 = (((1 << 0x10) | 0x60) << 0x10) | 0x8080;
            M2C_FIELD(temp_s0, s32 *, 0x34) = 0xFFFF;
            var_a2 = sp10;
            M2C_FIELD(temp_s0, u16 *, 0x32) = sp1C;
            M2C_FIELD(temp_s0, u16 *, 0x20) = var_a2;
            M2C_FIELD(temp_s0, u16 *, 0x22) = sp14;
            M2C_FIELD(temp_s0, u16 *, 0x30) = sp18;
            var_a4 = (M2C_UNK *) sp40;
            M2C_FIELD(temp_s0, s64 *, 0x10) = (s64) (((s64) ((s32) (((s32) (M2C_FIELD(var_s1, s32 *, 0xCC) << 7) / 60) * M2C_FIELD(var_a4, u8 *, 0xC)) / 30) << 0x18) | var_a3);
            var_a5 = (M2C_UNK *) sp50;
        }
        var_s1 += 0xD0;
        if (var_s3 >= 0) {
            goto loop_3;
        }
        var_s7 += 1;
        if (var_s7 < 8) {
            goto loop_2;
        }
        var_v1 = sp30;
    } while (var_v1 < 2);
}
