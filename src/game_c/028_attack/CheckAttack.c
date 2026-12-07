#include "ee_macros.h"
/* attack.c: hit detection between units and attack shapes. */
typedef struct AtkPoint {
    float x, y;
} AtkPoint;

/* CheckAttack types, from include/028_attack.h, with the hitmask union below. */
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
 /* FAKEMATCH: the union gives hitmask accesses alias set 0. The original reloads motion->attack after
    'hitmask = 0' (the store aliases it) while strict aliasing keeps the gDData load apart from the
    comboCurrent store (prologue save order); a plain U64 field gives only one of the two. */
 union {U64 mask;} hitmask;Info*info;void*parts;unsigned char pad10[0]; void *dw2_p10[2];Motion*motion;unsigned char pad1c[0]; void *dw2_p1c; unsigned char dw2_pad1c_20[6];signed char active;unsigned char pad27[5];short mode;unsigned char pad2e[2]; char dw2_a30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad2e_30[896]; char dw2_a3b0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad2e_3b0[3760]; void *dw2_p1260[2]; unsigned char dw2_pad2e_1268[8]; char dw2_a1270[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad2e_1270[3760]; void *dw2_p2120[2]; unsigned char dw2_pad2e_2128[8]; char dw2_a2130[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad2e_2130[24]; void *dw2_p2148; unsigned char dw2_pad2e_214c[28]; void *dw2_p2168; unsigned char dw2_pad2e_216c[28]; void *dw2_p2188; unsigned char dw2_pad2e_218c[28]; void *dw2_p21a8; unsigned char dw2_pad2e_21ac[20]; char dw2_a21c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_pad2e_21c0[4]; char dw2_a21c4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_pad2e_21c4[28];
} DData;
#else
typedef struct DData {
 /* FAKEMATCH: the union gives hitmask accesses alias set 0. The original reloads motion->attack after
    'hitmask = 0' (the store aliases it) while strict aliasing keeps the gDData load apart from the
    comboCurrent store (prologue save order); a plain U64 field gives only one of the two. */
 union {U64 mask;} hitmask;Info*info;void*parts;unsigned char pad10[8];Motion*motion;unsigned char pad1c[10];signed char active;unsigned char pad27[5];short mode;unsigned char pad2e[0x21e0-0x2e];
} DData;
#endif
#include "disp_slots.h"   /* DISP_UNITS slots for units (EVERY UNIT DRAWN on the PC) */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: an attacker's hits on the targets from slot 64 on are the pool's (disp_slots.h dw2_hit_more, only for a
   battle with more than 64 slots); the slot's own mask holds the first 64, as on the PS2 */
#define HIT_MORE(i, j) dw2_hit_more[(i) * DW2_HIT_MORE_WORDS + (((j) - 64) >> 6)]
static __inline__ void hit_forget_more(int i){unsigned int k;for(k=0;k<DW2_HIT_MORE_WORDS;k++)dw2_hit_more[i*DW2_HIT_MORE_WORDS+k]=0;}
#define HIT_SEEN(i, j) ((j) < 64 ? (unit->hitmask.mask&((U64)1<<(j)))!=0 : (int)(HIT_MORE(i, j)>>((j)&63)&1))
#define HIT_MARK(i, j) do{if((j)<64)unit->hitmask.mask|=(U64)result<<(j);else HIT_MORE(i, j)|=(U64)1<<((j)&63);}while(0)
#define HIT_FORGET(i) do{unit->hitmask.mask=0;if(DISP_UNITS>64)hit_forget_more(i);}while(0)
#else
#define HIT_SEEN(i, j) (unit->hitmask.mask&(hit<<j))
#define HIT_MARK(i, j) unit->hitmask.mask|=result<<j
#define HIT_FORGET(i) unit->hitmask.mask=0
#endif
typedef struct Player {unsigned char pad0[0x14];short combo,comboCurrent;} Player;
extern Player gPlayerData;extern DData*gDData;
extern void CheckHitBrokenObject(void),CheckArrowHitUnit(void),CheckInvolve(void),CheckHitFallenObject(void),combo_disp_start(unsigned short);
extern int check_hit(DData*,DData*);

void CheckAttack(void){
 AtkVector difference;DData*unit=gDData;int i;
 gPlayerData.comboCurrent=0;
 for(i=0;i<DISP_UNITS-1;i++,unit++){
  Motion*motion;Motion*initial;int kind;
  if(!unit->active)continue;
  initial=unit->motion;
  kind=initial->kind;
  motion=initial;
  if(kind<128){HIT_FORGET(i);motion->cooldown=250.0f;continue;}
  if(motion->frame<=motion->step || motion->frame<motion->attack->start || motion->attack->end<motion->frame)HIT_FORGET(i);
  if(motion->attack->start<=motion->frame && motion->frame<=motion->attack->end){
   DData*target;int j;int hit,stop;
   if(!unit->info->side)CheckHitBrokenObject();
   target=gDData;motion=unit->motion;
   for(j=0,hit=1,stop=2;j<DISP_UNITS;j++,target++){
    Motion*other;int result;
    if(i==j)continue;
    if(!target->active)continue;
    if(HIT_SEEN(i, j))continue;
    if(unit->info->team==target->info->team)continue;
    if(unit->mode<2)continue;
    other=target->motion;
    sdk_sub_vector(&difference,&motion->position,&other->position);
    {float x=sdk_abs(difference.v[0]);float y=sdk_abs(difference.v[1]);float z=sdk_abs(difference.v[2]);if(x+y+z>900.0f)continue;}
    if(*other->flags&0x2000){
     if(other->kind<128)continue;
     if(other->attack->flags&0x10)continue;
     if(!(other->attack->flags&8))continue;
     if(motion->kind!=136 && !(motion->attack->flags&8))continue;
    }
    result=check_hit(unit,target);
    if(result==hit){HIT_MARK(i, j);motion=unit->motion;}
    else {motion=unit->motion;if(result==stop)break;}
   }
  }
  if(motion->attack->end<=motion->frame)HIT_FORGET(i);
 }
 CheckArrowHitUnit();
 {unsigned short combo=gPlayerData.comboCurrent;if(gPlayerData.comboCurrent){gPlayerData.combo=combo;combo_disp_start(combo);}}
 CheckInvolve();CheckHitFallenObject();
}
