/* First draft (m2c --valid-syntax), not yet cleaned up: types are placeholders. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ({ __typeof__(expr) m2c_t = (expr); *(type *)&m2c_t; })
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
static f32 sp0;
static f32 sp8;
s32 GetModelData(); /* extern */
M2C_UNK GetRootTrans();             /* extern */
M2C_UNK InitFaceAnim(); /* extern */
s32 SetDispHorse();                              /* extern */
M2C_UNK dismount_horse();                     /* extern */
M2C_UNK set_draw_model();   /* extern */
M2C_UNK set_motion();       /* extern */
extern M2C_UNK gCharaParam;
extern void *gDData;
extern s32 gGameMode;
extern s32 gMaxDispCnt;
extern s32 gModelTable;
extern M2C_UNK gMotionData;
extern M2C_UNK gMotionModelID;
extern s32 gMotionTable;
extern M2C_UNK gStageClutTable;
extern M2C_UNK maindata;

void *set_disp_model(void *arg0, s32 arg2, s32 *arg3) {
    s32 sp10;
    s32 sp14;
    f32 temp_a5;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f1;
    s32 *var_a0;
    s32 *var_a2_2;
    s32 *var_a3;
    s32 *var_a3_2;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a0_2;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a2;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    u8 temp_a0;
    u8 var_a1_3;
    s8 *temp_a3;
    s8 *temp_s1;
    s8 *var_a5;
    s8 *var_s0;

    var_a2 = arg2;
    var_a3 = arg3;
    temp_s1 = arg0 + 0x50;
    temp_a0 = M2C_FIELD(arg0, u8 *, 0x26);
    sp10 = (s32) temp_a0;
    sp14 = (s32) M2C_FIELD(arg0, u8 *, 0x27);
    if (gGameMode & 4) {
        var_a2 = 0;
        var_v1 = 0;
        var_a5 = gDData;
        if ((gModelTable != -1) && (var_a0 = &gModelTable + 0x4A40, (gModelTable != temp_a0))) {
            var_a3 = (s32 *)-1;
loop_4:
            var_v1 += 1;
            var_a0 += 4;
            if (var_v1 < 0x27) {
                temp_v0 = *var_a0;
                if (temp_v0 == -1) {
                    sp10 = 0;
                } else {
                    if (temp_v0 == temp_a0) {
                        var_a2 = var_v1;
                        goto block_10;
                    }
                    goto loop_4;
                }
            } else {
                goto block_10;
            }
        } else {
block_10:
            sp10 = var_a2;
        }
    } else {
        var_a3 = &sp10;
        switch (temp_a0) {
        case 28:
        case 29:
        case 31:
        case 32:
        case 33:
        case 36:
        case 37:
        case 38:
            temp_v1 = sp14;
            var_a2 = (temp_v1 % 3) + (*((temp_v1 / 3) + (M2C_FIELD(&maindata, u8 *, 0x3E91) * 5) + &gStageClutTable) * 3);
            sp14 = var_a2;
            break;
        }
        var_a5 = gDData;
        if (gModelTable != -1) {
            var_a2 = *var_a3;
            var_a1 = 1;
            if (gModelTable == var_a2) {
                *var_a3 = 0;
            } else {
loop_17:
                if (var_a1 < 0x27) {
                    temp_v1_2 = (&gModelTable + 0x4A40)[var_a1];
                    if (temp_v1_2 != -1) {
                        if (temp_v1_2 != var_a2) {
                            var_a1 += 1;
                            goto loop_17;
                        }
                        *var_a3 = var_a1;
                    }
                }
            }
        }
    }
    var_a1_2 = gMaxDispCnt;
    var_v1_2 = 0;
    temp_a0_2 = var_a1_2;
    var_s0 = var_a5;
loop_26:
    if (var_v1_2 < temp_a0_2) {
        if (M2C_FIELD(var_s0, s8 *, 0x26) != 0) {
            if (M2C_FIELD(var_s0, s32 *, 0x18) == temp_s1) {
                if (var_v1_2 >= gMaxDispCnt) {
                    goto block_33;
                }
                goto block_65;
            }
            goto block_25;
        }
        var_a1_2 = ((var_a1_2 ^ temp_a0_2) == 0) ? var_v1_2 : var_a1_2;
block_25:
        var_v1_2 += 1;
        var_s0 += 0x21E0;
        goto loop_26;
    }
block_33:
    if (var_a1_2 != gMaxDispCnt) {
        var_s0 = (var_a1_2 * 0x21E0) + var_a5;
        M2C_FIELD(var_s0, s8 *, 0x28) = -1;
        M2C_FIELD(var_s0, s8 *, 0x26) = 1;
        M2C_FIELD(var_s0, s8 *, 0x2A) = -1;
        M2C_FIELD(var_s0, s8 *, 0x2B) = -1;
        M2C_FIELD(var_s0, s8 *, 0x29) = -1;
        M2C_FIELD(var_s0, void **, 8) = arg0;
        if (gGameMode & 4) {
            var_f0 = 1.0f;
        } else {
            if ((gGameMode & 0x12) != 2) {
                goto block_46;
            }
            if (M2C_FIELD(arg0, s8 *, 0x1DE) != 0x1A) {
block_46:
                var_a2 = 0x130;
                var_a1_2 = (s32) ((M2C_FIELD(arg0, u8 *, 0x26) * 0x130) + &gCharaParam);
                var_f0_2 = M2C_FIELD(var_a1_2, f32 *, 0xE8);
                var_f1 = M2C_FIELD(((*((M2C_FIELD(arg0, u8 *, 0x28) * 4) + &gMotionModelID) * 0x130) + &gCharaParam), f32 *, 0xE8);
            } else {
                var_f1 = 118.59f;
                var_f0_2 = M2C_FIELD(((M2C_FIELD(arg0, u8 *, 0x26) * 0x130) + &gCharaParam), f32 *, 0xE8);
            }
            var_f0 = var_f0_2 / var_f1;
        }
        M2C_FIELD(var_s0, f32 *, 0x21D0) = var_f0;
        set_draw_model(var_s0, GetModelData(sp10, (void *) var_a1_2, var_a2, var_a3, gMaxDispCnt, var_a5, &gModelTable), temp_s1, sp14 * 4);
        M2C_FIELD(var_s0, s16 *, 0x2E) = 0;
        if (((gGameMode & 0x12) != 2) && (M2C_FIELD(arg0, f32 *, 0x50) < 0.0f)) {
            M2C_FIELD(arg0, f32 *, 0x50) = 0.0f;
        }
        M2C_FIELD(var_s0, s8 *, 0x27) = 0;
        GetRootTrans(M2C_FIELD(temp_s1, s32 *, 0x30), sp, M2C_FIELD(arg0, f32 *, 0x50));
        M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
        M2C_ERROR(/* unknown instruction: vcallms 0x20 */);
        temp_a5 = M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */);
        var_a5 = M2C_ERROR(/* unknown instruction: qmfc2 $a5, $vf2 */);
        M2C_FIELD(temp_s1, f32 *, 0x50) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x50) + ((sp8 * temp_a5) + (sp0 * M2C_BITWISE(f32, var_a5))));
        M2C_FIELD(temp_s1, f32 *, 0x58) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x58) + ((sp8 * M2C_BITWISE(f32, var_a5)) - (sp0 * temp_a5)));
        var_a1_3 = M2C_FIELD(arg0, u8 *, 0x28);
        if (!(gGameMode & 4)) {
            var_a3_2 = (s32 *)0x350000;
            if (M2C_FIELD(&maindata, u8 *, 0x3E91) == 5) {
                if (var_a1_3 == 0x14) {
                    var_a1_3 = 0x15;
                } else {
                    var_a1_3 = ((var_a1_3 ^ 0x16) == 0) ? 0x17U : var_a1_3;
                    goto block_56;
                }
            }
        } else {
block_56:
            var_a3_2 = &gMotionTable;
        }
        var_v1_3 = 0;
        temp_a2 = *var_a3_2;
        var_a0_2 = 0;
        if (temp_a2 != -1) {
            var_a2_2 = var_a3_2;
            if (temp_a2 != var_a1_3) {
loop_60:
                var_a0_2 += 1;
                var_a2_2 += 4;
                if (var_a0_2 < 0x18) {
                    temp_v0_2 = *var_a2_2;
                    if (temp_v0_2 != -1) {
                        if (temp_v0_2 == var_a1_3) {
                            var_v1_3 = var_a0_2;
                        } else {
                            goto loop_60;
                        }
                    }
                }
            }
        }
        M2C_FIELD(var_s0, u16 *, 0x21D6) = (u16) M2C_FIELD(((var_v1_3 * 0x10) + &gMotionData), u16 *, 2);
block_65:
        M2C_FIELD(temp_s1, void **, 0x34) = var_s0;
        M2C_FIELD(temp_s1, s8 *, 0x190) = 1;
        temp_a3 = M2C_FIELD(var_s0, void **, 0x1C);
        InitFaceAnim(var_s0 + 0x2140, ((u32) ((M2C_FIELD(arg0, u8 *, 0x26) - 0x1C) & 0xFF) > 7U) ? 4 : 2, M2C_FIELD(temp_a3, s32 *, 0x14), temp_a3, 4, M2C_BITWISE(f32, var_a5));
        temp_a0_3 = M2C_FIELD(temp_s1, s32 *, 0x38);
        if ((temp_a0_3 != 0) && (SetDispHorse(temp_a0_3) == 0)) {
            dismount_horse(arg0);
            set_motion(0, temp_s1, 0);
        }
        return var_s0;
    }
    return NULL;
}
