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
M2C_UNK sceVu0ApplyMatrix(); /* extern */
M2C_UNK sceVu0FTOI4Vector(); /* extern */
extern M2C_UNK group_buff;
extern M2C_UNK mini_map_data;
extern M2C_UNK mm_data;
extern M2C_UNK pgroup_buff;

void set_minimap_group_unit(void *arg0, s32 arg3) {
    s16 sp0;
    u16 sp2;
    u16 sp4;
    u16 sp6;
    u16 sp10;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 sp2C;
    M2C_UNK sp30;
    f32 sp70;
    f32 sp74;
    s32 sp78;
    f32 sp7C;
    f32 sp80;
    f32 sp84;
    s32 sp88;
    f32 sp8C;
    f32 sp90;
    f32 sp94;
    s32 sp98;
    f32 sp9C;
    s32 spB0;
    f32 *spB4;
    f32 *spB8;
    f32 *spBC;
    s128 spC0;
    s128 spD0;
    s128 spE0;
    s128 spF0;
    s128 sp100;
    M2C_UNK *var_s4;
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f5;
    f32 temp_f7;
    f32 temp_f8;
    f32 var_f3;
    s128 var_a3_2;
    s128 var_a4;
    s128 var_a5;
    s128 var_a6;
    s128 var_a7;
    s32 temp_a0_2;
    s32 temp_a2_2;
    s32 temp_v0_5;
    s32 var_a3;
    s32 var_lo;
    s32 var_s7;
    s32 var_s7_2;
    s32 var_s7_3;
    s8 *temp_a0;
    s8 *temp_a2;
    s8 *temp_s0;
    s8 *temp_s1;
    s8 *temp_v0;
    s8 *temp_v0_2;
    s8 *temp_v0_3;
    s8 *temp_v0_4;
    s8 *temp_v1;

    var_a3 = arg3;
    if (M2C_FIELD(&pgroup_buff, s32 *, 0x188) != 0) {
        var_s7 = 0;
        spB4 = &sp70;
        spB8 = &sp80;
        spBC = &sp90;
        do {
            var_f3 = 0.0f;
            if (var_s7 == 0) {
                var_f3 = 3.0f;
            }
            temp_f0 = var_f3 + 3.0f;
            sp70 = 0.0f;
            temp_f2 = (var_f3 * 0.5f) + 6.0f;
            sp78 = 0;
            sp90 = temp_f0;
            temp_s0 = (*(s32 *)0x70003FFC * 0xC0) + ((var_s7 * 0x60) + &pgroup_buff) + 0x20;
            sp94 = temp_f2;
            sp74 = -(var_f3 + 6.0f);
            sp80 = -temp_f0;
            sp84 = temp_f2;
            sp7C = 1.0f;
            sp88 = 0;
            sp8C = 1.0f;
            sp98 = 0;
            sp9C = 1.0f;
            M2C_ERROR(/* unknown instruction: vsub.xyzw $vf4xyzw, $vf0xyzw, $vf0xyzw */);
            M2C_ERROR(/* unknown instruction: vadd.w $vf4w, $vf4w, $vf0w */);
            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf5xyzw, $vf4xyzw */);
            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf6xyzw, $vf5xyzw */);
            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf7xyzw, $vf6xyzw */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf4, 0x30($s3) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf5, 0x20($s3) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf6, 0x10($s3) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf7, ($s3) */);
            M2C_ERROR(/* unknown instruction: lqc2 $vf16, ($s3) */);
            M2C_ERROR(/* unknown instruction: lqc2 $vf17, 0x10($s3) */);
            M2C_ERROR(/* unknown instruction: lqc2 $vf18, 0x20($s3) */);
            M2C_ERROR(/* unknown instruction: lqc2 $vf19, 0x30($s3) */);
            M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
            M2C_ERROR(/* unknown instruction: vcallms 0x80 */);
            M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf16, ($s3) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf17, 0x10($s3) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf18, 0x20($s3) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf19, 0x30($s3) */);
            var_s7 += 1;
            sceVu0ApplyMatrix(&sp20, &sp30, spB4, var_a3);
            temp_v0 = (M2C_FIELD(&mm_data, s32 *, 8) * 0x10) + &mini_map_data;
            temp_f4 = sp24 * 0.5f;
            temp_f3 = M2C_FIELD(temp_v0, f32 *, 4);
            sp24 = temp_f4;
            sp20 += M2C_FIELD(arg0, f32 *, 0) + ((M2C_FIELD(M2C_FIELD(&pgroup_buff, void **, 0x180), f32 *, 0) * M2C_FIELD(temp_v0, f32 *, 0)) / 80000.0f);
            sp24 = temp_f4 + (M2C_FIELD(arg0, f32 *, 4) + (temp_f3 - ((M2C_FIELD(M2C_FIELD(&pgroup_buff, void **, 0x180), f32 *, 4) * temp_f3) / 80000.0f)));
            sceVu0FTOI4Vector(&sp10, &sp20, &mini_map_data);
            M2C_FIELD(temp_s0, u16 *, 0x10) = sp10;
            M2C_FIELD(temp_s0, u16 *, 0x12) = sp14;
            M2C_FIELD(temp_s0, s32 *, 0x14) = 0xFFFF;
            sceVu0ApplyMatrix(&sp20, &sp30, spB8);
            temp_v0_2 = (M2C_FIELD(&mm_data, s32 *, 8) * 0x10) + &mini_map_data;
            temp_f4_2 = sp24 * 0.5f;
            temp_f3_2 = M2C_FIELD(temp_v0_2, f32 *, 4);
            sp24 = temp_f4_2;
            sp20 += M2C_FIELD(arg0, f32 *, 0) + ((M2C_FIELD(M2C_FIELD(&pgroup_buff, void **, 0x180), f32 *, 0) * M2C_FIELD(temp_v0_2, f32 *, 0)) / 80000.0f);
            sp24 = temp_f4_2 + (M2C_FIELD(arg0, f32 *, 4) + (temp_f3_2 - ((M2C_FIELD(M2C_FIELD(&pgroup_buff, void **, 0x180), f32 *, 4) * temp_f3_2) / 80000.0f)));
            sceVu0FTOI4Vector(&sp10, &sp20, &mini_map_data);
            M2C_FIELD(temp_s0, u16 *, 0x20) = sp10;
            M2C_FIELD(temp_s0, u16 *, 0x22) = sp14;
            M2C_FIELD(temp_s0, s32 *, 0x24) = 0xFFFF;
            sceVu0ApplyMatrix(&sp20, &sp30, spBC);
            temp_v0_3 = (M2C_FIELD(&mm_data, s32 *, 8) * 0x10) + &mini_map_data;
            temp_f4_3 = sp24 * 0.5f;
            temp_f3_3 = M2C_FIELD(temp_v0_3, f32 *, 4);
            sp24 = temp_f4_3;
            sp20 += M2C_FIELD(arg0, f32 *, 0) + ((M2C_FIELD(M2C_FIELD(&pgroup_buff, void **, 0x180), f32 *, 0) * M2C_FIELD(temp_v0_3, f32 *, 0)) / 80000.0f);
            sp24 = temp_f4_3 + (M2C_FIELD(arg0, f32 *, 4) + (temp_f3_3 - ((M2C_FIELD(M2C_FIELD(&pgroup_buff, void **, 0x180), f32 *, 4) * temp_f3_3) / 80000.0f)));
            sceVu0FTOI4Vector(&sp10, &sp20, &mini_map_data);
            var_a3 = var_s7 < 2;
            M2C_FIELD(temp_s0, u16 *, 0x32) = sp14;
            M2C_FIELD(temp_s0, u16 *, 0x30) = sp10;
            M2C_FIELD(temp_s0, s32 *, 0x34) = 0xFFFF;
            M2C_FIELD(temp_s0, s64 *, 8) = (s64) ((M2C_FIELD(temp_s0, s64 *, 8) & ((((-1 << 0x10) | 0xFF) << 0x10) | 0xFFFF)) | ((s64) ((s32) (M2C_FIELD(&mm_data, u8 *, 0xC) << 7) / 30) << 0x18));
            M2C_FIELD(temp_s0, s64 *, 0x18) = (s64) ((M2C_FIELD(temp_s0, s64 *, 0x18) & ((((-1 << 0x10) | 0xFF) << 0x10) | 0xFFFF)) | ((s64) ((s32) (M2C_FIELD(&mm_data, u8 *, 0xC) << 7) / 30) << 0x18));
            M2C_FIELD(temp_s0, s64 *, 0x28) = (s64) ((M2C_FIELD(temp_s0, s64 *, 0x28) & ((((-1 << 0x10) | 0xFF) << 0x10) | 0xFFFF)) | ((s64) ((s32) (M2C_FIELD(&mm_data, u8 *, 0xC) << 7) / 30) << 0x18));
        } while (var_a3 != 0);
    }
    var_s4 = &group_buff;
    var_a7 = 0xFFFF;
    var_a3_2 = 0xFF;
    var_a5 = 0x40;
    var_a4 = 0x70;
    var_a6 = 1;
    var_s7_2 = 1;
    do {
        spB0 = var_s7_2;
        var_s7_3 = 0xFE;
loop_7:
        if (M2C_FIELD(var_s4, s32 *, 0xC8) != 0) {
            temp_v1 = M2C_FIELD(var_s4, void **, 0xC0);
            temp_f7 = M2C_FIELD(arg0, f32 *, 0);
            temp_v0_4 = (M2C_FIELD(&mm_data, s32 *, 8) * 0x10) + &mini_map_data;
            temp_f8 = M2C_FIELD(temp_v0_4, f32 *, 0);
            temp_f4_4 = M2C_FIELD(temp_v0_4, f32 *, 4);
            temp_f5 = M2C_FIELD(arg0, f32 *, 4);
            temp_s1 = (*(s32 *)0x70003FFC * 0x60) + var_s4 + 0x20;
            sp20 = temp_f7 + -3.5f + ((M2C_FIELD(temp_v1, f32 *, 0) * temp_f8) / 80000.0f);
            sp24 = temp_f5 + -1.75f + (temp_f4_4 - ((M2C_FIELD(temp_v1, f32 *, 4) * temp_f4_4) / 80000.0f));
            sp28 = temp_f7 + 3.5f + ((M2C_FIELD(temp_v1, f32 *, 0) * temp_f8) / 80000.0f);
            spC0 = var_a3_2;
            spD0 = var_a4;
            spE0 = var_a5;
            spF0 = var_a6;
            sp100 = var_a7;
            sp2C = temp_f5 + 1.75f + (temp_f4_4 - ((M2C_FIELD(temp_v1, f32 *, 4) * temp_f4_4) / 80000.0f));
            sceVu0FTOI4Vector(&sp10, &sp20, (M2C_UNK *)0x60, var_a3_2, var_a4, var_a5, var_a6, var_a7);
            M2C_FIELD(temp_s1, u16 *, 0x20) = sp10;
            M2C_FIELD(temp_s1, u16 *, 0x22) = sp14;
            M2C_FIELD(temp_s1, u16 *, 0x30) = sp18;
            M2C_FIELD(temp_s1, u16 *, 0x32) = sp1C;
            temp_a2 = M2C_FIELD(var_s4, void **, 0xC0);
            var_a7 = sp100;
            M2C_FIELD(temp_s1, s32 *, 0x24) = (s32) var_a7;
            M2C_FIELD(temp_s1, s32 *, 0x34) = (s32) var_a7;
            var_a6 = spF0;
            var_a3_2 = spC0;
            var_a4 = spD0;
            var_a5 = spE0;
            if (M2C_FIELD(M2C_FIELD(temp_a2, void **, 0x4C), u8 *, 0x10) == var_a6) {
                if (M2C_FIELD(temp_a2, u8 *, 0x30) == 0) {
                    sp0 = 0x40;
                    sp2 = 0x40;
                    var_lo = (s32) (M2C_FIELD(&mm_data, u8 *, 0xC) << 7) / 30;
                    sp4 = 0x80;
                } else {
                    sp0 = 0x80;
                    sp2 = 0x40;
                    var_lo = (s32) (M2C_FIELD(&mm_data, u8 *, 0xC) << 7) / 30;
                    sp4 = 0x40;
                }
            } else if (M2C_FIELD(temp_a2, u8 *, 0x30) == 0) {
                sp0 = 0;
                sp2 = 0;
                var_lo = (s32) (M2C_FIELD(&mm_data, u8 *, 0xC) << 6) / 30;
                sp4 = 0x80;
            } else {
                sp0 = 0x80;
                sp2 = 0;
                var_lo = (s32) (M2C_FIELD(&mm_data, u8 *, 0xC) << 6) / 30;
                sp4 = 0;
            }
            sp6 = (u16) var_lo;
            temp_a0 = M2C_FIELD(var_s4, void **, 0xC0);
            if (M2C_FIELD(temp_a0, u8 *, 0x31) != 2) {
                if (M2C_FIELD(M2C_FIELD(temp_a0, void **, 0x4C), u8 *, 0x10) == var_a6) {
                    temp_v0_5 = M2C_FIELD(var_s4, s32 *, 0xC4);
                    if (M2C_FIELD(temp_a0, u8 *, 0x30) == 0) {
                        if (temp_v0_5 >= 0x3C) {
                            sp0 = (s16) var_a4;
                            sp2 = (u16) var_a4;
                            sp4 = 0x80;
                        } else {
                            sp0 = 0x40;
                            sp2 = 0x40;
                            sp4 = 0x80;
                        }
                    } else {
                        sp0 = 0x80;
                        if (temp_v0_5 < 0x3C) {
                            sp2 = 0x40;
                            sp4 = 0x40;
                        } else {
                            sp2 = (u16) var_a4;
                            sp4 = (u16) var_a4;
                        }
                    }
                }
            } else {
                temp_a2_2 = M2C_FIELD(var_s4, s32 *, 0xC4);
                if (temp_a2_2 < 0x3C) {
                    sp0 = (u16) sp0 + ((s32) ((var_a3_2 - sp0) * temp_a2_2) / 60);
                    sp2 += (s32) ((var_a3_2 - (s16) sp2) * temp_a2_2) / 60;
                    sp4 += (s32) ((var_a5 - (s16) sp4) * temp_a2_2) / 60;
                } else {
                    temp_a0_2 = temp_a2_2 - 0x3C;
                    sp0 = var_a3_2 - ((s32) ((var_a3_2 - sp0) * temp_a0_2) / 60);
                    sp2 = var_a3_2 - ((s32) ((var_a3_2 - (s16) sp2) * temp_a0_2) / 60);
                    sp4 = var_a5 - ((s32) ((var_a5 - (s16) sp4) * temp_a0_2) / 60);
                }
            }
            M2C_FIELD(temp_s1, s64 *, 0x10) = (s64) (sp0 | (0x8000 << 0x11) | ((sp4 << 0x10) | ((s64) ((s64) sp2 << 0x30) >> 0x28)) | ((s64) ((s64) sp6 << 0x30) >> 0x18));
        }
        var_s7_3 -= 1;
        var_s4 += 0xD0;
        if (var_s7_3 >= 0) {
            goto loop_7;
        }
        var_s7_2 = spB0 + 1;
    } while (spB0 < 2);
}
