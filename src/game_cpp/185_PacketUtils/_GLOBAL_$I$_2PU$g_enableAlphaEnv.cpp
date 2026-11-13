/* Draft imported from legacy /tmp/claude-0/-home-user-HWDE-decomp/c508ecbf-d377-5b40-9ebe-3b4f4d7fde18/scratchpad/md__GLOBAL__I__2PU_g_enableAlphaEnv.cpp (wave 2, n5c). */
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

extern M2C_UNK _2PU$g_defaultDTHE;
extern M2C_UNK _2PU$g_disableAlphaEnv;
extern M2C_UNK _2PU$g_disableZBuffer;
extern M2C_UNK _2PU$g_enableAlphaEnv;
extern M2C_UNK _2PU$g_enableAlphaEnv2;
extern M2C_UNK _2PU$g_setupBattleEvent;
extern M2C_UNK _2PU$g_setupShadow;

void _GLOBAL_$I$_2PU$g_enableAlphaEnv(void) {
    s64 temp_a6;

    M2C_FIELD(&_2PU$g_disableAlphaEnv, s64 *, 0) = (s64) ((0x10000000 << 0x20) | 0x8001);
    M2C_FIELD(&_2PU$g_enableAlphaEnv, s32 *, 0) = 0;
    M2C_FIELD(&_2PU$g_enableAlphaEnv, s64 *, 0x48) = 8;
    M2C_FIELD(&_2PU$g_enableAlphaEnv2, s32 *, 0) = 0;
    M2C_FIELD(&_2PU$g_enableAlphaEnv2, s64 *, 0x48) = 8;
    M2C_FIELD(&_2PU$g_disableAlphaEnv, s64 *, 0x10) = 0x7000C;
    M2C_FIELD(&_2PU$g_disableAlphaEnv, s64 *, 0x18) = 0x47;
    M2C_FIELD(&_2PU$g_disableZBuffer, s32 *, 0) = 0;
    M2C_FIELD(&_2PU$g_disableZBuffer, s32 *, 0xC) = 0x51000004;
    M2C_FIELD(&_2PU$g_disableZBuffer, s64 *, 0x30) = 0xD;
    M2C_FIELD(&_2PU$g_enableAlphaEnv, s32 *, 8) = 0x13000000;
    M2C_FIELD(&_2PU$g_enableAlphaEnv, s32 *, 4) = 0;
    M2C_FIELD(&_2PU$g_defaultDTHE, s64 *, 0x10) = (s64) ((0x10000000 << 0x20) | 0x8002);
    M2C_FIELD(&_2PU$g_enableAlphaEnv, s64 *, 0x30) = 0x7000D;
    temp_a6 = (0x10000000 << 0x20) | 0x8003;
    M2C_FIELD(&_2PU$g_enableAlphaEnv, s32 *, 0xC) = 0x51000004;
    M2C_FIELD(&_2PU$g_enableAlphaEnv, s64 *, 0x10) = temp_a6;
    M2C_FIELD(&_2PU$g_enableAlphaEnv, s64 *, 0x18) = 0xE;
    M2C_FIELD(&_2PU$g_enableAlphaEnv, s64 *, 0x20) = 0x44;
    M2C_FIELD(&_2PU$g_enableAlphaEnv, s64 *, 0x28) = 0x42;
    M2C_FIELD(&_2PU$g_enableAlphaEnv, s64 *, 0x38) = 0x47;
    M2C_FIELD(&_2PU$g_setupBattleEvent, s64 *, 0x40) = (s64) (0x8000 << 0x18);
    M2C_FIELD(&_2PU$g_enableAlphaEnv, s64 *, 0x40) = 0;
    M2C_FIELD(&_2PU$g_setupBattleEvent, s64 *, 0x48) = 0x3B;
    M2C_FIELD(&_2PU$g_enableAlphaEnv2, s32 *, 4) = 0;
    M2C_FIELD(&_2PU$g_enableAlphaEnv2, s32 *, 8) = 0x13000000;
    M2C_FIELD(&_2PU$g_enableAlphaEnv2, s32 *, 0xC) = 0x51000004;
    M2C_FIELD(&_2PU$g_enableAlphaEnv2, s64 *, 0x10) = temp_a6;
    M2C_FIELD(&_2PU$g_enableAlphaEnv2, s64 *, 0x18) = 0xE;
    M2C_FIELD(&_2PU$g_enableAlphaEnv2, s64 *, 0x20) = 0x44;
    M2C_FIELD(&_2PU$g_enableAlphaEnv2, s64 *, 0x28) = 0x42;
    M2C_FIELD(&_2PU$g_enableAlphaEnv2, s64 *, 0x38) = 0x47;
    M2C_FIELD(&_2PU$g_enableAlphaEnv2, s64 *, 0x40) = 0;
    M2C_FIELD(&_2PU$g_disableAlphaEnv, s64 *, 8) = 0xE;
    M2C_FIELD(&_2PU$g_disableZBuffer, s32 *, 4) = 0;
    M2C_FIELD(&_2PU$g_disableZBuffer, s32 *, 8) = 0x13000000;
    M2C_FIELD(&_2PU$g_disableZBuffer, s64 *, 0x10) = temp_a6;
    M2C_FIELD(&_2PU$g_disableZBuffer, s64 *, 0x18) = 0xE;
    M2C_FIELD(&_2PU$g_disableZBuffer, s64 *, 0x20) = 0x44;
    M2C_FIELD(&_2PU$g_defaultDTHE, s64 *, 0x38) = 0x45;
    M2C_FIELD(&_2PU$g_setupShadow, s64 *, 0) = temp_a6;
    M2C_FIELD(&_2PU$g_disableZBuffer, s64 *, 0x48) = 8;
    M2C_FIELD(&_2PU$g_defaultDTHE, s32 *, 0) = 0;
    M2C_FIELD(&_2PU$g_defaultDTHE, s64 *, 0x30) = 1;
    M2C_FIELD(&_2PU$g_defaultDTHE, s32 *, 0xC) = 0x51000003;
    M2C_FIELD(&_2PU$g_defaultDTHE, s64 *, 0x20) = (s64) ((((0x60712435 << 0x10) | 0x7160) << 0x10) | 0x3524);
    M2C_FIELD(&_2PU$g_setupShadow, s64 *, 0x20) = 0xC00D;
    M2C_FIELD(&_2PU$g_setupShadow, s64 *, 0x38) = 8;
    M2C_FIELD(&_2PU$g_setupBattleEvent, s32 *, 0) = 0;
    M2C_FIELD(&_2PU$g_setupBattleEvent, s32 *, 0xC) = 0x51000005;
    M2C_FIELD(&_2PU$g_setupBattleEvent, s64 *, 0x10) = (s64) ((0x10000000 << 0x20) | 0x8004);
    M2C_FIELD(&_2PU$g_setupBattleEvent, s64 *, 0x28) = 0x42;
    M2C_FIELD(&_2PU$g_setupBattleEvent, s64 *, 0x30) = 0x7000D;
    M2C_FIELD(&_2PU$g_setupBattleEvent, s32 *, 8) = 0x13000000;
    M2C_FIELD(&_2PU$g_setupBattleEvent, s64 *, 0x18) = 0xE;
    M2C_FIELD(&_2PU$g_setupBattleEvent, s64 *, 0x20) = 0x44;
    M2C_FIELD(&_2PU$g_setupBattleEvent, s64 *, 0x38) = 0x47;
    M2C_FIELD(&_2PU$g_disableZBuffer, s64 *, 0x28) = 0x42;
    M2C_FIELD(&_2PU$g_disableZBuffer, s64 *, 0x38) = 0x47;
    M2C_FIELD(&_2PU$g_disableZBuffer, s64 *, 0x40) = 0;
    M2C_FIELD(&_2PU$g_defaultDTHE, s32 *, 4) = 0;
    M2C_FIELD(&_2PU$g_defaultDTHE, s32 *, 8) = 0x13000000;
    M2C_FIELD(&_2PU$g_defaultDTHE, s64 *, 0x18) = 0xE;
    M2C_FIELD(&_2PU$g_defaultDTHE, s64 *, 0x28) = 0x44;
    M2C_FIELD(&_2PU$g_setupShadow, s64 *, 0x18) = 0x42;
    M2C_FIELD(&_2PU$g_setupShadow, s64 *, 8) = 0xE;
    M2C_FIELD(&_2PU$g_setupShadow, s64 *, 0x10) = 0x44;
    M2C_FIELD(&_2PU$g_setupShadow, s64 *, 0x28) = 0x47;
    M2C_FIELD(&_2PU$g_setupShadow, s64 *, 0x30) = 0;
    M2C_FIELD(&_2PU$g_setupBattleEvent, s64 *, 0x58) = 8;
    M2C_FIELD(&_2PU$g_setupBattleEvent, s32 *, 4) = 0;
    M2C_FIELD(&_2PU$g_setupBattleEvent, s64 *, 0x50) = 5;
}

