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

M2C_UNK TransMatrix();                /* extern */
M2C_UNK sceVu0ApplyMatrix(void *, void *, void *, M2C_UNK, M2C_UNK, s64, s32, f32); /* extern */
extern s8 gArrowBuf[];
extern s8 gArrowLW[];
extern s32 gArrowNowNum;
extern s32 gGameMode;
extern s64 gLocusTex0;
static M2C_UNK D_003a7aa0;                          /* unable to generate initializer: unknown type; const */

s32 SetArrow2(void *arg0, void *arg2, s32 arg3) {
    f32 sp[4] __attribute__((aligned(16)));
    f32 var_f0;
    s32 temp_hi;
    s32 temp_s3;
    s32 temp_s5;
    s64 temp_a1;
    u8 var_v0;
    void *temp_s0;
    void *temp_s1;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v1;
    void *temp_v1_2;

    temp_s5 = gArrowNowNum;
    temp_hi = (s32) (temp_s5 + 1) % 50;
    temp_s3 = temp_s5 << 6;
    temp_s1 = temp_s3 + gArrowBuf;
    M2C_FIELD(temp_s1, s32 *, 0x38) = arg3;
    M2C_FIELD(temp_s1, f32 *, 0x10) = (f32) M2C_FIELD(arg0, f32 *, 0);
    M2C_FIELD(temp_s1, s32 *, 0x34) = 0;
    M2C_FIELD(temp_s1, s16 *, 0x3C) = 1;
    M2C_FIELD(temp_s1, f32 *, 0x14) = (f32) M2C_FIELD(arg0, f32 *, 4);
    M2C_FIELD(temp_s1, s16 *, 0x3E) = 0;
    M2C_FIELD(temp_s1, f32 *, 0x1C) = 1.0f;
    M2C_FIELD(temp_s1, f32 *, 0x18) = (f32) M2C_FIELD(arg0, f32 *, 8);
    M2C_FIELD(temp_s1, void **, 0x30) = arg2;
    M2C_FIELD(temp_s1, f32 *, 0x20) = (f32) M2C_FIELD(arg0, f32 *, 0);
    M2C_FIELD(temp_s1, f32 *, 0x24) = (f32) M2C_FIELD(arg0, f32 *, 4);
    M2C_FIELD(temp_s1, f32 *, 0x2C) = 1.0f;
    M2C_FIELD(temp_s1, f32 *, 0x28) = (f32) M2C_FIELD(arg0, f32 *, 8);
    gArrowNowNum = temp_hi;
    M2C_ERROR(/* unknown instruction: lqc2 $vf1, ($a1) */);
    M2C_ERROR(/* unknown instruction: vcallms 0x40 */);
    M2C_ERROR(/* unknown instruction: sqc2 $vf16, ($v1) */);
    M2C_ERROR(/* unknown instruction: sqc2 $vf17, 0x10($v1) */);
    M2C_ERROR(/* unknown instruction: sqc2 $vf18, 0x20($v1) */);
    M2C_ERROR(/* unknown instruction: sqc2 $vf19, 0x30($v1) */);
    var_f0 = 64.0f;
    if ((gGameMode & 0x12) == 2) {
        var_f0 = 36.0f;
    }
    temp_s0 = temp_s3 + 0x20 + gArrowLW;
    sceVu0ApplyMatrix(temp_s1, temp_s0, sp, 0x32, M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */), M2C_FIELD(&D_003a7aa0, s64 *, 0), temp_hi, var_f0);
    M2C_FIELD(temp_s1, s32 *, 0xC) = 0;
    TransMatrix(temp_s0, temp_s1 + 0x10);
    temp_v0 = temp_s3 + gArrowLW;
    temp_v1 = temp_v0 + 0x20;
    M2C_FIELD(temp_v0, s32 *, 0x5C) = 0;
    temp_v0_2 = temp_v0 + 0xFF0;
    M2C_FIELD(temp_v0, s128 *, 0xFF0) = (s128) M2C_FIELD(temp_v0, s128 *, 0x20);
    M2C_FIELD(temp_v0_2, s128 *, 0x10) = (s128) M2C_FIELD(temp_v1, s128 *, 0x10);
    M2C_FIELD(temp_v0_2, s128 *, 0x20) = (s128) M2C_FIELD(temp_v1, s128 *, 0x20);
    M2C_FIELD(temp_v0_2, s128 *, 0x30) = (s128) M2C_FIELD(temp_v1, s128 *, 0x30);
    var_v0 = 0;
    if (arg2 != NULL) {
        var_v0 = M2C_FIELD(arg2, u8 *, 0x29);
    }
    temp_v1_2 = gArrowLW + (temp_s5 * 0x10);
    temp_a1 = gLocusTex0 + ((s64) var_v0 << 0x26);
    M2C_FIELD(temp_v1_2, s64 *, 0xCA0) = temp_a1;
    M2C_FIELD(temp_v1_2, s64 *, 0xCA8) = 7;
    M2C_FIELD(temp_v1_2, s64 *, 0x1C70) = temp_a1;
    M2C_FIELD(temp_v1_2, s64 *, 0x1C78) = 7;
    return 1;
}
