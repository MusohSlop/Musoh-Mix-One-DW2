/* Draft imported from legacy /tmp/claude-0/-home-user-HWDE-decomp/c508ecbf-d377-5b40-9ebe-3b4f4d7fde18/scratchpad/md_Init__8CScene10RC13_SOpeningInfo.cpp (wave 2, n5c). */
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

extern M2C_UNK _10CBaseScene$m_leaderArray;
extern s32 _10CBaseScene$m_pEffect3D;
extern s32 _10CBaseScene$m_pLocus;
extern M2C_UNK _13CSceneManager$m_modelArray;
extern M2C_UNK _13CSceneManager$m_motionArray;
extern s32 _13CSceneManager$m_nCurrentTick;
extern s32 _13CSceneManager$m_pCamera;
extern s32 _13CSceneManager$m_pLightManager;
extern s32 _nScaleNum;
extern f32 g_fPI;

void Init__8CScene10RC13_SOpeningInfo(void *arg0, void *arg1, s8 arg2, s32 arg3, s32 arg4) {
    s8 sp[0x400];
    M2C_UNK sp8;
    M2C_UNK sp4;
    M2C_UNK sp0;
    M2C_UNK sp10;
    f32 sp50;
    f32 sp54;
    f32 sp58;
    f32 sp5C;
    void *sp60;
    void **sp64;
    M2C_UNK *var_v1_7;
    f32 temp_f0;
    f32 var_f12;
    s32 *temp_s1;
    s32 *var_a0_4;
    s32 *var_s1;
    s32 temp_a1_2;
    s32 temp_a1_3;
    s32 temp_a2_10;
    s32 temp_a5;
    s32 temp_a5_2;
    s32 temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;
    s32 temp_s2_7;
    s32 temp_s2_8;
    s32 temp_s2_9;
    s32 temp_v0_11;
    s32 temp_v0_12;
    s32 temp_v0_14;
    s32 temp_v0_20;
    s32 temp_v0_22;
    s32 temp_v0_24;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_7;
    s32 temp_v1;
    s32 temp_v1_10;
    s32 temp_v1_12;
    s32 temp_v1_13;
    s32 temp_v1_14;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 temp_v1_9;
    s32 var_a3;
    s32 var_a3_2;
    s32 var_a3_3;
    s32 var_a3_4;
    s32 var_a4;
    s32 var_a5;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s2_3;
    s32 var_s2_4;
    s32 var_s2_5;
    s32 var_s2_6;
    s32 var_s2_7;
    s32 var_s3;
    s32 var_s3_2;
    s32 var_s3_3;
    s32 var_s5;
    s32 var_s5_2;
    s32 var_s6;
    s32 var_s6_2;
    s32 var_s6_3;
    s32 var_s7;
    s32 var_v0;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 var_v1_4;
    s32 var_v1_5;
    s32 var_v1_6;
    s8 var_a2;
    u32 temp_v1_11;
    u8 temp_v0_25;
    void **temp_a1;
    void **var_a0;
    void **var_a0_2;
    void **var_a0_3;
    void **var_a1;
    void **var_s0_5;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_a0_4;
    void *temp_a2;
    void *temp_a2_2;
    void *temp_a2_3;
    void *temp_a2_4;
    void *temp_a2_5;
    void *temp_a2_6;
    void *temp_a2_7;
    void *temp_a2_8;
    void *temp_a2_9;
    void *temp_a3;
    void *temp_a3_2;
    void *temp_s0_10;
    void *temp_s0_11;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;
    void *temp_s0_6;
    void *temp_s0_7;
    void *temp_s0_8;
    void *temp_s0_9;
    void *temp_s1_10;
    void *temp_s1_2;
    void *temp_s1_3;
    void *temp_s1_4;
    void *temp_s1_5;
    void *temp_s1_6;
    void *temp_s1_7;
    void *temp_s1_8;
    void *temp_s1_9;
    void *temp_s8;
    void *temp_v0;
    void *temp_v0_10;
    void *temp_v0_13;
    void *temp_v0_15;
    void *temp_v0_16;
    void *temp_v0_17;
    void *temp_v0_18;
    void *temp_v0_19;
    void *temp_v0_21;
    void *temp_v0_23;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_6;
    void *temp_v0_8;
    void *temp_v0_9;
    void *var_a2_2;
    void *var_s0;
    void *var_s0_2;
    void *var_s0_3;
    void *var_s0_4;

    var_a2 = arg2;
    var_a3 = arg3;
    var_a4 = arg4;
    _13CSceneManager$m_nCurrentTick = 0;
    sp60 = arg1;
    sp64 = arg0 + 4;
    temp_s8 = arg1 + 0xB8;
    var_s2 = 0;
    do {
        temp_s0 = var_s2 * 4;
        temp_s1 = temp_s8 + temp_s0;
        *(sp + temp_s0) = GetWeaponID__Fii(*temp_s1, 0xA, var_a2, var_a3, var_a4);
        temp_a1 = &sp64[var_s2];
        var_a2 = var_s2 == 0;
        var_a4 = temp_s0;
        temp_v0 = *((*temp_s1 * 4) + &_10CBaseScene$m_leaderArray);
        var_a3 = var_s2 + 1;
        *temp_a1 = temp_v0;
        M2C_FIELD(temp_v0, s8 *, 0x56) = var_a2;
        temp_v0_2 = *temp_a1;
        var_v1 = M2C_FIELD(temp_v0_2, s32 *, 0x3E4);
        M2C_FIELD(temp_v0_2, s32 *, 0x11C) = (s32) var_a2;
        if (var_v1 > 0) {
            var_a1 = temp_v0_2 + 0x3D4;
            var_a2 = 0x8000;
            do {
                temp_v0_3 = *var_a1;
                var_v1 -= 1;
                var_a1 += 4;
                M2C_FIELD(temp_v0_3, s32 *, 0x80B0) = 1;
            } while (var_v1 != 0);
        }
        var_s2 = var_a3;
        M2C_FIELD(sp64[var_s2], s8 *, 0x58) = 1;
    } while (var_s2 < 3);
    InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(0x17, 0x3940F0, var_a2, var_a3, var_a4);
    if (M2C_FIELD(arg1, s32 *, 0xB8) == 0xD) {
        SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 4), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4E4));
        temp_s1_2 = M2C_FIELD(arg0, void **, 4);
        temp_a0 = temp_s1_2 + 0x150;
        temp_a2 = *M2C_FIELD(temp_s1_2, void ***, 0x114);
        temp_v1 = *((sp0 * 4) + &_13CSceneManager$m_modelArray);
        M2C_FIELD(temp_a0, s32 *, 0xE0) = 0;
        M2C_FIELD(temp_a0, s32 *, 0x11C) = 0;
        temp_s2 = (M2C_FIELD(temp_a2, s32 *, 0x10) < 0x21) ? 0x10 : 0x17;
        M2C_FIELD(temp_a0, s8 *, 0x56) = 0;
        if (temp_v1 != 0) {
            var_s0 = temp_s1_2 + 0x290;
            M2C_FIELD(var_s0, s32 *, 0x114) = temp_v1;
            SetMotion__13CBaseModelObjP11CMotionData(var_s0, M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4F4), temp_a2, 0x10, M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4F4));
            M2C_FIELD(var_s0, s32 *, 0xE4) = temp_s2;
            goto block_32;
        }
        goto block_33;
    }
    temp_s2_2 = GetOppositeWeapon__Fi(sp0);
    temp_v0_4 = GetWeaponType__Fii(M2C_FIELD(arg1, s32 *, 0xB8), 0xA);
    switch (temp_v0_4) {                            /* switch 1; irregular */
    case 3:                                         /* switch 1 */
        temp_v1_2 = M2C_FIELD(arg1, s32 *, 0xB8);
        if ((temp_v1_2 == 4) || (temp_v1_2 == 0x14)) {
            SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 4), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4E0));
            temp_s1_3 = M2C_FIELD(arg0, void **, 4);
            temp_a2_2 = *M2C_FIELD(temp_s1_3, void ***, 0x114);
            temp_v1_3 = *((sp0 * 4) + &_13CSceneManager$m_modelArray);
            temp_v0_5 = M2C_FIELD(temp_a2_2, s32 *, 0x10) < 0x21;
            var_s6 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4EC);
            var_s5 = (temp_v0_5 == 0) ? 0x17 : 0x10;
            var_s2_2 = *((temp_s2_2 * 4) + &_13CSceneManager$m_modelArray);
            if (temp_v1_3 != 0) {
                temp_s0_2 = temp_s1_3 + 0x150;
                M2C_FIELD(temp_s0_2, s32 *, 0x114) = temp_v1_3;
                SetMotion__13CBaseModelObjP11CMotionData(temp_s0_2, M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4F0), temp_a2_2, 0x17, 0x12, M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4F0));
                M2C_FIELD(temp_s0_2, s32 *, 0xE4) = (s32) ((temp_v0_5 != 0) ? 0x12 : 0x19);
                M2C_FIELD(temp_s0_2, s8 *, 0x56) = 1;
                M2C_FIELD(temp_s0_2, s32 *, 0x11C) = 1;
                M2C_FIELD(temp_s0_2, void **, 0xE0) = temp_s1_3;
            } else {
                temp_v0_6 = temp_s1_3 + 0x150;
                M2C_FIELD(temp_v0_6, s32 *, 0xE0) = 0;
                M2C_FIELD(temp_v0_6, s32 *, 0x11C) = 0;
                M2C_FIELD(temp_v0_6, s8 *, 0x56) = 0;
            }
            var_s0 = temp_s1_3 + 0x290;
            if (var_s2_2 == 0) {
                goto block_33;
            }
            goto block_31;
        }
        SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 4), M2C_FIELD((void *)0x3A0960, s32 *, 0x4DC));
        temp_s1_4 = M2C_FIELD(arg0, void **, 4);
        temp_a2_3 = *M2C_FIELD(temp_s1_4, void ***, 0x114);
        temp_v1_4 = *((sp0 * 4) + &_13CSceneManager$m_modelArray);
        temp_v0_7 = M2C_FIELD(temp_a2_3, s32 *, 0x10) < 0x21;
        var_s6 = M2C_FIELD((void *)0x3A0960, s32 *, 0x4EC);
        temp_a5 = M2C_FIELD((void *)0x3A0960, s32 *, 0x4F0);
        var_s5 = (temp_v0_7 == 0) ? 0x17 : 0x10;
        var_s2_2 = *((temp_s2_2 * 4) + &_13CSceneManager$m_modelArray);
        if (temp_v1_4 != 0) {
            temp_s0_3 = temp_s1_4 + 0x150;
            M2C_FIELD(temp_s0_3, s32 *, 0x114) = temp_v1_4;
            SetMotion__13CBaseModelObjP11CMotionData(temp_s0_3, temp_a5, temp_a2_3, 0x17, 0x12, temp_a5);
            M2C_FIELD(temp_s0_3, s32 *, 0xE4) = (s32) ((temp_v0_7 != 0) ? 0x12 : 0x19);
            M2C_FIELD(temp_s0_3, s8 *, 0x56) = 1;
            M2C_FIELD(temp_s0_3, s32 *, 0x11C) = 1;
            M2C_FIELD(temp_s0_3, void **, 0xE0) = temp_s1_4;
        } else {
            temp_v0_8 = temp_s1_4 + 0x150;
            M2C_FIELD(temp_v0_8, s32 *, 0xE0) = 0;
            M2C_FIELD(temp_v0_8, s32 *, 0x11C) = 0;
            M2C_FIELD(temp_v0_8, s8 *, 0x56) = 0;
        }
        var_s0 = temp_s1_4 + 0x290;
        if (var_s2_2 != 0) {
block_31:
            M2C_FIELD(var_s0, s32 *, 0x114) = var_s2_2;
            SetMotion__13CBaseModelObjP11CMotionData(var_s0, var_s6);
            M2C_FIELD(var_s0, s32 *, 0xE4) = var_s5;
block_32:
            M2C_FIELD(var_s0, s8 *, 0x56) = 1;
            M2C_FIELD(var_s0, void **, 0xE0) = M2C_FIELD(arg0, void **, 4);
            M2C_FIELD(var_s0, s32 *, 0x11C) = 1;
        } else {
block_33:
            temp_v0_9 = M2C_FIELD(arg0, void **, 4) + 0x290;
            M2C_FIELD(temp_v0_9, s8 *, 0x56) = 0;
            M2C_FIELD(temp_v0_9, s32 *, 0x11C) = 0;
        }
        break;
    default:                                        /* switch 1 */
        SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 4), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x418));
        var_a0 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), void ***, 0x114);
        var_v1_2 = sp0 * 4;
        var_a3_2 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x41C);
block_16:
        temp_v1_5 = *(var_v1_2 + &_13CSceneManager$m_modelArray);
        temp_s2_3 = (M2C_FIELD(*var_a0, s32 *, 0x10) < 0x21) ? 0x12 : 0x19;
        if (temp_v1_5 != 0) {
            temp_s0_4 = M2C_FIELD(arg0, void **, 4) + 0x150;
            M2C_FIELD(temp_s0_4, s32 *, 0x114) = temp_v1_5;
            SetMotion__13CBaseModelObjP11CMotionData(temp_s0_4, var_a3_2, (void *)0x12, var_a3_2);
            M2C_FIELD(temp_s0_4, s32 *, 0xE4) = temp_s2_3;
            M2C_FIELD(temp_s0_4, s8 *, 0x56) = 1;
            M2C_FIELD(temp_s0_4, s32 *, 0x11C) = 1;
            M2C_FIELD(temp_s0_4, void **, 0xE0) = M2C_FIELD(arg0, void **, 4);
        } else {
            temp_v0_10 = M2C_FIELD(arg0, void **, 4) + 0x150;
            M2C_FIELD(temp_v0_10, s32 *, 0xE0) = 0;
            M2C_FIELD(temp_v0_10, s32 *, 0x11C) = 0;
            M2C_FIELD(temp_v0_10, s8 *, 0x56) = 0;
        }
        goto block_33;
    case 2:                                         /* switch 1 */
        SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 4), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4D4));
        var_a0 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), void ***, 0x114);
        var_v1_2 = sp0 * 4;
        var_a3_2 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4E8);
        goto block_16;
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 4), s8 *, 0x58) = 1;
    if (M2C_FIELD(temp_s8, s32 *, 4) == 0xD) {
        SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 8), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4E4));
        temp_s1_5 = M2C_FIELD(arg0, void **, 8);
        temp_a0_2 = temp_s1_5 + 0x150;
        temp_a2_4 = *M2C_FIELD(temp_s1_5, void ***, 0x114);
        temp_v1_6 = *((sp4 * 4) + &_13CSceneManager$m_modelArray);
        M2C_FIELD(temp_a0_2, s32 *, 0xE0) = 0;
        M2C_FIELD(temp_a0_2, s32 *, 0x11C) = 0;
        temp_s2_4 = (M2C_FIELD(temp_a2_4, s32 *, 0x10) < 0x21) ? 0x10 : 0x17;
        M2C_FIELD(temp_a0_2, s8 *, 0x56) = 0;
        if (temp_v1_6 != 0) {
            temp_s0_5 = temp_s1_5 + 0x290;
            M2C_FIELD(temp_s0_5, s32 *, 0x114) = temp_v1_6;
            SetMotion__13CBaseModelObjP11CMotionData(temp_s0_5, M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4F4), temp_a2_4, 0x10, M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4F4));
            M2C_FIELD(temp_s0_5, s32 *, 0xE4) = temp_s2_4;
            M2C_FIELD(temp_s0_5, s8 *, 0x56) = 1;
            M2C_FIELD(temp_s0_5, void **, 0xE0) = temp_s1_5;
            M2C_FIELD(temp_s0_5, s32 *, 0x11C) = 1;
        } else {
            goto block_61;
        }
    } else {
        temp_s2_5 = GetOppositeWeapon__Fi(sp4);
        temp_v0_11 = GetWeaponType__Fii(M2C_FIELD(temp_s8, s32 *, 4), 0xA);
        switch (temp_v0_11) {                       /* switch 2; irregular */
        case 3:                                     /* switch 2 */
            temp_v1_7 = M2C_FIELD(temp_s8, s32 *, 4);
            if ((temp_v1_7 == 4) || (temp_v1_7 == 0x14)) {
                SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 8), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4E0));
                temp_s1_6 = M2C_FIELD(arg0, void **, 8);
                temp_a2_5 = *M2C_FIELD(temp_s1_6, void ***, 0x114);
                temp_v1_8 = *((sp4 * 4) + &_13CSceneManager$m_modelArray);
                temp_v0_12 = M2C_FIELD(temp_a2_5, s32 *, 0x10) < 0x21;
                var_s7 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4EC);
                var_s6_2 = (temp_v0_12 == 0) ? 0x17 : 0x10;
                var_s2_3 = *((temp_s2_5 * 4) + &_13CSceneManager$m_modelArray);
                if (temp_v1_8 != 0) {
                    temp_s0_6 = temp_s1_6 + 0x150;
                    M2C_FIELD(temp_s0_6, s32 *, 0x114) = temp_v1_8;
                    SetMotion__13CBaseModelObjP11CMotionData(temp_s0_6, M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4F0), temp_a2_5, 0x17, 0x12, M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4F0));
                    M2C_FIELD(temp_s0_6, s32 *, 0xE4) = (s32) ((temp_v0_12 != 0) ? 0x12 : 0x19);
                    M2C_FIELD(temp_s0_6, s8 *, 0x56) = 1;
                    M2C_FIELD(temp_s0_6, s32 *, 0x11C) = 1;
                    M2C_FIELD(temp_s0_6, void **, 0xE0) = temp_s1_6;
                } else {
                    temp_v0_13 = temp_s1_6 + 0x150;
                    M2C_FIELD(temp_v0_13, s32 *, 0xE0) = 0;
                    M2C_FIELD(temp_v0_13, s32 *, 0x11C) = 0;
                    M2C_FIELD(temp_v0_13, s8 *, 0x56) = 0;
                }
                var_s0_2 = temp_s1_6 + 0x290;
                if (var_s2_3 == 0) {
                    goto block_61;
                }
                goto block_60;
            }
            SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 8), M2C_FIELD((void *)0x3A0960, s32 *, 0x4DC));
            temp_s1_7 = M2C_FIELD(arg0, void **, 8);
            temp_a2_6 = *M2C_FIELD(temp_s1_7, void ***, 0x114);
            temp_v1_9 = *((sp4 * 4) + &_13CSceneManager$m_modelArray);
            temp_v0_14 = M2C_FIELD(temp_a2_6, s32 *, 0x10) < 0x21;
            var_s7 = M2C_FIELD((void *)0x3A0960, s32 *, 0x4EC);
            temp_a5_2 = M2C_FIELD((void *)0x3A0960, s32 *, 0x4F0);
            var_s6_2 = (temp_v0_14 == 0) ? 0x17 : 0x10;
            var_s2_3 = *((temp_s2_5 * 4) + &_13CSceneManager$m_modelArray);
            if (temp_v1_9 != 0) {
                temp_s0_7 = temp_s1_7 + 0x150;
                M2C_FIELD(temp_s0_7, s32 *, 0x114) = temp_v1_9;
                SetMotion__13CBaseModelObjP11CMotionData(temp_s0_7, temp_a5_2, temp_a2_6, 0x17, 0x12, temp_a5_2);
                M2C_FIELD(temp_s0_7, s32 *, 0xE4) = (s32) ((temp_v0_14 != 0) ? 0x12 : 0x19);
                M2C_FIELD(temp_s0_7, s8 *, 0x56) = 1;
                M2C_FIELD(temp_s0_7, s32 *, 0x11C) = 1;
                M2C_FIELD(temp_s0_7, void **, 0xE0) = temp_s1_7;
            } else {
                temp_v0_15 = temp_s1_7 + 0x150;
                M2C_FIELD(temp_v0_15, s32 *, 0xE0) = 0;
                M2C_FIELD(temp_v0_15, s32 *, 0x11C) = 0;
                M2C_FIELD(temp_v0_15, s8 *, 0x56) = 0;
            }
            var_s0_2 = temp_s1_7 + 0x290;
            if (var_s2_3 != 0) {
block_60:
                M2C_FIELD(var_s0_2, s32 *, 0x114) = var_s2_3;
                SetMotion__13CBaseModelObjP11CMotionData(var_s0_2, var_s7);
                M2C_FIELD(var_s0_2, s32 *, 0xE4) = var_s6_2;
                M2C_FIELD(var_s0_2, s8 *, 0x56) = 1;
                M2C_FIELD(var_s0_2, void **, 0xE0) = M2C_FIELD(arg0, void **, 8);
                M2C_FIELD(var_s0_2, s32 *, 0x11C) = 1;
            } else {
block_61:
                temp_v0_16 = M2C_FIELD(arg0, void **, 8) + 0x290;
                M2C_FIELD(temp_v0_16, s8 *, 0x56) = 0;
                M2C_FIELD(temp_v0_16, s32 *, 0x11C) = 0;
            }
            break;
        default:                                    /* switch 2 */
            SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 8), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x424));
            var_a0_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), void ***, 0x114);
            var_v1_3 = sp4 * 4;
            var_a3_3 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x428);
block_45:
            temp_v1_10 = *(var_v1_3 + &_13CSceneManager$m_modelArray);
            temp_s2_6 = (M2C_FIELD(*var_a0_2, s32 *, 0x10) < 0x21) ? 0x12 : 0x19;
            if (temp_v1_10 != 0) {
                temp_s0_8 = M2C_FIELD(arg0, void **, 8) + 0x150;
                M2C_FIELD(temp_s0_8, s32 *, 0x114) = temp_v1_10;
                SetMotion__13CBaseModelObjP11CMotionData(temp_s0_8, var_a3_3, (void *)0x12, var_a3_3);
                M2C_FIELD(temp_s0_8, s32 *, 0xE4) = temp_s2_6;
                M2C_FIELD(temp_s0_8, s8 *, 0x56) = 1;
                M2C_FIELD(temp_s0_8, s32 *, 0x11C) = 1;
                M2C_FIELD(temp_s0_8, void **, 0xE0) = M2C_FIELD(arg0, void **, 8);
            } else {
                temp_v0_17 = M2C_FIELD(arg0, void **, 8) + 0x150;
                M2C_FIELD(temp_v0_17, s32 *, 0xE0) = 0;
                M2C_FIELD(temp_v0_17, s32 *, 0x11C) = 0;
                M2C_FIELD(temp_v0_17, s8 *, 0x56) = 0;
            }
            goto block_61;
        case 2:                                     /* switch 2 */
            SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 8), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4D8));
            var_a0_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), void ***, 0x114);
            var_v1_3 = sp4 * 4;
            var_a3_3 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4E8);
            goto block_45;
        }
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 8), s8 *, 0x58) = 1;
    temp_v1_11 = M2C_FIELD(temp_s8, u32 *, 8);
    temp_s2_7 = GetOppositeWeapon__Fi(sp8);
    switch (temp_v1_11) {                           /* switch 3 */
    case 5:                                         /* switch 3 */
        SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 0xC), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x430));
        var_a0_3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0xC), void ***, 0x114);
        var_v1_4 = sp8 * 4;
        var_a3_4 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x478);
block_65:
        var_v1_5 = *(var_v1_4 + &_13CSceneManager$m_modelArray);
        var_s2_4 = (M2C_FIELD(*var_a0_3, s32 *, 0x10) < 0x21) ? 0x12 : 0x19;
        if (var_v1_5 == 0) {
block_98:
            temp_v0_18 = M2C_FIELD(arg0, void **, 0xC) + 0x150;
            M2C_FIELD(temp_v0_18, s32 *, 0xE0) = 0;
            M2C_FIELD(temp_v0_18, s32 *, 0x11C) = 0;
            M2C_FIELD(temp_v0_18, s8 *, 0x56) = 0;
        } else {
block_97:
            temp_s0_9 = M2C_FIELD(arg0, void **, 0xC) + 0x150;
            M2C_FIELD(temp_s0_9, s32 *, 0x114) = var_v1_5;
            SetMotion__13CBaseModelObjP11CMotionData(temp_s0_9, var_a3_4, (void *)0x12, var_a3_4);
            M2C_FIELD(temp_s0_9, s32 *, 0xE4) = var_s2_4;
            M2C_FIELD(temp_s0_9, s8 *, 0x56) = 1;
            M2C_FIELD(temp_s0_9, s32 *, 0x11C) = 1;
            M2C_FIELD(temp_s0_9, void **, 0xE0) = M2C_FIELD(arg0, void **, 0xC);
        }
block_99:
        temp_v0_19 = M2C_FIELD(arg0, void **, 0xC) + 0x290;
        M2C_FIELD(temp_v0_19, s8 *, 0x56) = 0;
        M2C_FIELD(temp_v0_19, s32 *, 0x11C) = 0;
        break;
    case 10:                                        /* switch 3 */
        SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 0xC), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x434));
        var_a0_3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0xC), void ***, 0x114);
        var_v1_4 = sp8 * 4;
        var_a3_4 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x47C);
        goto block_65;
    case 1:                                         /* switch 3 */
        SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 0xC), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x460));
        var_a0_3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0xC), void ***, 0x114);
        var_v1_4 = sp8 * 4;
        var_a3_4 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4B8);
        goto block_65;
    case 8:                                         /* switch 3 */
        SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 0xC), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x464));
        temp_s1_8 = M2C_FIELD(arg0, void **, 0xC);
        temp_a0_3 = temp_s1_8 + 0x150;
        temp_a2_7 = *M2C_FIELD(temp_s1_8, void ***, 0x114);
        temp_v1_12 = *((sp8 * 4) + &_13CSceneManager$m_modelArray);
        M2C_FIELD(temp_a0_3, s32 *, 0xE0) = 0;
        M2C_FIELD(temp_a0_3, s32 *, 0x11C) = 0;
        temp_s2_8 = (M2C_FIELD(temp_a2_7, s32 *, 0x10) < 0x21) ? 0x10 : 0x17;
        M2C_FIELD(temp_a0_3, s8 *, 0x56) = 0;
        if (temp_v1_12 != 0) {
            var_s0_3 = temp_s1_8 + 0x290;
            M2C_FIELD(var_s0_3, s32 *, 0x114) = temp_v1_12;
            SetMotion__13CBaseModelObjP11CMotionData(var_s0_3, M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4BC), temp_a2_7, 0x10, M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4BC));
            M2C_FIELD(var_s0_3, s32 *, 0xE4) = temp_s2_8;
block_92:
            M2C_FIELD(var_s0_3, s8 *, 0x56) = 1;
            M2C_FIELD(var_s0_3, void **, 0xE0) = M2C_FIELD(arg0, void **, 0xC);
            M2C_FIELD(var_s0_3, s32 *, 0x11C) = 1;
        } else {
            goto block_99;
        }
        break;
    case 26:                                        /* switch 3 */
        SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 0xC), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x438));
        var_a0_3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0xC), void ***, 0x114);
        var_v1_4 = sp8 * 4;
        var_a3_4 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x480);
        goto block_65;
    case 13:                                        /* switch 3 */
        SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 0xC), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x43C));
        temp_s1_9 = M2C_FIELD(arg0, void **, 0xC);
        temp_a0_4 = temp_s1_9 + 0x150;
        temp_a2_8 = *M2C_FIELD(temp_s1_9, void ***, 0x114);
        temp_v1_13 = *((sp8 * 4) + &_13CSceneManager$m_modelArray);
        M2C_FIELD(temp_a0_4, s32 *, 0xE0) = 0;
        M2C_FIELD(temp_a0_4, s32 *, 0x11C) = 0;
        temp_s2_9 = (M2C_FIELD(temp_a2_8, s32 *, 0x10) < 0x21) ? 0x10 : 0x17;
        M2C_FIELD(temp_a0_4, s8 *, 0x56) = 0;
        if (temp_v1_13 != 0) {
            var_s0_3 = temp_s1_9 + 0x290;
            M2C_FIELD(var_s0_3, s32 *, 0x114) = temp_v1_13;
            SetMotion__13CBaseModelObjP11CMotionData(var_s0_3, M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x484), temp_a2_8, 0x10, M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x484));
            M2C_FIELD(var_s0_3, s32 *, 0xE4) = temp_s2_9;
            goto block_92;
        }
        goto block_99;
    case 21:                                        /* switch 3 */
        SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 0xC), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x440));
        var_a0_3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0xC), void ***, 0x114);
        var_v1_4 = sp8 * 4;
        var_a3_4 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x488);
        goto block_65;
    case 15:                                        /* switch 3 */
        SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 0xC), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x444));
        var_a2_2 = *M2C_FIELD(M2C_FIELD(arg0, void **, 0xC), void ***, 0x114);
        var_v1_6 = *((sp8 * 4) + &_13CSceneManager$m_modelArray);
        temp_v0_20 = M2C_FIELD(var_a2_2, s32 *, 0x10) < 0x21;
        var_s6_3 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x48C);
        var_a5 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x490);
        var_s5_2 = (temp_v0_20 == 0) ? 0x17 : 0x10;
        var_s2_5 = *((temp_s2_7 * 4) + &_13CSceneManager$m_modelArray);
        var_s3 = (temp_v0_20 != 0) ? 0x12 : 0x19;
        if (var_v1_6 != 0) {
block_76:
            temp_s0_10 = M2C_FIELD(arg0, void **, 0xC) + 0x150;
            M2C_FIELD(temp_s0_10, s32 *, 0x114) = var_v1_6;
            SetMotion__13CBaseModelObjP11CMotionData(temp_s0_10, var_a5, var_a2_2, 0x17, 0x12, var_a5);
            M2C_FIELD(temp_s0_10, s32 *, 0xE4) = var_s3;
            M2C_FIELD(temp_s0_10, s8 *, 0x56) = 1;
            M2C_FIELD(temp_s0_10, s32 *, 0x11C) = 1;
            M2C_FIELD(temp_s0_10, void **, 0xE0) = M2C_FIELD(arg0, void **, 0xC);
        } else {
block_77:
            temp_v0_21 = M2C_FIELD(arg0, void **, 0xC) + 0x150;
            M2C_FIELD(temp_v0_21, s32 *, 0xE0) = 0;
            M2C_FIELD(temp_v0_21, s32 *, 0x11C) = 0;
            M2C_FIELD(temp_v0_21, s8 *, 0x56) = 0;
        }
block_78:
        var_s0_3 = M2C_FIELD(arg0, void **, 0xC) + 0x290;
        if (var_s2_5 == 0) {
            goto block_99;
        }
block_91:
        M2C_FIELD(var_s0_3, s32 *, 0x114) = var_s2_5;
        SetMotion__13CBaseModelObjP11CMotionData(var_s0_3, var_s6_3);
        M2C_FIELD(var_s0_3, s32 *, 0xE4) = var_s5_2;
        goto block_92;
    case 25:                                        /* switch 3 */
        SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 0xC), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x448));
        var_a0_4 = (temp_s2_7 * 4) + &_13CSceneManager$m_modelArray;
        var_a2_2 = *M2C_FIELD(M2C_FIELD(arg0, void **, 0xC), void ***, 0x114);
        var_v1_6 = *((sp8 * 4) + &_13CSceneManager$m_modelArray);
        var_v0 = M2C_FIELD(var_a2_2, s32 *, 0x10) < 0x21;
        var_s6_3 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x494);
        var_a5 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x498);
block_81:
        var_s5_2 = (var_v0 == 0) ? 0x17 : 0x10;
        var_s2_5 = *var_a0_4;
        var_s3 = (var_v0 != 0) ? 0x12 : 0x19;
        if (var_v1_6 == 0) {
            goto block_77;
        }
        goto block_76;
        goto block_78;
    case 4:                                         /* switch 3 */
        SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 0xC), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x44C));
        var_a0_4 = (temp_s2_7 * 4) + &_13CSceneManager$m_modelArray;
        var_a2_2 = *M2C_FIELD(M2C_FIELD(arg0, void **, 0xC), void ***, 0x114);
        var_v1_6 = *((sp8 * 4) + &_13CSceneManager$m_modelArray);
        var_v0 = M2C_FIELD(var_a2_2, s32 *, 0x10) < 0x21;
        var_s6_3 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x49C);
        var_a5 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4A0);
        goto block_81;
    case 12:                                        /* switch 3 */
        SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 0xC), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x450));
        var_a0_3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0xC), void ***, 0x114);
        var_v1_4 = sp8 * 4;
        var_a3_4 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4A4);
        goto block_65;
    case 24:                                        /* switch 3 */
        SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 0xC), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x454));
        var_a0_3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0xC), void ***, 0x114);
        var_v1_4 = sp8 * 4;
        var_a3_4 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4A8);
        goto block_65;
    case 16:                                        /* switch 3 */
        SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 0xC), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x458));
        var_a0_3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0xC), void ***, 0x114);
        var_v1_4 = sp8 * 4;
        var_a3_4 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4AC);
        goto block_65;
    case 20:                                        /* switch 3 */
        SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 0xC), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x45C));
        temp_s1_10 = M2C_FIELD(arg0, void **, 0xC);
        temp_a2_9 = *M2C_FIELD(temp_s1_10, void ***, 0x114);
        temp_v1_14 = *((sp8 * 4) + &_13CSceneManager$m_modelArray);
        temp_v0_22 = M2C_FIELD(temp_a2_9, s32 *, 0x10) < 0x21;
        var_s6_3 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4B0);
        var_s5_2 = (temp_v0_22 == 0) ? 0x17 : 0x10;
        var_s2_5 = *((temp_s2_7 * 4) + &_13CSceneManager$m_modelArray);
        if (temp_v1_14 != 0) {
            temp_s0_11 = temp_s1_10 + 0x150;
            M2C_FIELD(temp_s0_11, s32 *, 0x114) = temp_v1_14;
            SetMotion__13CBaseModelObjP11CMotionData(temp_s0_11, M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4B4), temp_a2_9, 0x17, 0x12, M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4B4));
            M2C_FIELD(temp_s0_11, s32 *, 0xE4) = (s32) ((temp_v0_22 != 0) ? 0x12 : 0x19);
            M2C_FIELD(temp_s0_11, s8 *, 0x56) = 1;
            M2C_FIELD(temp_s0_11, s32 *, 0x11C) = 1;
            M2C_FIELD(temp_s0_11, void **, 0xE0) = temp_s1_10;
        } else {
            temp_v0_23 = temp_s1_10 + 0x150;
            M2C_FIELD(temp_v0_23, s32 *, 0xE0) = 0;
            M2C_FIELD(temp_v0_23, s32 *, 0x11C) = 0;
            M2C_FIELD(temp_v0_23, s8 *, 0x56) = 0;
        }
        var_s0_3 = temp_s1_10 + 0x290;
        if (var_s2_5 != 0) {
            goto block_91;
        }
        goto block_99;
    case 7:                                         /* switch 3 */
    case 9:                                         /* switch 3 */
    case 11:                                        /* switch 3 */
        SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 0xC), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x468));
        var_a0_3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0xC), void ***, 0x114);
        var_v1_4 = sp8 * 4;
        var_a3_4 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4C0);
        goto block_65;
    case 2:                                         /* switch 3 */
    case 6:                                         /* switch 3 */
    case 18:                                        /* switch 3 */
    case 19:                                        /* switch 3 */
    case 22:                                        /* switch 3 */
    case 23:                                        /* switch 3 */
    case 27:                                        /* switch 3 */
        SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 0xC), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x46C));
        var_a0_3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0xC), void ***, 0x114);
        var_v1_4 = sp8 * 4;
        var_a3_4 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4C4);
        goto block_65;
    case 0:                                         /* switch 3 */
    case 14:                                        /* switch 3 */
        SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 0xC), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x470));
        var_a0_3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0xC), void ***, 0x114);
        var_v1_4 = sp8 * 4;
        var_a3_4 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4C8);
        goto block_65;
    case 3:                                         /* switch 3 */
    case 17:                                        /* switch 3 */
        SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 0xC), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x474));
        var_a3_4 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x4CC);
        var_v1_5 = *((sp8 * 4) + &_13CSceneManager$m_modelArray);
        var_s2_4 = (M2C_FIELD(*M2C_FIELD(M2C_FIELD(arg0, void **, 0xC), void ***, 0x114), s32 *, 0x10) < 0x21) ? 0x12 : 0x19;
        if (var_v1_5 != 0) {
            goto block_97;
        }
        goto block_98;
        goto block_99;
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 0xC), s8 *, 0x58) = 1;
    SetParallelLight__13CSceneManager(arg0);
    SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(_13CSceneManager$m_pLightManager, _13CSceneManager$m_pCamera, M2C_FIELD(temp_s8, s32 *, 0x10), M2C_FIELD(temp_s8, s32 *, 0x14), 0xA);
    var_f12 = 0.0f;
    if (M2C_FIELD(sp60, s32 *, 0xD0) == 0) {
        var_f12 = -g_fPI + ((f32) (rand(0) % 9) * (g_fPI / 9.0f));
    }
    InitStage__2SRi7OP_TIME10OP_WEATHERfb(M2C_FIELD(temp_s8, s32 *, 0xC), M2C_FIELD(temp_s8, s32 *, 0x10), M2C_FIELD(temp_s8, s32 *, 0x14), 0, var_f12);
    var_v1_7 = (M2C_UNK *)0x3A0000;
    if ((u32) (M2C_FIELD(temp_s8, s32 *, 0x10) - 2) < 2U) {
        temp_v0_24 = GetPotNum__2SRv();
        var_v1_7 = (M2C_UNK *)0x3A0000;
        if (temp_v0_24 != 0) {
            var_s2_6 = GetPotPosition__2SRv();
            Unit__7CMatrix(&sp10);
            RotateX__7CMatrixf(&sp10, g_fPI);
            RotateY__7CMatrixf(&sp10, GetPotRotate__2SRv());
            var_s3_2 = temp_v0_24;
            if (temp_v0_24 > 0) {
                var_s0_4 = var_s2_6 + 0xC;
                do {
                    var_s2_6 += 0x18;
                    memset(&sp50, 0, 0x10);
                    var_s3_2 -= 1;
                    sp5C = 1.0f;
                    sp50 = M2C_FIELD(var_s0_4, f32 *, 0);
                    sp54 = M2C_FIELD(var_s0_4, f32 *, 4);
                    temp_f0 = M2C_FIELD(var_s0_4, f32 *, 8);
                    var_s0_4 = var_s2_6 + 0xC;
                    sp58 = temp_f0;
                    sceVu0ApplyMatrix(&sp50, &sp10, &sp50);
                    sp54 = -180.0f;
                    SetIndelible__9CEffect3DPfi(_10CBaseScene$m_pEffect3D, &sp50, 0);
                } while (var_s3_2 != 0);
            }
            var_v1_7 = &_13CSceneManager$m_motionArray;
        }
    }
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    var_s2_7 = 0;
    var_s3_3 = 1;
    var_s1 = sp;
    var_s0_5 = sp64;
    M2C_FIELD(arg0, s32 *, 0x14) = (s32) M2C_FIELD(*M2C_FIELD(var_v1_7, void ***, 0x420), s32 *, 0x1C);
    M2C_FIELD(arg0, s32 *, 0x18) = (s32) M2C_FIELD(*M2C_FIELD(var_v1_7, void ***, 0x42C), s32 *, 0x1C);
    M2C_FIELD(arg0, s32 *, 0x1C) = (s32) M2C_FIELD(*M2C_FIELD(var_v1_7, void ***, 0x4D0), s32 *, 0x1C);
    do {
        temp_a1_2 = var_s2_7 * 2;
        temp_a3 = *var_s0_5 + 0x150;
        var_s2_7 += 1;
        CreateLocus__6CLocusiiP13CBaseModelObjii(_10CBaseScene$m_pLocus, temp_a1_2, *var_s1, (M2C_FIELD(temp_a3, u8 *, 0x56) == 0) ? NULL : temp_a3, 0, 1);
        temp_a1_3 = var_s3_3;
        temp_a2_10 = *var_s1;
        temp_a3_2 = *var_s0_5 + 0x290;
        temp_v0_25 = M2C_FIELD(temp_a3_2, u8 *, 0x56);
        var_s3_3 += 2;
        var_s0_5 += 4;
        var_s1 += 4;
        CreateLocus__6CLocusiiP13CBaseModelObjii(_10CBaseScene$m_pLocus, temp_a1_3, temp_a2_10, (temp_v0_25 == 0) ? NULL : temp_a3_2, 0, 1);
    } while (var_s2_7 < 3);
    _nScaleNum = 0;
    Trace__FPCce(0x3B4AA0);
}

