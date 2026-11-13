/* Draft imported from legacy /tmp/claude-0/-home-user-HWDE-decomp/c508ecbf-d377-5b40-9ebe-3b4f4d7fde18/scratchpad/md__SetEvScheduler.c (wave 2, n5c). */
/* m2c --valid-syntax draft (wave 2, n5c): mechanical first draft, field accesses still raw offsets. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
typedef float f32; typedef double f64;
typedef int s128 __attribute__((mode(TI))); typedef unsigned int u128 __attribute__((mode(TI)));
#define NULL ((void *)0)
/*
 * This header contains macros emitted by m2c in "valid syntax" mode,
 * which can be enabled by passing `--valid-syntax` on the command line.
 *
 * In this mode, unhandled types and expressions are emitted as macros so
 * that the output is compilable without human intervention.
 */

#ifndef M2C_MACROS_H
#define M2C_MACROS_H

/* Unknown types */
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;

/* Unknown field access, like `*(type_ptr) &expr->unk_offset` */
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

/* Bitwise (reinterpret) cast */
#define M2C_BITWISE(type, expr) ((type)(expr))

/* Unaligned reads */
#define M2C_LWL(expr) (expr)
#define M2C_FIRST3BYTES(expr) (expr)
#define M2C_UNALIGNED32(expr) (expr)

/* Unhandled instructions */
#define M2C_ERROR(desc) (0)
#define M2C_TRAP_IF(cond) (0)
#define M2C_BREAK() (0)
#define M2C_SYNC() (0)
#define M2C_DCACHE_CLEAN(addr) (0)
#define M2C_DCACHE_INVALIDATE(addr) (0)
#define M2C_DCACHE_CLEAN_INVALIDATE(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO_LOCKED(addr) (0)
#define M2C_ICACHE_INVALIDATE(addr) (0)
#define M2C_PREFETCH(addr) (0)
#define M2C_PREFETCH_STORE(addr) (0)

#define GLUE_F64(a, b) (0.0)
#define MULT_HI(a, b) (0)
#define MULTU_HI(a, b) (0)
#define DMULT_HI(a, b) (0)
#define DMULTU_HI(a, b) (0)
#define CLZ(x) (0)
#define REVERSE_BITS(x) (0)
#define ROTATE_RIGHT(x, shift) (0)
#define ARM_RRX(x, carry) (0)
#define BSWAP32(x) (0)
#define BSWAP16(x) (0)
#define BSWAP16X2(x) (0)

/* Carry/overflow bits from partially-implemented instructions */
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)

/* Memcpy patterns */
#define M2C_MEMCPY_ALIGNED memcpy
#define M2C_MEMCPY_UNALIGNED memcpy
#define M2C_STRUCT_COPY memcpy

/* Sh2 control register loads/stores */
#define M2C_LOAD_SR() (0)
#define M2C_LOAD_GBR() (0)
#define M2C_LOAD_VBR() (0)
#define M2C_STORE_SR(a)
#define M2C_STORE_GBR(a)
#define M2C_STORE_VBR(a)

#define M2C_CMP_STR(a, b) (0)
#define M2C_TAS_B(a) (0)

#endif

extern s32 set_evrob;
extern s32 jtbl_003ab5d0;
extern s32 draw_evrob;
extern M2C_UNK EndEventDeadFlag_evcont;
extern s8 EndEventDeadFlag_rob;
extern M2C_UNK EvBaseMATRIX;
extern f32 EvBaseYANG;
extern M2C_UNK EvrobLiveID;
extern M2C_UNK _nGeneHorseMot;
extern M2C_UNK _nGeneMot;
extern s32 gGameMode;
extern s32 gGameModeSet;
extern M2C_UNK maindata;
extern M2C_UNK unit_data_table;

void _SetEvScheduler(f32 *arg0) {
    s8 sp[0x400];
    M2C_UNK sp94;
    M2C_UNK sp28;
    f32 sp30;
    f32 sp3C;
    f32 sp40;
    f32 sp4C;
    f32 spC0;
    f32 spC4;
    f32 spC8;                                       /* compiler-managed */
    f32 spCC;
    M2C_UNK spD0;
    f32 spE0;
    M2C_UNK spE4;
    M2C_UNK spE8;
    s32 spEC;
    s32 spF0;
    f32 *spF4;
    s32 spF8;
    s32 spFC;
    s32 sp100;
    s32 sp104;
    s32 sp108;
    s32 sp10C;
    s32 sp110;
    s32 sp114;
    f32 *sp118;
    f32 *sp11C;
    M2C_UNK *var_a2_2;
    M2C_UNK *var_v0;
    f32 *temp_a0;
    f32 *temp_a0_3;
    f32 temp_f24;
    f32 *temp_s1;
    f32 *temp_s1_2;
    f32 *temp_s1_3;
    f32 *temp_s1_4;
    f32 *temp_s2;
    f32 *temp_s2_2;
    f32 *temp_s2_3;
    f32 *temp_s2_4;
    f32 *var_a1;
    f32 *var_a2;
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f23;
    f32 temp_f2;
    f32 var_f12;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f20;
    f32 var_f20_2;
    f32 var_f21;
    f32 var_f21_2;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f3;
    s16 temp_a0_5;
    s16 temp_a0_6;
    s16 temp_a1_5;
    s16 temp_a1_6;
    s16 temp_s1_9;
    s16 temp_s2_5;
    s16 temp_s3_6;
    s16 temp_v1;
    s16 temp_v1_4;
    s32 temp_a0_4;
    s32 temp_a2_4;
    s32 temp_a2_5;
    s32 temp_s1_10;
    s32 temp_s3_7;
    s32 temp_s4_6;
    s32 temp_s5_4;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 var_a0;
    s32 var_v0_4;
    s8 temp_a1_4;
    s8 temp_s5;
    s8 temp_s5_2;
    s8 temp_s5_3;
    s8 temp_s7;
    s8 temp_s7_2;
    s8 temp_v0;
    s8 temp_v1_2;
    s8 temp_v1_3;
    s8 var_v0_2;
    s8 var_v0_3;
    u16 temp_s3;
    u16 temp_s3_2;
    u16 temp_s4;
    u16 temp_s4_2;
    u8 temp_a1;
    u8 temp_a2_2;
    u8 temp_s3_3;
    u8 temp_s3_4;
    u8 temp_s3_5;
    u8 temp_s4_3;
    u8 temp_s4_4;
    u8 temp_s4_5;
    u8 temp_s7_3;
    u8 var_a3;
    u8 var_a4;
    void **temp_s0;
    void **temp_s0_2;
    void *temp_a0_2;
    void *temp_a0_7;
    void *temp_a1_2;
    void *temp_a1_3;
    void *temp_a2;
    void *temp_a2_3;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;
    void *temp_s0_6;
    void *temp_s1_5;
    void *temp_s1_6;
    void *temp_s1_7;
    void *temp_s1_8;
    void *temp_s8;
    void *temp_v0_2;
    void *temp_v0_5;
    void *var_s0;
    void *var_s2;
    void *var_s6;

    spF4 = arg0;
    if (gGameMode & 2) {
        temp_s8 = g_EventGetManagerPtr();
        if (M2C_FIELD(spF4, u16 *, 0x10) == 1) {
            EndEventDeadFlag_rob = 0;
            *(M2C_FIELD(spF4, u16 *, 2) + &EndEventDeadFlag_evcont) = 0;
            M2C_ERROR(/* unknown instruction: vsub.xyzw $vf4xyzw, $vf0xyzw, $vf0xyzw */);
            M2C_ERROR(/* unknown instruction: vadd.w $vf4w, $vf4w, $vf0w */);
            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf5xyzw, $vf4xyzw */);
            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf6xyzw, $vf5xyzw */);
            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf7xyzw, $vf6xyzw */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf4, 0x30($v1) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf5, 0x20($v1) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf6, 0x10($v1) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf7, ($v1) */);
            PushOfViewData(&EndEventDeadFlag_evcont, &EndEventDeadFlag_evcont, spF4);
            InitUnitEvent();
            g_InitEventData();
        }
        if (*(M2C_FIELD(spF4, u16 *, 2) + &EndEventDeadFlag_evcont) != 0) {
            g_ClearEventData(spF4);
            UnlinkList(spF4);
            PopOfViewData();
            RecoverUnitEvent();
            SetCameraZAng(0.0f);
            if (g_EventCheckStack() == 0) {
                M2C_FIELD(temp_s8, s32 *, 0x6F4) = 0;
                KPutsStandard();
                kanji_fade(0);
                gGameModeSet |= 0x10;
                fade_start(0x28, g_EventGetFadeType(), 0);
            }
        } else {
            var_s6 = M2C_FIELD(spF4, void **, 0x5C);
            temp_v0 = g_EventGetEndFlag(spF4);
            if ((temp_v0 == 1) && (g_EventGetFadeFlag(spF4) == 0)) {
                EndEventDeadFlag_rob = temp_v0;
                sp118 = &sp30;
                sp11C = &sp40;
                *(M2C_FIELD(spF4, u16 *, 2) + &EndEventDeadFlag_evcont) = temp_v0;
            } else {
                var_a1 = &sp30;
                var_a2 = &sp40;
                sp118 = var_a1;
                sp11C = var_a2;
                if ((u16) M2C_FIELD(spF4, u16 *, 0x12) < (u16) M2C_FIELD(spF4, u16 *, 0x10)) {
loop_11:
                    temp_v1 = M2C_FIELD(var_s6, s16 *, 0);
                    if ((u32) temp_v1 < 0x100U) {
                        temp_a0 = *((temp_v1 * 4) + &jtbl_003ab5d0);
                        switch (temp_v1) {
                        case 0x0:
                            temp_v0_2 = var_s6 + 4;
                            spCC = 1.0f;
                            spC4 = -(f32) M2C_FIELD(temp_v0_2, s32 *, 4);
                            spC0 = (f32) M2C_FIELD(var_s6, s32 *, 4);
                            spC8 = -(f32) M2C_FIELD(temp_v0_2, s32 *, 8);
                            var_f3 = -(((f32) M2C_FIELD(temp_v0_2, s32 *, 0xC) * 3.1415927f) / 180.0f);
                            spE0 = var_f3;
                            if (var_f3 > 3.1415927f) {
                                var_f3 -= 6.2831855f;
                                goto block_17;
                            }
                            var_v0 = (M2C_UNK *)0x420000;
                            if (var_f3 <= -3.1415927f) {
                                var_f3 += 6.2831855f;
block_17:
                                var_v0 = &EvBaseMATRIX;
                            }
                            spE0 = var_f3;
                            M2C_ERROR(/* unknown instruction: vsub.xyzw $vf4xyzw, $vf0xyzw, $vf0xyzw */);
                            M2C_ERROR(/* unknown instruction: vadd.w $vf4w, $vf4w, $vf0w */);
                            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf5xyzw, $vf4xyzw */);
                            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf6xyzw, $vf5xyzw */);
                            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf7xyzw, $vf6xyzw */);
                            M2C_ERROR(/* unknown instruction: sqc2 $vf4, 0x30($s0) */);
                            M2C_ERROR(/* unknown instruction: sqc2 $vf5, 0x20($s0) */);
                            M2C_ERROR(/* unknown instruction: sqc2 $vf6, 0x10($s0) */);
                            M2C_ERROR(/* unknown instruction: sqc2 $vf7, ($s0) */);
                            M2C_ERROR(/* unknown instruction: lqc2 $vf16, ($s0) */);
                            M2C_ERROR(/* unknown instruction: lqc2 $vf17, 0x10($s0) */);
                            M2C_ERROR(/* unknown instruction: lqc2 $vf18, 0x20($s0) */);
                            M2C_ERROR(/* unknown instruction: lqc2 $vf19, 0x30($s0) */);
                            M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
                            M2C_ERROR(/* unknown instruction: vcallms 0x70 */);
                            M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */);
                            M2C_ERROR(/* unknown instruction: sqc2 $vf16, ($s0) */);
                            M2C_ERROR(/* unknown instruction: sqc2 $vf17, 0x10($s0) */);
                            M2C_ERROR(/* unknown instruction: sqc2 $vf18, 0x20($s0) */);
                            M2C_ERROR(/* unknown instruction: sqc2 $vf19, 0x30($s0) */);
                            sceVu0TransMatrix(var_v0, var_v0, &spC0);
                            EvBaseYANG = spE0;
                            spC0 = M2C_FIELD(var_v0, f32 *, 0x30);
                            spC4 = M2C_FIELD(var_v0, f32 *, 0x34);
                            spC8 = M2C_FIELD(var_v0, f32 *, 0x38);
                            spCC = 1.0f;
                            g_SetEventStgEfctStat(0);
                            break;
                        case 0x1:
                            g_EventSetBaseDynamic(M2C_FIELD(&maindata, u8 *, 0x3E91), &spC0, &spE0);
                            M2C_ERROR(/* unknown instruction: vsub.xyzw $vf4xyzw, $vf0xyzw, $vf0xyzw */);
                            M2C_ERROR(/* unknown instruction: vadd.w $vf4w, $vf4w, $vf0w */);
                            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf5xyzw, $vf4xyzw */);
                            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf6xyzw, $vf5xyzw */);
                            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf7xyzw, $vf6xyzw */);
                            M2C_ERROR(/* unknown instruction: sqc2 $vf4, 0x30($a0) */);
                            M2C_ERROR(/* unknown instruction: sqc2 $vf5, 0x20($a0) */);
                            M2C_ERROR(/* unknown instruction: sqc2 $vf6, 0x10($a0) */);
                            M2C_ERROR(/* unknown instruction: sqc2 $vf7, ($a0) */);
                            M2C_ERROR(/* unknown instruction: lqc2 $vf16, ($a0) */);
                            M2C_ERROR(/* unknown instruction: lqc2 $vf17, 0x10($a0) */);
                            M2C_ERROR(/* unknown instruction: lqc2 $vf18, 0x20($a0) */);
                            M2C_ERROR(/* unknown instruction: lqc2 $vf19, 0x30($a0) */);
                            M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
                            M2C_ERROR(/* unknown instruction: vcallms 0x70 */);
                            M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */);
                            M2C_ERROR(/* unknown instruction: sqc2 $vf16, ($a0) */);
                            M2C_ERROR(/* unknown instruction: sqc2 $vf17, 0x10($a0) */);
                            M2C_ERROR(/* unknown instruction: sqc2 $vf18, 0x20($a0) */);
                            M2C_ERROR(/* unknown instruction: sqc2 $vf19, 0x30($a0) */);
                            sceVu0TransMatrix(&EvBaseMATRIX, &EvBaseMATRIX, &spC0);
                            EvBaseYANG = spE0;
                            g_SetEventStgEfctStat(1);
                            break;
                        case 0x2:
                            spC0 = (f32) M2C_FIELD(var_s6, s16 *, 6);
                            spC4 = -(f32) M2C_FIELD(var_s6, s16 *, 8);
                            spCC = 1.0f;
                            spC8 = -(f32) M2C_FIELD(var_s6, s16 *, 0xA);
                            M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
                            M2C_ERROR(/* unknown instruction: vcallms 0x0 */);
                            M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */);
                            M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
                            M2C_ERROR(/* unknown instruction: vcallms 0x10 */);
                            M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */);
                            M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
                            M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf2 */);
                            M2C_ERROR(/* unknown instruction: vcallms 0x30 */);
                            var_f2 = M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */) + EvBaseYANG;
                            spE0 = var_f2;
                            if (var_f2 > 3.1415927f) {
                                var_f2 -= 6.2831855f;
                                goto block_26;
                            }
                            if (!(var_f2 <= -3.1415927f)) {
                                var_a2_2 = (M2C_UNK *)0x420000;
                            } else {
                                var_f2 += 6.2831855f;
block_26:
                                var_a2_2 = &EvBaseMATRIX;
                            }
                            spE0 = var_f2;
                            sceVu0ApplyMatrix(&spC0, var_a2_2, &spC0);
                            temp_s3 = M2C_FIELD(var_s6, u16 *, 2);
                            temp_s4 = (u16) M2C_FIELD(var_s6, s32 *, 4);
                            temp_s0 = (temp_s3 * 4) + &EvrobLiveID;
                            spF8 = (s32) M2C_FIELD(var_s6, u8 *, 0xE);
                            temp_s5 = M2C_FIELD(var_s6, s8 *, 0x10);
                            spFC = (s32) M2C_FIELD(var_s6, u8 *, 0x12);
                            sp100 = (s32) M2C_FIELD(var_s6, u8 *, 0x14);
                            temp_a1 = M2C_FIELD(var_s6, u8 *, 0x1A);
                            temp_s7 = M2C_FIELD(var_s6, s8 *, 0x18);
                            sp104 = (s32) temp_a1;
                            temp_a0_2 = *temp_s0;
                            var_f20 = (f32) M2C_FIELD(var_s6, s16 *, 0x16);
                            var_f21 = (f32) M2C_FIELD(var_s6, s16 *, 0x1C);
                            var_s2 = temp_a0_2;
                            if (temp_a0_2 == NULL) {
                                var_s2 = getList(5, temp_a1);
                                if (var_s2 != NULL) {
                                    *temp_s0 = var_s2;
                                    goto block_30;
                                }
                            } else {
block_30:
                                var_s0 = var_s2 + 0x10;
                                temp_s1 = var_s2 + 0x60;
                                if (M2C_FIELD(var_s0, s32 *, 0x88) != 0) {
                                    dismount_horse(var_s0);
                                }
                                M2C_FIELD(var_s0, s8 *, 0x14) = (s8) temp_s3;
                                M2C_FIELD(var_s0, f32 *, 0xA0) = spC0;
                                M2C_FIELD(var_s0, f32 *, 0xA4) = spC4;
                                M2C_FIELD(var_s0, f32 *, 0xA8) = spC8;
                                M2C_FIELD(var_s0, s8 *, 0x1C) = 0;
                                M2C_FIELD(var_s0, f32 *, 0xAC) = 1.0f;
                                M2C_FIELD(var_s0, s8 *, 0x17) = 6;
                                M2C_FIELD(var_s0, s8 *, 0x1D) = 1;
                                M2C_FIELD(var_s0, s8 *, 0x16) = 1;
                                temp_v0_3 = temp_s4 * 7;
                                M2C_FIELD(var_s0, f32 *, 0xA4) = get_height2(var_s2 + 0xB0, &spD0, &spE4, 1);
                                M2C_FIELD(var_s0, f32 *, 0x94) = spE0;
                                temp_a2 = &unit_data_table + temp_v0_3;
                                M2C_FIELD(var_s0, u8 *, 0x25) = (u8) *(temp_v0_3 + &unit_data_table);
                                M2C_FIELD(var_s0, u8 *, 0x26) = (u8) M2C_FIELD(temp_a2, u8 *, 2);
                                M2C_FIELD(var_s0, u8 *, 0x27) = (u8) M2C_FIELD(temp_a2, u8 *, 3);
                                M2C_FIELD(var_s0, u8 *, 0x2A) = (u8) M2C_FIELD(temp_a2, u8 *, 5);
                                M2C_FIELD(var_s0, u8 *, 0x28) = (u8) M2C_FIELD(temp_a2, u8 *, 4);
                                if (temp_s5 > 0) {
                                    M2C_FIELD(var_s0, u8 *, 0x28) = (u8) temp_s5;
                                    init_motion_table(temp_s1, temp_s5 & 0xFF, temp_a2, temp_a2, temp_a2);
                                }
                                if (var_f20 < 1.0f) {
                                    var_f20 = 1.0f;
                                }
                                set_motion(spFC, temp_s1, var_f20);
                                if (spF8 != 0) {
                                    if (RideHorse(var_s0, 0, spF8) != 0) {
                                        temp_s1_2 = M2C_FIELD(temp_s1, f32 **, 0x38);
                                        if (temp_s7 > 0) {
                                            if (temp_s7 == 0x1A) {
                                                change_motion_type(temp_s1_2, 0x1A);
                                            } else {
                                                change_motion_type(temp_s1_2, -1);
                                            }
                                            if (var_f21 < 1.0f) {
                                                var_f21 = 1.0f;
                                            }
                                            set_motion(sp104, temp_s1_2, var_f21);
                                        }
                                    }
                                } else {
                                    M2C_FIELD(temp_s1, f32 **, 0x38) = NULL;
                                }
                                var_v0_2 = 3;
                                if (sp100 != 0) {

                                } else {
block_75:
                                    var_v0_2 = 2;
                                }
block_76:
                                M2C_FIELD(var_s0, s8 *, 0x1A) = var_v0_2;
                                M2C_FIELD(var_s0, s8 *, 0x29) = 0;
                                temp_a1_2 = var_s2 + 0x260;
                                M2C_FIELD(temp_a1_2, s8 *, 0x11) = 0x1F;
                                M2C_FIELD(temp_a1_2, s8 *, 0x10) = 0x1F;
                                M2C_FIELD(var_s2, M2C_UNK **, 0x280) = &set_evrob;
                                M2C_FIELD(var_s2, M2C_UNK **, 0x284) = &draw_evrob;
                            }
                            break;
                        case 0x3:
                            temp_f2 = EvBaseYANG + 3.1415927f;
                            spE0 = temp_f2;
                            if (temp_f2 > 3.1415927f) {
                                var_f1 = temp_f2 - 6.2831855f;
                            } else {
                                var_f1 = temp_f2;
                                if (var_f1 <= -3.1415927f) {
                                    var_f1 += 6.2831855f;
                                }
                            }
                            temp_s3_2 = M2C_FIELD(var_s6, u16 *, 2);
                            spE0 = var_f1;
                            temp_a2_2 = M2C_FIELD(temp_s8, u8 *, 0x6D8);
                            temp_s0_2 = (temp_s3_2 * 4) + &EvrobLiveID;
                            temp_s4_2 = M2C_FIELD(temp_s8, u16 *, 0x6D4);
                            sp108 = (s32) temp_a2_2;
                            temp_s5_2 = (s8) M2C_FIELD(var_s6, s32 *, 4);
                            sp10C = (s32) (u8) M2C_FIELD(var_s6, s16 *, 6);
                            sp110 = (s32) (u8) M2C_FIELD(var_s6, s16 *, 8);
                            temp_s7_2 = (s8) M2C_FIELD(var_s6, s16 *, 0xC);
                            sp114 = (s32) M2C_FIELD(var_s6, u8 *, 0xE);
                            temp_a1_3 = *temp_s0_2;
                            var_f20_2 = (f32) M2C_FIELD(var_s6, s16 *, 0xA);
                            temp_f24 = M2C_FIELD(&EvBaseMATRIX, f32 *, 0x38);
                            var_f21_2 = (f32) (s16) M2C_FIELD(var_s6, s8 *, 0x10);
                            temp_f22 = M2C_FIELD(&EvBaseMATRIX, f32 *, 0x30);
                            temp_f23 = M2C_FIELD(&EvBaseMATRIX, f32 *, 0x34);
                            if (temp_a1_3 == NULL) {
                                var_s2 = getList(5, (u8) temp_a1_3, temp_a2_2);
                                if (var_s2 != NULL) {
                                    *temp_s0_2 = var_s2;
                                    goto block_57;
                                }
                            } else {
                                var_s2 = temp_a1_3;
block_57:
                                var_s0 = var_s2 + 0x10;
                                temp_s1_3 = var_s2 + 0x60;
                                if (M2C_FIELD(var_s0, s32 *, 0x88) != 0) {
                                    dismount_horse(var_s0);
                                }
                                M2C_FIELD(var_s0, s8 *, 0x14) = (s8) temp_s3_2;
                                M2C_FIELD(var_s0, f32 *, 0xA0) = temp_f22;
                                M2C_FIELD(var_s0, f32 *, 0xA4) = temp_f23;
                                M2C_FIELD(var_s0, f32 *, 0xA8) = temp_f24;
                                M2C_FIELD(var_s0, s8 *, 0x1C) = 0;
                                M2C_FIELD(var_s0, f32 *, 0xAC) = 1.0f;
                                M2C_FIELD(var_s0, s8 *, 0x17) = 6;
                                M2C_FIELD(var_s0, s8 *, 0x1D) = 1;
                                M2C_FIELD(var_s0, s8 *, 0x16) = 1;
                                temp_v0_4 = temp_s4_2 * 7;
                                M2C_FIELD(var_s0, f32 *, 0xA4) = get_height2(var_s2 + 0xB0, &spD0, &spE8, 1);
                                M2C_FIELD(var_s0, f32 *, 0x94) = var_f1;
                                temp_a2_3 = &unit_data_table + temp_v0_4;
                                M2C_FIELD(var_s0, u8 *, 0x25) = (u8) *(temp_v0_4 + &unit_data_table);
                                M2C_FIELD(var_s0, u8 *, 0x26) = (u8) M2C_FIELD(temp_a2_3, u8 *, 2);
                                M2C_FIELD(var_s0, u8 *, 0x27) = (u8) M2C_FIELD(temp_a2_3, u8 *, 3);
                                M2C_FIELD(var_s0, u8 *, 0x2A) = (u8) M2C_FIELD(temp_a2_3, u8 *, 5);
                                M2C_FIELD(var_s0, u8 *, 0x28) = (u8) M2C_FIELD(temp_a2_3, u8 *, 4);
                                if (temp_s5_2 > 0) {
                                    M2C_FIELD(var_s0, u8 *, 0x28) = (u8) temp_s5_2;
                                    init_motion_table(temp_s1_3, temp_s5_2 & 0xFF, temp_a2_3, temp_a2_3, temp_a2_3);
                                }
                                if (var_f20_2 < 1.0f) {
                                    var_f20_2 = 1.0f;
                                }
                                set_motion(sp10C, temp_s1_3, var_f20_2);
                                if (sp108 != 0) {
                                    if (RideHorse(var_s0, 0, sp108) != 0) {
                                        temp_s1_4 = M2C_FIELD(temp_s1_3, f32 **, 0x38);
                                        if (temp_s7_2 > 0) {
                                            if (temp_s7_2 == 0x1A) {
                                                change_motion_type(temp_s1_4, 0x1A);
                                            } else {
                                                change_motion_type(temp_s1_4, -1);
                                            }
                                            if (var_f21_2 < 1.0f) {
                                                var_f21_2 = 1.0f;
                                            }
                                            set_motion(sp114, temp_s1_4, var_f21_2);
                                        }
                                    }
                                } else {
                                    M2C_FIELD(temp_s1_3, f32 **, 0x38) = NULL;
                                }
                                var_v0_2 = 3;
                                if (sp110 == 0) {
                                    goto block_75;
                                }
                                goto block_76;
                            }
                            break;
                        case 0x4:
                            temp_a1_4 = (s8) M2C_FIELD(var_s6, s32 *, 4);
                            temp_s3_3 = (u8) M2C_FIELD(var_s6, s16 *, 6);
                            temp_s4_3 = (u8) M2C_FIELD(var_s6, s16 *, 8);
                            temp_s1_5 = *(((u8) M2C_FIELD(var_s6, u16 *, 2) * 4) + &EvrobLiveID);
                            temp_s5_3 = (s8) M2C_FIELD(var_s6, s16 *, 0xC);
                            temp_s7_3 = M2C_FIELD(var_s6, u8 *, 0xE);
                            if (temp_s1_5 != NULL) {
                                temp_s0_3 = temp_s1_5 + 0x10;
                                temp_s2 = temp_s1_5 + 0x60;
                                if (temp_a1_4 > 0) {
                                    if (M2C_FIELD(temp_s0_3, u8 *, 0x28) != temp_a1_4) {
                                        M2C_FIELD(temp_s0_3, u8 *, 0x28) = (u8) temp_a1_4;
                                        change_motion_type(temp_s2, temp_a1_4 & 0xFF, (s32) var_a2);
                                    }
                                    set_next_motion(temp_s3_3, temp_s2, M2C_FIELD(temp_s1_5, f32 *, 0x60));
                                    var_v0_3 = 3;
                                    if (temp_s4_3 == 0) {
                                        var_v0_3 = 2;
                                    }
                                    M2C_FIELD(temp_s0_3, s8 *, 0x1A) = var_v0_3;
                                }
                                if (temp_s5_3 > 0) {
                                    temp_a0_3 = M2C_FIELD(temp_s2, f32 **, 0x38);
                                    if (temp_a0_3 != NULL) {
                                        if (temp_s5_3 == 0x1A) {
                                            change_motion_type(temp_a0_3, 0x1A);
                                        } else {
                                            change_motion_type(temp_a0_3, -1);
                                        }
                                        set_next_motion(temp_s7_3, temp_a0_3, *temp_a0_3);
                                    }
                                }
                            }
                            break;
                        case 0x5:
                            temp_a2_4 = (s32) M2C_FIELD(temp_s8, u16 *, 0x6D4);
                            temp_s1_6 = *(((u8) M2C_FIELD(var_s6, u16 *, 2) * 4) + &EvrobLiveID);
                            temp_v1_2 = M2C_FIELD((&unit_data_table + (temp_a2_4 * 7)), s8 *, 4);
                            temp_s3_4 = (u8) M2C_FIELD(var_s6, s32 *, 4);
                            temp_s4_4 = (u8) M2C_FIELD(var_s6, s16 *, 6);
                            if (temp_s1_6 != NULL) {
                                temp_s0_4 = temp_s1_6 + 0x10;
                                temp_s2_2 = temp_s1_6 + 0x60;
                                if (temp_v1_2 > 0) {
                                    if (M2C_FIELD(temp_s0_4, u8 *, 0x28) != temp_v1_2) {
                                        M2C_FIELD(temp_s0_4, u8 *, 0x28) = (u8) temp_v1_2;
                                        change_motion_type(temp_s2_2, temp_v1_2 & 0xFF, temp_a2_4);
                                    }
                                    set_next_motion(temp_s3_4, temp_s2_2, M2C_FIELD(temp_s1_6, f32 *, 0x60));
                                    if (temp_s4_4 != 0) {
                                        M2C_FIELD(temp_s0_4, s8 *, 0x1A) = 3;
                                    } else {
                                        M2C_FIELD(temp_s0_4, s8 *, 0x1A) = 2;
                                    }
                                }
                            }
                            break;
                        case 0x6:
                            if ((s32) M2C_FIELD(temp_s8, u8 *, 0x6D8) != 0) {
                                var_a0 = *(((s32) M2C_FIELD(temp_s8, u16 *, 0x6D4) * 4) + &_nGeneHorseMot);
                            } else {
                                var_a0 = (*(((s32) M2C_FIELD(temp_s8, u16 *, 0x6D4) * 4) + &_nGeneMot) * 3) + (s16) M2C_FIELD(var_s6, s32 *, 4) + 0x32;
                            }
                            temp_s4_5 = (u8) M2C_FIELD(var_s6, s16 *, 6);
                            temp_s0_5 = *(((u8) M2C_FIELD(var_s6, u16 *, 2) * 4) + &EvrobLiveID);
                            if (temp_s0_5 != NULL) {
                                temp_s1_7 = temp_s0_5 + 0x10;
                                temp_s2_3 = temp_s0_5 + 0x60;
                                if (M2C_FIELD(temp_s1_7, u8 *, 0x28) != 0x1A) {
                                    M2C_FIELD(temp_s1_7, u8 *, 0x28) = 0x1AU;
                                    change_motion_type(temp_s2_3, 0x1A, (s32) var_a2);
                                }
                                set_next_motion(var_a0 & 0xFF, temp_s2_3, M2C_FIELD(temp_s0_5, f32 *, 0x60));
                                if (temp_s4_5 != 0) {
                                    M2C_FIELD(temp_s1_7, s8 *, 0x1A) = 3;
                                } else {
                                    M2C_FIELD(temp_s1_7, s8 *, 0x1A) = 2;
                                }
                            }
                            break;
                        case 0x7:
                            M2C_FIELD(spF4, u16 *, 0x12) = (u16) (M2C_FIELD(var_s6, u16 *, 2) - 2);
                            break;
                        case 0x8:
                            var_a4 = (u8) M2C_FIELD(var_s6, s32 *, 4);
                            var_v0_4 = (u8) M2C_FIELD(var_s6, u16 *, 2) * 4;
                            var_a3 = (u8) M2C_FIELD(var_s6, s16 *, 6);
block_112:
                            temp_a2_5 = *(var_v0_4 + &EvrobLiveID);
                            if (temp_a2_5 != 0) {
                                temp_v0_5 = temp_a2_5 + 0x260;
                                M2C_FIELD(temp_v0_5, u8 *, 0x10) = (u8) ((var_a3 < 0x20U) ? var_a3 : 0x1FU);
                                M2C_FIELD(temp_v0_5, u8 *, 0x11) = (u8) ((var_a4 < 0x20U) ? var_a4 : 0x1FU);
                            }
                            break;
                        case 0x1C:
                            temp_a0_4 = (s32) M2C_FIELD(temp_s8, u16 *, 0x6D4);
                            if (temp_a0_4 < 0x1C) {
                                GetOriginalWeaponID(temp_a0_4, &spEC, &spF0);
                            } else {
                                spEC = 0x12;
                                spF0 = 0x1F;
                            }
                            var_a4 = (u8) spF0;
                            var_v0_4 = (u8) M2C_FIELD(var_s6, u16 *, 2) * 4;
                            var_a3 = (u8) spEC;
                            goto block_112;
                        case 0xA:
                            g_EventRunArc(var_s6 + 2, var_a1, (s32) var_a2);
                            break;
                        case 0xB:
                            temp_f12 = -(((f32) (s16) M2C_FIELD(var_s6, s32 *, 4) * 3.1415927f) / 180.0f);
                            spE0 = temp_f12;
                            if (temp_f12 > 3.1415927f) {
                                var_f1_2 = temp_f12 - 6.2831855f;
                            } else {
                                var_f1_2 = temp_f12;
                                if (var_f1_2 <= -3.1415927f) {
                                    var_f1_2 += 6.2831855f;
                                }
                            }
                            spE0 = var_f1_2;
                            g_EventRotateUnit(M2C_FIELD(var_s6, u16 *, 2), var_a1, (s32) var_a2, var_f1_2);
                            break;
                        case 0xC:
                            temp_f21 = (f32) M2C_FIELD(var_s6, s16 *, 8);
                            temp_f22_2 = (f32) M2C_FIELD(var_s6, s16 *, 0xA);
                            temp_s0_6 = *(((u8) M2C_FIELD(var_s6, u16 *, 2) * 4) + &EvrobLiveID);
                            temp_v1_3 = (s8) M2C_FIELD(var_s6, s32 *, 4);
                            temp_f20 = (f32) M2C_FIELD(var_s6, s16 *, 0xC);
                            temp_s3_5 = (u8) M2C_FIELD(var_s6, s16 *, 6);
                            if (temp_s0_6 != NULL) {
                                temp_s1_8 = temp_s0_6 + 0x10;
                                temp_s2_4 = temp_s0_6 + 0x60;
                                if (temp_v1_3 > 0) {
                                    if (M2C_FIELD(temp_s1_8, u8 *, 0x28) != temp_v1_3) {
                                        M2C_FIELD(temp_s1_8, u8 *, 0x28) = (u8) temp_v1_3;
                                        change_motion_type(temp_s2_4, temp_v1_3 & 0xFF, (s32) var_a2);
                                    }
                                    set_next_motion(temp_s3_5, temp_s2_4, M2C_FIELD(temp_s0_6, f32 *, 0x60));
                                    M2C_FIELD(temp_s1_8, s8 *, 0x1A) = 2;
                                    M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
                                    M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf2 */);
                                    M2C_ERROR(/* unknown instruction: vcallms 0x30 */);
                                    M2C_FIELD(temp_s2_4, f32 *, 0xC) = (f32) M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */);
                                    M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
                                    M2C_ERROR(/* unknown instruction: vsqrt $q, $vf1x */);
                                    M2C_ERROR(/* unknown instruction: vwaitq */);
                                    M2C_FIELD(temp_s2_4, f32 *, 0x10) = (f32) M2C_ERROR(/* unknown instruction: cfc2 $a5, $vi22 */);
                                    M2C_FIELD(temp_s2_4, s32 *, 0x14) = (s32) (M2C_BITWISE(s32, temp_f22_2) & 0x7FFFFFFF);
                                }
                            }
                            break;
                        case 0x23:
                            temp_f0 = -(f32) M2C_FIELD(var_s6, s16 *, 6);
                            spE0 = temp_f0;
                            g_EventArrowAim(M2C_FIELD(var_s6, u16 *, 2), var_a1, (s32) var_a2, -(f32) (s16) M2C_FIELD(var_s6, s32 *, 4), temp_f0);
                            break;
                        case 0xE:
                            g_SetEventSpecial(&EvBaseMATRIX, var_s6 + 2, (s32) var_a2, EvBaseYANG);
                            break;
                        case 0xF:
                            g_SetEventSuper((s16) M2C_FIELD(var_s6, u16 *, 2), 1, (s32) M2C_FIELD(temp_s8, u16 *, 0x6D4), 1, -1, (s16) M2C_FIELD(var_s6, s32 *, 4), 0);
                            break;
                        case 0x10:
                            g_SetEventSuper((s16) M2C_FIELD(var_s6, u16 *, 2), 0, (s32) M2C_FIELD(temp_s8, u16 *, 0x6D4), (s16) M2C_FIELD(var_s6, s32 *, 4), M2C_FIELD(var_s6, s16 *, 6), 0, M2C_FIELD(var_s6, s16 *, 8));
                            break;
                        case 0x11:
                            if (g_EventGetEndFlag(temp_a0, var_a1, (s32) var_a2) == 0) {
                                fade_start(M2C_FIELD(var_s6, s16 *, 6), (s16) M2C_FIELD(var_s6, u16 *, 2) != 0, (s16) M2C_FIELD(var_s6, s32 *, 4) != 0);
                                g_EventSaveFadeType((s16) M2C_FIELD(var_s6, u16 *, 2) != 0);
                                g_EventSetFadeFlag(1);
                                if (M2C_FIELD(var_s6, s16 *, 8) == 0) {
                                    g_EventSetEndFlag(1);
                                    g_EventSetCancelFlag(0);
                                } else {
                                    g_EventSetCancelFlag(1);
                                }
                            }
                            break;
                        case 0x12:
                            temp_v1_4 = M2C_FIELD(var_s6, s16 *, 6);
                            if (temp_v1_4 >= 0) {
                                temp_a0_5 = (s16) M2C_FIELD(var_s6, u16 *, 2);
                                temp_a1_5 = (s16) M2C_FIELD(var_s6, s32 *, 4);
                                if (temp_a0_5 == 4) {
                                    msVoiceOn(4, temp_a1_5, temp_v1_4 * 5, (u8) M2C_FIELD(var_s6, s16 *, 0xA), (u8) M2C_FIELD(var_s6, s16 *, 8));
                                } else {
                                    msVoiceOn(temp_a0_5, temp_a1_5, temp_v1_4, (u8) M2C_FIELD(var_s6, s16 *, 0xA), (u8) M2C_FIELD(var_s6, s16 *, 8));
                                }
                            } else {
                                temp_a0_6 = (s16) M2C_FIELD(var_s6, u16 *, 2);
                                temp_a1_6 = (s16) M2C_FIELD(var_s6, s32 *, 4);
                                if (temp_a0_6 == 5) {
                                    msSeOnIdEvent(5, temp_a1_6, 0x7FU, (u8) M2C_FIELD(var_s6, s16 *, 8), 0x3C, (u8) M2C_FIELD(var_s6, s16 *, 0xC));
                                    g_EventSoundSeData(var_s6);
                                } else {
                                    msSeOnIdEvent(temp_a0_6, temp_a1_6, (u8) M2C_FIELD(var_s6, s16 *, 0xA), (u8) M2C_FIELD(var_s6, s16 *, 8), 0x3C, (u8) M2C_FIELD(var_s6, s16 *, 0xC));
                                }
                            }
                            break;
                        case 0x24:
                            if ((s16) M2C_FIELD(var_s6, s32 *, 4) >= 0) {
                                g_EventSoundStopID(var_s6, var_a1, (s32) var_a2);
                            } else {
                                msSeOff((s16) M2C_FIELD(var_s6, u16 *, 2), var_a1, (s32) var_a2);
                            }
                            break;
                        case 0x28:
                            g_EventSoundFadeSet(var_s6, var_a1, (s32) var_a2);
                            break;
                        case 0x13:
                            msSetBgmFading((s16) M2C_FIELD(var_s6, u16 *, 2), -1, (s32) var_a2);
                            break;
                        case 0x14:
                            kSndWrapBGMstop(temp_a0, var_a1, (s32) var_a2);
                            break;
                        case 0x15:
                            M2C_FIELD(temp_s8, s32 *, 0x6A4) = 1;
                            M2C_FIELD(temp_s8, s32 *, 0x6A8) = 0x1E;
                            M2C_FIELD(temp_s8, s32 *, 0x6AC) = (s32) (s16) M2C_FIELD(var_s6, u16 *, 2);
                            break;
                        case 0x16:
                            set_sight_stage_range(temp_a0, var_a1, (s32) var_a2, (f32) (s16) M2C_FIELD(var_s6, u16 *, 2), (f32) (s16) M2C_FIELD(var_s6, s32 *, 4));
                            break;
                        case 0x17:
                            temp_s3_6 = (s16) M2C_FIELD(var_s6, u16 *, 2);
                            temp_s5_4 = fptosi(temp_a0, var_a1, &EvBaseMATRIX, M2C_FIELD(&EvBaseMATRIX, f32 *, 0x30));
                            temp_s3_7 = temp_s3_6 + temp_s5_4;
                            temp_s1_9 = -(s16) M2C_FIELD(var_s6, s32 *, 4);
                            temp_s4_6 = fptosi(M2C_FIELD(&EvBaseMATRIX, f32 *, 0x34));
                            temp_s1_10 = temp_s1_9 + temp_s4_6;
                            temp_s2_5 = -M2C_FIELD(var_s6, s16 *, 6);
                            temp_v0_6 = fptosi(M2C_FIELD(&EvBaseMATRIX, f32 *, 0x38));
                            g_EventShootArrowTarget(temp_s3_7, temp_s1_10, temp_s2_5 + temp_v0_6, M2C_FIELD(var_s6, s16 *, 8) + temp_s5_4, temp_s4_6 - M2C_FIELD(var_s6, s16 *, 0xA), temp_v0_6 - M2C_FIELD(var_s6, s16 *, 0xC));
                            break;
                        case 0x18:
                            g_EventShowShip((s16) M2C_FIELD(var_s6, u16 *, 2), (s16) M2C_FIELD(var_s6, s32 *, 4), M2C_FIELD(var_s6, s16 *, 6));
                            break;
                        case 0x19:
                            g_EventMoveShip((s16) M2C_FIELD(var_s6, u16 *, 2), var_a1, (s32) var_a2, (f32) (s16) M2C_FIELD(var_s6, s32 *, 4));
                            break;
                        case 0x1A:
                            g_EventShootCatapult(var_s6, var_a1, (s32) var_a2);
                            break;
                        case 0x1B:
                            SetMobjEventFlag((u8) M2C_FIELD(var_s6, u16 *, 2), var_a1, (s32) var_a2);
                            break;
                        case 0x1D:
                            M2C_FIELD(temp_s8, s32 *, 0x6EC) = 1;
                            break;
                        case 0x1E:
                            M2C_FIELD(temp_s8, s32 *, 0x6EC) = 0;
                            break;
                        case 0x1F:
                            g_EventShowObject((s16) M2C_FIELD(var_s6, u16 *, 2), (s16) M2C_FIELD(var_s6, s32 *, 4), M2C_FIELD(var_s6, s16 *, 6));
                            break;
                        case 0x20:
                            var_s6 = g_EventSetIf(var_s6, var_a1, (s32) var_a2);
                            break;
                        case 0x21:
                            var_s6 = g_EventSetElse(var_s6, var_a1, (s32) var_a2);
                            break;
                        case 0x22:
                            g_EventSetEndIf(var_s6, var_a1, (s32) var_a2);
                            break;
                        case 0x25:
                            SetVibration(1, M2C_FIELD(var_s6, s16 *, 6), (s16) M2C_FIELD(var_s6, u16 *, 2));
                            SetVibration(0, M2C_FIELD(var_s6, s16 *, 6), (s16) M2C_FIELD(var_s6, s32 *, 4));
                            break;
                        case 0x26:
                            if ((s16) M2C_FIELD(var_s6, s32 *, 4) != 0) {
                                event_flag_on((s16) M2C_FIELD(var_s6, u16 *, 2), var_a1, (s32) var_a2);
                            } else {
                                event_flag_off(temp_a0, var_a1, (s32) var_a2);
                            }
                            break;
                        case 0x27:
                            g_EventFlagSwing(var_s6, var_a1, (s32) var_a2);
                            break;
                        case 0x29:
                            g_EventSetMakeMouth((u8) M2C_FIELD(var_s6, u16 *, 2), (s16) M2C_FIELD(var_s6, s32 *, 4), -1, M2C_FIELD(var_s6, s16 *, 6));
                            break;
                        case 0x2A:
                            set_face_anim((u8) M2C_FIELD(var_s6, u16 *, 2), 0, (u8) M2C_FIELD(var_s6, s32 *, 4));
                            set_face_anim((u8) M2C_FIELD(var_s6, u16 *, 2), 3, (u8) M2C_FIELD(var_s6, s16 *, 6));
                            set_face_anim((u8) M2C_FIELD(var_s6, u16 *, 2), 2, (u8) M2C_FIELD(var_s6, s16 *, 8));
                            break;
                        case 0x2C:
                            spC0 = M2C_FIELD(&EvBaseMATRIX, f32 *, 0x30);
                            spC4 = M2C_FIELD(&EvBaseMATRIX, f32 *, 0x34);
                            spC8 = M2C_FIELD(&EvBaseMATRIX, f32 *, 0x38);
                            spCC = 1.0f;
                            SetMobjEventMobj(var_s6, &spC0, (s32) var_a2);
                            break;
                        case 0x30:
                            g_SetEventName((s16) M2C_FIELD(var_s6, u16 *, 2), (s16) M2C_FIELD(var_s6, s32 *, 4), (s32) var_a2);
                            break;
                        case 0x2D:
                            g_SetEventNameDynamic((s16) M2C_FIELD(var_s6, u16 *, 2), (s32) M2C_FIELD(temp_s8, u16 *, 0x6D4), M2C_FIELD(&maindata, u8 *, 0x3E91));
                            break;
                        case 0x2E:
                            g_ClearEventName((s16) M2C_FIELD(var_s6, u16 *, 2), var_a1, (s32) var_a2);
                            break;
                        case 0x2B:
                            g_EventChangeLight(temp_a0, var_a1, (s32) var_a2, (f32) (s16) M2C_FIELD(var_s6, u16 *, 2), (f32) (s16) M2C_FIELD(var_s6, s32 *, 4));
                            break;
                        case 0xFF:
                            EndEventDeadFlag_rob = 1;
                            *(M2C_FIELD(spF4, u16 *, 2) + &EndEventDeadFlag_evcont) = 1;
                            g_EventSetEndFlag(1, &EndEventDeadFlag_evcont, spF4);
                            g_EventSetFinishFlag(1);
                            break;
                        }
                    }
                    var_a2 = spF4;
                    if (*(M2C_FIELD(spF4, u16 *, 2) + &EndEventDeadFlag_evcont) == 0) {
                        var_a1 = spF4;
                        var_s6 += 0x20;
                        M2C_FIELD(var_a1, void **, 0x5C) = var_s6;
                        if ((u16) M2C_FIELD(var_a1, u16 *, 0x12) >= (u16) M2C_FIELD(var_a1, u16 *, 0x10)) {

                        } else {
                            goto loop_11;
                        }
                    }
                }
            }
            temp_a0_7 = M2C_FIELD(spF4, void **, 0x60);
            temp_v0_7 = M2C_FIELD(temp_a0_7, s32 *, 8);
            if (temp_v0_7 >= 0) {
                var_f2_2 = (f32) temp_v0_7;
            } else {
                var_f2_2 = 2.0f * (f32) ((temp_v0_7 & 1) | ((u32) temp_v0_7 >> 1));
            }
            if (M2C_FIELD(temp_s8, s32 *, 0x6EC) != 0) {
                M2C_FIELD(temp_s8, f32 *, 0x6F0) = (f32) (M2C_FIELD(temp_s8, f32 *, 0x6F0) + 1.0f);
            }
            var_f12 = M2C_FIELD(temp_s8, f32 *, 0x6F0);
            if (var_f2_2 <= var_f12) {
                var_f12 = var_f2_2 - 1.0f;
            }
            playback_camera(temp_a0_7, sp, spF4, var_f12);
            sp4C = 1.0f;
            sp3C = 1.0f;
            sceVu0ApplyMatrix(sp118, (M2C_UNK *)0x426450, sp118);
            sceVu0ApplyMatrix(sp11C, (M2C_UNK *)0x426450, sp11C);
            SetCameraPos(sp118);
            SetCameraInt(sp11C);
            SetCameraVsAng(sp94);
            SetCameraZAng(sp28);
            M2C_FIELD(spF4, u16 *, 0x10) = (u16) (M2C_FIELD(spF4, u16 *, 0x10) + 1);
            g_EventExecuteData();
        }
    }
}

