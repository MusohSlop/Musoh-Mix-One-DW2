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
    unsigned char pad0[116];
    int *state;                 /* 0x74 */
    unsigned char pad78[12];
    struct BowUnit *unit;       /* 0x84 */
    unsigned char pad88[280];
    float pos[4];               /* 0x1a0 */
    unsigned char pad1b0[48];
    unsigned char alive;        /* 0x1e0 */
} BowTarget;
typedef struct BowActor {
    unsigned char pad0[36];
    int *state;                 /* 0x24 */
    unsigned char pad28[296];
    float pos[4];               /* 0x150 */
    unsigned char pad160[112];
    float aim_x, aim_y;         /* 0x1d0 */
} BowActor;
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
typedef struct BowPlayer {
    unsigned char pad0[28];
    BowTarget *lock;            /* 0x1c */
    unsigned char pad20[4];
    BowActor *actor;            /* 0x24 */
    unsigned char pad28[4];
    BowUnit *unit;              /* 0x2c */
} BowPlayer;
extern BowUnit *gDData;

#endif
