#ifndef DW2_041_ARROW_H
#define DW2_041_ARROW_H
/* Shared declarations for /home/asuzuki/act3/sc/arrow.c (TU 041). */
#include "ee_macros.h"

#define ARROW_MAX 50
#include "disp_slots.h"   /* the display slots: DISP_UNITS units, then horses (EVERY UNIT DRAWN on the PC) */
#define ARROW_UNIT_MAX DISP_SLOTS
#define ARROW_HIT_UNIT_MAX DISP_UNITS

typedef struct ArrowUnitInfo {
    unsigned char pad0[21];
    unsigned char side;         /* 0x15 */
    unsigned char pad16;
    unsigned char kind;         /* 0x17 */
} ArrowUnitInfo;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct ArrowActor { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char pad0[32]; void *dw2_p20;
    int *state;                 /* 0x24 */
    unsigned char pad28[0]; void *dw2_p28[5]; unsigned char dw2_pad28_3c[4]; char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad28_40[128]; void *dw2_pc0[3]; unsigned char dw2_pad28_cc[4]; char dw2_ad0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad28_d0[128];
    char dw2_a150[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); float pos[4];               /* 0x150 */
} ArrowActor;
#else
typedef struct ArrowActor {
    unsigned char pad0[36];
    int *state;                 /* 0x24 */
    unsigned char pad28[296];
    float pos[4];               /* 0x150 */
} ArrowActor;
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_display_layout.h"
typedef struct ArrowUnit {
    unsigned char pad0[8];
    ArrowUnitInfo *info;
    void *coord, *packet[2];
    ArrowActor *actor;
    void *model;
    unsigned char pad20[6];
    signed char active;
    unsigned char pad27[9];
    Dw2DisplayTail tail;
} ArrowUnit;
DW2_DISPLAY_STRIDE(ArrowUnit, ArrowUnit);
DW2_DISPLAY_CHECK(ArrowUnitActive, DW2_DISPLAY_AT(ArrowUnit, active, 0x26, 0x3e));
#else
typedef struct ArrowUnit {
    unsigned char pad0[8];
    ArrowUnitInfo *info;        /* 0x08 */
    unsigned char pad0c[12];
    ArrowActor *actor;          /* 0x18 */
    unsigned char pad1c[10];
    signed char active;         /* 0x26 */
    unsigned char pad27[0x21e0 - 0x27];
} ArrowUnit;
#endif

typedef struct AttackData { unsigned char bytes[32]; } AttackData;

/* One flying arrow (0x40 bytes). */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): 0x50 bytes, 16-aligned, as SetArrow2's view with its vectors (owner at 0x30, frame 0x38) */
typedef struct __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 4))) Arrow {
#else
typedef struct Arrow {
#endif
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
