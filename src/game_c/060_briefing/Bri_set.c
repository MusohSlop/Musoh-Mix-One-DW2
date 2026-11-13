/* Bri_set: m2c --valid-syntax mechanical draft (wave6/big2d); field accesses still raw offsets, types not recovered. */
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
s32 g_get_blink(s32, s32);
s32 get_locus_id(); /* extern */
extern s8 bf_g_xy;
extern s8 bf_gaiyo_xy;
extern s8 bf_seiryoku_color;
extern s8 bf_sp_data;
extern s8 *brbuf;
extern s32 counter_345;
extern s32 gResV_div;
extern s32 gScreenX;
extern s32 gScreenY;
extern s8 group_info;
extern s8 maindata;
extern s32 selgifcnt;

void Bri_set(void) {
    s32 sp0;                                        /* compiler-managed */
    s32 sp4;
    s32 sp8;
    s32 spC;
    s32 sp10;
    void *sp14;
    void *sp18;
    void *sp1C;
    void *sp20;
    void *sp24;
    s32 var_t4_3;
    s32 var_t5;
    s32 var_t9;
    s16 temp_a0_6;
    s16 temp_v0_10;
    s16 temp_v0_11;
    s16 temp_v0_12;
    s16 temp_v0_17;
    s16 temp_v0_18;
    s16 temp_v1_4;
    s16 temp_v1_5;
    s16 var_v0_10;
    s16 var_v0_3;
    s16 var_v0_6;
    s16 var_v0_7;
    s16 var_v0_8;
    s16 var_v0_9;
    s16 var_v1_4;
    s16 var_v1_5;
    s16 var_v1_6;
    s32 *temp_a2_5;
    s8 *temp_t6;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_7;
    s32 temp_a1;
    s32 temp_a1_4;
    s32 temp_a1_5;
    s32 temp_a2_2;
    s32 temp_a2_4;
    s32 temp_a3;
    s32 temp_a7;
    s32 temp_a7_2;
    s32 temp_hi;
    s32 temp_lo;
    s32 temp_lo_2;
    s32 temp_lo_3;
    s32 temp_s1_2;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_v0_13;
    s32 temp_v0_14;
    s32 temp_v0_19;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v0_9;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a2;
    s32 var_a3;
    s32 var_a4_2;
    s32 var_a5_2;
    s32 var_a7;
    s32 var_a7_2;
    s32 var_a7_3;
    s32 var_a7_4;
    s32 var_a7_5;
    s32 var_a7_6;
    s32 var_a7_7;
    s32 var_a7_8;
    s32 var_s2_2;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v1_3;
    s64 *var_a1_2;
    s64 *var_v1_2;
    s64 temp_a0;
    s64 temp_a0_8;
    s64 temp_a1_2;
    s64 temp_a2_3;
    s64 temp_s2_5;
    s64 temp_t5;
    s64 temp_v0;
    s64 temp_v0_15;
    s64 temp_v0_16;
    s64 temp_v0_2;
    s64 temp_v0_3;
    s64 temp_v1;
    s64 temp_v1_10;
    s64 temp_v1_7;
    s64 temp_v1_9;
    u8 *var_a4;
    s32 *var_a5;
    s64 var_a6;
    s64 var_a6_2;
    s64 var_s2;
    s64 var_v0_4;
    s64 var_v0_5;
    s8 *temp_a2_6;
    s8 *temp_v1_8;
    u8 *temp_a1_3;
    void *temp_a0_5;
    void *temp_a2;
    void *temp_a5;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;
    void *temp_s1;
    void *temp_s3;
    void *temp_s8;
    void *temp_t4;
    void *temp_t4_2;
    void *temp_t4_3;
    void *temp_v0_6;
    void *temp_v1_6;
    void *var_a1;
    void *var_a6_3;
    void *var_t4;
    void *var_t4_2;
    void *var_t5_2;
    void *var_t7;
    void *var_v0_11;
    void *var_v1;

    temp_v1 = ((s64)0x8000 << 0x11);
    var_a7 = 7;
    temp_t6 = brbuf;
    temp_s3 = brbuf + ((*(s32 *)0x70003FFC * 0xD10) + 0x21C0);
    temp_t4 = temp_s3 + 0xE0;
    M2C_FIELD(temp_s3, s64 *, 0x370) = temp_v1;
    M2C_FIELD(temp_t4, s64 *, 0x50) = temp_v1;
    M2C_FIELD(temp_t4, s64 *, 0x10) = temp_v1;
    var_t4 = temp_s3 + 0x160;
    do {
        M2C_FIELD(var_t4, s64 *, 0x10) = (s64) (((s64)0x8000 << 0x11));
        var_a7 -= 1;
        var_t4 += 0x40;
    } while (var_a7 >= 0);
    temp_v0 = ((s64)0x8000 << 0x11);
    temp_s0 = temp_s3 + 0x9D0;
    var_a7_2 = 0;
    M2C_FIELD(temp_s0, s64 *, 8) = temp_v0;
    M2C_FIELD(temp_s0, s64 *, 0x38) = temp_v0;
    M2C_FIELD(temp_s0, s64 *, 0x28) = temp_v0;
    M2C_FIELD(temp_s0, s64 *, 0x18) = temp_v0;
    var_a1 = temp_t6 + ((*(s32 *)0x70003FFC << 8) + 0x3CC0);
    temp_s0_2 = temp_s3 + 0x840;
    M2C_FIELD(temp_s0_2, s64 *, 8) = temp_v0;
    temp_a2 = temp_s3 + 0xA20;
    M2C_FIELD(temp_s0_2, s64 *, 0x38) = temp_v0;
    sp1C = temp_s3 + 0x20;
    temp_s8 = temp_s3 + 0x980;
    M2C_FIELD(temp_s0_2, s64 *, 0x28) = temp_v0;
    sp20 = temp_s3 + 0x60;
    temp_a0 = ((s64)0x8000 << 0x11);
    M2C_FIELD(temp_s0_2, s64 *, 0x18) = temp_v0;
    sp18 = temp_s3 + 0x930;
    sp24 = temp_s3 + 0xA0;
    var_v1 = temp_s3 + 0xA70;
    sp14 = temp_s3 + 0xB20;
    do {
        M2C_FIELD(var_v1, s64 *, 0x38) = temp_a0;
        var_a7_2 += 1;
        M2C_FIELD(var_v1, s64 *, 0x28) = temp_a0;
        M2C_FIELD(var_v1, s64 *, 0x18) = temp_a0;
        M2C_FIELD(var_v1, s64 *, 8) = temp_a0;
        M2C_FIELD(var_a1, s64 *, 0x28) = temp_a0;
        var_v1 += 0x50;
        M2C_FIELD(var_a1, s64 *, 0x38) = temp_a0;
        M2C_FIELD(var_a1, s64 *, 0x48) = temp_a0;
        M2C_FIELD(var_a1, s64 *, 0x58) = temp_a0;
        M2C_FIELD(var_a1, s64 *, 0x68) = temp_a0;
        var_a1 += 0x80;
    } while (var_a7_2 < 2);
    temp_v0_2 = ((s64)0x8000 << 0x11);
    M2C_FIELD(temp_a2, s64 *, 8) = temp_v0_2;
    M2C_FIELD(temp_a2, s64 *, 0x38) = temp_v0_2;
    var_a7_3 = 0x11;
    M2C_FIELD(temp_a2, s64 *, 0x28) = temp_v0_2;
    var_v1_2 = temp_s3 + 0x800;
    M2C_FIELD(temp_a2, s64 *, 0x18) = temp_v0_2;
    do {
        *var_v1_2 = ((s64)0x8000 << 0x11);
        var_a7_3 -= 1;
        var_v1_2 -= 0x40;
    } while (var_a7_3 >= 0);
    temp_v0_3 = ((s64)0x8000 << 0x11);
    var_v1_3 = 0xBD0;
    var_a7_4 = 3;
    do {
        temp_s0_3 = temp_s3 + var_v1_3;
        var_a7_4 -= 1;
        M2C_FIELD(temp_s0_3, s64 *, 8) = temp_v0_3;
        var_v1_3 += 0x50;
        M2C_FIELD(temp_s0_3, s64 *, 0x38) = temp_v0_3;
        M2C_FIELD(temp_s0_3, s64 *, 0x28) = temp_v0_3;
        M2C_FIELD(temp_s0_3, s64 *, 0x18) = temp_v0_3;
    } while (var_a7_4 >= 0);
    temp_v1_2 = M2C_FIELD(temp_t6, s32 *, 0x6628);
    var_v0 = 0;
    if (temp_v1_2 > 0) {
        var_v0 = M2C_FIELD(temp_t6, s32 *, 0x6618) == 1;
    }
    temp_v0_4 = temp_v1_2 + var_v0;
    switch (temp_v0_4) {
    case 1:
        temp_v0_5 = M2C_FIELD(temp_t6, s32 *, 0x6640);
        if (temp_v0_5 != 0) {
            M2C_FIELD(temp_t6, s32 *, 0x6640) = (s32) (temp_v0_5 - 1);
        }
        if (M2C_FIELD(temp_t6, s32 *, 0x6648) == 0) {
            goto block_21;
        }
        if (M2C_FIELD(temp_t6, s32 *, 0x6640) != 0) {
block_21:
            if ((s64) M2C_FIELD(temp_t6, s32 *, 0x6640) != (((s64)0xA000 << 0x14))) {
                M2C_FIELD(temp_t6, s32 *, 0x6654) = 0;
                var_a6 = 0;
            } else {
                var_v0_2 = 1;
                goto block_25;
            }
        } else {
            var_v0_2 = 2;
block_25:
            var_a6 = 0x80;
            M2C_FIELD(temp_t6, s32 *, 0x6654) = var_v0_2;
        }
        temp_v0_6 = &bf_sp_data + 0xEA;
        temp_t4_2 = temp_s3 + 0x360;
        sp0 = (s32) M2C_FIELD(&bf_sp_data, s16 *, 0xEA);
        sp8 = (s32) M2C_FIELD(temp_v0_6, s16 *, 4);
        if (((gResV_div > 0) ? gResV_div : 1) == 1) {
            var_v0_3 = M2C_FIELD(temp_v0_6, s16 *, 6);
            var_v1_4 = M2C_FIELD(temp_v0_6, s16 *, 2);
        } else {
            var_v0_3 = (s16) ((s32) ((u16) M2C_FIELD(temp_v0_6, s16 *, 6) << 0x10) >> 0x11);
            var_v1_4 = (s16) ((s32) ((u16) M2C_FIELD(temp_v0_6, s16 *, 2) << 0x10) >> 0x11);
        }
        spC = (s32) var_v0_3;
        sp4 = (s32) var_v1_4;
        temp_a7 = M2C_FIELD(temp_t6, s32 *, 0x664C);
        temp_v0_7 = sp4 + ((s32) (M2C_FIELD(&bf_gaiyo_xy, s16 *, 6) * ((temp_a7 >= 0xA) ? 9 : temp_a7)) / (s32) gResV_div);
        sp4 = temp_v0_7;
        temp_v0_8 = temp_v0_7 + (0x18 / (s32) gResV_div);
        spC = temp_v0_8;
        M2C_FIELD(temp_t6, s32 *, 0x6A38) = sp0;
        M2C_FIELD(temp_t6, s32 *, 0x6A3C) = (s32) (sp4 * gResV_div);
        sp0 = (gScreenX + (sp0)) * 0x10;
        sp4 = (sp4 + gScreenY) * 0x10;
        M2C_FIELD(temp_t4_2, u16 *, 0x20) = (u16) sp0;
        spC = (temp_v0_8 + gScreenY) * 0x10;
        sp8 = (gScreenX + (sp8)) * 0x10;
        M2C_FIELD(temp_t4_2, u16 *, 0x22) = (u16) sp4;
        M2C_FIELD(temp_t4_2, s32 *, 0x24) = 0xFFF8;
        M2C_FIELD(temp_t4_2, u16 *, 0x30) = (u16) sp8;
        M2C_FIELD(temp_t4_2, s32 *, 0x34) = 0xFFF8;
        M2C_FIELD(temp_t4_2, u16 *, 0x32) = (u16) spC;
        if (var_a6 > 0) {
            temp_v0_9 = M2C_FIELD(temp_t6, s32 *, 0x661C) * 8;
            temp_hi = temp_v0_9 % 128;
            var_s2 = (!((temp_v0_9 / 128) & 1) ? temp_hi : (0x80 - temp_hi)) + 0x20;
        } else {
            var_s2 = 0;
        }
        M2C_FIELD(temp_t6, s32 *, 0x6A40) = (s32) var_a6;
        M2C_FIELD(temp_t6, s32 *, 0x6A44) = (s32) var_s2;
        M2C_FIELD(temp_t4_2, s64 *, 0x10) = (s64) (var_a6 | (((s64)0x8000 << 0x11)) | ((var_a6 << 0x10) | (var_a6 << 8)) | (var_s2 << 0x18));
        break;
    case 3:
        var_t9 = 0;
block_36:
        temp_a0_2 = M2C_FIELD(temp_t6, s32 *, 0x6634);
        if (temp_a0_2 != 0) {
            if (temp_a0_2 >= 6) {
                var_a6_2 = ((0xA - temp_a0_2) * 0x19) + 0x40;
            } else {
                var_a6_2 = (temp_a0_2 * 0x19) + 0x40;
            }
        } else {
            var_a6_2 = 0x40;
        }
        temp_t4_3 = temp_s3 + 0xE0;
        if (M2C_FIELD(temp_t6, s32 *, 0x6638) == 1) {
            var_v0_4 = var_a6_2 | (((s64)0x8000 << 0x11)) | ((var_a6_2 << 0x10) | (var_a6_2 << 8)) | (((s64)0x8000 << 0x10));
        } else {
            var_v0_4 = (((1 << 0x10) | 0x8040) << 0x10) | 0x4040;
        }
        M2C_FIELD(temp_t4_3, s64 *, 0x10) = var_v0_4;
        if (M2C_FIELD(temp_t6, s32 *, 0x6638) == 2) {
            var_v0_5 = var_a6_2 | (((s64)0x8000 << 0x11)) | ((var_a6_2 << 0x10) | (var_a6_2 << 8)) | (((s64)0x8000 << 0x10));
        } else {
            var_v0_5 = (((1 << 0x10) | 0x8040) << 0x10) | 0x4040;
        }
        M2C_FIELD((temp_t4_3 + 0x40), s64 *, 0x10) = var_v0_5;
        var_t5 = var_t9 * 4;
        var_t4_2 = temp_s3 + 0x160;
        temp_lo = (s16) M2C_FIELD(((((s32 *)(temp_t6 + 0x66A8))[var_t9] * 0x290) + (var_t9 * 0x1EC0) + &maindata), s16 *, 0x270) / 100;
        temp_s2 = (temp_lo > 8) ? 8 : temp_lo;
        temp_s2_2 = (temp_s2 <= -1) ? 0 : temp_s2;
        temp_a5 = &bf_g_xy + 8;
        if (temp_s2_2 > 0) {
            var_a7_5 = temp_s2_2;
            do {
                M2C_FIELD(var_t4_2, s64 *, 0x10) = (s64) ((((1 << 0x10) | 0x8080) << 0x10) | 0x8080);
                var_a7_5 -= 1;
                var_t4_2 += 0x40;
            } while (var_a7_5 != 0);
        }
        sp0 = (s32) M2C_FIELD(&bf_g_xy, s16 *, 8);
        sp8 = (s32) M2C_FIELD(temp_a5, s16 *, 4);
        if (((gResV_div > 0) ? gResV_div : 1) == 1) {
            var_v0_6 = M2C_FIELD(temp_a5, s16 *, 6);
            var_v1_5 = M2C_FIELD(temp_a5, s16 *, 2);
        } else {
            var_v0_6 = (s16) ((s32) ((u16) M2C_FIELD(temp_a5, s16 *, 6) << 0x10) >> 0x11);
            var_v1_5 = (s16) ((s32) ((u16) M2C_FIELD(temp_a5, s16 *, 2) << 0x10) >> 0x11);
        }
        spC = (s32) var_v0_6;
        sp4 = (s32) var_v1_5;
        temp_a0_3 = sp0;
        temp_a1 = M2C_FIELD(temp_t6, s32 *, 0x667C);
        temp_s2_3 = (temp_a1 < 0x101) ? temp_a1 : 0x100;
        sp0 = (gScreenX + (temp_a0_3)) * 0x10;
        temp_s2_4 = (s32) (temp_s2_3 + ((u32) temp_s2_3 >> 0x1F)) >> 1;
        M2C_FIELD(temp_s0, u16 *, 0x10) = (u16) sp0;
        temp_a2_2 = temp_s2_4 * 0x50;
        sp4 = (sp4 + gScreenY) * 0x10;
        sp8 = (gScreenX + (temp_a0_3 + temp_s2_4)) * 0x10;
        spC = (var_v0_6 + gScreenY) * 0x10;
        M2C_FIELD(temp_s0, u16 *, 0x12) = (u16) sp4;
        M2C_FIELD(temp_s0, s32 *, 0x14) = 0xFFF8;
        var_a5 = (((1 << 0x10) | 0x80A0) << 0x10) | 0x8000;
        temp_v1_3 = (s32) ((temp_a2_2 > -1) ? temp_a2_2 : (temp_a2_2 + 0x7F)) >> 7;
        M2C_FIELD(temp_s0, u16 *, 0x20) = (u16) sp8;
        M2C_FIELD(temp_s0, s32 *, 0x24) = 0xFFF8;
        M2C_FIELD(temp_s0, u16 *, 0x22) = (u16) sp4;
        var_a4 = (((1 << 0x10) | 0x8040) << 0x10) | 0x2000;
        sp10 = var_t9 * 0x4FB0;
        M2C_FIELD(temp_s0, u16 *, 0x30) = (u16) sp0;
        temp_a2_3 = (((1 << 0x10) | 0x80FF) << 0x10) | 0xA0A0;
        temp_a1_2 = ((s64)0xC030 << 0x11);
        var_s2_2 = 0;
        var_a7_6 = 0;
        M2C_FIELD(temp_s0, s32 *, 0x34) = 0xFFF8;
        var_t7 = &bf_g_xy + 0x20;
        M2C_FIELD(temp_s0, u16 *, 0x32) = (u16) spC;
        var_t4_3 = 0x1C;
        M2C_FIELD(temp_s0, u16 *, 0x40) = (u16) sp8;
        M2C_FIELD(temp_s0, s32 *, 0x44) = 0xFFF8;
        M2C_FIELD(temp_s0, u16 *, 0x42) = (u16) spC;
        M2C_FIELD(temp_s0, s64 *, 8) = var_a5;
        M2C_FIELD(temp_s0, s64 *, 0x18) = (s64) (((temp_v1_3 + 0x80) << 8) | ((temp_v1_3 + 0xA0) << 0x10) | (((s64)0xC000 << 0x11)));
        M2C_FIELD(temp_s0, s64 *, 0x38) = var_a4;
        M2C_FIELD(temp_s0, s64 *, 0x28) = var_a4;
        M2C_FIELD(temp_s0_2, s64 *, 0x38) = temp_a1_2;
        M2C_FIELD(temp_s0_2, s64 *, 0x28) = temp_a2_3;
        M2C_FIELD(temp_s0_2, s64 *, 8) = temp_a2_3;
        M2C_FIELD(temp_s0_2, s64 *, 0x18) = temp_a1_2;
        do {
            temp_s1 = temp_t6 + ((*(s32 *)0x70003FFC << 8) + 0x3CC0) + (var_a7_6 << 7);
            temp_s0_4 = temp_s3 + ((var_a7_6 * 0x50) + 0xA70);
            if (var_a7_6 == 1) {
                sp8 = (s32) M2C_FIELD(var_t7, s16 *, 4);
                sp0 = (s32) M2C_FIELD(var_t7, s16 *, 0);
                if (((gResV_div > 0) ? gResV_div : var_a7_6) == var_a7_6) {
                    var_v0_7 = M2C_FIELD(var_t7, s16 *, 6);
                    var_v1_6 = M2C_FIELD(var_t7, s16 *, 2);
                } else {
                    var_v0_7 = (s16) ((s32) ((u16) M2C_FIELD(var_t7, s16 *, 6) << 0x10) >> 0x11);
                    var_v1_6 = (s16) ((s32) ((u16) M2C_FIELD(var_t7, s16 *, 2) << 0x10) >> 0x11);
                }
                spC = (s32) var_v0_7;
                sp4 = (s32) var_v1_6;
                var_a5 = (s32 *) (temp_t6 + 0x66B8 + var_t5);
                var_a4 = (u8 *) gScreenX;
                temp_a1_3 = (gScreenX + (sp0));
                temp_a2_4 = sp4 + gScreenY;
                temp_a3 = sp8 + var_a4;
                sp0 = temp_a1_3;
                temp_a0_4 = spC + gScreenY;
                sp4 = temp_a2_4;
                sp8 = temp_a3;
                spC = temp_a0_4;
                sp0 = (s32) temp_a1_3 * 0x10;
                sp4 = temp_a2_4 * 0x10;
                sp8 = temp_a3 * 0x10;
                M2C_FIELD(temp_s0_4, u16 *, 0x10) = (u16) sp0;
                M2C_FIELD(temp_s0_4, u16 *, 0x12) = (u16) sp4;
                spC = (temp_a0_4 + ((s32) (*var_a5 * var_t4_3) / (s32) gResV_div)) * 0x10;
                M2C_FIELD(temp_s0_4, s32 *, 0x14) = 0xFFF0;
                M2C_FIELD(temp_s0_4, u16 *, 0x20) = (u16) sp8;
                M2C_FIELD(temp_s0_4, s32 *, 0x24) = 0xFFF0;
                M2C_FIELD(temp_s0_4, u16 *, 0x22) = (u16) sp4;
                M2C_FIELD(temp_s0_4, u16 *, 0x30) = (u16) sp0;
                M2C_FIELD(temp_s0_4, s32 *, 0x34) = 0xFFF0;
                M2C_FIELD(temp_s0_4, u16 *, 0x32) = (u16) spC;
                M2C_FIELD(temp_s0_4, u16 *, 0x40) = (u16) sp8;
                M2C_FIELD(temp_s0_4, s32 *, 0x44) = 0xFFF0;
                M2C_FIELD(temp_s0_4, u16 *, 0x42) = (u16) spC;
                temp_a1_4 = *var_a5;
                M2C_FIELD(temp_t6, u16 *, 0x63D0) = (u16) M2C_FIELD(&bf_g_xy, u16 *, 0x20);
                M2C_FIELD(temp_t6, u16 *, 0x63D2) = (u16) M2C_FIELD(&bf_g_xy, u16 *, 0x22);
                M2C_FIELD(temp_t6, u16 *, 0x63D4) = (u16) M2C_FIELD(&bf_g_xy, u16 *, 0x24);
                temp_v0_10 = M2C_FIELD(&bf_g_xy, u16 *, 0x26) + (temp_a1_4 * var_t4_3);
                M2C_FIELD(temp_t6, s16 *, 0x63D6) = temp_v0_10;
                if (temp_a1_4 == 0) {
                    M2C_FIELD(temp_t6, s16 *, 0x63D6) = (s16) (temp_v0_10 - 2);
                }
                temp_a2_5 = temp_t6 + 0x63D0;
                temp_v0_11 = (gScreenX + ((s16) M2C_FIELD(temp_t6, u16 *, 0x63D0))) * 0x10;
                M2C_FIELD(temp_s1, s32 *, 0x34) = 0xFFF8;
                M2C_FIELD(temp_s1, s16 *, 0x70) = temp_v0_11;
                M2C_FIELD(temp_s1, s16 *, 0x30) = temp_v0_11;
                M2C_FIELD(temp_s1, s32 *, 0x74) = 0xFFF8;
                temp_v0_12 = (gScreenY + ((s16) M2C_FIELD(temp_a2_5, s16 *, 2) / (s32) gResV_div)) * 0x10;
                M2C_FIELD(temp_s1, s16 *, 0x32) = temp_v0_12;
                M2C_FIELD(temp_s1, s16 *, 0x72) = temp_v0_12;
                M2C_FIELD(temp_s1, s16 *, 0x42) = temp_v0_12;
                M2C_FIELD(temp_s1, s32 *, 0x44) = 0xFFF8;
                temp_v1_4 = (gScreenX + (M2C_FIELD(temp_a2_5, s16 *, 4))) * 0x10;
                M2C_FIELD(temp_s1, s16 *, 0x40) = temp_v1_4;
                M2C_FIELD(temp_s1, s16 *, 0x50) = temp_v1_4;
                M2C_FIELD(temp_s1, s32 *, 0x54) = 0xFFF8;
                temp_v1_5 = (gScreenY + ((s16) M2C_FIELD(temp_a2_5, s16 *, 6) / (s32) gResV_div)) * 0x10;
                M2C_FIELD(temp_s1, s16 *, 0x52) = temp_v1_5;
                M2C_FIELD(temp_s1, s16 *, 0x62) = temp_v1_5;
                M2C_FIELD(temp_s1, s32 *, 0x64) = 0xFFF8;
                M2C_FIELD(temp_s1, s16 *, 0x60) = (s16) ((gScreenX + ((s16) M2C_FIELD(temp_t6, u16 *, 0x63D0))) * 0x10);
            }
            temp_a7_2 = get_locus_id(sp10 + ((M2C_FIELD(((*(brbuf + 0x66A8 + var_t5) * 0x290) + (var_t9 * 0x1EC0) + &maindata), s32 *, 0x258) * 0x50) + &group_info), sp10, 0x290, 0x50, (u8 *) var_a4, (s32 *) var_a5);
            temp_v0_13 = temp_a7_2 * 4;
            var_a5 = (s32 *) brbuf;
            temp_v1_6 = &bf_seiryoku_color + temp_v0_13;
            var_a4 = (u8 *) (temp_v0_13 + &bf_seiryoku_color);
            temp_v1_7 = *var_a4 | (((s64)0x8000 << 0x11)) | (((s64) M2C_FIELD(temp_v1_6, u8 *, 2) << 0x10) | ((s64) M2C_FIELD(temp_v1_6, u8 *, 1) << 8)) | ((s64) *(temp_v0_13 + (&bf_seiryoku_color + 3)) << 0x18);
            M2C_FIELD(temp_s0_4, s64 *, 8) = temp_v1_7;
            M2C_FIELD(temp_s0_4, s64 *, 0x38) = temp_v1_7;
            M2C_FIELD(temp_s0_4, s64 *, 0x28) = temp_v1_7;
            M2C_FIELD(temp_s0_4, s64 *, 0x18) = temp_v1_7;
            if ((s8) *var_a4 >= 0) {
                var_v0_8 = *var_a4 * 2;
            } else {
                var_v0_8 = 0xFF;
            }
            M2C_FIELD(var_a5, s16 *, 0x63D0) = var_v0_8;
            temp_v0_14 = temp_a7_2 * 4;
            temp_a2_6 = temp_v0_14 + (&bf_seiryoku_color + 1);
            if (*temp_a2_6 >= 0) {
                var_v0_9 = (u8) *temp_a2_6 * 2;
            } else {
                var_v0_9 = 0xFF;
            }
            M2C_FIELD(brbuf, s16 *, 0x63D2) = var_v0_9;
            temp_v1_8 = temp_v0_14 + (&bf_seiryoku_color + 2);
            if (*temp_v1_8 >= 0) {
                var_v0_10 = (u8) *temp_v1_8 * 2;
            } else {
                var_v0_10 = 0xFF;
            }
            M2C_FIELD(brbuf, s16 *, 0x63D4) = var_v0_10;
            var_s2_2 += 1;
            var_a7_6 = var_s2_2;
            temp_v0_15 = M2C_FIELD(brbuf, s16 *, 0x63D0) | (((s64)0x8000 << 0x11)) | (((s64) M2C_FIELD(brbuf, s16 *, 0x63D4) << 0x10) | ((s64) M2C_FIELD(brbuf, s16 *, 0x63D2) << 8)) | (((s64)0x8000 << 0x10));
            M2C_FIELD(temp_s1, s64 *, 0x68) = temp_v0_15;
            M2C_FIELD(temp_s1, s64 *, 0x28) = temp_v0_15;
            M2C_FIELD(temp_s1, s64 *, 0x38) = temp_v0_15;
            M2C_FIELD(temp_s1, s64 *, 0x48) = temp_v0_15;
            M2C_FIELD(temp_s1, s64 *, 0x58) = temp_v0_15;
        } while (var_a7_6 < 2);
        break;
    case 4:
        var_t9 = 1;
        goto block_36;
    case 5:
        temp_v0_16 = (((1 << 0x10) | 0x80FF) << 0x10) | 0xA0A0;
        temp_v1_9 = ((s64)0xC030 << 0x11);
        M2C_FIELD(temp_a2, s64 *, 0x28) = temp_v0_16;
        M2C_FIELD(temp_a2, s64 *, 8) = temp_v0_16;
        var_a1_2 = temp_s3 + 0x800;
        M2C_FIELD(temp_a2, s64 *, 0x38) = temp_v1_9;
        M2C_FIELD(temp_a2, s64 *, 0x18) = temp_v1_9;
        var_a7_7 = 0x11;
        do {
            *var_a1_2 = (((1 << 0x10) | 0x8080) << 0x10) | 0x8080;
            var_a7_7 -= 1;
            var_a1_2 -= 0x40;
        } while (var_a7_7 >= 0);
        break;
    case 6:
        var_a7_8 = 0;
        if (M2C_FIELD(temp_t6, s32 *, 0x6690) > 0) {
            var_a6_3 = temp_s3 + 0xBD0;
            temp_t5 = ((s64)0x9800 << 0x11);
            do {
                temp_a0_5 = temp_t6 + (var_a7_8 * 8);
                var_a7_8 += 1;
                if (gResV_div == 0) {
                }
                temp_lo_2 = (s16) M2C_FIELD(temp_a0_5, s16 *, 0x63B6) / (s32) gResV_div;
                temp_a0_6 = M2C_FIELD(temp_a0_5, s16 *, 0x63B0);
                if (gResV_div == 0) {
                }
                sp0 = (gScreenX + (temp_a0_6)) * 0x10;
                sp8 = (gScreenX + (temp_a0_6 + M2C_FIELD(temp_a0_5, s16 *, 0x63B4))) * 0x10;
                M2C_FIELD(var_a6_3, u16 *, 0x10) = (u16) sp0;
                sp4 = (temp_lo_2 + gScreenY) * 0x10;
                spC = (temp_lo_2 + (0x12 / (s32) gResV_div) + 1 + gScreenY) * 0x10;
                M2C_FIELD(var_a6_3, s32 *, 0x14) = 0xFFF8;
                M2C_FIELD(var_a6_3, u16 *, 0x12) = (u16) sp4;
                M2C_FIELD(var_a6_3, u16 *, 0x20) = (u16) sp8;
                M2C_FIELD(var_a6_3, s32 *, 0x24) = 0xFFF8;
                M2C_FIELD(var_a6_3, u16 *, 0x22) = (u16) sp4;
                M2C_FIELD(var_a6_3, u16 *, 0x30) = (u16) sp0;
                M2C_FIELD(var_a6_3, s32 *, 0x34) = 0xFFF8;
                M2C_FIELD(var_a6_3, u16 *, 0x32) = (u16) spC;
                M2C_FIELD(var_a6_3, u16 *, 0x40) = (u16) sp8;
                M2C_FIELD(var_a6_3, s32 *, 0x44) = 0xFFF8;
                M2C_FIELD(var_a6_3, u16 *, 0x42) = (u16) spC;
                M2C_FIELD(var_a6_3, s64 *, 0x38) = temp_t5;
                M2C_FIELD(var_a6_3, s64 *, 0x28) = temp_t5;
                M2C_FIELD(var_a6_3, s64 *, 0x18) = temp_t5;
                M2C_FIELD(var_a6_3, s64 *, 8) = temp_t5;
                var_a6_3 += 0x50;
            } while (var_a7_8 < M2C_FIELD(temp_t6, s32 *, 0x6690));
        }
        break;
    }
    temp_a0_7 = M2C_FIELD(temp_t6, s32 *, 0x6680);
    var_t5_2 = sp14;
    temp_v0_17 = (gScreenY + ((s32) (temp_a0_7 + 0x3C) / (s32) gResV_div)) * 0x10;
    M2C_FIELD(sp24, s16 *, 0x22) = temp_v0_17;
    M2C_FIELD(sp20, s16 *, 0x22) = temp_v0_17;
    M2C_FIELD(sp1C, s16 *, 0x22) = temp_v0_17;
    temp_v0_18 = (gScreenY + ((s32) (temp_a0_7 + 0x5C) / (s32) gResV_div)) * 0x10;
    M2C_FIELD(sp24, s16 *, 0x32) = temp_v0_18;
    M2C_FIELD(sp20, s16 *, 0x32) = temp_v0_18;
    M2C_FIELD(sp1C, s16 *, 0x32) = temp_v0_18;
    sp0 = M2C_FIELD(&bf_sp_data, s16 *, 0) + 2;
    temp_lo_3 = (s32) (M2C_FIELD(&bf_sp_data, s16 *, 2) + (M2C_FIELD(temp_t6, s32 *, 0x6680) + 4)) / (s32) gResV_div;
    sp8 = M2C_FIELD(&bf_sp_data, s16 *, 0x28) - 2;
    sp4 = temp_lo_3;
    var_a5_2 = gScreenY;
    sp0 = (s32) &M2C_FIELD((gScreenX + (M2C_FIELD(&bf_sp_data, s16 *, 0))), M2C_UNK *, 2) * 0x10;
    M2C_FIELD(sp18, u16 *, 0x10) = (u16) sp0;
    sp4 = (temp_lo_3 + var_a5_2) * 0x10;
    sp8 = (s32) &M2C_FIELD((gScreenX + (M2C_FIELD(&bf_sp_data, s16 *, 0x28))), M2C_UNK *, -2) * 0x10;
    var_a3 = gResV_div;
    M2C_FIELD(sp18, u16 *, 0x12) = (u16) sp4;
    spC = (((s32) (M2C_FIELD(&bf_sp_data, s16 *, 2) + (M2C_FIELD(temp_t6, s32 *, 0x6680) + 0x10)) / (s32) gResV_div) + gScreenY) * 0x10;
    M2C_FIELD(sp18, s32 *, 0x14) = 0xFFF8;
    M2C_FIELD(sp18, u16 *, 0x20) = (u16) sp8;
    M2C_FIELD(sp18, s32 *, 0x24) = 0xFFF8;
    M2C_FIELD(sp18, u16 *, 0x22) = (u16) sp4;
    M2C_FIELD(sp18, u16 *, 0x30) = (u16) sp0;
    M2C_FIELD(sp18, s32 *, 0x34) = 0xFFF8;
    M2C_FIELD(sp18, u16 *, 0x32) = (u16) spC;
    M2C_FIELD(sp18, u16 *, 0x40) = (u16) sp8;
    M2C_FIELD(sp18, s32 *, 0x44) = 0xFFF8;
    M2C_FIELD(sp18, u16 *, 0x42) = (u16) spC;
    sp4 = (((s32) (M2C_FIELD(&bf_sp_data, s16 *, 6) + (M2C_FIELD(temp_t6, s32 *, 0x6680) - 0x10)) / var_a3) + gScreenY) * 0x10;
    var_a2 = gScreenY;
    M2C_FIELD(temp_s8, u16 *, 0x10) = (u16) sp0;
    M2C_FIELD(temp_s8, u16 *, 0x12) = (u16) sp4;
    spC = (((s32) (M2C_FIELD(&bf_sp_data, s16 *, 6) + (M2C_FIELD(temp_t6, s32 *, 0x6680) - 2)) / (s32) gResV_div) + var_a2) * 0x10;
    M2C_FIELD(temp_s8, s32 *, 0x14) = 0xFFF8;
    M2C_FIELD(temp_s8, u16 *, 0x20) = (u16) sp8;
    M2C_FIELD(temp_s8, s32 *, 0x24) = 0xFFF8;
    M2C_FIELD(temp_s8, u16 *, 0x22) = (u16) sp4;
    M2C_FIELD(temp_s8, u16 *, 0x30) = (u16) sp0;
    M2C_FIELD(temp_s8, s32 *, 0x34) = 0xFFF8;
    M2C_FIELD(temp_s8, u16 *, 0x32) = (u16) spC;
    M2C_FIELD(temp_s8, u16 *, 0x40) = (u16) sp8;
    M2C_FIELD(temp_s8, s32 *, 0x44) = 0xFFF8;
    M2C_FIELD(temp_s8, u16 *, 0x42) = (u16) spC;
    temp_a1_5 = M2C_FIELD(temp_t6, s32 *, 0x6634);
    temp_v0_19 = selgifcnt * 2;
    var_a4_2 = M2C_FIELD(temp_t6, s32 *, 0x6638);
    if (temp_v0_19 > 0) {
        var_a0 = temp_v0_19;
        temp_v1_10 = ((s64)0x8000 << 0x11);
        var_v0_11 = var_t5_2;
        do {
            M2C_FIELD(var_v0_11, s64 *, 0x38) = temp_v1_10;
            var_a0 -= 1;
            M2C_FIELD(var_v0_11, s64 *, 0x28) = temp_v1_10;
            M2C_FIELD(var_v0_11, s64 *, 0x18) = temp_v1_10;
            M2C_FIELD(var_v0_11, s64 *, 8) = temp_v1_10;
            var_v0_11 += 0x50;
        } while (var_a0 != 0);
    }
    if (((u32) (var_a4_2 - 1) < 2U) && (temp_a1_5 != 0)) {
        var_a3 = selgifcnt;
        var_a5_2 = (s32) (temp_a1_5 << 7) / 9;
        temp_a0_8 = var_a5_2 - 0x40;
        var_a2 = (s32) ((0xA - temp_a1_5) << 7) / 9;
        if (var_a4_2 == 2) {
            var_t5_2 += var_a3 * 0x50;
        }
        var_a4_2 = var_a3;
        if (var_a4_2 > 0) {
            var_a3 = (((temp_a0_8 <= -1) ? 0 : temp_a0_8) << 0x18) | ((((1 << 0x10) | 0xFF) << 0x10) | 0xE0E0);
            var_a2 = (s32) ((s64) var_a2 << 0x18);
            var_a0_2 = var_a4_2;
            do {
                M2C_FIELD(var_t5_2, s64 *, 8) = (s64) var_a3;
                var_a0_2 -= 1;
                M2C_FIELD(var_t5_2, s64 *, 0x18) = (s64) (((s64) var_a5_2 << 0x18) | ((((1 << 0x10) | 0xFF) << 0x10) | 0xF0F0));
                M2C_FIELD(var_t5_2, s64 *, 0x28) = (s64) (var_a2 | ((((1 << 0x10) | 0xFF) << 0x10) | 0xFFFF));
                M2C_FIELD(var_t5_2, s64 *, 0x38) = (s64) var_a3;
                var_t5_2 += 0x50;
            } while (var_a0_2 != 0);
        }
    }
    temp_s1_2 = (s32) counter_345 >> 3;
    temp_s2_5 = ((s64)0xC000 << 0x11);
    temp_s0_5 = (*(s32 *)0x70003FFC * 0x70) + temp_t6 + 0x3C00;
    M2C_FIELD(temp_s0_5, s64 *, 8) = (s64) (((g_get_blink(temp_s1_2, 0x40) + 0x10) << 0x10) | temp_s2_5);
    M2C_FIELD(temp_s0_5, s64 *, 0x18) = (s64) (((g_get_blink(temp_s1_2 + 0x20, 0x40) + 0x10) << 0x10) | temp_s2_5);
    M2C_FIELD(temp_s0_5, s64 *, 0x28) = (s64) (((g_get_blink(temp_s1_2 + 0x40, 0x40) + 0x10) << 0x10) | temp_s2_5);
    M2C_FIELD(temp_s0_5, s64 *, 0x38) = (s64) (((g_get_blink(temp_s1_2 + 0x60, 0x40) + 0x10) << 0x10) | temp_s2_5);
    counter_345 += 1;
}
