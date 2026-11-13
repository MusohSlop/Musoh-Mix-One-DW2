#ifndef DW2_034_HORSE_H
#define DW2_034_HORSE_H
/* horse.c: horse objects (gHorseInfoTop[64], 0x200 bytes each) and the rider's frame. */
typedef float HorseVector[4] __attribute__((aligned(16)));

struct HorseUnit;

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

typedef struct HorseUnit {
    char pad0[0x16];
    unsigned char kind;                 /* 0x16 */
    char pad17[0x13];
    unsigned char id;                   /* 0x2a */
    char pad2b[0x25];
    HorseFrame frame;                   /* 0x50 */
} HorseUnit;

typedef struct HorseMotion { unsigned int flags; } HorseMotion;

typedef struct HorseInfo {
    char pad0[0x24];
    HorseMotion *motion;                /* 0x24 */
    char pad28[0x18];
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

extern HorseInfo *gHorseInfoTop;
extern int gGameMode;
extern void set_motion(int motion, HorseFrame *frame, float start);
#endif
