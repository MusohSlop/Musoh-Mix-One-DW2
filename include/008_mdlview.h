#include "frame_parity.h"
#ifndef DW2_008_MDLVIEW_H
#define DW2_008_MDLVIEW_H
/* mdlview.c: character model drawing through VU1. */

typedef float MdlMatrix[4][4] __attribute__((aligned(16)));

typedef struct MdlWeapon {
    unsigned char prefix[38];
    unsigned char kind;             /* 0x26 */
    unsigned char gap27;
    unsigned char type;             /* 0x28 */
} MdlWeapon;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct MdlMotion { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char prefix[32]; void *dw2_p20;
    int *state;                     /* 0x24 */
    unsigned char gap28[0]; void *dw2_p28[5];
    short motion;                   /* 0x3c */
} MdlMotion;
#else
typedef struct MdlMotion {
    unsigned char prefix[36];
    int *state;                     /* 0x24 */
    unsigned char gap28[20];
    short motion;                   /* 0x3c */
} MdlMotion;
#endif

typedef struct MdlFrames {
    unsigned char prefix[4736];
    MdlMatrix *matrix[2];           /* 0x1280, per draw buffer */
} MdlFrames;

/* Per-hand data: weapon locus (sword trail) and the weapon model drawn with it. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the side's range pointer at +0xeb0 named (the display model's canonical layout: a side is
   0xed0 bytes, 16-aligned, on x86-64) */
typedef struct MdlSide { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char locus[0xeb0];
    void *range;                    /* +0xeb0 */
    void *model;                    /* +0xeb4 */
    int pad;
    int event;                      /* +0xebc */
} MdlSide; /* 0xec0 */
#else
typedef struct MdlSide {
    unsigned char locus[3764];
    void *model;                    /* +0xeb4 */
    int pad;
    int event;                      /* +0xebc */
} MdlSide; /* 0xec0 */
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct MdlUnit { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char prefix[8];
    MdlWeapon *weapon;              /* 0x08 */
    MdlFrames *frames;              /* 0x0c */
    unsigned char gap10[0]; void *dw2_p10[2];
    MdlMotion *motion;              /* 0x18 */
    unsigned char gap1c[0]; void *dw2_p1c; unsigned char dw2_gap1c_20[6];
    signed char active;             /* 0x26 */
    unsigned char gap27[9]; char dw2_a30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_gap27_30[896];
    MdlSide side[2];                char dw2_a2130[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); /* 0x3b0 */
    unsigned char gap2130[24]; void *dw2_p2148; unsigned char dw2_gap2130_214c[28]; void *dw2_p2168; unsigned char dw2_gap2130_216c[28]; void *dw2_p2188; unsigned char dw2_gap2130_218c[28]; void *dw2_p21a8; unsigned char dw2_gap2130_21ac[20]; char dw2_a21c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_gap2130_21c0[4]; char dw2_a21c4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_gap2130_21c4[28];
} MdlUnit; /* 0x21e0 */
#else
typedef struct MdlUnit {
    unsigned char prefix[8];
    MdlWeapon *weapon;              /* 0x08 */
    MdlFrames *frames;              /* 0x0c */
    unsigned char gap10[8];
    MdlMotion *motion;              /* 0x18 */
    unsigned char gap1c[10];
    signed char active;             /* 0x26 */
    unsigned char gap27[905];
    MdlSide side[2];                /* 0x3b0 */
    unsigned char gap2130[176];
} MdlUnit; /* 0x21e0 */
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct MdlPlayer { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char prefix[32]; void *dw2_p20;
    int *state;                     /* 0x24 */
    unsigned char gap28[0]; void *dw2_p28[5]; unsigned char dw2_gap28_3c[4]; char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_gap28_40[128]; void *dw2_pc0[3]; unsigned char dw2_gap28_cc[4]; char dw2_ad0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_gap28_d0[128];
    char dw2_a150[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char aim[1];           /* 0x150 */
} MdlPlayer;
#else
typedef struct MdlPlayer {
    unsigned char prefix[36];
    int *state;                     /* 0x24 */
    unsigned char gap28[296];
    unsigned char aim[1];           /* 0x150 */
} MdlPlayer;
#endif

extern int gGameMode;
extern MdlUnit *gDData;
extern struct { unsigned char prefix[0x24]; MdlPlayer *player; } gPlayerData;
extern unsigned char gModelWeapon[];
extern unsigned char gVif1Packet[];
extern void InitDrawVU1(void);
extern void SetAimingTarget(void *);
extern void draw_model_vu1(MdlUnit *);
extern void draw_weapon(void *, void *);
extern void DrawLocus(void *);
extern void set_stage_draw_env(void *, int);
extern void sceVu0MulMatrix(MdlMatrix, MdlMatrix, MdlMatrix);
extern void draw_event_flag(void *, MdlMatrix);

#define MDL_DBUF_ID (DW2_FRAME_PARITY)

#endif
