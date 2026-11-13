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
void *getList();             /* extern */
M2C_UNK set_sheet_obj(); /* extern */
extern s64 FIRE1_TEX;
static M2C_UNK _ControlSheetFireBlow;               /* unable to generate initializer: unknown type; const */

void _SetEffectFireBlowSheet(void *arg0, void *arg1, void *arg2) {
    s32 var_s4;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a1;
    void *temp_a2;
    void *temp_s5;
    void *temp_v0;
    void *temp_v1;
    void *temp_v1_2;
    void *var_a1;
    void *var_a2;

    var_a1 = arg1;
    var_a2 = arg2;
    temp_s5 = var_a1;
    var_s4 = 0;
loop_1:
    temp_v0 = getList(0, var_a1, var_a2);
    if (temp_v0 != NULL) {
        var_s4 += 1;
        M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(arg0, f32 *, 4) + 40.0f);
        set_sheet_obj(temp_v0, arg0, FIRE1_TEX, 0x80, 0x44700000, 0x449B0000);
        temp_v1 = temp_v0 + 0x40;
        temp_a0 = temp_v0 + 0x58;
        M2C_FIELD(temp_v1, f32 *, 0xC) = 1.0f;
        temp_a1 = temp_v0 + 0x70;
        M2C_FIELD(temp_v1, s32 *, 8) = 0xFFFFFFFF;
        temp_a2 = temp_v0 + 0x88;
        temp_v1_2 = temp_v0 + 0xD0;
        M2C_FIELD(temp_v0, M2C_UNK **, 0x260) = &_ControlSheetFireBlow;
        M2C_FIELD(temp_v1_2, f32 *, 0xC) = 1.0f;
        M2C_FIELD(temp_v1_2, s32 *, 8) = 0xFFFFFFFF;
        M2C_FIELD(temp_a0, f32 *, 0xC) = 1.0f;
        M2C_FIELD(temp_a0, s32 *, 8) = 0xFFFFFFFF;
        temp_a0_2 = temp_v0 + 0xE8;
        M2C_FIELD(temp_v0, s16 *, 0x1FC) = (s16) temp_s5;
        M2C_FIELD(temp_a0_2, f32 *, 0xC) = 1.0f;
        M2C_FIELD(temp_a0_2, s32 *, 8) = 0xFFFFFFFF;
        M2C_FIELD(temp_a1, f32 *, 0xC) = 1.0f;
        M2C_FIELD(temp_a1, s32 *, 8) = 0;
        var_a1 = temp_v0 + 0x100;
        M2C_FIELD(temp_v0, s16 *, 0x204) = 0;
        M2C_FIELD(var_a1, f32 *, 0xC) = 1.0f;
        M2C_FIELD(var_a1, s32 *, 8) = 0;
        M2C_FIELD(temp_a2, f32 *, 0xC) = 1.0f;
        M2C_FIELD(temp_a2, s32 *, 8) = 0;
        var_a2 = temp_v0 + 0x118;
        M2C_FIELD(temp_v0, s16 *, 0x206) = 0;
        M2C_FIELD(var_a2, f32 *, 0xC) = 1.0f;
        M2C_FIELD(var_a2, s32 *, 8) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x1B0) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x1B4) = 0;
        M2C_FIELD(temp_v0, f32 *, 0x1B8) = 3.1415927f;
        M2C_FIELD(temp_v0, s16 *, 0x208) = 0x20;
        M2C_FIELD(temp_v0, s16 *, 0x20A) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x20C) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x210) = 0x20;
        M2C_FIELD(temp_v0, s16 *, 0x20E) = 0x20;
        if (var_s4 < 0xA) {
            goto loop_1;
        }
    }
}
