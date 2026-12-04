/* charsel.c (054_charsel.c): stage/character select screens. Shared declarations. */
#ifndef DW2_054_CHARSEL_H
#define DW2_054_CHARSEL_H
#include "region.h"

/* SLUS_200.79: cross decides and circle cancels (JP the other way round), the free-mode value of
   maindata.stage is 7 (JP 6), KWindowPutType does not exist, the select screens read their
   textures from other sectors, and csel_buff->vec[1] starts at 0x130 (JP 0x148);
   set_ps_cursor moves the second player's cursor 304 pixels (JP 160). */
/* SLES_500.58 / SLES_500.59: the work areas before csel_buff->pkt and ssel_buff->current differ in size. */
#if DW2_REGION == DW2_REGION_FR
#define CSEL_PKT_OFS 0x2550
#define CSEL_PS_CURSOR_DX_FRDE 336
#define CSEL_TITLE_N 10
#define SSEL_TITLE_N 6
#define SSEL_SUB_N 12
#define SSEL_MODE_N 10
#define SEL_TITLE_SIZE 28                 /* title glyph size */
#define SEL_SUB_X 96
#define CSEL_TITLE_TEXT "PERSONNAGE"
#define SEL_SUB_TEXT "SELECTIONNER"
#define SSEL_TITLE_TEXT "PARTIE"
#define CSEL_SUB_N 12
#define CSEL_MODE_N 10
#define SSEL_CURRENT_OFS 13912
#elif DW2_REGION == DW2_REGION_DE
#define CSEL_PKT_OFS 0x1c50
#define CSEL_PS_CURSOR_DX_FRDE 320
#define CSEL_TITLE_N 6
#define SSEL_TITLE_N 9
#define SSEL_SUB_N 6
#define SSEL_MODE_N 12
#define SEL_TITLE_SIZE 32
#define SEL_SUB_X 0x80
#define CSEL_TITLE_TEXT "PERSON"
#define SEL_SUB_TEXT "W[HLEN"
#define SSEL_TITLE_TEXT "ABSCHNITT"
#define CSEL_SUB_N 6
#define CSEL_MODE_N 12
#define SSEL_CURRENT_OFS 13624
#else
#define CSEL_PKT_OFS 0x1d70
#define SSEL_CURRENT_OFS 11896
#define CSEL_TITLE_N 9                /* 144-byte font packets per frame before pkt */
#define SSEL_TITLE_N 5                /* the same in ssel_buff */
#define SSEL_SUB_N 6
#define SSEL_MODE_N 10
#define SEL_TITLE_SIZE 32
#define SEL_SUB_X 0x80
#define CSEL_TITLE_TEXT "CHARACTER"
#define SEL_SUB_TEXT "SELECT"
#define SSEL_TITLE_TEXT "STAGE"
#define CSEL_SUB_N 6
#define CSEL_MODE_N 10
#endif
#define CSEL_VEC_OFS (CSEL_PKT_OFS + 0x5d10)       /* csel_buff->vec: 0x7a80 in JP/US/EU */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#undef CSEL_VEC_OFS
#define CSEL_VEC_OFS (CSEL_PKT_OFS + 0x5d10 + (__SIZEOF_POINTER__ == 8 ? 28 * 0x40 : 0))   /* PC: 28 units of 0x290 on x86-64 */
#endif

#if DW2_REGION >= DW2_REGION_US
#define CSEL_PAD_DECIDE 0x4000
#define CSEL_PAD_CANCEL 0x2000
#define CSEL_STAGE_FREE 7
#define CSEL_PUT_TYPE(type) ((void)0)
#define CSEL_TIM_SECTOR 0xea44
#define SSEL_BACK_SECTOR 0xea66
#define SSEL_NAME_SECTOR 0xea55
#define SSEL_NAME_SIZE 0x11
#define CSEL_VEC1_START 0x130
#ifdef CSEL_PS_CURSOR_DX_FRDE
#define CSEL_PS_CURSOR_DX CSEL_PS_CURSOR_DX_FRDE
#else
#define CSEL_PS_CURSOR_DX 304    /* set_ps_cursor: x step of the second player's cursor */
#endif
#else
#define CSEL_PAD_DECIDE 0x2000
#define CSEL_PAD_CANCEL 0x4000
#define CSEL_STAGE_FREE 6
#define CSEL_PUT_TYPE(type) KWindowPutType(type)
#define CSEL_TIM_SECTOR 0xeb30
#define SSEL_BACK_SECTOR 0xeb4a
#define SSEL_NAME_SECTOR 0xeb41
#define SSEL_NAME_SIZE 9
#define CSEL_VEC1_START 0x148
#define CSEL_PS_CURSOR_DX 160
#endif

/* gResV_div: volatile per route B (tools/volatile_test.py, 13 exact units; docs/PROCESS.md). */
extern volatile int gResV_div;

typedef struct SsBuffer {
    char pad[SSEL_CURRENT_OFS];
    int current;
} SsBuffer;

extern SsBuffer *ssel_buff;
extern short ss_init_data[];
extern short stage_point_data[][2];
extern void g_ivector_ADD_gScreen(int *vector);


/* csel_buff (character select work area, 0x7ac4 bytes). Field names from pad_charsel. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the select screen's characters are battle units (unit_algo_one.c's Unit: 0x290 bytes on x86-64)
   and a model is the unit's motion frame (021_frame.h's Frame): its pointers 8 bytes, its vectors 16-aligned */
typedef struct CselModel { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); /* 0x200 */
    char pad0[0x20]; void *dw2_p20[5];
    void *disp;                     /* 0x34 */
    void *dw2_p38; char pad1[4]; char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    float rot[4];                   /* 0x40 */
    float pos[4];                   /* 0x50 */
    char pad2[96]; void *dw2_pc0[3]; char dw2_pad2_cc[4]; char dw2_ad0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad2_d0[192];
    unsigned char shown;            /* 0x190 */
    char pad3[0x1ac - 0x191]; void *dw2_p1ac; char dw2_pad1b0[0x1cc - 0x1b0]; void *dw2_p1cc; char dw2_pad1d0[0x200 - 0x1d0];
} CselModel;
#else
typedef struct CselModel {          /* 0x200 */
    char pad0[0x34];
    void *disp;                     /* 0x34 */
    char pad1[0x40 - 0x38];
    float rot[4];                   /* 0x40 */
    float pos[4];                   /* 0x50 */
    char pad2[0x190 - 0x60];
    unsigned char shown;            /* 0x190 */
    char pad3[0x200 - 0x191];
} CselModel;
#endif
typedef struct CselObj {            /* 0x250 */
    char pad0[0x26];
    unsigned char chara;            /* 0x26 */
    char pad1[0x50 - 0x27];
    CselModel model;                /* 0x50 */
} CselObj;
typedef struct CselBuff {
    char pad0[0x28];
    float cam_z;                    /* 0x28 */
    char pad1[CSEL_PKT_OFS - 0x2c];
    char pkt[2][0xd60];             /* 0x1d70 */
    char font[0x39c0 - 0x3830];     /* 0x3830 */
    CselObj obj[28];                /* 0x39c0 */
    int vec[4];                     /* 0x7a80 */
    int timer;                      /* 0x7a90 */
    float previous;                 /* 0x7a94 */
    float target;                   /* 0x7a98 */
    int pad7a9c;
    int slot;                       /* 0x7aa0 */
    int selected;                   /* 0x7aa4 */
    int direction;                  /* 0x7aa8 */
    int count;                      /* 0x7aac */
    float radius;                   /* 0x7ab0 */
    int saved;                      /* 0x7ab4 */
    int frame;                      /* 0x7ab8 */
    int selecting_side;             /* 0x7abc */
    int side;                       /* 0x7ac0 */
} CselBuff;

#endif
