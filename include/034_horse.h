#ifndef DW2_034_HORSE_H
#define DW2_034_HORSE_H
/* horse.c: horse objects (gHorseInfoTop[HORSE_MAX], 0x200 bytes each) and the rider's frame. */
#include "region.h"

#if DW2_REGION >= DW2_REGION_EU
#define HORSE_MAX 64                    /* Europe: 64 again (slti 64 / addiu 63 in RideHorse, SearchHorse) */
#elif DW2_REGION >= DW2_REGION_US
#define HORSE_MAX 48                    /* US: 48 horse slots (slti 48 / addiu 47 in RideHorse, SearchHorse) */
#else
#define HORSE_MAX 64
#endif
/* Per-frame horse move speeds (renew_frame_horse): Europe runs at 50 Hz, so 1.2 times the 60 Hz steps. */
#if DW2_PAL
#define HORSE_RUN_SPEED 24.0f
#define HORSE_WALK_SPEED 9.6f
#else
#define HORSE_RUN_SPEED 20.0f
#define HORSE_WALK_SPEED 8.0f
#endif
typedef float HorseVector[4] __attribute__((aligned(16)));

struct HorseUnit;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): 021_frame.h Frame (the unit's frame): its pointers 0x20-0x38, the vectors from 0x60, the local
   matrices 16-aligned */
typedef struct HorseFrame { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    char pad0[0x20]; void *dw2_p20[6];
    struct HorseInfo *horse;            /* 0x38 */
    char pad3c[4];
    HorseVector rotation;               /* 0x40 */
    HorseVector position;               /* 0x50 */
    char pad60[96]; void *dw2_pc0[3]; char dw2_pad60_cc[4]; char dw2_ad0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad60_d0[128];
    HorseVector previous;               /* 0x150 */
    char pad160[0x30];
    unsigned char locked;               /* 0x190 */
} HorseFrame;
#else
typedef struct HorseFrame {             /* embedded in a unit at +0x50 */
    char pad0[0x38];
    struct HorseInfo *horse;            /* 0x38 */
    char pad3c[4];
    HorseVector rotation;               /* 0x40 */
    HorseVector position;               /* 0x50 */
    char pad60[0xf0];
    HorseVector previous;               /* 0x150 */
    char pad160[0x30];
    unsigned char locked;               /* 0x190 */
} HorseFrame;
#endif

typedef struct HorseUnit {
    char pad0[0x16];
    unsigned char kind;                 /* 0x16 */
    char pad17[0x13];
    unsigned char id;                   /* 0x2a */
    char pad2b[0x25];
    HorseFrame frame;                   /* 0x50 */
} HorseUnit;

typedef struct HorseMotion { unsigned int flags; char pad4[4]; unsigned char next; } HorseMotion;
typedef struct HorseMotionEntry { unsigned int flags; char pad4[4]; unsigned char link, blend; char pada[6]; } HorseMotionEntry;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the horse's display model (025_dispunit Disp): its coordinates at 0x10 (GsCoord, 0xa0 bytes: yaw
   is coord[1] + 8, neck coord[10] + 8), its actor at 0x28, the motion's frame count at 0x3a */
typedef struct HorseLink {
    char pad0[__SIZEOF_POINTER__ == 8 ? 0x10 : 0xc];
    struct HorseLink *model;
    char pad10[__SIZEOF_POINTER__ == 8 ? 0x10 : 8];
    __INTPTR_TYPE__ active;
    char pad1c[__SIZEOF_POINTER__ == 8 ? 10 : 6];
    short frames;
    char pad24[__SIZEOF_POINTER__ == 8 ? 0x6c : 0x74];
    float yaw;
    char pad9c[__SIZEOF_POINTER__ == 8 ? 0x59c : 0x50c];
    float neck;
} HorseLink;
#else
typedef struct HorseLink {              /* the rider-side motion object; model is the same type */
    char pad0[0xc];
    struct HorseLink *model;            /* 0x0c */
    char pad10[8];
    int active;                         /* 0x18 */
    char pad1c[6];
    short frames;                       /* 0x22 */
    char pad24[0x74];
    float yaw;                          /* 0x98 */
    char pad9c[0x50c];
    float neck;                         /* 0x5a8 */
} HorseLink;
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct HorseInfo { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    float frame;                        /* 0x00 */
    float end;                          /* 0x04 */
    float speed;                        /* 0x08 */
    char padc[0x14];
    HorseMotionEntry *table;            /* 0x20 */
    HorseMotion *motion;                /* 0x24 */
    /* PC (64-bit): a horse is a frame (set_motion, run_frame_horse): 021_frame.h Frame's pointers at 0x28/0x2c
       (animations), 0x38 (rider), 0x1ac (ground) and 0x1cc (partner) */
    char pad28[0]; void *dw2_p28[2];
    void *motion_data;                  /* 0x30: the motion data (set_interpolate_motion), a pointer (64-bit) */
    HorseLink *link;                    /* 0x34 */
    char pad38[0]; void *dw2_p38;
    short current;                      /* 0x3c */
    short next;                         /* 0x3e */
    HorseVector rotation;               /* 0x40 */
    HorseVector position;               /* 0x50 */
    char pad60[96]; void *dw2_pc0[3]; char dw2_pad60_cc[4]; char dw2_ad0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad60_d0[128];
    HorseVector previous;               /* 0x150 */
    HorseVector older;                  /* 0x160 */
    char pad170[0x10];
    float height;                       /* 0x180 */
    char pad184[0xc];
    unsigned char displayed;            /* 0x190 */
    char pad191[0x1b]; void *dw2_p1ac; char dw2_pad1b0[0x1c]; void *dw2_p1cc; char dw2_pad1d0[0x20];
    HorseUnit *rider;                   /* 0x1f0 */
    int used;                           /* 0x1f4 */
    char pad1f8[6];
    short number;                       /* 0x1fe */
} HorseInfo;
#else
typedef struct HorseInfo {
    float frame;                        /* 0x00 */
    float end;                          /* 0x04 */
    float speed;                        /* 0x08 */
    char padc[0x14];
    HorseMotionEntry *table;            /* 0x20 */
    HorseMotion *motion;                /* 0x24 */
    char pad28[8];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    void *motion_data;                  /* 0x30: the motion data (set_interpolate_motion), a pointer (64-bit) */
#else
    int motion_data;                    /* 0x30 */
#endif
    HorseLink *link;                    /* 0x34 */
    char pad38[4];
    short current;                      /* 0x3c */
    short next;                         /* 0x3e */
    HorseVector rotation;               /* 0x40 */
    HorseVector position;               /* 0x50 */
    char pad60[0xf0];
    HorseVector previous;               /* 0x150 */
    HorseVector older;                  /* 0x160 */
    char pad170[0x10];
    float height;                       /* 0x180 */
    char pad184[0xc];
    unsigned char displayed;            /* 0x190 */
    char pad191[0x5f];
    HorseUnit *rider;                   /* 0x1f0 */
    int used;                           /* 0x1f4 */
    char pad1f8[6];
    short number;                       /* 0x1fe */
} HorseInfo;
#endif

extern HorseInfo *gHorseInfoTop;
extern int gGameMode;
/* frame.c set_motion; same prototype as include/021_frame.h (frame as void * here). */
extern void set_motion(float blend, int motion, void *frame);
#endif
