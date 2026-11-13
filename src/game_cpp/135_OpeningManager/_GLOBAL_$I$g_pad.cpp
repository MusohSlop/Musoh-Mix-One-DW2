/* Draft imported from legacy /tmp/claude-0/-home-user-HWDE-decomp/c508ecbf-d377-5b40-9ebe-3b4f4d7fde18/scratchpad/md__GLOBAL__I_g_pad.cpp (wave 2, n5c). */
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

extern s32 _10CBaseScene$m_pCameraMotion;
extern s32 _10CBaseScene$m_pData;
extern s32 _10CBaseScene$m_pEffect2D;
extern s32 _10CBaseScene$m_pEffect3D;
extern s32 _10CBaseScene$m_pLightMotion;
extern s32 _10CBaseScene$m_pLocus;
extern f32 _16_GLOBAL_$N$g_pad$g_fDelta;
extern M2C_UNK *_16_GLOBAL_$N$g_pad$g_scene00;
extern M2C_UNK *_16_GLOBAL_$N$g_pad$g_scene01;
extern M2C_UNK *_16_GLOBAL_$N$g_pad$g_scene02;
extern M2C_UNK *_16_GLOBAL_$N$g_pad$g_scene03;
extern M2C_UNK *_16_GLOBAL_$N$g_pad$g_scene04;
extern M2C_UNK *_16_GLOBAL_$N$g_pad$g_scene05;
extern M2C_UNK *_16_GLOBAL_$N$g_pad$g_scene06;
extern M2C_UNK *_16_GLOBAL_$N$g_pad$g_scene07;
extern M2C_UNK *_16_GLOBAL_$N$g_pad$g_scene08;
extern M2C_UNK *_16_GLOBAL_$N$g_pad$g_scene09;
extern M2C_UNK *_16_GLOBAL_$N$g_pad$g_scene10;
extern M2C_UNK _16_GLOBAL_$N$g_pad$g_viewInfo;
extern f32 g_fPI;
extern M2C_UNK g_pad;
static M2C_UNK _vt$8CScene00;                       /* unable to generate initializer: unknown type; const */
static M2C_UNK _vt$8CScene01;                       /* unable to generate initializer: unknown type; const */
static M2C_UNK _vt$8CScene02;                       /* unable to generate initializer: unknown type; const */
static M2C_UNK _vt$8CScene03;                       /* unable to generate initializer: unknown type; const */
static M2C_UNK _vt$8CScene04;                       /* unable to generate initializer: unknown type; const */
static M2C_UNK _vt$8CScene05;                       /* unable to generate initializer: unknown type; const */
static M2C_UNK _vt$8CScene06;                       /* unable to generate initializer: unknown type; const */
static M2C_UNK _vt$8CScene07;                       /* unable to generate initializer: unknown type; const */
static M2C_UNK _vt$8CScene08;                       /* unable to generate initializer: unknown type; const */
static M2C_UNK _vt$8CScene09;                       /* unable to generate initializer: unknown type; const */
static M2C_UNK _vt$8CScene10;                       /* unable to generate initializer: unknown type; const */

void _GLOBAL_$I$g_pad(void) {
    M2C_UNK **var_a0;
    M2C_UNK **var_s0;
    M2C_UNK **var_v0;
    M2C_UNK **var_v0_3;
    M2C_UNK **var_v0_4;
    M2C_UNK **var_v0_6;
    M2C_UNK *temp_s0;
    M2C_UNK *temp_s1;
    M2C_UNK *temp_s2;
    M2C_UNK *temp_s3;
    M2C_UNK *temp_s4;
    M2C_UNK *temp_s5;
    M2C_UNK *temp_s6;
    M2C_UNK *temp_s7;
    s32 var_v0_2;
    s32 var_v0_5;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 var_v1_4;
    void *temp_v1;

    __Q26CKzPad5SInfo(&g_pad + 0x11C);
    __Q26CKzPad5SInfo(&g_pad + 0x128);
    M2C_FIELD(&g_pad, s32 *, 0x110) = 0;
    M2C_FIELD(&g_pad, s32 *, 0x108) = -1;
    M2C_FIELD(&g_pad, s32 *, 0x104) = 0;
    M2C_FIELD(&g_pad, s32 *, 0x100) = 0;
    M2C_FIELD(&g_pad, s32 *, 0x114) = 0;
    M2C_FIELD(&g_pad, s32 *, 0x118) = 0;
    M2C_FIELD(&g_pad, s32 *, 0x10C) = 0;
    __13CSceneManager(&_16_GLOBAL_$N$g_pad$g_scene00);
    _10CBaseScene$m_pEffect3D = 0;
    _10CBaseScene$m_pEffect2D = 0;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_scene00, M2C_UNK **, 0) = &_vt$8CScene00;
    _10CBaseScene$m_pLocus = 0;
    _10CBaseScene$m_pCameraMotion = 0;
    _10CBaseScene$m_pLightMotion = 0;
    _10CBaseScene$m_pData = 0;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_scene00, s32 *, 4) = 0;
    __13CSceneManager(&_16_GLOBAL_$N$g_pad$g_scene01);
    _10CBaseScene$m_pEffect3D = 0;
    _10CBaseScene$m_pEffect2D = 0;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_scene01, M2C_UNK **, 0) = &_vt$8CScene01;
    _10CBaseScene$m_pLocus = 0;
    _10CBaseScene$m_pCameraMotion = 0;
    _10CBaseScene$m_pLightMotion = 0;
    _10CBaseScene$m_pData = 0;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_scene01, s32 *, 4) = 0;
    __13CSceneManager(&_16_GLOBAL_$N$g_pad$g_scene02);
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_scene02, s32 *, 8) = 0;
    _10CBaseScene$m_pEffect3D = 0;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_scene02, M2C_UNK **, 0) = &_vt$8CScene02;
    _10CBaseScene$m_pEffect2D = 0;
    _10CBaseScene$m_pLocus = 0;
    _10CBaseScene$m_pCameraMotion = 0;
    _10CBaseScene$m_pLightMotion = 0;
    _10CBaseScene$m_pData = 0;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_scene02, s32 *, 4) = 0;
    __13CSceneManager(&_16_GLOBAL_$N$g_pad$g_scene03);
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_scene03, s32 *, 0x20) = 0;
    _10CBaseScene$m_pEffect3D = 0;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_scene03, M2C_UNK **, 0) = &_vt$8CScene03;
    _10CBaseScene$m_pEffect2D = 0;
    _10CBaseScene$m_pLocus = 0;
    _10CBaseScene$m_pCameraMotion = 0;
    _10CBaseScene$m_pLightMotion = 0;
    _10CBaseScene$m_pData = 0;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_scene03, s32 *, 4) = 0;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_scene03, s32 *, 0x1C) = 0;
    __13CSceneManager(&_16_GLOBAL_$N$g_pad$g_scene04);
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_scene04, s32 *, 8) = 0;
    _10CBaseScene$m_pEffect3D = 0;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_scene04, M2C_UNK **, 0) = &_vt$8CScene04;
    _10CBaseScene$m_pEffect2D = 0;
    _10CBaseScene$m_pLocus = 0;
    _10CBaseScene$m_pCameraMotion = 0;
    _10CBaseScene$m_pLightMotion = 0;
    _10CBaseScene$m_pData = 0;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_scene04, s32 *, 4) = 0;
    __13CSceneManager(&_16_GLOBAL_$N$g_pad$g_scene05);
    _10CBaseScene$m_pEffect3D = 0;
    _10CBaseScene$m_pEffect2D = 0;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_scene05, M2C_UNK **, 0) = &_vt$8CScene05;
    _10CBaseScene$m_pLocus = 0;
    _10CBaseScene$m_pCameraMotion = 0;
    _10CBaseScene$m_pLightMotion = 0;
    _10CBaseScene$m_pData = 0;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_scene05, s32 *, 4) = 0;
    __13CSceneManager(&_16_GLOBAL_$N$g_pad$g_scene06);
    _10CBaseScene$m_pEffect3D = 0;
    _10CBaseScene$m_pEffect2D = 0;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_scene06, M2C_UNK **, 0) = &_vt$8CScene06;
    _10CBaseScene$m_pLocus = 0;
    _10CBaseScene$m_pCameraMotion = 0;
    _10CBaseScene$m_pLightMotion = 0;
    _10CBaseScene$m_pData = 0;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_scene06, s32 *, 4) = 0;
    __13CSceneManager(&_16_GLOBAL_$N$g_pad$g_scene07);
    _10CBaseScene$m_pEffect3D = 0;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_scene07, M2C_UNK **, 0) = &_vt$8CScene07;
    _10CBaseScene$m_pEffect2D = 0;
    var_v1 = 6;
    _10CBaseScene$m_pLocus = 0;
    var_v0 = &_16_GLOBAL_$N$g_pad$g_scene07 + 0x1C;
    _10CBaseScene$m_pCameraMotion = 0;
    _10CBaseScene$m_pLightMotion = 0;
    _10CBaseScene$m_pData = 0;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_scene07, s32 *, 0x70) = 0;
    do {
        *var_v0 = NULL;
        var_v1 -= 1;
        var_v0 -= 4;
    } while (var_v1 >= 0);
    var_a0 = &_16_GLOBAL_$N$g_pad$g_scene07 + 0x5C;
    var_v0_2 = 0xF;
    do {
        *var_a0 = NULL;
        var_v0_2 -= 1;
        var_a0 -= 4;
    } while (var_v0_2 >= 0);
    __13CSceneManager(&_16_GLOBAL_$N$g_pad$g_scene08);
    _10CBaseScene$m_pEffect3D = 0;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_scene08, M2C_UNK **, 0) = &_vt$8CScene08;
    _10CBaseScene$m_pEffect2D = 0;
    var_v1_2 = 2;
    _10CBaseScene$m_pLocus = 0;
    var_v0_3 = &_16_GLOBAL_$N$g_pad$g_scene08 + 0xC;
    _10CBaseScene$m_pCameraMotion = 0;
    _10CBaseScene$m_pLightMotion = 0;
    _10CBaseScene$m_pData = 0;
    do {
        *var_v0_3 = NULL;
        var_v1_2 -= 1;
        var_v0_3 -= 4;
    } while (var_v1_2 >= 0);
    var_v1_3 = 0xB;
    var_v0_4 = &_16_GLOBAL_$N$g_pad$g_scene08 + 0x3C;
    do {
        *var_v0_4 = NULL;
        var_v1_3 -= 1;
        var_v0_4 -= 4;
    } while (var_v1_3 >= 0);
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_scene08, s32 *, 0x40) = 0;
    __13CSceneManager(&_16_GLOBAL_$N$g_pad$g_scene09);
    _10CBaseScene$m_pEffect3D = 0;
    _10CBaseScene$m_pEffect2D = 0;
    _10CBaseScene$m_pLocus = 0;
    _16_GLOBAL_$N$g_pad$g_scene09 = &_vt$8CScene09;
    var_s0 = &_16_GLOBAL_$N$g_pad$g_scene09 + 0xC;
    _10CBaseScene$m_pCameraMotion = 0;
    var_v0_5 = 2;
    _10CBaseScene$m_pLightMotion = 0;
    _10CBaseScene$m_pData = 0;
    do {
        *var_s0 = NULL;
        var_v0_5 -= 1;
        var_s0 -= 4;
    } while (var_v0_5 >= 0);
    __13CSceneManager(&_16_GLOBAL_$N$g_pad$g_scene10);
    _10CBaseScene$m_pEffect3D = 0;
    _10CBaseScene$m_pEffect2D = 0;
    _10CBaseScene$m_pLocus = 0;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_scene10, M2C_UNK **, 0) = &_vt$8CScene09;
    _10CBaseScene$m_pCameraMotion = 0;
    var_v1_4 = 2;
    _10CBaseScene$m_pLightMotion = 0;
    var_v0_6 = &_16_GLOBAL_$N$g_pad$g_scene10 + 0xC;
    _10CBaseScene$m_pData = 0;
    do {
        *var_v0_6 = NULL;
        var_v1_4 -= 1;
        var_v0_6 -= 4;
    } while (var_v1_4 >= 0);
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_scene10, M2C_UNK **, 0) = &_vt$8CScene10;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_scene10, s32 *, 0x10) = 0;
    temp_s0 = &_16_GLOBAL_$N$g_pad$g_viewInfo + 0x10;
    temp_s1 = &_16_GLOBAL_$N$g_pad$g_viewInfo + 0x20;
    temp_s2 = &_16_GLOBAL_$N$g_pad$g_viewInfo + 0x30;
    temp_s3 = &_16_GLOBAL_$N$g_pad$g_viewInfo + 0x40;
    temp_s4 = &_16_GLOBAL_$N$g_pad$g_viewInfo + 0x50;
    temp_s5 = &_16_GLOBAL_$N$g_pad$g_viewInfo + 0x60;
    temp_s6 = &_16_GLOBAL_$N$g_pad$g_viewInfo + 0x70;
    temp_s7 = &_16_GLOBAL_$N$g_pad$g_viewInfo + 0x90;
    _16_GLOBAL_$N$g_pad$g_fDelta = g_fPI / 180.0f;
    Unit__7CVector(&_16_GLOBAL_$N$g_pad$g_viewInfo);
    Unit__7CVector(temp_s0);
    Unit__7CVector(temp_s1);
    Unit__7CVector(temp_s2);
    Unit__7CVector(temp_s3);
    Unit__7CVector(temp_s4);
    Unit__7CVector(temp_s5);
    Unit__7CVector(temp_s6);
    Unit__7CVector((M2C_UNK *)0x39DBD0);
    Unit__7CVector(temp_s7);
    Unit__7CVector(&_16_GLOBAL_$N$g_pad$g_viewInfo + 0xA0);
    temp_v1 = &_16_GLOBAL_$N$g_pad$g_viewInfo + 0x80;
    M2C_FIELD(temp_s4, f32 *, 8) = 200.0f;
    M2C_FIELD(temp_s0, f32 *, 8) = -1.0f;
    M2C_FIELD(temp_s5, f32 *, 8) = 0.7f;
    M2C_FIELD(temp_v1, f32 *, 8) = 0.2f;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, s32 *, 0xB8) = 0x1D;
    M2C_FIELD(temp_s7, f32 *, 8) = 0.1f;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, s32 *, 0) = 0;
    M2C_FIELD(temp_s1, s32 *, 8) = 0;
    M2C_FIELD(temp_s2, f32 *, 8) = 200.0f;
    M2C_FIELD(temp_s3, f32 *, 8) = 200.0f;
    M2C_FIELD(temp_s6, f32 *, 8) = 0.2f;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, s32 *, 4) = 0;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, f32 *, 8) = 1.0f;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, s32 *, 0x10) = 0;
    M2C_FIELD(temp_s0, s32 *, 4) = 0;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, s32 *, 0x20) = 0;
    M2C_FIELD(temp_s1, f32 *, 4) = 1.0f;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, s32 *, 0x30) = 0;
    M2C_FIELD(temp_s2, f32 *, 4) = 200.0f;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, s32 *, 0x40) = 0;
    M2C_FIELD(temp_s3, f32 *, 4) = 200.0f;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, s32 *, 0x50) = 0;
    M2C_FIELD(temp_s4, f32 *, 4) = 200.0f;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, f32 *, 0x60) = 0.7f;
    M2C_FIELD(temp_s5, f32 *, 4) = 0.7f;
    M2C_ERROR(/* unknown instruction: c1 0xc0144 */);
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, f32 *, 0x70) = 0.2f;
    M2C_FIELD(temp_s6, f32 *, 4) = 0.2f;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, f32 *, 0x80) = 0.2f;
    M2C_FIELD(temp_v1, f32 *, 4) = 0.2f;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, f32 *, 0x90) = 0.1f;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, s32 *, 0xB0) = 0;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, s32 *, 0xB4) = 0;
    M2C_FIELD(temp_s7, f32 *, 4) = 0.1f;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, s32 *, 0xBC) = 0;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, s32 *, 0xC0) = 0;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, s32 *, 0xCC) = 0;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, f32 *, 0xD0) = 1.0f;
    if (M2C_ERROR(/* Read from unset register $f5 */) != M2C_ERROR(/* Read from unset register $f5 */)) {
        sqrtf(0x40400000);
    }
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, f32 *, 0xD8) = 1.0f;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, s8 *, 0xE7) = 0x80;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, s8 *, 0xE4) = 0xFF;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, f32 *, 0xDC) = 800.0f;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, f32 *, 0xD4) = (f32) (1.0f / M2C_ERROR(/* Read from unset register $f5 */));
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, f32 *, 0xE0) = 15000.0f;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, s8 *, 0xE5) = 0x80;
    M2C_FIELD(&_16_GLOBAL_$N$g_pad$g_viewInfo, s8 *, 0xE6) = 0x80;
}

