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
void *getList();                             /* extern */
f32 get_height2(); /* extern */
s32 rand();                                         /* extern */
M2C_UNK set_sheet_obj(); /* extern */
extern s64 HEI_TEX;
extern s8 _arnForcePos[];
static M2C_UNK _ControlEffectPaperSoldier;          /* unable to generate initializer: unknown type; const */

void g_SetEffectPaperSoldier(void *arg0) {
    f32 sp[4] __attribute__((aligned(16)));
    M2C_UNK sp10;
    s32 sp20;
    M2C_UNK *var_v1_2;
    f32 temp_f0;
    f32 temp_f1;
    s32 temp_hi;
    s32 temp_s1;
    s32 temp_v0_3;
    s32 var_a0;
    s32 var_s3;
    s32 var_s5;
    s32 var_v1;
    u32 temp_v0;
    void *temp_v0_2;

    var_a0 = 0;
    var_s5 = 0 * 8;
    do {
        sp20 = var_a0 + 1;
        var_v1 = 0;
loop_2:
        sp[1] = 1.0f;
        sp[3] = 1.0f;
        var_s3 = 0;
        var_v1_2 = _arnForcePos;
loop_3:
        sp[0] = (f32) *(var_s5 + var_v1_2) + ((f32) var_v1 * 165.0f) + M2C_FIELD(arg0, f32 *, 0);
        temp_hi = rand() % 100;
        sp[2] = (f32) *(var_s5 + (_arnForcePos + 4)) + ((f32) (var_s3 * 2) * 181.0f) + M2C_FIELD(arg0, f32 *, 8);
        sp[0] += (f32) (temp_hi - 0x32);
        sp[2] += (f32) ((rand() % 100) - 0x32);
        sp[1] = get_height2(sp, &sp10, 0, 1);
        temp_v0 = rand();
        temp_s1 = temp_v0 - (((s32) (temp_v0 + (temp_v0 >> 0x1F)) >> 1) * 2);
        temp_v0_2 = getList(2);
        if (temp_v0_2 != NULL) {
            sp[0] += 100.0f;
            sp[1] -= 100.0f;
            set_sheet_obj(temp_v0_2, sp, HEI_TEX, 0xFF, 0x43960000, 0x43480000);
            temp_v0_3 = temp_s1 << 5;
            M2C_FIELD(temp_v0_2, s16 *, 0x20E) = 0x20;
            M2C_FIELD(temp_v0_2, s16 *, 0x1F4) = 1;
            temp_f0 = ((f32) temp_v0_3 * 0.00390625f) + 0.001953125f;
            M2C_FIELD(temp_v0_2, s16 *, 0x210) = 0x40;
            temp_f1 = ((f32) (temp_v0_3 + 0x60) * 0.00390625f) + 0.001953125f;
            M2C_FIELD(temp_v0_2, f32 *, 0x1DC) = 0.7519531f;
            M2C_FIELD(temp_v0_2, s16 *, 0x1F0) = 0;
            M2C_FIELD(temp_v0_2, s32 *, 0x1B0) = 0;
            M2C_FIELD(temp_v0_2, s32 *, 0x1B4) = 0;
            M2C_FIELD(temp_v0_2, f32 *, 0x1C8) = temp_f0;
            M2C_FIELD(temp_v0_2, f32 *, 0x1D8) = temp_f1;
            M2C_FIELD(temp_v0_2, s32 *, 0x1B8) = 0;
            M2C_FIELD(temp_v0_2, s16 *, 0x204) = 0;
            M2C_FIELD(temp_v0_2, s16 *, 0x206) = 0;
            M2C_FIELD(temp_v0_2, s16 *, 0x208) = 0;
            M2C_FIELD(temp_v0_2, s16 *, 0x20A) = 0;
            M2C_FIELD(temp_v0_2, s16 *, 0x20C) = 0;
            M2C_FIELD(temp_v0_2, M2C_UNK **, 0x260) = &_ControlEffectPaperSoldier;
            M2C_FIELD(temp_v0_2, f32 *, 0x1C0) = temp_f0;
            M2C_FIELD(temp_v0_2, f32 *, 0x1C4) = 0.5019531f;
            M2C_FIELD(temp_v0_2, f32 *, 0x1CC) = 0.7519531f;
            M2C_FIELD(temp_v0_2, f32 *, 0x1D0) = temp_f1;
            M2C_FIELD(temp_v0_2, f32 *, 0x1D4) = 0.5019531f;
        }
        var_s3 += 1;
        var_v1_2 = (M2C_UNK *)0x380000;
        if (var_s3 < 5) {
            goto loop_3;
        }
        var_v1 += 1;
        var_a0 = sp20;
        if (var_v1 < 5) {
            goto loop_2;
        }
        var_s5 = var_a0 * 8;
    } while (var_a0 < 0x14);
}
