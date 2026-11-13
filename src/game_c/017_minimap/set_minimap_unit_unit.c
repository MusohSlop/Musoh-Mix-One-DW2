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
static s8 sp[1024];
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_STRUCT_COPY(dst, src, size) (dst = src)
static s32 sp14;
static s32 sp18;
static s32 sp1C;
M2C_UNK ScaleMatrix();    /* extern */
s32 dpmul();                                /* extern */
u16 dptoli();                                    /* extern */
s32 fptodp();                                    /* extern */
u16 fptosi();                          /* extern */
M2C_UNK sceVu0ApplyMatrix(); /* extern */
M2C_UNK sceVu0FTOI4Vector();            /* extern */
M2C_UNK sceVu0MulMatrix(); /* extern */
M2C_UNK sceVu0TransMatrix(); /* extern */
extern M2C_UNK mini_map_data;
extern M2C_UNK mm_data;
extern M2C_UNK player_buff;
extern M2C_UNK player_buff_child;
extern M2C_UNK unit_buff;
static s64 D_003a7258[0x20] = {
    0x407F40007D000000,
    0x3FC999999999999A,
    0x3F69BC65C28F5C29,
    0x3F69BC65C28F5C29,
    0,
    0x3F6666663F666666,
    0x3F8000003F666666,
    0x42C80000,
    0x3F800000C148CCCD,
    0x22B1B80022B09C,
    0x22B1B80022B1B8,
    0x22B6DC0022B1B8,
    0x22B2540022B1C0,
    0x22B2540022B254,
    0x22B30C0022B254,
    0x22B6DC0022B6DC,
    0x22B6DC0022B6DC,
    0x22B6DC0022B6DC,
    0x22B6DC0022B6DC,
    0x22B6DC0022B6DC,
    0x22B6DC0022B6DC,
    0x22B6DC0022B6DC,
    0x22B6DC0022B6DC,
    0x22B6DC0022B6DC,
    0x22B6DC0022B6DC,
    0x22B6DC0022B6DC,
    0x22B6DC0022B6DC,
    0x22B6DC0022B6DC,
    0x22B6DC0022B6DC,
    0x22B6DC0022B6DC,
    0x22B6DC0022B6DC,
    0x22B6DC0022B6DC,
}; /* const */

void set_minimap_unit_unit(s32 arg1, s32 arg3) {
    u16 sp0;
    u16 sp2;
    u16 sp4;
    u16 sp6;
    u16 sp10;
    f32 sp20;
    f32 sp24;
    M2C_UNK32 sp28;
    M2C_UNK32 sp2C;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 sp3C;
    f32 sp40;
    f32 sp44;
    s32 sp48;
    f32 sp4C;
    f32 sp50;
    f32 sp54;
    s32 sp58;
    f32 sp5C;
    M2C_UNK sp70;
    f32 spB0;
    f32 spB4;
    s32 spC0;
    f32 *spC8;
    f32 *spCC;
    f32 *spD0;
    M2C_UNK *var_a2;
    M2C_UNK *var_s3;
    M2C_UNK *var_s3_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f2;
    f32 var_f3;
    s32 temp_s5;
    s32 temp_v1_4;
    s32 var_a3;
    s32 var_s6;
    s32 var_s6_2;
    s32 var_s6_3;
    u16 temp_v0_2;
    u16 temp_v0_3;
    u16 temp_v0_5;
    u16 var_v1;
    u8 temp_v1_3;
    s8 *temp_s0;
    s8 *temp_s0_2;
    s8 *temp_s0_3;
    s8 *temp_v0;
    s8 *temp_v0_4;
    s8 *temp_v1;
    s8 *temp_v1_2;
    s8 *var_a0;

    var_a3 = arg3;
    var_a2 = &mm_data;
    temp_v0 = (M2C_FIELD(&mm_data, s32 *, 8) * 0x10) + &mini_map_data;
    spC0 = arg1;
    spB4 = M2C_FIELD(temp_v0, f32 *, 4) / 10000.0f;
    spB0 = M2C_FIELD(temp_v0, f32 *, 0) / 10000.0f;
    if (M2C_FIELD(&player_buff, s32 *, 0x184) != 0) {
        var_s6 = 0;
        spC8 = &sp30;
        spCC = &sp40;
        spD0 = &sp50;
        temp_s5 = (((-1 << 0x10) | 0xFF) << 0x10) | 0xFFFF;
        do {
            var_f3 = 0.0f;
            if (var_s6 == 0) {
                var_f3 = 3.0f;
            }
            temp_f0 = var_f3 + 1.5f;
            temp_f2 = (var_f3 * 0.5f) + 3.0f;
            sp50 = temp_f0;
            sp30 = 0.0f;
            sp54 = temp_f2;
            sp44 = temp_f2;
            sp34 = -(var_f3 + 3.0f);
            temp_s0 = (*(s32 *)0x70003FFC * 0xC0) + (&player_buff + (var_s6 * 0x60)) + 0x20;
            sp40 = -temp_f0;
            sp38 = 0.0f;
            sp3C = 1.0f;
            sp48 = 0;
            sp4C = 1.0f;
            sp58 = 0;
            sp5C = 1.0f;
            M2C_ERROR(/* unknown instruction: vsub.xyzw $vf4xyzw, $vf0xyzw, $vf0xyzw */);
            M2C_ERROR(/* unknown instruction: vadd.w $vf4w, $vf4w, $vf0w */);
            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf5xyzw, $vf4xyzw */);
            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf6xyzw, $vf5xyzw */);
            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf7xyzw, $vf6xyzw */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf4, 0x30($s1) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf5, 0x20($s1) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf6, 0x10($s1) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf7, ($s1) */);
            M2C_ERROR(/* unknown instruction: lqc2 $vf16, ($s1) */);
            M2C_ERROR(/* unknown instruction: lqc2 $vf17, 0x10($s1) */);
            M2C_ERROR(/* unknown instruction: lqc2 $vf18, 0x20($s1) */);
            M2C_ERROR(/* unknown instruction: lqc2 $vf19, 0x30($s1) */);
            M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
            M2C_ERROR(/* unknown instruction: vcallms 0x80 */);
            M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf16, ($s1) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf17, 0x10($s1) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf18, 0x20($s1) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf19, 0x30($s1) */);
            sp20 = 1.0f;
            sp24 = 0.5f;
            sp28 = 0x3F800000;
            var_s6 += 1;
            sp2C = 0x3F800000;
            ScaleMatrix(&sp70, &sp20, (s64) var_a2, var_a3);
            temp_f1 = M2C_FIELD(M2C_FIELD(&player_buff, void **, 0x180), f32 *, 0x1A0);
            sp20 = (temp_f1 - temp_f1) * spB0;
            temp_f0_2 = M2C_FIELD(M2C_FIELD(&player_buff, void **, 0x180), f32 *, 0x1A8);
            sp28 = 0;
            sp2C = 0;
            sp24 = -(temp_f0_2 - temp_f0_2) * spB4;
            sceVu0TransMatrix(&sp70, &sp70, &sp20);
            sceVu0MulMatrix(&sp70, spC0, &sp70);
            sceVu0ApplyMatrix(&sp20, &sp70, spC8);
            sceVu0FTOI4Vector(&sp10, &sp20);
            M2C_FIELD(temp_s0, u16 *, 0x10) = sp10;
            M2C_FIELD(temp_s0, u16 *, 0x12) = sp14;
            M2C_FIELD(temp_s0, s32 *, 0x14) = 0xFFFF;
            sceVu0ApplyMatrix(&sp20, &sp70, spCC);
            sceVu0FTOI4Vector(&sp10, &sp20);
            M2C_FIELD(temp_s0, u16 *, 0x20) = sp10;
            M2C_FIELD(temp_s0, u16 *, 0x22) = sp14;
            M2C_FIELD(temp_s0, s32 *, 0x24) = 0xFFFF;
            sceVu0ApplyMatrix(&sp20, &sp70, spD0);
            sceVu0FTOI4Vector(&sp10, &sp20);
            var_a3 = var_s6 < 2;
            M2C_FIELD(temp_s0, u16 *, 0x30) = sp10;
            M2C_FIELD(temp_s0, u16 *, 0x32) = sp14;
            M2C_FIELD(temp_s0, s32 *, 0x34) = 0xFFFF;
            var_a2 = (M2C_UNK *) ((M2C_FIELD(temp_s0, s64 *, 8) & temp_s5) | ((s64) ((s32) (M2C_FIELD(&mm_data, u8 *, 0xC) << 7) / 30) << 0x18));
            M2C_FIELD(temp_s0, s64 *, 8) = (s64) var_a2;
            M2C_FIELD(temp_s0, s64 *, 0x18) = (s64) ((M2C_FIELD(temp_s0, s64 *, 0x18) & temp_s5) | ((s64) ((s32) (M2C_FIELD(&mm_data, u8 *, 0xC) << 7) / 30) << 0x18));
            M2C_FIELD(temp_s0, s64 *, 0x28) = (s64) ((M2C_FIELD(temp_s0, s64 *, 0x28) & temp_s5) | ((s64) ((s32) (M2C_FIELD(&mm_data, u8 *, 0xC) << 7) / 30) << 0x18));
        } while (var_a3 != 0);
    }
    var_s3 = &player_buff_child;
    var_s6_2 = 7;
    do {
        if (M2C_FIELD(var_s3, s32 *, 0xC4) != 0) {
            M2C_ERROR(/* unknown instruction: vsub.xyzw $vf4xyzw, $vf0xyzw, $vf0xyzw */);
            M2C_ERROR(/* unknown instruction: vadd.w $vf4w, $vf4w, $vf0w */);
            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf5xyzw, $vf4xyzw */);
            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf6xyzw, $vf5xyzw */);
            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf7xyzw, $vf6xyzw */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf4, 0x30($s1) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf5, 0x20($s1) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf6, 0x10($s1) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf7, ($s1) */);
            M2C_ERROR(/* unknown instruction: lqc2 $vf16, ($s1) */);
            M2C_ERROR(/* unknown instruction: lqc2 $vf17, 0x10($s1) */);
            M2C_ERROR(/* unknown instruction: lqc2 $vf18, 0x20($s1) */);
            M2C_ERROR(/* unknown instruction: lqc2 $vf19, 0x30($s1) */);
            M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
            M2C_ERROR(/* unknown instruction: vcallms 0x80 */);
            M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf16, ($s1) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf17, 0x10($s1) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf18, 0x20($s1) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf19, 0x30($s1) */);
            sp20 = 1.0f;
            sp24 = 0.5f;
            sp28 = 0x3F800000;
            sp2C = 0x3F800000;
            ScaleMatrix(&sp70, &sp20);
            temp_v1 = M2C_FIELD(var_s3, void **, 0xC0);
            sp20 = (M2C_FIELD(temp_v1, f32 *, 0x1A0) - M2C_FIELD(M2C_FIELD(&player_buff, void **, 0x180), f32 *, 0x1A0)) * spB0;
            sp28 = 0;
            sp2C = 0;
            sp24 = -(M2C_FIELD(temp_v1, f32 *, 0x1A8) - M2C_FIELD(M2C_FIELD(&player_buff, void **, 0x180), f32 *, 0x1A8)) * spB4;
            sceVu0TransMatrix(&sp70, &sp70, &sp20, M2C_FIELD(&player_buff, void **, 0x180));
            sceVu0MulMatrix(&sp70, spC0, &sp70);
            sp28 = 0;
            sp24 = 0.0f;
            sp20 = 0.0f;
            sp2C = 0x3F800000;
            sceVu0ApplyMatrix(&sp20, &sp70, &sp20);
            temp_s0_2 = (*(s32 *)0x70003FFC * 0x60) + var_s3 + 0x20;
            sp38 = sp20 + 3.5f;
            sp30 = sp20 - 3.5f;
            sp34 = sp24 - 1.75f;
            sp3C = sp24 + 1.75f;
            sceVu0FTOI4Vector(&sp10, &sp30);
            M2C_FIELD(temp_s0_2, u16 *, 0x20) = sp10;
            M2C_FIELD(temp_s0_2, s32 *, 0x24) = 0xFFFF;
            M2C_FIELD(temp_s0_2, u16 *, 0x22) = sp14;
            M2C_FIELD(temp_s0_2, u16 *, 0x30) = sp18;
            M2C_FIELD(temp_s0_2, s32 *, 0x34) = 0xFFFF;
            M2C_FIELD(temp_s0_2, u16 *, 0x32) = sp1C;
            if (M2C_FIELD(var_s3, f32 *, 0xCC) < 2.025e7f) {
                sp6 = 0x60;
            } else {
                M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
                M2C_ERROR(/* unknown instruction: vsqrt $q, $vf1x */);
                M2C_ERROR(/* unknown instruction: vwaitq */);
                sp6 = dptoli(dpmul(fptodp((5000.0f - M2C_ERROR(/* unknown instruction: cfc2 $a5, $vi22 */)) * 96.0f), *D_003a7258));
            }
            M2C_FIELD(temp_s0_2, s64 *, 0x10) = (s64) (((s64) ((s32) ((s16) sp6 * M2C_FIELD(&mm_data, u8 *, 0xC)) / 30) << 0x18) | ((1 << 0x20) | 0x4000));
            if ((s16) sp6 < 0) {
                sp6 = 0;
            }
        }
        var_s6_2 -= 1;
        var_s3 += 0xD0;
    } while (var_s6_2 >= 0);
    var_s3_2 = &unit_buff;
    var_s6_3 = 0x143;
    do {
        if (M2C_FIELD(var_s3_2, s32 *, 0xC4) != 0) {
            M2C_ERROR(/* unknown instruction: vsub.xyzw $vf4xyzw, $vf0xyzw, $vf0xyzw */);
            M2C_ERROR(/* unknown instruction: vadd.w $vf4w, $vf4w, $vf0w */);
            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf5xyzw, $vf4xyzw */);
            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf6xyzw, $vf5xyzw */);
            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf7xyzw, $vf6xyzw */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf4, 0x30($s2) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf5, 0x20($s2) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf6, 0x10($s2) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf7, ($s2) */);
            M2C_ERROR(/* unknown instruction: lqc2 $vf16, ($s2) */);
            M2C_ERROR(/* unknown instruction: lqc2 $vf17, 0x10($s2) */);
            M2C_ERROR(/* unknown instruction: lqc2 $vf18, 0x20($s2) */);
            M2C_ERROR(/* unknown instruction: lqc2 $vf19, 0x30($s2) */);
            M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
            M2C_ERROR(/* unknown instruction: vcallms 0x80 */);
            M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf16, ($s2) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf17, 0x10($s2) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf18, 0x20($s2) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf19, 0x30($s2) */);
            sp20 = 1.0f;
            sp24 = 0.5f;
            sp28 = 0x3F800000;
            sp2C = 0x3F800000;
            ScaleMatrix(&sp70, &sp20);
            temp_v1_2 = M2C_FIELD(var_s3_2, void **, 0xC0);
            sp20 = (M2C_FIELD(temp_v1_2, f32 *, 0x1A0) - M2C_FIELD(M2C_FIELD(&player_buff, void **, 0x180), f32 *, 0x1A0)) * spB0;
            sp28 = 0;
            sp2C = 0;
            sp24 = -(M2C_FIELD(temp_v1_2, f32 *, 0x1A8) - M2C_FIELD(M2C_FIELD(&player_buff, void **, 0x180), f32 *, 0x1A8)) * spB4;
            sceVu0TransMatrix(&sp70, &sp70, &sp20, M2C_FIELD(&player_buff, void **, 0x180));
            sceVu0MulMatrix(&sp70, spC0, &sp70);
            sp2C = 0x3F800000;
            sp20 = 0.0f;
            sp28 = 0;
            sp24 = 0.0f;
            sceVu0ApplyMatrix(&sp20, &sp70, &sp20);
            temp_s0_3 = (*(s32 *)0x70003FFC * 0x60) + var_s3_2 + 0x20;
            sp38 = sp20 + 3.5f;
            sp30 = sp20 - 3.5f;
            sp34 = sp24 - 1.75f;
            sp3C = sp24 + 1.75f;
            sceVu0FTOI4Vector(&sp10, &sp30);
            var_a0 = M2C_FIELD(var_s3_2, void **, 0xC0);
            M2C_FIELD(temp_s0_3, u16 *, 0x20) = sp10;
            M2C_FIELD(temp_s0_3, s32 *, 0x24) = 0xFFFF;
            M2C_FIELD(temp_s0_3, u16 *, 0x22) = sp14;
            M2C_FIELD(temp_s0_3, u16 *, 0x30) = sp18;
            M2C_FIELD(temp_s0_3, s32 *, 0x34) = 0xFFFF;
            M2C_FIELD(temp_s0_3, u16 *, 0x32) = sp1C;
            if ((u8) M2C_FIELD(var_a0, u8 *, 0x17) >= 5U) {
                sp6 = 0x60;
                if (M2C_FIELD(var_a0, u8 *, 0x15) == 0) {
                    sp0 = 0;
                    sp2 = 0;
                    sp4 = 0x80;
                } else {
                    sp0 = 0x80;
                    sp2 = 0;
                    sp4 = 0;
                }
            } else {
                temp_v1_3 = M2C_FIELD(var_a0, u8 *, 0x15);
                if (temp_v1_3 != 0) {
                    temp_v1_4 = M2C_FIELD(var_s3_2, s32 *, 0xC8);
                    sp2 = 0x40;
                    var_a0 = (void *)0x40;
                    sp0 = 0x80;
                    sp4 = 0x40;
                    sp6 = 0x80;
                    if (temp_v1_4 < 0x3C) {
                        sp0 = 0x80;
                        var_v1 = ((s32) (temp_v1_4 * 0x30) / 60) + 0x40;
                        sp2 = var_v1;
                        goto block_26;
                    }
                    sp0 = 0x80;
                    temp_v0_2 = 0x70 - ((s32) ((temp_v1_4 - 0x3C) * 0x30) / 60);
                    sp2 = temp_v0_2;
                    sp4 = temp_v0_2;
                } else {
                    var_a0 = (void *) M2C_FIELD(var_s3_2, s32 *, 0xC8);
                    sp0 = 0x40;
                    sp2 = 0x40;
                    sp4 = 0x80;
                    sp6 = 0x80;
                    if ((s32) var_a0 < 0x3C) {
                        var_v1 = ((s32) temp_v1_3 / 60) + 0x80;
                        temp_v0_3 = ((s32) ((s32) var_a0 * 0x30) / 60) + 0x40;
                        sp0 = temp_v0_3;
                        sp2 = temp_v0_3;
                    } else {
                        temp_v0_4 = var_a0 - 0x3C;
                        var_a0 = (void *)0x80;
                        var_v1 = 0x80 - ((s32) temp_v1_3 / 60);
                        temp_v0_5 = 0x70 - ((s32) ((s32) temp_v0_4 * 0x30) / 60);
                        sp0 = temp_v0_5;
                        sp2 = temp_v0_5;
                    }
block_26:
                    sp4 = var_v1;
                }
            }
            if (M2C_FIELD(var_s3_2, f32 *, 0xCC) >= 2.025e7f) {
                M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
                M2C_ERROR(/* unknown instruction: vsqrt $q, $vf1x */);
                M2C_ERROR(/* unknown instruction: vwaitq */);
                sp6 = fptosi((s32) var_a0, sp6, ((f32) (s16) sp6 * (5000.0f - M2C_ERROR(/* unknown instruction: cfc2 $a5, $vi22 */))) / 500.00012f);
            }
            M2C_FIELD(temp_s0_3, s64 *, 0x10) = (s64) ((s16) sp0 | (0x8000 << 0x11) | ((sp4 << 0x10) | ((s64) ((s64) sp2 << 0x30) >> 0x28)) | ((s64) ((s32) ((s16) sp6 * M2C_FIELD(&mm_data, u8 *, 0xC)) / 30) << 0x18));
        }
        var_s6_3 -= 1;
        var_s3_2 += 0xD0;
    } while (var_s6_3 >= 0);
}
