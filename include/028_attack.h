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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 /* PC (64-bit): the unit's motion frame (021_frame.h's Frame, its GsCoord's pointers at 0xc0-0xc8 included) */
 char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));float frame,p4,step;unsigned char padc[0x20-12];void *dw2_p20;int *flags;void *p28;Attack*attack;void *dw2_p30[3];short kind;unsigned char pad3e[2];char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char dw2_pad40[0xc0-0x40];void *dw2_pc0[3];unsigned char dw2_padcc[4];char dw2_ad0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char dw2_padd0[0x150-0xd0];AtkVector position;unsigned char pad160[0x1ac-0x160];void *dw2_p1ac;unsigned char dw2_pad1b0[0x1c4-0x1b0];float cooldown;
#else
 float frame,p4,step;unsigned char padc[0x24-12];int *flags;unsigned int p28;Attack*attack;unsigned char pad30[12];short kind;unsigned char pad3e[0x150-0x3e];AtkVector position;unsigned char pad160[0x1c4-0x160];float cooldown;
#endif
} Motion;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct DData { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
 U64 hitmask;Info*info;void*parts;unsigned char pad10[0]; void *dw2_p10[2];Motion*motion;unsigned char pad1c[0]; void *dw2_p1c; unsigned char dw2_pad1c_20[6];signed char active;unsigned char pad27[5];short mode;unsigned char pad2e[2]; char dw2_a30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad2e_30[896]; char dw2_a3b0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad2e_3b0[3760]; void *dw2_p1260[2]; unsigned char dw2_pad2e_1268[8]; char dw2_a1270[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad2e_1270[3760]; void *dw2_p2120[2]; unsigned char dw2_pad2e_2128[8]; char dw2_a2130[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad2e_2130[24]; void *dw2_p2148; unsigned char dw2_pad2e_214c[28]; void *dw2_p2168; unsigned char dw2_pad2e_216c[28]; void *dw2_p2188; unsigned char dw2_pad2e_218c[28]; void *dw2_p21a8; unsigned char dw2_pad2e_21ac[20]; char dw2_a21c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_pad2e_21c0[4]; char dw2_a21c4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_pad2e_21c4[28];
} DData;
#else
typedef struct DData {
 U64 hitmask;Info*info;void*parts;unsigned char pad10[8];Motion*motion;unsigned char pad1c[10];signed char active;unsigned char pad27[5];short mode;unsigned char pad2e[0x21e0-0x2e];
} DData;
#endif
typedef struct Player {unsigned char pad0[0x14];short combo,comboCurrent;} Player;
extern Player gPlayerData;extern DData*gDData;
extern void CheckHitBrokenObject(void),CheckArrowHitUnit(void),CheckInvolve(void),CheckHitFallenObject(void),combo_disp_start(unsigned short);
extern int check_hit(DData*,DData*);
#endif
