#ifndef DW2_041_ARROW_H
#define DW2_041_ARROW_H
/* Shared declarations for /home/asuzuki/act3/sc/arrow.c (TU 041). */
#include "ee_macros.h"

#define ARROW_MAX 50
#define ARROW_UNIT_MAX 56
#define ARROW_HIT_UNIT_MAX 28

typedef struct ArrowUnitInfo {
    unsigned char pad0[21];
    unsigned char side;         /* 0x15 */
    unsigned char pad16;
    unsigned char kind;         /* 0x17 */
} ArrowUnitInfo;

typedef struct ArrowActor {
    unsigned char pad0[36];
    int *state;                 /* 0x24 */
    unsigned char pad28[296];
    float pos[4];               /* 0x150 */
} ArrowActor;

typedef struct ArrowUnit {
    unsigned char pad0[8];
    ArrowUnitInfo *info;        /* 0x08 */
    unsigned char pad0c[12];
    ArrowActor *actor;          /* 0x18 */
    unsigned char pad1c[10];
    signed char active;         /* 0x26 */
    unsigned char pad27[0x21e0 - 0x27];
} ArrowUnit;

typedef struct AttackData { unsigned char bytes[32]; } AttackData;

/* One flying arrow (0x40 bytes). */
typedef struct Arrow {
    unsigned char pad0[16];
    float pos[4];               /* 0x10 */
    unsigned char pad20[16];
    ArrowUnitInfo *owner;       /* 0x30 */
    int frame;                  /* 0x34 */
    int attack;                 /* 0x38 */
    unsigned short active;      /* 0x3c */
    unsigned short pad3e;
} Arrow;

extern Arrow gArrowBuf[ARROW_MAX];
extern AttackData gAtkDataArrow[];
extern ArrowUnit *gDData;
extern int rand(void);
extern void set_damage2(ArrowUnitInfo *source, ArrowUnitInfo *target, AttackData *attack);
extern void msSeOn3D(int, int, int, float *);

#endif
