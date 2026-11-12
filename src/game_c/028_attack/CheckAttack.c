#include "ee_macros.h"
#include "028_attack.h"

void CheckAttack(void){
 AtkVector difference;DData*unit=gDData;int i;
 gPlayerData.comboCurrent=0;
 for(i=0;i<27;i++,unit++){
  Motion*motion;
  if(!unit->active)continue;
  motion=unit->motion;
  if(motion->kind<128){unit->hitmask=0;motion->cooldown=250.0f;continue;}
  if(motion->frame<=motion->step || motion->frame<motion->attack->start || motion->attack->end<motion->frame)unit->hitmask=0;
  if(motion->attack->start<=motion->frame && motion->frame<=motion->attack->end){
   DData*target;int j;
   if(!unit->info->side)CheckHitBrokenObject();
   target=gDData;motion=unit->motion;
   for(j=0;j<28;j++,target++){
    Motion*other;int result;
    if(i==j)continue;
    if(!target->active)continue;
    if(unit->hitmask&(1<<j))continue;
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
    if(result==1)unit->hitmask|=result<<j;
    else if(result==2){motion=unit->motion;break;}
    motion=unit->motion;
   }
  }
  if(motion->attack->end<=motion->frame)unit->hitmask=0;
 }
 CheckArrowHitUnit();
 if(gPlayerData.comboCurrent){gPlayerData.combo=gPlayerData.comboCurrent;combo_disp_start((unsigned short)gPlayerData.comboCurrent);}
 CheckInvolve();CheckHitFallenObject();
}
