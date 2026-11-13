/* Bri_main: m2c --valid-syntax mechanical draft (wave6/big2d); field accesses still raw offsets, types not recovered. */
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
M2C_UNK Bri_draw();                          /* extern */
s32 Bri_fade_loop();                         /* extern */
M2C_UNK Bri_set();                                  /* extern */
s32 CheckSectorReadList(); /* extern */
M2C_UNK FlushCache();                        /* extern */
M2C_UNK KPutsFade();           /* extern */
M2C_UNK KPutsPlAlphaSet();         /* extern */
M2C_UNK KPutsSeatFlagChg();             /* extern */
M2C_UNK KPutsVifTrans();                            /* extern */
s32 NowBgmVolumGet();                        /* extern */
M2C_UNK OMakeMsgVifgt(); /* extern */
M2C_UNK briefing_se(); /* extern */
s32 check_on_game();                        /* extern */
s32 fade_proc();                         /* extern */
M2C_UNK fade_start();      /* extern */
M2C_UNK g_all_clear_font_moji();              /* extern */
s32 g_get_blink();                      /* extern */
M2C_UNK g_kPutsLoopClear();             /* extern */
M2C_UNK g_set_briefing_stagename();           /* extern */
s32 g_strlen2();                   /* extern */
M2C_UNK get_jh_id();           /* extern */
M2C_UNK kSndWrapBGMvolume(); /* extern */
M2C_UNK kSndWrapFlush();                     /* extern */
M2C_UNK msVoiceOff();                   /* extern */
M2C_UNK msVoiceOn(); /* extern */
M2C_UNK sceVif1PkRef(); /* extern */
s32 set_BriLoopMoji();         /* extern */
M2C_UNK set_briefing_model();                /* extern */
M2C_UNK set_butaijyoho();                        /* extern */
M2C_UNK set_etc_moji();                             /* extern */
s32 set_j_bu();                                  /* extern */
M2C_UNK set_j_gun();                             /* extern */
M2C_UNK set_j_moji();                            /* extern */
M2C_UNK set_j_syo();                             /* extern */
M2C_UNK set_jr_moji();                        /* extern */
M2C_UNK set_menu_VS();                       /* extern */
M2C_UNK set_menu_item_moji();                       /* extern */
M2C_UNK set_menu_moji();                            /* extern */
M2C_UNK set_objalpha();             /* extern */
M2C_UNK set_seigenjikan();                   /* extern */
M2C_UNK set_sh_moji();                              /* extern */
M2C_UNK wait_vsync();                               /* extern */
extern M2C_UNK OFontSize;
extern M2C_UNK bf_sh_cam;
extern void *brbuf;
extern s32 counter_345;
extern M2C_UNK gVif1Packet;
extern void *gulClutData;
extern M2C_UNK maindata;
extern s64 pad_data;
extern s64 pad_tr;
static const s8 D_003b1828[0x58] = {
    0x4E,
    0x4F,
    0x57,
    0x20,
    0x4C,
    0x4F,
    0x41,
    0x44,
    0x49,
    0x4E,
    0x47,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0x50,
    0x27,
    0x2A,
    0,
    0x68,
    0x27,
    0x2A,
    0,
    0x80,
    0x27,
    0x2A,
    0,
    0x98,
    0x27,
    0x2A,
    0,
    0xB0,
    0x27,
    0x2A,
    0,
    -0x38,
    0x27,
    0x2A,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    -0x34,
    0x6A,
    0x2A,
    0,
    0x14,
    0x76,
    0x2A,
    0,
    -0x20,
    0x6C,
    0x2A,
    0,
    -0x18,
    0x6C,
    0x2A,
    0,
    0x74,
    0x74,
    0x2A,
    0,
    -0x1C,
    0x74,
    0x2A,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
}; /* const */

s32 Bri_main(void) {
    s32 sp0;
    s32 sp4;
    s32 sp8;
    f32 temp_a5_2;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f20;
    f32 var_f20_2;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f2_3;
    f32 var_f2_4;
    s128 *var_a1;
    s128 *var_a1_2;
    s128 *var_v1;
    s128 *var_v1_2;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_9;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a1_6;
    s32 temp_a1_7;
    s32 temp_a1_8;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_a2_3;
    s32 temp_a4_5;
    s32 temp_hi;
    s32 temp_hi_2;
    s32 temp_lo;
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s7;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_8;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 temp_v1_5;
    s32 temp_v1_8;
    s32 temp_v1_9;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_s0;
    s32 var_s0_11;
    s32 var_s0_12;
    s32 var_s0_13;
    s32 var_s0_14;
    s32 var_s0_15;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_s0_4;
    s32 var_s0_5;
    s32 var_s0_6;
    s32 var_s0_7;
    s32 var_s0_9;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s1_5;
    s32 var_s1_7;
    s32 var_s2;
    s32 var_s3;
    s32 var_s3_2;
    s32 var_s4;
    s32 var_s5;
    s32 var_s5_3;
    s32 var_s6;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_4;
    s64 temp_a0_5;
    s64 temp_a0_6;
    s64 temp_a0_7;
    s64 temp_a0_8;
    s64 temp_a1_3;
    s64 temp_a1_4;
    s64 temp_a3;
    s64 temp_a3_2;
    s64 temp_s2_4;
    s64 temp_v0_7;
    s64 temp_v1_10;
    s64 var_s5_2;
    s8 *var_s4_2;
    s8 *var_v1_4;
    s8 var_s0_10;
    u32 temp_a0_3;
    u32 temp_a0_4;
    u32 temp_v1_2;
    u32 temp_v1_4;
    u32 var_v0_7;
    u32 var_v1_3;
    void *temp_a1_5;
    void *temp_a2_4;
    void *temp_a4;
    void *temp_a4_2;
    void *temp_a4_3;
    void *temp_a4_4;
    void *temp_a5;
    void *temp_a6;
    void *temp_s0;
    void *temp_v1_6;
    void *temp_v1_7;
    void *var_s0_8;
    void *var_s1_6;
    void *var_v0_10;
    void *var_v0_3;
    void *var_v0_5;
    void *var_v0_6;
    void *var_v0_8;
    void *var_v0_9;
    void *var_v1_5;

    var_s4 = 0;
    var_s6 = 0;
    var_s3 = 0;
    M2C_FIELD(brbuf, s32 *, 0x6644) = 0xA;
    temp_a1 = M2C_FIELD(brbuf, s32 *, 0x6628);
    M2C_FIELD(brbuf, s32 *, 0x6664) = 4;
    M2C_FIELD(brbuf, s32 *, 0x662C) = temp_a1;
    M2C_FIELD(brbuf, s32 *, 0x6674) = -1;
    M2C_FIELD(brbuf, s32 *, 0x6654) = 0;
    M2C_FIELD(brbuf, s32 *, 0x6630) = temp_a1;
    M2C_FIELD(brbuf, s32 *, 0x6670) = -1;
    M2C_FIELD(brbuf, s32 *, 0x666C) = -1;
    M2C_FIELD(brbuf, s32 *, 0x6678) = -1;
    sp4 = set_BriLoopMoji(0xA, temp_a1, 4);
    temp_v0 = Bri_fade_loop(0);
    sp0 = temp_v0;
    if (temp_v0 == 0) {
        do {
            if (var_s6 == 1) {
                var_s6 = 0;
                sp4 = set_BriLoopMoji();
            }
            if (var_s4 != 1) {
                if (M2C_FIELD(brbuf, s32 *, 0x6684) != 0) {
                    set_menu_moji();
                }
            } else {
                set_menu_moji();
                M2C_FIELD(brbuf, s32 *, 0x6664) = 4;
                M2C_FIELD(brbuf, s32 *, 0x6644) = 0xA;
                set_objalpha(0, 0xA);
                temp_v1 = M2C_FIELD(brbuf, s32 *, 0x6628);
                var_v0 = 0;
                if (temp_v1 > 0) {
                    var_v0 = ((M2C_FIELD(brbuf, s32 *, 0x6618) ^ 1) != 0) ? 0 : var_s4;
                }
                temp_v1_2 = temp_v1 + var_v0;
                if (temp_v1_2 < 7U) {
                    switch (temp_v1_2) {            /* switch 1 */
                    case 0:                         /* switch 1 */
                        set_menu_VS(0);
                        set_menu_VS(1);
                        var_s4 = 0;
                        break;
                    case 1:                         /* switch 1 */
                        M2C_FIELD(brbuf, s32 *, 0x6650) = -1;
                        M2C_FIELD(brbuf, s32 *, 0x6658) = 0;
                        M2C_FIELD(brbuf, s32 *, 0x6654) = 0;
                        M2C_FIELD(brbuf, s32 *, 0x6648) = 0;
                        M2C_FIELD(brbuf, s32 *, 0x6644) = 0;
                        M2C_FIELD(brbuf, s32 *, 0x6640) = 0;
                        M2C_FIELD(brbuf, s32 *, 0x663C) = 0;
                        msVoiceOn(1, 0, 0, 0x7F, 0x40);
                        var_s4 = 0;
                        break;
                    case 2:                         /* switch 1 */
                        M2C_FIELD(brbuf, u32 *, 0x6688) = 0U;
                        M2C_FIELD(brbuf, s32 *, 0x6668) = 0;
                        M2C_FIELD(brbuf, s32 *, 0x6664) = 0;
                        M2C_FIELD(brbuf, s32 *, 0x6660) = 0;
                        M2C_FIELD(brbuf, s32 *, 0x665C) = 0;
                        set_objalpha(2);
                        set_seigenjikan(1);
                        var_s4 = 0;
                        break;
                    case 3:                         /* switch 1 */
                        set_j_moji(temp_a0);
                        set_j_gun(0);
                        set_j_syo(0);
                        var_a0 = 0;
block_16:
                        var_s4 = 0;
                        M2C_FIELD(brbuf, s32 *, 0x667C) = set_j_bu(var_a0);
                        M2C_FIELD(brbuf, u32 *, 0x6688) = 0U;
                        break;
                    case 4:                         /* switch 1 */
                        set_j_moji(temp_a0);
                        set_j_gun(1);
                        set_j_syo(1);
                        var_a0 = 1;
                        goto block_16;
                    case 5:                         /* switch 1 */
                        var_s4 = 0;
                        set_butaijyoho(temp_a0);
                        M2C_FIELD(brbuf, u32 *, 0x6688) = 0U;
                        break;
                    case 6:                         /* switch 1 */
                        M2C_FIELD(brbuf, s32 *, 0x6694) = 0;
                        goto block_19;
                    }
                } else {
block_19:
                    var_s4 = 0;
                }
            }
            Bri_set();
            set_briefing_model(1);
            set_etc_moji();
            set_sh_moji();
            temp_v1_3 = M2C_FIELD(brbuf, s32 *, 0x6628);
            var_v0_2 = 0;
            if (temp_v1_3 > 0) {
                var_v0_2 = M2C_FIELD(brbuf, s32 *, 0x6618) == 1;
            }
            temp_v1_4 = temp_v1_3 + var_v0_2;
            switch (temp_v1_4) {                    /* switch 2 */
            case 0:                                 /* switch 2 */
                if (var_s3 == 0) {
                    if (pad_data & 0x10) {
                        var_s3 = 0xA;
                        temp_a2 = M2C_FIELD(brbuf, s32 *, 0x6620);
                        M2C_FIELD(brbuf, s32 *, 0x66C0) = (s32) ((s32) ((M2C_FIELD(brbuf, s32 *, 0x66C0) + temp_a2) - 1) % temp_a2);
                        briefing_se(1, 0x70, temp_a2, brbuf);
                    } else if (pad_data & 0x40) {
                        var_s3 = 0xA;
                        temp_hi = (s32) (M2C_FIELD(brbuf, s32 *, 0x66C0) + 1) % (s32) M2C_FIELD(brbuf, s32 *, 0x6620);
                        M2C_FIELD(brbuf, s32 *, 0x66C0) = temp_hi;
                        briefing_se(1, 0x70, temp_hi, brbuf);
                    } else if (pad_tr & 8) {
                        temp_v0_2 = M2C_FIELD(brbuf, s32 *, 0x6620) - 1;
                        if (M2C_FIELD(brbuf, s32 *, 0x66C0) != temp_v0_2) {
                            M2C_FIELD(brbuf, s32 *, 0x66C0) = temp_v0_2;
                            var_s3 = 0xA;
                            briefing_se(1, 0x70);
                        } else {
                            var_s3 = 0xA;
                            sp0 = 1;
                            M2C_FIELD(brbuf, s32 *, 0x6684) = 0xA;
                            briefing_se(3, 0x70);
                        }
                    } else if ((pad_tr & 0x4000) && (M2C_FIELD(brbuf, s32 *, 0x6618) == 1)) {
                        var_s3 = 0xA;
                        sp0 = 1;
                        M2C_FIELD(brbuf, s32 *, 0x6684) = 0xA;
                        briefing_se(4, 0x70);
                    }
                }
                if (pad_tr & 0x2000) {
                    if (sp0 == 0) {
                        temp_a0_2 = M2C_FIELD(brbuf, s32 *, 0x66C0);
                        if (temp_a0_2 < (M2C_FIELD(brbuf, s32 *, 0x6620) - 1)) {
                            M2C_FIELD(brbuf, s32 *, 0x662C) = (s32) (temp_a0_2 + 1);
                        } else {
                            sp0 = 1;
                        }
                        if (sp0 != 1) {
                            temp_v1_5 = M2C_FIELD(brbuf, s32 *, 0x662C);
                            if (temp_v1_5 == 2) {
                                var_s1 = 0;
                                var_s0 = 0;
loop_49:
                                if (var_s0 < 0xC) {
                                    if (check_on_game(0, var_s0) >= 5) {
                                        if (var_s0 != 0xC) {
                                            var_s1 += 1;
                                            goto block_48;
                                        }
                                    } else {
block_48:
                                        var_s0 += 1;
                                        goto loop_49;
                                    }
                                }
                                if (var_s1 == 0) {
                                    goto block_67;
                                }
                                goto block_68;
                            }
                            if (temp_v1_5 == 3) {
                                var_s1_2 = 0xC;
                                var_s0_2 = 0;
loop_61:
                                if (var_s0_2 < 0xC) {
                                    if (check_on_game(1, var_s0_2) >= 5) {
                                        if (var_s0_2 != 0xC) {
                                            var_s1_2 += 1;
                                            goto block_60;
                                        }
                                    } else {
block_60:
                                        var_s0_2 += 1;
                                        goto loop_61;
                                    }
                                }
                                if ((var_s1_2 ^ 0xC) == 0) {
block_67:
                                    M2C_FIELD(brbuf, s32 *, 0x662C) = (s32) M2C_FIELD(brbuf, s32 *, 0x6628);
                                default:            /* switch 2 */
                                } else {
                                    goto block_68;
                                }
                            } else {
block_68:
                                set_menu_VS(0);
                                goto block_69;
                            }
                        } else {
block_69:
                            var_s3 = 0xA;
                            M2C_FIELD(brbuf, s32 *, 0x6684) = 0xA;
                            briefing_se(3, 0x70);
                            goto block_70;
                        }
                    } else {
                        goto block_71;
                    }
                } else {
block_70:
block_71:
                    if (var_s3 == 0xA) {
                        var_s4 = 1;
                        var_s6 = 1;
                    }
                }
                break;
            case 1:                                 /* switch 2 */
                if (pad_tr & 0x2000) {
                    msVoiceOff(1, M2C_FIELD(brbuf, s32 *, 0x6658));
                    if (M2C_FIELD(brbuf, s32 *, 0x6648) == 0) {
                        g_all_clear_font_moji(brbuf + 0x3EC0);
                        set_menu_item_moji();
                        if (M2C_FIELD(brbuf, s32 *, 0x6644) < 0xA) {
                            M2C_FIELD(brbuf, s32 *, 0x6644) = -1;
                        } else {
                            temp_a2_2 = M2C_FIELD(brbuf, s32 *, 0x6658) + 1;
                            M2C_FIELD(brbuf, s32 *, 0x6658) = temp_a2_2;
                            msVoiceOn(1, 0, temp_a2_2, 0x7F, 0x40);
                            M2C_FIELD(brbuf, s32 *, 0x6644) = 0;
                        }
                        M2C_FIELD(brbuf, s32 *, 0x6640) = 0;
                        briefing_se(3, 0x70);
                        goto block_79;
                    }
                    goto block_82;
                }
block_79:
                if (pad_tr & 0x4000) {
                    msVoiceOff(1, M2C_FIELD(brbuf, s32 *, 0x6658));
                }
block_81:
                if (pad_tr & 0x4000) {
block_82:
                    briefing_se(4, 0x70);
block_83:
                    var_s6 = 1;
                    set_menu_VS(0);
                    var_s4 = 1;
                    g_all_clear_font_moji(brbuf + 0x3EC0);
                    g_set_briefing_stagename(brbuf + 0x3EC0);
                    M2C_FIELD(brbuf, s32 *, 0x6684) = -0xA;
                    M2C_FIELD(brbuf, s32 *, 0x662C) = 0;
                }
                break;
            case 2:                                 /* switch 2 */
                temp_v1_6 = brbuf;
                temp_a0_3 = M2C_FIELD(temp_v1_6, u32 *, 0x6688);
                switch (temp_a0_3) {                /* switch 3 */
                case 0:                             /* switch 3 */
                    M2C_FIELD(brbuf, s128 *, 0x6310) = (s128) M2C_FIELD(brbuf, s128 *, 0x62F0);
                    var_a1 = brbuf + 0x6320;
                    var_v1 = brbuf + 0x6300;
block_111:
                    *var_a1 = *var_v1;
block_112:
                    M2C_FIELD(brbuf, s32 *, 0x6688) = (s32) (M2C_FIELD(brbuf, s32 *, 0x6688) + 1);
                    break;
                case 1:                             /* switch 3 */
                    M2C_FIELD(brbuf, s128 *, 0x6330) = (s128) M2C_FIELD(brbuf, s128 *, 0x62F0);
                    M2C_FIELD(brbuf, s128 *, 0x6340) = (s128) M2C_FIELD(brbuf, s128 *, 0x6300);
                    M2C_FIELD(brbuf, M2C_UNK32 *, 0x6350) = (M2C_UNK32) *((M2C_FIELD(&maindata, u8 *, 0x3E91) * 0x10) + &bf_sh_cam);
                    M2C_FIELD(brbuf, M2C_UNK32 *, 0x6354) = (M2C_UNK32) M2C_FIELD((&bf_sh_cam + (M2C_FIELD(&maindata, u8 *, 0x3E91) * 0x10)), M2C_UNK32 *, 4);
                    M2C_FIELD(brbuf, f32 *, 0x6358) = (f32) M2C_FIELD((&bf_sh_cam + (M2C_FIELD(&maindata, u8 *, 0x3E91) * 0x10)), f32 *, 8);
                    M2C_FIELD(brbuf, s128 *, 0x6360) = (s128) M2C_FIELD(brbuf, s128 *, 0x6300);
                    M2C_FIELD(brbuf, u32 *, 0x6688) = (u32) (M2C_FIELD(brbuf, u32 *, 0x6688) + 1);
                    M2C_FIELD(brbuf, f32 *, 0x6364) = (f32) M2C_FIELD((&bf_sh_cam + (M2C_FIELD(&maindata, u8 *, 0x3E91) * 0x10)), f32 *, 0xC);
                    break;
                case 2:                             /* switch 3 */
                case 6:                             /* switch 3 */
                    M2C_FIELD(brbuf, s128 *, 0x6330) = (s128) M2C_FIELD(brbuf, s128 *, 0x62F0);
                    M2C_FIELD(brbuf, s128 *, 0x6340) = (s128) M2C_FIELD(brbuf, s128 *, 0x6300);
                    M2C_FIELD(brbuf, s32 *, 0x668C) = 0;
                    M2C_FIELD(brbuf, u32 *, 0x6688) = (u32) (M2C_FIELD(brbuf, u32 *, 0x6688) + 1);
                    break;
                case 3:                             /* switch 3 */
                case 7:                             /* switch 3 */
                    var_v0_3 = temp_v1_6 + 0x6300;
                    var_s0_3 = 2;
                    temp_f20 = (f32) M2C_FIELD(temp_v1_6, s32 *, 0x668C) / 10.0f;
                    do {
                        temp_f3 = M2C_FIELD(var_v0_3, f32 *, 0x30);
                        var_f1 = temp_f20;
                        if (temp_f20 > 1.0f) {
                            var_f1 = 1.0f;
                        }
                        if (var_f1 < 0.0f) {

                        }
                        M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
                        M2C_ERROR(/* unknown instruction: vcallms 0x10 */);
                        temp_f4 = M2C_FIELD(var_v0_3, f32 *, 0x40);
                        var_f2 = temp_f20;
                        M2C_FIELD(var_v0_3, f32 *, -0x10) = (f32) (temp_f3 + ((M2C_FIELD(var_v0_3, f32 *, 0x50) - temp_f3) * (1.0f - M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */)) * 0.5f));
                        if (temp_f20 > 1.0f) {
                            var_f2 = 1.0f;
                        }
                        if (var_f2 < 0.0f) {

                        }
                        M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
                        M2C_ERROR(/* unknown instruction: vcallms 0x10 */);
                        var_s0_3 -= 1;
                        M2C_FIELD(var_v0_3, f32 *, 0) = (f32) (temp_f4 + ((M2C_FIELD(var_v0_3, f32 *, 0x60) - temp_f4) * (1.0f - M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */)) * 0.5f));
                        var_v0_3 += 4;
                    } while (var_s0_3 >= 0);
                    temp_v0_3 = M2C_FIELD(brbuf, s32 *, 0x668C) + 1;
                    M2C_FIELD(brbuf, s32 *, 0x668C) = temp_v0_3;
                    if (temp_v0_3 >= 0xB) {
                        goto block_112;
                    }
                    break;
                case 4:                             /* switch 3 */
                    if (pad_tr & 0x4000) {
                        briefing_se(4, 0x70);
                        M2C_FIELD(brbuf, u32 *, 0x6688) = (u32) (M2C_FIELD(brbuf, u32 *, 0x6688) + 1);
                    } else if (pad_tr & 0x2000) {
                        if (M2C_FIELD(brbuf, s32 *, 0x6668) == 0) {
                            if (M2C_FIELD(brbuf, s32 *, 0x6664) < 4) {
                                g_all_clear_font_moji(brbuf + 0x3EC0);
                                set_menu_item_moji();
                                set_seigenjikan(1);
                                M2C_FIELD(brbuf, s32 *, 0x666C) = -1;
                                M2C_FIELD(brbuf, s32 *, 0x6664) = -1;
                                M2C_FIELD(brbuf, s32 *, 0x6660) = 0;
                                M2C_FIELD(brbuf, s32 *, 0x6670) = -1;
                            }
                            briefing_se(3, 0x70);
                        }
                    }
                    break;
                case 5:                             /* switch 3 */
                    M2C_FIELD(brbuf, s128 *, 0x6350) = (s128) M2C_FIELD(brbuf, s128 *, 0x6310);
                    var_a1 = brbuf + 0x6360;
block_110:
                    var_v1 = brbuf + 0x6320;
                    goto block_111;
                case 8:                             /* switch 3 */
                    M2C_FIELD(brbuf, s128 *, 0x62F0) = (s128) M2C_FIELD(brbuf, s128 *, 0x6310);
                    var_a1 = brbuf + 0x6300;
                    goto block_110;
                }
                var_v0_4 = M2C_FIELD(temp_v1_6, s32 *, 0x6688) < 9;
block_178:
                if (var_v0_4 == 0) {
                    goto block_83;
                }
                break;
            case 3:                                 /* switch 2 */
                var_s5 = 0;
block_117:
                temp_v1_7 = brbuf;
                temp_a0_4 = M2C_FIELD(temp_v1_7, u32 *, 0x6688);
                switch (temp_a0_4) {                /* switch 4 */
                case 0:                             /* switch 4 */
                    M2C_FIELD(brbuf, s128 *, 0x6310) = (s128) M2C_FIELD(brbuf, s128 *, 0x62F0);
                    var_a1_2 = brbuf + 0x6320;
                    var_v1_2 = brbuf + 0x6300;
block_164:
                    *var_a1_2 = *var_v1_2;
block_165:
                    M2C_FIELD(brbuf, s32 *, 0x6688) = (s32) (M2C_FIELD(brbuf, s32 *, 0x6688) + 1);
                    break;
                case 1:                             /* switch 4 */
                    if (var_s5 >= 0) {
                        var_s1_3 = (var_s5 == 0) ? 0 : 0xC;
                        temp_s2 = M2C_FIELD((temp_v1_7 + (var_s5 * 4)), s32 *, 0x66A8);
                        var_s0_4 = 0;
loop_124:
                        if (var_s0_4 < 0xC) {
                            if (check_on_game(var_s5, var_s0_4) >= 5) {
                                if (var_s0_4 != temp_s2) {
                                    var_s1_3 += 1;
                                    goto block_123;
                                }
                            } else {
block_123:
                                var_s0_4 += 1;
                                goto loop_124;
                            }
                        }
                    } else {
                        temp_s2_2 = M2C_FIELD(temp_v1_7, s32 *, 0x66B0);
                        var_s1_3 = 0;
                        var_s0_5 = 0;
loop_133:
                        if (var_s0_5 < 0xC) {
                            if (check_on_game(0, var_s0_5) >= 5) {
                                if (var_s0_5 != temp_s2_2) {
                                    var_s1_3 += 1;
                                    goto block_132;
                                }
                            } else {
block_132:
                                var_s0_5 += 1;
                                goto loop_133;
                            }
                        }
                    }
                    M2C_FIELD(brbuf, M2C_UNK32 *, 0x6350) = 0x43D20000;
                    M2C_FIELD(brbuf, M2C_UNK32 *, 0x6354) = 0x435C0000;
                    M2C_FIELD(brbuf, f32 *, 0x6358) = (f32) M2C_FIELD(brbuf, f32 *, 0x62F8);
                    M2C_FIELD(brbuf, s128 *, 0x6360) = (s128) M2C_FIELD(((var_s1_3 * 0x10) + brbuf), s128 *, 0x5210);
                    M2C_FIELD(brbuf, u32 *, 0x6688) = (u32) (M2C_FIELD(brbuf, u32 *, 0x6688) + 1);
                    M2C_FIELD(brbuf, f32 *, 0x6364) = (f32) (M2C_FIELD(brbuf, f32 *, 0x6364) + -50.0f);
                    break;
                case 2:                             /* switch 4 */
                case 6:                             /* switch 4 */
                    M2C_FIELD(temp_v1_7, s128 *, 0x6330) = (s128) M2C_FIELD(temp_v1_7, s128 *, 0x62F0);
                    M2C_FIELD(temp_v1_7, s128 *, 0x6340) = (s128) M2C_FIELD(temp_v1_7, s128 *, 0x6300);
                    M2C_FIELD(temp_v1_7, s32 *, 0x668C) = 0;
                    M2C_FIELD(temp_v1_7, u32 *, 0x6688) = (u32) (M2C_FIELD(temp_v1_7, u32 *, 0x6688) + 1);
                    /* fallthrough */
                case 3:                             /* switch 4 */
                case 7:                             /* switch 4 */
                    var_v0_5 = temp_v1_7 + 0x6300;
                    var_s0_6 = 2;
                    temp_f20_2 = (f32) M2C_FIELD(temp_v1_7, s32 *, 0x668C) / 10.0f;
                    do {
                        temp_f3_2 = M2C_FIELD(var_v0_5, f32 *, 0x30);
                        var_f1_2 = temp_f20_2;
                        if (temp_f20_2 > 1.0f) {
                            var_f1_2 = 1.0f;
                        }
                        if (var_f1_2 < 0.0f) {

                        }
                        M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
                        M2C_ERROR(/* unknown instruction: vcallms 0x10 */);
                        temp_f4_2 = M2C_FIELD(var_v0_5, f32 *, 0x40);
                        var_f2_2 = temp_f20_2;
                        M2C_FIELD(var_v0_5, f32 *, -0x10) = (f32) (temp_f3_2 + ((M2C_FIELD(var_v0_5, f32 *, 0x50) - temp_f3_2) * (1.0f - M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */)) * 0.5f));
                        if (temp_f20_2 > 1.0f) {
                            var_f2_2 = 1.0f;
                        }
                        if (var_f2_2 < 0.0f) {

                        }
                        M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
                        M2C_ERROR(/* unknown instruction: vcallms 0x10 */);
                        var_s0_6 -= 1;
                        M2C_FIELD(var_v0_5, f32 *, 0) = (f32) (temp_f4_2 + ((M2C_FIELD(var_v0_5, f32 *, 0x60) - temp_f4_2) * (1.0f - M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */)) * 0.5f));
                        var_v0_5 += 4;
                    } while (var_s0_6 >= 0);
                    temp_v0_4 = M2C_FIELD(brbuf, s32 *, 0x668C) + 1;
                    M2C_FIELD(brbuf, s32 *, 0x668C) = temp_v0_4;
                    if (temp_v0_4 >= 0xB) {
                        goto block_165;
                    }
                    break;
                case 4:                             /* switch 4 */
                    if (pad_tr & 0x4000) {
                        briefing_se(4, 0x70);
                        M2C_FIELD(brbuf, u32 *, 0x6688) = (u32) (M2C_FIELD(brbuf, u32 *, 0x6688) + 1);
                    } else if (var_s5 >= 0) {
                        if (pad_data & 0x80) {
                            M2C_FIELD(brbuf, s32 *, 0x6638) = 1;
                            M2C_FIELD(brbuf, s32 *, 0x6634) = 0xA;
                            get_jh_id(var_s5, -1, 0xA);
                        } else if (pad_data & 0x20) {
                            M2C_FIELD(brbuf, s32 *, 0x6638) = 2;
                            M2C_FIELD(brbuf, s32 *, 0x6634) = 0xA;
                            get_jh_id(var_s5, 1, 0xA);
                        }
                        if (M2C_FIELD(brbuf, s32 *, 0x6634) == 0xA) {
                            g_all_clear_font_moji(brbuf + 0x3EC0);
                            set_menu_item_moji();
                            set_j_moji();
                            set_j_gun(var_s5);
                            set_j_syo(var_s5);
                            M2C_FIELD(brbuf, s32 *, 0x667C) = set_j_bu(var_s5);
                            briefing_se(1, 0x70);
                            M2C_FIELD(brbuf, u32 *, 0x6688) = 1U;
                        }
                    }
                    break;
                case 5:                             /* switch 4 */
                    M2C_FIELD(brbuf, s128 *, 0x6350) = (s128) M2C_FIELD(brbuf, s128 *, 0x6310);
                    var_a1_2 = brbuf + 0x6360;
block_163:
                    var_v1_2 = brbuf + 0x6320;
                    goto block_164;
                case 8:                             /* switch 4 */
                    M2C_FIELD(brbuf, s128 *, 0x62F0) = (s128) M2C_FIELD(brbuf, s128 *, 0x6310);
                    var_a1_2 = brbuf + 0x6300;
                    goto block_163;
                }
                var_v0_4 = M2C_FIELD(temp_v1_7, s32 *, 0x6688) < 9;
                goto block_178;
            case 4:                                 /* switch 2 */
                var_s5 = 1;
                goto block_117;
            case 5:                                 /* switch 2 */
                var_s5 = -1;
                if (check_on_game(0, M2C_FIELD(brbuf, s32 *, 0x66B0)) >= 5) {
                    goto block_117;
                }
                goto block_81;
            case 6:                                 /* switch 2 */
                temp_v1_8 = M2C_FIELD(brbuf, s32 *, 0x6694);
                switch (temp_v1_8) {                /* switch 5; irregular */
                case 0:                             /* switch 5 */
                    set_jr_moji(brbuf);
block_176:
                    M2C_FIELD(brbuf, s32 *, 0x6694) = (s32) (M2C_FIELD(brbuf, s32 *, 0x6694) + 1);
                    break;
                case 1:                             /* switch 5 */
                    if (pad_tr & 0x4000) {
                        g_all_clear_font_moji(brbuf + 0x3EC0);
                        set_menu_item_moji();
                        briefing_se(4, 0x70);
                        goto block_176;
                    }
                    break;
                }
                var_v0_4 = M2C_FIELD(brbuf, s32 *, 0x6694) < 2;
                goto block_178;
            }
            var_s3 = (var_s3 != 0) ? (var_s3 - 1) : var_s3;
            temp_v0_5 = M2C_FIELD(brbuf, s32 *, 0x6634);
            if ((temp_v0_5 == 0) || (temp_v0_6 = temp_v0_5 - 1, M2C_FIELD(brbuf, s32 *, 0x6634) = temp_v0_6, (temp_v0_6 == 0))) {
                M2C_FIELD(brbuf, s32 *, 0x6638) = 0;
            }
            if (var_s4 == 1) {
                M2C_FIELD(brbuf, s32 *, 0x6628) = (s32) M2C_FIELD(brbuf, s32 *, 0x662C);
            }
            if (pad_data & 8) {
                sp0 = (pad_data & 1) ? 3 : sp0;
            }
            Bri_draw(1);
            KPutsVifTrans();
            kSndWrapFlush(1);
            wait_vsync();
            M2C_FIELD(brbuf, s32 *, 0x661C) = (s32) (M2C_FIELD(brbuf, s32 *, 0x661C) + 1);
        } while (sp0 == 0);
    }
    temp_a5 = brbuf;
    if (M2C_FIELD(brbuf, s32 *, 0x6618) == 0) {
        M2C_FIELD(temp_a5, s32 *, 0x6A48) = 0;
        temp_v1_9 = ((sp0 ^ 1) == 0) ? 0 : sp0;
        sp0 = temp_v1_9;
        M2C_FIELD(temp_a5, u32 *, 0x6A50) = 0U;
        M2C_FIELD(temp_a5, f32 *, 0x6A5C) = 0.0f;
        if (temp_v1_9 == 0) {
            var_v1_3 = M2C_FIELD(temp_a5, u32 *, 0x6A50);
loop_191:
            switch (var_v1_3) {                     /* switch 6 */
            case 0:                                 /* switch 6 */
                KPutsFade(sp4, 1, 0x1D);
                M2C_FIELD(brbuf, s128 *, 0x6330) = (s128) M2C_FIELD(brbuf, s128 *, 0x62F0);
                M2C_FIELD(brbuf, s128 *, 0x6340) = (s128) M2C_FIELD(brbuf, s128 *, 0x6300);
                var_s1_4 = 0;
                temp_s2_3 = M2C_FIELD(brbuf, s32 *, 0x66B0);
                var_s0_7 = 0;
                M2C_FIELD(brbuf, M2C_UNK32 *, 0x6350) = 0;
                M2C_FIELD(brbuf, f32 *, 0x6358) = (f32) M2C_FIELD(brbuf, f32 *, 0x62F8);
                M2C_FIELD(brbuf, M2C_UNK32 *, 0x6354) = 0;
loop_195:
                if (var_s0_7 < 0xC) {
                    if (check_on_game(0, var_s0_7) >= 5) {
                        if (var_s0_7 != temp_s2_3) {
                            var_s1_4 += 1;
                            goto block_194;
                        }
                    } else {
block_194:
                        var_s0_7 += 1;
                        goto loop_195;
                    }
                }
                M2C_FIELD(brbuf, s128 *, 0x6360) = (s128) M2C_FIELD(((var_s1_4 * 0x10) + brbuf), s128 *, 0x5210);
                M2C_FIELD(brbuf, s32 *, 0x6A54) = 0;
                M2C_FIELD(brbuf, u32 *, 0x6A50) = (u32) (M2C_FIELD(brbuf, u32 *, 0x6A50) + 1);
            default:                                /* switch 6 */
                break;
            case 1:                                 /* switch 6 */
                temp_a1_2 = M2C_FIELD(temp_a5, s32 *, 0x6A54);
                temp_a6 = temp_a5 + ((*(s32 *)0x70003FFC * 0xD10) + 0x21C0);
                if (temp_a1_2 < 0x1E) {
                    var_s5_2 = 0x80 - ((s32) (temp_a1_2 << 7) / 30);
                } else {
                    var_s5_2 = 0;
                }
                temp_a1_3 = var_s5_2 << 0x18;
                temp_a4 = temp_a6 + 0x930;
                temp_v0_7 = temp_a1_3 | ((((1 << 0x10) | 0x60) << 0x10) | 0x6060);
                temp_a0_5 = temp_a1_3 | (0x8010 << 0x11);
                M2C_FIELD(temp_a6, s64 *, 0x30) = temp_v0_7;
                M2C_FIELD(temp_a6, s64 *, 0x70) = temp_v0_7;
                M2C_FIELD(temp_a6, s64 *, 0xB0) = temp_v0_7;
                M2C_FIELD(temp_a4, s64 *, 0x38) = temp_a0_5;
                M2C_FIELD(temp_a4, s64 *, 0x18) = temp_v0_7;
                temp_v1_10 = ((s64) (var_s5_2 >> 1) << 0x18) | ((((1 << 0x10) | 0x50) << 0x10) | 0x5050);
                M2C_FIELD(temp_a4, s64 *, 8) = temp_v0_7;
                var_s0_8 = temp_a5 + 0x3EC0;
                M2C_FIELD(temp_a4, s64 *, 0x28) = temp_a0_5;
                temp_a4_2 = temp_a6 + 0x980;
                temp_a0_6 = M2C_FIELD(temp_a4_2, s64 *, -0x48);
                var_s1_5 = 0x31;
                temp_a3 = M2C_FIELD(temp_a4_2, s64 *, -0x28);
                M2C_FIELD(temp_a4_2, s64 *, 0x38) = temp_a0_6;
                M2C_FIELD(temp_a4_2, s64 *, 0x28) = temp_a0_6;
                M2C_FIELD(temp_a4_2, s64 *, 0x18) = temp_a3;
                M2C_FIELD(temp_a4_2, s64 *, 8) = temp_a3;
                temp_a4_3 = temp_a6 + 0x890;
                M2C_FIELD(temp_a4_3, s64 *, 0x38) = temp_v1_10;
                M2C_FIELD(temp_a4_3, s64 *, 8) = temp_v1_10;
                M2C_FIELD(temp_a4_3, s64 *, 0x18) = temp_v1_10;
                M2C_FIELD(temp_a4_3, s64 *, 0x28) = (s64) (temp_a1_3 | ((((1 << 0x10) | 0xB0) << 0x10) | 0x8080));
                temp_a4_4 = temp_a6 + 0x8E0;
                temp_a0_7 = M2C_FIELD(temp_a4_4, s64 *, -0x48);
                M2C_FIELD(temp_a4_4, s64 *, 0x38) = temp_a0_7;
                M2C_FIELD(temp_a4_4, s64 *, 0x18) = (s64) M2C_FIELD(temp_a4_4, s64 *, -0x38);
                M2C_FIELD(temp_a4_4, s64 *, 0x28) = (s64) M2C_FIELD(temp_a4_4, s64 *, -0x28);
                M2C_FIELD(temp_a4_4, s64 *, 8) = temp_a0_7;
                do {
                    if (M2C_FIELD(var_s0_8, s32 *, 0xC8) > 0) {
                        KPutsPlAlphaSet(M2C_FIELD(var_s0_8, s32 *, 0), 1, var_s5_2);
                    }
                    var_s1_5 -= 1;
                    var_s0_8 += 4;
                } while (var_s1_5 >= 0);
                temp_a1_4 = (var_s5_2 << 0x18) | ((((1 << 0x10) | 0x80) << 0x10) | 0x8080);
                var_s0_9 = 9;
                var_v0_6 = (*(s32 *)0x70003FFC * 0x5A0) + (brbuf + 0x20);
                do {
                    M2C_FIELD(var_v0_6, s64 *, 0x10) = temp_a1_4;
                    var_s0_9 -= 1;
                    M2C_FIELD(var_v0_6, s64 *, 0x28) = temp_a1_4;
                    M2C_FIELD(var_v0_6, s64 *, 0x40) = temp_a1_4;
                    M2C_FIELD(var_v0_6, s64 *, 0x58) = temp_a1_4;
                    var_v0_6 += 0x90;
                } while (var_s0_9 >= 0);
                if (M2C_FIELD(brbuf, s32 *, 0x6A54) >= 0x1F) {
                    g_kPutsLoopClear(1, temp_a1_4);
                    var_v0_7 = M2C_FIELD(brbuf, u32 *, 0x6A50);
block_223:
                    M2C_FIELD(brbuf, s32 *, 0x6A50) = (s32) (var_v0_7 + 1);
                }
                break;
            case 2:                                 /* switch 6 */
                var_s5_3 = 0;
                do {
                    temp_a2_3 = var_s5_3 + 1;
                    var_a0_2 = 0;
                    sp8 = temp_a2_3;
                    temp_a1_5 = (var_s5_3 * 0x630) + temp_a5 + 0x1440;
                    var_v1_4 = D_003b1828;
                    if (*D_003b1828 != 0) {
                        do {
                            var_v1_4 += 1;
                            var_a0_2 += 1;
                        } while (*var_v1_4 != 0);
                    }
                    var_s1_6 = temp_a1_5;
                    var_s3_2 = 0;
                    var_s4_2 = D_003b1828;
                    var_s2 = 0x270 - (var_a0_2 * 0x14);
                    temp_s7 = g_strlen2(D_003b1828, temp_a1_5, temp_a2_3);
loop_216:
                    var_s0_10 = 0x20;
                    if (var_s3_2 < temp_s7) {
                        var_s0_10 = *var_s4_2;
                        var_s4_2 += 1;
                    }
                    var_s3_2 += 1;
                    FlushCache(0);
                    OMakeMsgVifgt(var_s0_10 & 0xFF, var_s1_6, M2C_FIELD(&OFontSize, s32 *, 4), 1, var_s2, 0x190);
                    M2C_FIELD(var_s1_6, s64 *, 0x28) = 0x35C;
                    var_s2 += M2C_FIELD(&OFontSize, s32 *, 4);
                    M2C_FIELD(var_s1_6, s64 *, 0x20) = (s64) ((M2C_FIELD(var_s1_6, s64 *, 0x20) & ((((0xFFF8001F << 0x10) | 0xFFFF) << 0x10) | 0xFFFF)) | (((u64) M2C_FIELD(gulClutData, u64 *, 0xA20) >> 6) << 0x25));
                    var_s1_6 += 0x90;
                    if (var_s3_2 < 0xB) {
                        goto loop_216;
                    }
                    temp_a3_2 = (((1 << 0x10) | 0x80) << 0x10) | 0x8080;
                    var_s0_11 = 0xA;
                    var_v0_8 = (var_s5_3 * 0x630) + (brbuf + 0x1460);
loop_220:
                    M2C_FIELD(var_v0_8, s64 *, 0x10) = temp_a3_2;
                    var_s0_11 -= 1;
                    M2C_FIELD(var_v0_8, s64 *, 0x28) = temp_a3_2;
                    M2C_FIELD(var_v0_8, s64 *, 0x40) = temp_a3_2;
                    M2C_FIELD(var_v0_8, s64 *, 0x58) = temp_a3_2;
                    var_v0_8 += 0x90;
                    if (var_s0_11 >= 0) {
                        goto loop_220;
                    }
                    var_s5_3 = sp8;
                } while (var_s5_3 < 2);
                var_v0_7 = M2C_FIELD(brbuf, u32 *, 0x6A50);
                M2C_FIELD(brbuf, s32 *, 0x6A54) = 0;
                goto block_223;
            case 3:                                 /* switch 6 */
                temp_a1_6 = M2C_FIELD(temp_a5, s32 *, 0x6A54);
                temp_hi_2 = temp_a1_6 % 128;
                temp_a4_5 = (((1 << 0x10) | 0x80) << 0x10) | 0x8080;
                temp_a2_4 = temp_a5 + 0x1460;
                var_s0_12 = 0xA;
                temp_a1_7 = (temp_a1_6 / 128) & 1;
                temp_a0_8 = ((s64) ((temp_a1_7 != 0) ? (0x80 - temp_hi_2) : temp_hi_2) << 0x18) | temp_a4_5;
                var_v1_5 = (*(s32 *)0x70003FFC * 0x630) + temp_a2_4;
                do {
                    M2C_FIELD(var_v1_5, s64 *, 0x10) = temp_a0_8;
                    var_s0_12 -= 1;
                    M2C_FIELD(var_v1_5, s64 *, 0x28) = temp_a0_8;
                    M2C_FIELD(var_v1_5, s64 *, 0x40) = temp_a0_8;
                    M2C_FIELD(var_v1_5, s64 *, 0x58) = temp_a0_8;
                    var_v1_5 += 0x90;
                } while (var_s0_12 >= 0);
                var_f20 = (f32) M2C_FIELD(temp_a5, s32 *, 0x6A54) / 1200.0f;
                if (var_f20 > 0.8f) {
                    var_f20 = 0.8f;
                }
                var_v0_9 = temp_a5 + 0x6300;
                var_s0_13 = 2;
                do {
                    temp_f3_3 = M2C_FIELD(var_v0_9, f32 *, 0x30);
                    var_f2_3 = var_f20;
                    if (var_f20 > 1.0f) {
                        var_f2_3 = 1.0f;
                    }
                    if (var_f2_3 < 0.0f) {
                        var_f2_3 = 0.0f;
                    }
                    temp_f4_3 = M2C_FIELD(var_v0_9, f32 *, 0x40);
                    var_f1_3 = var_f20 * 1.5f;
                    M2C_FIELD(var_v0_9, f32 *, -0x10) = (f32) (temp_f3_3 + ((M2C_FIELD(var_v0_9, f32 *, 0x50) - temp_f3_3) * var_f2_3));
                    if (var_f1_3 > 1.0f) {
                        var_f1_3 = 1.0f;
                    }
                    if (var_f1_3 < 0.0f) {

                    }
                    M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
                    M2C_ERROR(/* unknown instruction: vcallms 0x0 */);
                    temp_a5_2 = M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */);
                    var_s0_13 -= 1;
                    M2C_FIELD(var_v0_9, f32 *, 0) = (f32) (temp_f4_3 + ((M2C_FIELD(var_v0_9, f32 *, 0x60) - temp_f4_3) * temp_a5_2));
                    var_v0_9 += 4;
                } while (var_s0_13 >= 0);
                if (CheckSectorReadList(temp_a0_8, temp_a1_7, temp_a2_4, 0x630, temp_a4_5, temp_a5_2) != 0) {
                    fade_start(0x3C, 0, 1);
                    M2C_FIELD(brbuf, s32 *, 0x6A48) = 1;
                    M2C_FIELD(brbuf, f32 *, 0x6A5C) = var_f20;
                    M2C_FIELD(brbuf, u32 *, 0x6A50) = (u32) (M2C_FIELD(brbuf, u32 *, 0x6A50) + 1);
                    M2C_FIELD(brbuf, s32 *, 0x6A58) = 0;
                    M2C_FIELD(brbuf, s32 *, 0x6A64) = NowBgmVolumGet(1);
                }
                break;
            case 4:                                 /* switch 6 */
                temp_f3_4 = M2C_FIELD(temp_a5, f32 *, 0x6A5C);
                temp_v0_8 = M2C_FIELD(temp_a5, s32 *, 0x6A58);
                var_f20_2 = temp_f3_4 + (((0.95f - temp_f3_4) * (f32) temp_v0_8) / 60.0f);
                if (var_f20_2 > 0.95f) {
                    var_f20_2 = 0.95f;
                }
                M2C_FIELD(temp_a5, s32 *, 0x6A58) = (s32) (temp_v0_8 + 1);
                var_s0_14 = 2;
                var_v0_10 = temp_a5 + 0x6300;
                do {
                    temp_f3_5 = M2C_FIELD(var_v0_10, f32 *, 0x30);
                    var_f2_4 = var_f20_2;
                    if (var_f20_2 > 1.0f) {
                        var_f2_4 = 1.0f;
                    }
                    if (var_f2_4 < 0.0f) {
                        var_f2_4 = 0.0f;
                    }
                    temp_f4_4 = M2C_FIELD(var_v0_10, f32 *, 0x40);
                    var_f1_4 = var_f20_2 * 1.5f;
                    M2C_FIELD(var_v0_10, f32 *, -0x10) = (f32) (temp_f3_5 + ((M2C_FIELD(var_v0_10, f32 *, 0x50) - temp_f3_5) * var_f2_4));
                    if (var_f1_4 > 1.0f) {
                        var_f1_4 = 1.0f;
                    }
                    if (var_f1_4 < 0.0f) {

                    }
                    M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
                    M2C_ERROR(/* unknown instruction: vcallms 0x0 */);
                    var_s0_14 -= 1;
                    M2C_FIELD(var_v0_10, f32 *, 0) = (f32) (temp_f4_4 + ((M2C_FIELD(var_v0_10, f32 *, 0x60) - temp_f4_4) * M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */)));
                    var_v0_10 += 4;
                } while (var_s0_14 >= 0);
                temp_f2 = (f32) M2C_FIELD(brbuf, s32 *, 0x6A58);
                M2C_FIELD(brbuf, f32 *, 0x62F8) = (f32) (M2C_FIELD(brbuf, f32 *, 0x62F8) + (temp_f2 * 0.0005454154f * temp_f2));
                break;
            }
            temp_s2_4 = 0xC000 << 0x11;
            M2C_FIELD(brbuf, s32 *, 0x6A54) = (s32) (M2C_FIELD(brbuf, s32 *, 0x6A54) + 1);
            set_briefing_model(1);
            temp_s1 = (s32) counter_345 >> 3;
            temp_s0 = (*(s32 *)0x70003FFC * 0x70) + brbuf + 0x3C00;
            M2C_FIELD(temp_s0, s64 *, 8) = (s64) (((g_get_blink(temp_s1, 0x40) + 0x10) << 0x10) | temp_s2_4);
            M2C_FIELD(temp_s0, s64 *, 0x18) = (s64) (((g_get_blink(temp_s1 + 0x20, 0x40) + 0x10) << 0x10) | temp_s2_4);
            M2C_FIELD(temp_s0, s64 *, 0x28) = (s64) (((g_get_blink(temp_s1 + 0x40, 0x40) + 0x10) << 0x10) | temp_s2_4);
            M2C_FIELD(temp_s0, s64 *, 0x38) = (s64) (((g_get_blink(temp_s1 + 0x60, 0x40) + 0x10) << 0x10) | temp_s2_4);
            counter_345 += 1;
            Bri_draw(1);
            if (M2C_FIELD(brbuf, u32 *, 0x6A50) == 3) {
                var_s1_7 = 0;
                var_s0_15 = 0xA;
                do {
                    temp_a0_9 = *(s32 *)0x70003FFC;
                    var_s0_15 -= 1;
                    sceVif1PkRef((temp_a0_9 << 5) + &gVif1Packet, brbuf + (temp_a0_9 * 0x630) + var_s1_7, 9, 0, 0, 0);
                    var_s1_7 += 0x90;
                } while (var_s0_15 >= 0);
            }
            KPutsVifTrans();
            kSndWrapFlush(1);
            if (M2C_FIELD(brbuf, s32 *, 0x6A48) != 1) {
                M2C_FIELD(brbuf, s32 *, 0x6A4C) = 0;
            } else {
                temp_a1_8 = *(s32 *)0x70003FFC;
                M2C_FIELD(brbuf, s32 *, 0x6A4C) = fade_proc((temp_a1_8 << 5) + &gVif1Packet, temp_a1_8);
                temp_lo = (s32) (M2C_FIELD(brbuf, s32 *, 0x6A64) * (0x3C - M2C_FIELD(brbuf, s32 *, 0x6A58))) / 60;
                M2C_FIELD(brbuf, s32 *, 0x6A68) = temp_lo;
                if (temp_lo > 0x1FFF) {
                    M2C_FIELD(brbuf, s32 *, 0x6A68) = 0x1FFF;
                }
                if (M2C_FIELD(brbuf, s32 *, 0x6A68) < 0) {
                    M2C_FIELD(brbuf, s32 *, 0x6A68) = 0;
                }
                kSndWrapBGMvolume(M2C_FIELD(brbuf, s32 *, 0x6A68), 0x3C, 0x3C, brbuf, 0x1FFF);
            }
            wait_vsync();
            if (!(pad_data & 8) || (((s64) ((pad_data & 1) << 0x20) >> 0x20) == 0)) {
                if (M2C_FIELD(brbuf, s32 *, 0x6A4C) != 1) {
                    M2C_FIELD(brbuf, s32 *, 0x661C) = (s32) (M2C_FIELD(brbuf, s32 *, 0x661C) + 1);
                    if (sp0 == 0) {
                        var_v1_3 = M2C_FIELD(brbuf, u32 *, 0x6A50);
                        goto loop_191;
                    }
                } else {
                    sp0 = 1;
                }
            } else {
                sp0 = 3;
            }
        }
    } else {
        sp0 = ((Bri_fade_loop(1) ^ 3) == 0) ? 3 : sp0;
        g_kPutsLoopClear();
        if (M2C_FIELD(brbuf, s32 *, 0x6618) == 1) {
            KPutsSeatFlagChg(sp4 >> 0x10, 0);
        }
        g_all_clear_font_moji(brbuf + 0x3EC0);
    }
    wait_vsync();
    wait_vsync();
    return sp0;
}
