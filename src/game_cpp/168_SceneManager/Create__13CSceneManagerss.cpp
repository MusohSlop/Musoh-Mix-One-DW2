/* Draft imported from legacy /tmp/claude-0/-home-user-HWDE-decomp/c508ecbf-d377-5b40-9ebe-3b4f4d7fde18/scratchpad/md_Create__13CSceneManagerss.cpp (wave 2, n5c). */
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

extern void *_13CSceneManager$m_pCamera;
extern void *_13CSceneManager$m_pLightManager;
extern void *_13CSceneManager$m_pSceneReader;
extern void *_13CSceneManager$m_pSpriteManager;
extern void *_13CSceneManager$m_pTexManager;
extern f32 g_fPI;
static M2C_UNK _vt$7CCamera;                        /* unable to generate initializer: unknown type; const */
static M2C_UNK _vt$10CSdfReader;                    /* unable to generate initializer: unknown type; const */
static M2C_UNK _vt$15CTextureManager;               /* unable to generate initializer: unknown type; const */

s32 Create__13CSceneManagerss(void **arg0, s16 arg1, s16 arg2) {
    s8 sp[0x400];
    f32 sp0;
    f32 sp4;
    f32 sp8;
    f32 spC;
    M2C_UNK sp10;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    s32 *temp_v0_6;
    s32 var_s1;
    s32 var_s1_2;
    void *temp_a3;
    void *temp_s1;
    void *temp_s2;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v1;
    void *var_s0;
    void *var_s0_2;

    temp_a3 = *arg0;
    M2C_FIELD(temp_a3, M2C_UNK (**)(void *, s32, s32, void *), 0x24)(arg0 + M2C_FIELD(temp_a3, s16 *, 0x20), arg1 << 0x10, arg2 << 0x10, temp_a3);
    temp_v0 = __builtin_new(0x802C);
    M2C_FIELD(temp_v0, M2C_UNK **, 0x8028) = &_vt$15CTextureManager;
    temp_s2 = temp_v0 + 0x400C;
    memset(temp_v0, 0, 0x4000);
    M2C_FIELD(temp_v0, s32 *, 0x4000) = 0;
    memset(temp_s2, 0, 0x4000);
    M2C_FIELD(temp_s2, s32 *, 0x4000) = 0;
    M2C_FIELD(temp_v0, s16 *, 0x8020) = 0;
    M2C_FIELD(temp_v0, s16 *, 0x8022) = 0;
    _13CSceneManager$m_pTexManager = temp_v0;
    if (temp_v0 != NULL) {
        var_s1 = 2;
        temp_v0_2 = __builtin_new(0xB0);
        var_s0 = temp_v0_2;
        do {
            var_s1 -= 1;
            Unit__7CVector(var_s0);
            var_s0 += 0x10;
        } while (var_s1 != -1);
        var_s0_2 = temp_v0_2 + 0x30;
        var_s1_2 = 2;
        do {
            var_s1_2 -= 1;
            Unit__7CVector(var_s0_2);
            var_s0_2 += 0x10;
        } while (var_s1_2 != -1);
        Unit__7CMatrix(temp_v0_2 + 0x60);
        M2C_FIELD(temp_v0_2, s32 *, 0xA0) = 0;
        sp8 = -1.0f;
        sp0 = 0.0f;
        sp4 = 0.0f;
        spC = 1.0f;
        Unit__7CMatrix(&sp10);
        RotateY__7CMatrixf(&sp10, g_fPI / 6.0f);
        RotateX__7CMatrixf(&sp10, g_fPI / 3.0f);
        __aml__7CVectorRC7CMatrix(sp, &sp10);
        SetLightDirection__13CLightManagerifff(temp_v0_2, 0, sp0, sp4, sp8);
        temp_f0 = -sp0;
        temp_f1 = -sp4;
        temp_f2 = -sp8;
        sp0 = temp_f0;
        sp4 = temp_f1;
        sp8 = temp_f2;
        SetLightDirection__13CLightManagerifff(temp_v0_2, 1, temp_f0, temp_f1, temp_f2);
        SetLightColor__13CLightManagerifff(temp_v0_2, 0, 0.6f, 0.6f, 0.6f);
        SetLightColor__13CLightManagerifff(temp_v0_2, 1, 0.2f, 0.2f, 0.2f);
        SetLightColor__13CLightManagerifff(temp_v0_2, 2, 0.0f, 0.0f, 0.0f);
        SetAmbientColor__13CLightManagerfff(temp_v0_2, 0.1f, 0.1f, 0.1f);
        _13CSceneManager$m_pLightManager = temp_v0_2;
        if ((temp_v0_2 == NULL) || (temp_v0_3 = __builtin_new(0x1E0), M2C_FIELD(temp_v0_3, M2C_UNK **, 0x1D0) = &_vt$7CCamera, Unit__7CVector(temp_v0_3), Unit__7CVector(temp_v0_3 + 0x10), Unit__7CMatrix(temp_v0_3 + 0x20), Unit__7CMatrix(temp_v0_3 + 0x60), Unit__7CMatrix(temp_v0_3 + 0xA0), Unit__7CMatrix(temp_v0_3 + 0xE0), Unit__7CMatrix(temp_v0_3 + 0x120), Unit__7CMatrix(temp_v0_3 + 0x160), M2C_FIELD(temp_v0_3, f32 *, 0x1B8) = 1.0f, M2C_FIELD(temp_v0_3, f32 *, 0x1A8) = 8.0f, M2C_FIELD(temp_v0_3, f32 *, 0x1A4) = (f32) ((g_fPI * 25.0f) / 180.0f), M2C_FIELD(temp_v0_3, f32 *, 0x1AC) = 65535.0f, M2C_FIELD(temp_v0_3, f32 *, 4) = 100.0f, M2C_FIELD(temp_v0_3, f32 *, 8) = 200.0f, M2C_FIELD(temp_v0_3, f32 *, 0x14) = 50.0f, M2C_FIELD(temp_v0_3, s32 *, 0x1B4) = 0, M2C_FIELD(temp_v0_3, s32 *, 0x1A0) = 0, SetFog__7CCameraffUc(temp_v0_3, 0x80, 5000.0f, 20000.0f), MakeViewMatrix__7CCamera(temp_v0_3), MakeClipMatrix__7CCamera(temp_v0_3), MakeScreenMatrix__7CCamera(temp_v0_3), _13CSceneManager$m_pCamera = temp_v0_3, (temp_v0_3 == NULL)) || (temp_v0_4 = __builtin_new(0x8018), memset(temp_v0_4, 0, 0x4000), temp_s1 = temp_v0_4 + 0x400C, M2C_FIELD(temp_v0_4, s32 *, 0x4000) = 0, memset(temp_s1, 0, 0x4000), M2C_FIELD(temp_s1, s32 *, 0x4000) = 0, _13CSceneManager$m_pSpriteManager = temp_v0_4, (temp_v0_4 == NULL))) {
            goto block_8;
        }
        temp_v0_5 = __builtin_new(0xC);
        M2C_FIELD(temp_v0_5, s32 *, 0) = 0;
        M2C_FIELD(temp_v0_5, M2C_UNK **, 8) = &_vt$10CSdfReader;
        _13CSceneManager$m_pSceneReader = temp_v0_5;
        temp_v1 = M2C_FIELD(_13CSceneManager$m_pTexManager, void **, 0x8028);
        M2C_FIELD(temp_v1, M2C_UNK (**)(void *, s16, s16, void *), 0x14)(_13CSceneManager$m_pTexManager + M2C_FIELD(temp_v1, s16 *, 0x10), arg1, arg2, _13CSceneManager$m_pTexManager);
        temp_v0_6 = sceDmaGetChan(1);
        *temp_v0_6 |= 0x40;
        FlushCache(0);
        return 1;
    }
block_8:
    return 0;
}

