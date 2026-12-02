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

typedef struct MdlMotion {
    unsigned char prefix[36];
    int *state;                     /* 0x24 */
    unsigned char gap28[20];
    short motion;                   /* 0x3c */
} MdlMotion;

typedef struct MdlFrames {
    unsigned char prefix[4736];
    MdlMatrix *matrix[2];           /* 0x1280, per draw buffer */
} MdlFrames;

/* Per-hand data: weapon locus (sword trail) and the weapon model drawn with it. */
typedef struct MdlSide {
    unsigned char locus[3764];
    void *model;                    /* +0xeb4 */
    int pad;
    int event;                      /* +0xebc */
} MdlSide; /* 0xec0 */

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

typedef struct MdlPlayer {
    unsigned char prefix[36];
    int *state;                     /* 0x24 */
    unsigned char gap28[296];
    unsigned char aim[1];           /* 0x150 */
} MdlPlayer;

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
