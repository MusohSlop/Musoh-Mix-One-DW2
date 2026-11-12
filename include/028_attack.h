#ifndef DW2_028_ATTACK_H
#define DW2_028_ATTACK_H
/* attack.c: hit detection between units and attack shapes. */
typedef struct AtkPoint {
    float x, y;
} AtkPoint;

/* CheckAttack (layouts from the SDK-assisted draft; to be refined) */
typedef unsigned long long U64;
typedef struct __attribute__((aligned(16))) AtkVector {float v[4];} AtkVector;
typedef struct Attack {unsigned int p0;unsigned short flags;unsigned char pad6[4],start,end;} Attack;
typedef struct Info {unsigned char pad0[0x15],team,pad16,side;} Info;
typedef struct Motion {
 float frame,p4,step;unsigned char padc[0x24-12];int *flags;unsigned int p28;Attack*attack;unsigned char pad30[12];short kind;unsigned char pad3e[0x150-0x3e];AtkVector position;unsigned char pad160[0x1c4-0x160];float cooldown;
} Motion;
typedef struct DData {
 U64 hitmask;Info*info;void*parts;unsigned char pad10[8];Motion*motion;unsigned char pad1c[10];signed char active;unsigned char pad27[5];short mode;unsigned char pad2e[0x21e0-0x2e];
} DData;
typedef struct Player {unsigned char pad0[0x14];short combo,comboCurrent;} Player;
extern Player gPlayerData;extern DData*gDData;
extern void CheckHitBrokenObject(void),CheckArrowHitUnit(void),CheckInvolve(void),CheckHitFallenObject(void),combo_disp_start(unsigned short);
extern int check_hit(DData*,DData*);
#endif
