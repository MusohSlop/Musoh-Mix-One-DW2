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
s32 CollisionDetectFobj(); /* extern */
f32 get_height2(); /* extern */
extern s8 gArrowBuf[];
extern s8 gArrowLW[];

void MoveArrow(void) {
    f32 sp[4] __attribute__((aligned(16)));
    M2C_UNK sp10;
    M2C_UNK sp20;
    M2C_UNK *var_s2;
    s32 var_s3;
    void *temp_v0;
    void *var_s1;

    var_s2 = gArrowBuf;
    var_s3 = 0;
    var_s1 = gArrowBuf + 0x10;
    do {
        if (M2C_FIELD(var_s1, u16 *, 0x2C) != 0) {
            M2C_FIELD(var_s1, f32 *, 0x10) = (f32) M2C_FIELD(var_s1, f32 *, 0);
            M2C_FIELD(var_s1, f32 *, 0x14) = (f32) M2C_FIELD(var_s1, f32 *, 4);
            M2C_FIELD(var_s1, f32 *, 0x18) = (f32) M2C_FIELD(var_s1, f32 *, 8);
            M2C_FIELD(var_s1, f32 *, 0x1C) = (f32) M2C_FIELD(var_s1, f32 *, 0xC);
            M2C_ERROR_(/* unknown instruction: lqc2 $vf1, ($s1) */);
            M2C_ERROR_(/* unknown instruction: lqc2 $vf2, ($s2) */);
            M2C_ERROR_(/* unknown instruction: vadd.xyzw $vf1xyzw, $vf1xyzw, $vf2xyzw */);
            M2C_ERROR_(/* unknown instruction: vnop */);
            M2C_ERROR_(/* unknown instruction: vnop */);
            M2C_ERROR_(/* unknown instruction: vnop */);
            M2C_ERROR_(/* unknown instruction: sqc2 $vf1, ($s1) */);
            if (CollisionDetectFobj(sp, &sp10, var_s2 + 0x20, var_s1) != 0) {
                M2C_FIELD(var_s1, s32 *, 0x24) = 0xF0;
                M2C_FIELD(var_s1, s32 *, -0x10) = 0;
                M2C_FIELD(var_s1, s32 *, -0xC) = 0;
                M2C_FIELD(var_s1, s32 *, -8) = 0;
                M2C_FIELD(var_s1, s32 *, -4) = 0;
                M2C_FIELD(var_s1, f32 *, 0) = sp[0];
                M2C_FIELD(var_s1, f32 *, 4) = sp[1];
                M2C_FIELD(var_s1, f32 *, 8) = sp[2];
            } else if (get_height2(var_s1, &sp10, &sp20, 0) <= M2C_FIELD(var_s1, f32 *, 4)) {
                M2C_FIELD(var_s1, u16 *, 0x2C) = 0U;
            }
            M2C_FIELD(var_s1, s32 *, 0x24) = (s32) (M2C_FIELD(var_s1, s32 *, 0x24) + 1);
            temp_v0 = (var_s3 << 6) + (*(s32 *)0x70003FFC * 0xFD0) + gArrowLW;
            M2C_FIELD(temp_v0, f32 *, 0x58) = (f32) M2C_FIELD(var_s1, f32 *, 8);
            M2C_FIELD(temp_v0, f32 *, 0x50) = (f32) M2C_FIELD(var_s1, f32 *, 0);
            M2C_FIELD(temp_v0, f32 *, 0x54) = (f32) M2C_FIELD(var_s1, f32 *, 4);
        }
        var_s3 += 1;
        var_s1 += 0x40;
        var_s2 += 0x40;
    } while (var_s3 < 0x32);
}
