#ifndef DW2_022_OBJECT_H
#define DW2_022_OBJECT_H
/* Shared declarations for /home/asuzuki/act3/sc/object.c (TU 022). */
#include "ee_macros.h"

typedef unsigned long long u64;

typedef union {
    ee_u128 all;
    float f[4];
} ObjVec;

typedef struct ObjFlags { int flags; } ObjFlags;
typedef struct ObjAction {
    char pad0[4];
    unsigned short flags;       /* 0x04 */
    char pad6[18];
    unsigned char frame;        /* 0x18 */
} ObjAction;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Actor { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    float frame, end, speed;    /* 0x00 */
    char pad0c[20]; void *dw2_p20;
    ObjFlags *state;            /* 0x24 */
    void *table;                /* 0x28 */
    ObjAction *action;          /* 0x2c */
    char pad30[0]; void *dw2_p30[2];
    struct Actor *mount;        /* 0x38 */
    short motion, pad3e;        /* 0x3c */
    ObjVec rot;                 /* 0x40 */
    ObjVec pos;                 /* 0x50 */
    char pad60[96]; void *dw2_pc0[3]; char dw2_pad60_cc[4]; char dw2_ad0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad60_d0[128];
    ObjVec aim;                 /* 0x150 */
    char pad160[40];
    float ground;               /* 0x188 */
    char pad18c[8];
    int commands;               /* 0x194 */
    u64 keys;                   /* 0x198 */
    char pad1a0[12]; void *dw2_p1ac; char dw2_pad1a0_1b0[28]; void *dw2_p1cc; char dw2_pad1a0_1d0[16];
    ObjVec bow;                 /* 0x1e0 */
} Actor;
#else
typedef struct Actor {
    float frame, end, speed;    /* 0x00 */
    char pad0c[24];
    ObjFlags *state;            /* 0x24 */
    void *table;                /* 0x28 */
    ObjAction *action;          /* 0x2c */
    char pad30[8];
    struct Actor *mount;        /* 0x38 */
    short motion, pad3e;        /* 0x3c */
    ObjVec rot;                 /* 0x40 */
    ObjVec pos;                 /* 0x50 */
    char pad60[240];
    ObjVec aim;                 /* 0x150 */
    char pad160[40];
    float ground;               /* 0x188 */
    char pad18c[8];
    int commands;               /* 0x194 */
    u64 keys;                   /* 0x198 */
    char pad1a0[64];
    ObjVec bow;                 /* 0x1e0 */
} Actor;
#endif

typedef struct ObjUnit { char pad[28]; unsigned char dead; } ObjUnit;
typedef struct Player {
    int pad0, shift;            /* 0x00 */
    char pad8[24];
    ObjUnit *unit;              /* 0x20 */
    Actor *actor;               /* 0x24 */
} Player;

extern int gGameMode;
extern int StartWinOfView(void);
extern int StartLoseOfView(void);
extern int ShiftOfView_Target(ObjVec *, ObjVec *);
extern int ShiftOfView_Target_h(ObjVec *, ObjVec *);
extern void SetViewOfFall_Spot(ObjVec *, ObjVec *);
extern void SetViewOfCharge_Spot(ObjVec *, ObjVec *);
extern void SetViewOfUtiai_Spot(ObjVec *, ObjVec *);
extern void SetViewOfTsubazeri(ObjVec *, ObjVec *);
extern void DeadOfView_Target(ObjVec *);
extern void BowOfView_Target(ObjVec *, ObjVec *);
extern void ChargeOfView_Target(ObjVec *, ObjVec *);
extern void ChaseOfView_Target(ObjVec *, ObjVec *);
extern void ChaseOfView_Target_h(ObjVec *, ObjVec *);


/* Vibration (actuator) state, 3 bytes per pad port. */
typedef struct ActuatorData { unsigned char small, big, pad; } ActuatorData;
extern ActuatorData gActuatorData[2];
extern struct GameStatus { char pad[0x44]; int vibration; } gstatus;
extern int SetActuator(int, int, ActuatorData *);


/* Bow lock-on (BowLockOn / BowAiming). */
typedef struct BowUnitInfo {
    unsigned char pad0[21];
    unsigned char side;         /* 0x15 */
    unsigned char pad16;
    unsigned char kind;         /* 0x17 */
} BowUnitInfo;
struct BowUnit;
typedef struct BowTarget {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC (64-bit): a battle unit, its frame (021_frame.h Frame) at 0x50: the motion state pointer at 0x78, the
       display model at 0x98, the pivot at 0x1d0, active at 0x210 */
    unsigned char pad0[__SIZEOF_POINTER__ == 8 ? 0x78 : 116];
    int *state;                 /* 0x74 */
    unsigned char pad78[__SIZEOF_POINTER__ == 8 ? 0x18 : 12];
    struct BowUnit *unit;       /* 0x84 */
    unsigned char pad88[__SIZEOF_POINTER__ == 8 ? 0x130 : 280];
#else
    unsigned char pad0[116];
    int *state;                 /* 0x74 */
    unsigned char pad78[12];
    struct BowUnit *unit;       /* 0x84 */
    unsigned char pad88[280];
#endif
    float pos[4];               /* 0x1a0 */
    unsigned char pad1b0[48];
    unsigned char alive;        /* 0x1e0 */
} BowTarget;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct BowActor { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char pad0[32]; void *dw2_p20;
    int *state;                 /* 0x24 */
    unsigned char pad28[0]; void *dw2_p28[5]; unsigned char dw2_pad28_3c[4]; char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad28_40[128]; void *dw2_pc0[3]; unsigned char dw2_pad28_cc[4]; char dw2_ad0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad28_d0[128];
    float pos[4];               /* 0x150 */
    unsigned char pad160[76]; void *dw2_p1ac; unsigned char dw2_pad160_1b0[28]; void *dw2_p1cc;
    float aim_x, aim_y;         /* 0x1d0 */
} BowActor;
#else
typedef struct BowActor {
    unsigned char pad0[36];
    int *state;                 /* 0x24 */
    unsigned char pad28[296];
    float pos[4];               /* 0x150 */
    unsigned char pad160[112];
    float aim_x, aim_y;         /* 0x1d0 */
} BowActor;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the display model's canonical layout (its pointers 8 bytes, the weapon sides 16-aligned, the face
   motions' tail 8-aligned: as m64_split.py gives the other views; native-m64-run's brief) */
typedef struct BowUnit { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char pad0[8];
    BowUnitInfo *info;          /* 0x08 */
    unsigned char pad0c[0]; void *dw2_pc[3];
    BowActor *actor;            /* 0x18 */
    unsigned char pad1c[0]; void *dw2_p1c; unsigned char dw2_pad1c_20[6];
    signed char active;         /* 0x26 */
    unsigned char pad27[9]; char dw2_a30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    float screen[3];            /* 0x30: x, y, w */
    unsigned char pad3c[0x3b0 - 0x3c]; char dw2_a3b0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad3c_3b0[3760]; void *dw2_p1260[2]; unsigned char dw2_pad3c_1268[8]; char dw2_a1270[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad3c_1270[3760]; void *dw2_p2120[2]; unsigned char dw2_pad3c_2128[8]; char dw2_a2130[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad3c_2130[24]; void *dw2_p2148; unsigned char dw2_pad3c_214c[28]; void *dw2_p2168; unsigned char dw2_pad3c_216c[28]; void *dw2_p2188; unsigned char dw2_pad3c_218c[28]; void *dw2_p21a8; unsigned char dw2_pad3c_21ac[20]; char dw2_a21c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_pad3c_21c0[4]; char dw2_a21c4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_pad3c_21c4[28];
} BowUnit;
#else
typedef struct BowUnit {
    unsigned char pad0[8];
    BowUnitInfo *info;          /* 0x08 */
    unsigned char pad0c[12];
    BowActor *actor;            /* 0x18 */
    unsigned char pad1c[10];
    signed char active;         /* 0x26 */
    unsigned char pad27[9];
    float screen[3];            /* 0x30: x, y, w */
    unsigned char pad3c[0x21e0 - 0x3c];
} BowUnit;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the player (gPlayerData, 007_gmain.h PlayerData). The lock at 0x1c is a 4-byte slot that action.c clears as
   an int (`aiming`) and init_player as `state`: on x86-64 it keeps the target's heap offset (dw2_fileptr.h
   DW2_HEAP_AT); the player's pointers follow at 0x20-0x38 */
#include "dw2_fileptr.h"
typedef struct BowPlayer {
    unsigned char pad0[28];
#if __SIZEOF_POINTER__ == 8
    unsigned int lock;          /* 0x1c: DW2_HEAP_AT(BowTarget, lock) */
    void *dw2_p20;
    BowActor *actor;            /* 0x24 */
    void *dw2_p28;
    BowUnit *unit;              /* 0x2c */
#else
    BowTarget *lock;            /* 0x1c */
    unsigned char pad20[4];
    BowActor *actor;            /* 0x24 */
    unsigned char pad28[4];
    BowUnit *unit;              /* 0x2c */
#endif
} BowPlayer;
#else
typedef struct BowPlayer {
    unsigned char pad0[28];
    BowTarget *lock;            /* 0x1c */
    unsigned char pad20[4];
    BowActor *actor;            /* 0x24 */
    unsigned char pad28[4];
    BowUnit *unit;              /* 0x2c */
} BowPlayer;
#endif
extern BowUnit *gDData;

#endif
