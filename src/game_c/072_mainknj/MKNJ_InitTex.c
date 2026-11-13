/* Draft imported from legacy /tmp/claude-0/-home-user-HWDE-decomp/c508ecbf-d377-5b40-9ebe-3b4f4d7fde18/scratchpad/md_MKNJ_InitTex.c (wave 2, n5c). */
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

M2C_UNK KPutsReStart(s16);                          /* extern */
M2C_UNK KanjiLoadUV(s32, s32, s32);                 /* extern */
u32 strlen(s32);                                    /* extern */
extern u8 MKNJ_Tex;
extern s32 chara_name;
extern M2C_UNK group_info;
extern M2C_UNK unit_data_table;

void MKNJ_InitTex(void) {
    s16 var_s1;
    s32 *var_s3;
    s32 *var_s3_2;
    s32 temp_a1;
    s32 temp_lo;
    s32 var_a2;
    s32 var_a3;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s2_3;
    s32 var_s2_4;
    u16 temp_a2;
    u32 temp_v0;
    u8 *var_s0;
    u8 *var_s0_2;
    u8 *var_s0_3;
    void *temp_v1;
    void *var_a1;

    var_s2 = 0xFF;
    var_s0 = &MKNJ_Tex;
    do {
        *var_s0 = 0;
        var_s2 -= 1;
        var_s0 += 4;
    } while (var_s2 >= 0);
    var_s2_2 = 0;
    var_a3 = 0;
    do {
        var_a1 = &group_info + var_a3;
        var_a2 = 0xFE;
loop_4:
        temp_v1 = M2C_FIELD(var_a1, void **, 0x4C);
        var_a2 -= 1;
        if (M2C_FIELD(temp_v1, u8 *, 0xE) != 0) {
            *((*((M2C_FIELD(temp_v1, u8 *, 0xA) * 7) + &unit_data_table) * 4) + &MKNJ_Tex) = 1;
            *((*((M2C_FIELD(M2C_FIELD(var_a1, void **, 0x4C), u8 *, 0xB) * 7) + &unit_data_table) * 4) + &MKNJ_Tex) = 1;
        }
        var_a1 += 0x50;
        if (var_a2 >= 0) {
            goto loop_4;
        }
        var_s2_2 += 1;
        var_a3 += 0x4FB0;
    } while (var_s2_2 < 2);
    var_s0_2 = &MKNJ_Tex + 0x3730;
    var_s3 = &chara_name;
    var_s1 = 0;
    var_s2_3 = 0xFF;
    do {
        temp_v0 = strlen(*var_s3) >> 1;
        M2C_FIELD(var_s0_2, s8 *, 1) = (s8) temp_v0;
        if (M2C_FIELD(var_s0_2, u8 *, 0) != 0) {
            temp_lo = var_s1 / 42;
            temp_a1 = temp_v0 & 0xFF;
            if (temp_lo != ((s32) (var_s1 + temp_a1) / 42)) {
                var_s1 = (temp_lo * 0x2A) + 0x2A;
            }
            M2C_FIELD(var_s0_2, s16 *, 2) = var_s1;
            var_s1 += temp_a1;
        } else {
            M2C_FIELD(var_s0_2, s16 *, 2) = 0;
        }
        var_s3 += 4;
        var_s2_3 -= 1;
        var_s0_2 += 4;
    } while (var_s2_3 >= 0);
    var_s0_3 = &MKNJ_Tex;
    KPutsReStart(var_s1);
    var_s2_4 = 0xFF;
    var_s3_2 = &chara_name;
    do {
        if (M2C_FIELD(var_s0_3, u8 *, 0) != 0) {
            temp_a2 = M2C_FIELD(var_s0_3, u16 *, 2);
            KanjiLoadUV(*var_s3_2, (temp_a2 % 42U) * 0x18, (temp_a2 / 42U) * 0x18);
        }
        var_s3_2 += 4;
        var_s2_4 -= 1;
        var_s0_3 += 4;
    } while (var_s2_4 >= 0);
}
