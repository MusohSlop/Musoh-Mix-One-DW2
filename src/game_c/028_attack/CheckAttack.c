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
 float frame,p4,step;unsigned char padc[0x24-12];int *flags;unsigned int p28;Attack*attack;unsigned char pad30[12];short kind;unsigned char pad3e[0x150-0x3e];AtkVector position;unsigned char pad160[0x1c4-0x160];float cooldown;
} Motion;
typedef struct DData {
 /* FAKEMATCH: the union gives hitmask accesses alias set 0. The original reloads motion->attack after
    'hitmask = 0' (the store aliases it) while strict aliasing keeps the gDData load apart from the
    comboCurrent store (prologue save order); a plain U64 field gives only one of the two. */
 union {U64 mask;} hitmask;Info*info;void*parts;unsigned char pad10[8];Motion*motion;unsigned char pad1c[10];signed char active;unsigned char pad27[5];short mode;unsigned char pad2e[0x21e0-0x2e];
} DData;
typedef struct Player {unsigned char pad0[0x14];short combo,comboCurrent;} Player;
extern Player gPlayerData;extern DData*gDData;
extern void CheckHitBrokenObject(void),CheckArrowHitUnit(void),CheckInvolve(void),CheckHitFallenObject(void),combo_disp_start(unsigned short);
extern int check_hit(DData*,DData*);

void CheckAttack(void){
 AtkVector difference;DData*unit=gDData;int i;
 gPlayerData.comboCurrent=0;
 for(i=0;i<27;i++,unit++){
  Motion*motion;Motion*initial;int kind;
  if(!unit->active)continue;
  initial=unit->motion;
  kind=initial->kind;
  motion=initial;
  if(kind<128){unit->hitmask.mask=0;motion->cooldown=250.0f;continue;}
  if(motion->frame<=motion->step || motion->frame<motion->attack->start || motion->attack->end<motion->frame)unit->hitmask.mask=0;
  if(motion->attack->start<=motion->frame && motion->frame<=motion->attack->end){
   DData*target;int j;int hit,stop;
   if(!unit->info->side)CheckHitBrokenObject();
   target=gDData;motion=unit->motion;
   for(j=0,hit=1,stop=2;j<28;j++,target++){
    Motion*other;int result;
    if(i==j)continue;
    if(!target->active)continue;
    if(unit->hitmask.mask&(hit<<j))continue;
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
    if(result==hit){unit->hitmask.mask|=result<<j;motion=unit->motion;}
    else {motion=unit->motion;if(result==stop)break;}
   }
  }
  if(motion->attack->end<=motion->frame)unit->hitmask.mask=0;
 }
 CheckArrowHitUnit();
 {unsigned short combo=gPlayerData.comboCurrent;if(gPlayerData.comboCurrent){gPlayerData.combo=combo;combo_disp_start(combo);}}
 CheckInvolve();CheckHitFallenObject();
}
