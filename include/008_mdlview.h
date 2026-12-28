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
#include "dw2_display_layout.h"
typedef Dw2DisplaySide MdlSide;
#else
typedef struct MdlSide {
    unsigned char locus[3764];
    void *model;                    /* +0xeb4 */
    int pad;
    int event;                      /* +0xebc */
} MdlSide; /* 0xec0 */
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct MdlUnit {
    unsigned char prefix[8];
    MdlWeapon *weapon;
    MdlFrames *frames;
    void *packet[2];
    MdlMotion *motion;
    void *model;
    unsigned char gap20[6];
    signed char active;
    unsigned char gap27[9];
    unsigned char screen_and_shadow[0x3b0 - 0x30] DW2_DISPLAY_ALIGN;
    MdlSide side[2];
    Dw2DisplayState state;
} MdlUnit;
DW2_DISPLAY_STRIDE(MdlUnit, MdlUnit);
DW2_DISPLAY_CHECK(MdlUnitScreenAndShadow, DW2_DISPLAY_AT(MdlUnit, screen_and_shadow, 0x30, 0x50));
DW2_DISPLAY_CHECK(MdlUnitSide, DW2_DISPLAY_AT(MdlUnit, side, 0x3b0, 0x3d0));
DW2_DISPLAY_CHECK(MdlUnitState, DW2_DISPLAY_AT(MdlUnit, state, 0x2130, 0x2170));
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
