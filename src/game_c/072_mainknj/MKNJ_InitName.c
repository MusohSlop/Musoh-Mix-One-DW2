/* Draft imported from legacy /tmp/claude-0/-home-user-HWDE-decomp/c508ecbf-d377-5b40-9ebe-3b4f4d7fde18/scratchpad/md_MKNJ_InitName.c (wave 2, n5c). */
/* m2c --valid-syntax draft (wave 2, n5c): mechanical first draft, field accesses still raw offsets. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
typedef float f32; typedef double f64;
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

M2C_UNK GSPRM_InitGourTexPacket(void *, s32, M2C_UNK *, M2C_UNK, M2C_UNK *); /* extern */
M2C_UNK GSPRM_InitSprtPacket(void *, s32, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK GSPRM_InitVif1Code(void *, M2C_UNK);        /* extern */
extern M2C_UNK MKNJ_HPTexInfo;
extern M2C_UNK MKNJ_NameColor;
extern s32 MKNJ_NameDisp;
extern M2C_UNK MKNJ_NamePkt;
extern M2C_UNK MKNJ_NameTexInfo;
extern void *gulClutData;
extern void *gulTexData;
extern s64 sprt_tex0;

void MKNJ_InitName(void) {
    M2C_UNK *temp_a2;
    M2C_UNK *var_s1_2;
    s32 var_a1;
    s32 var_s0;
    s32 var_s2;
    s64 temp_s5;
    u64 temp_a1;
    void *temp_s0;
    void *var_s1;
    void *var_s2_2;

    MKNJ_NameDisp = 0;
    var_a1 = 0;
    temp_s5 = (0x80 << 0x20) | 0x44;
loop_1:
    var_s2 = 0;
    var_s1 = (var_a1 * 0x78C0) + &MKNJ_NamePkt;
    do {
        GSPRM_InitVif1Code(var_s1, 0x44);
        temp_s0 = var_s1 + 0x10;
        var_s2_2 = var_s1 + 0x110;
        GSPRM_InitGourTexPacket(temp_s0, ((u64) M2C_FIELD(gulTexData, u64 *, 0x40) >> 6) | (0x8000 << 0x30) | ((((u64) M2C_FIELD(gulClutData, u64 *, 0x24E0) >> 6) << 0x25) | (((6 << 0x10) | 0xA944) << 0x10)) | (0x8000 << 0x25), &MKNJ_NameTexInfo, 0xFFFF, &MKNJ_NameColor);
        var_s1_2 = &MKNJ_HPTexInfo;
        M2C_FIELD(temp_s0, s64 *, 0x30) = temp_s5;
        var_s0 = 3;
loop_3:
        temp_a2 = var_s1_2;
        temp_a1 = M2C_FIELD(((M2C_FIELD(var_s1_2, s32 *, 0x18) << 5) + gulClutData), u64 *, 0xA00);
        var_s1_2 += 0x20;
        var_s0 -= 1;
        GSPRM_InitSprtPacket(var_s2_2, (sprt_tex0 & ((((0xFFF8001F << 0x10) | 0xFFFF) << 0x10) | 0xFFFF)) | ((temp_a1 >> 6) << 0x25), temp_a2, 0xFFFF);
        M2C_FIELD(var_s2_2, s64 *, 0x30) = temp_s5;
        var_s2_2 += 0xD0;
        if (var_s0 >= 0) {
            goto loop_3;
        }
        var_s2 += 1;
        var_s1 += 0x450;
    } while (var_s2 < 0x1C);
    var_a1 += 1;
    if (var_a1 < 2) {
        goto loop_1;
    }
}
