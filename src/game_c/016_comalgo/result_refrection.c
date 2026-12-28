#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
#include "field_slots.h"   /* EVERY UNIT DRAWN: a slot of up to 16 bits (DW2_SLOT: the byte on the PS2) */
struct Def469 {unsigned char p0[6],linked,p7;unsigned short hp;unsigned char leader,p11[4],parent,rank,p17,character,behavior,p20[6];unsigned short value;unsigned char p28[4];};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Unit469 {float pos[2],prev[2],target[2];unsigned char pad0[6],from[2],pad1[2],dest[2],pad2[2],units,bit;unsigned short timer;short hp,current,max;unsigned char team,moveMask,wait,killer,pad3,mode,flags,unknown,targetUnit,dead,pad4,kills;unsigned short timer2,totalKills;int score;unsigned char pad5[8];DW2_REL32(struct Def469) definition;};
#else
struct Unit469 {float pos[2],prev[2],target[2];unsigned char pad0[6],from[2],pad1[2],dest[2],pad2[2],units,bit;unsigned short timer;short hp,current,max;unsigned char team,moveMask,wait,killer,pad3,mode,flags,unknown,targetUnit,dead,pad4,kills;unsigned short timer2,totalKills;int score;unsigned char pad5[8];struct Def469*definition;};
#endif
struct Cell469 {unsigned char departures[2],arrivals[2],pad[4],groups[2],units[2];int mask;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_field_layout.h"
typedef struct Battle469 {
    unsigned char prefix[0x1c];
    unsigned char active, alive;
    unsigned char pad1e[0x70 - 0x1e];
    void *motions;
    unsigned int *flags;            /* leader's motion entry */
    void *animations, *animation, *motion_set, *ride, *rider;
    short motion, next_motion;
    Dw2FieldTransform transform;
    float position[4];
    Dw2FieldMemberTail tail;
    Dw2FieldGroupRest rest;
} Battle469;
DW2_FIELD_GROUP_VIEW(Battle469);
DW2_FIELD_CHECK(BattleFlags, DW2_FIELD_OFFSET(Battle469, flags, 0x74, 0x78));
#else
struct Battle469 {unsigned char pad[0x1c],active,alive,pad2[0x56];unsigned int*flags;unsigned char pad3[0x1468];};
#endif
struct GroupTable {struct Unit469 side[2][255];};extern struct GroupTable group_info;extern struct Cell469 map_info[256];extern struct Battle469*unit_group;extern unsigned int gGameMode;
extern void result_refrection_unit(struct Unit469*),data_revision_for_dmg(struct Unit469*),set_and_change_unit_cnt(int,int),calc_army_morale_for_dead_unit(struct Unit469*,int,int),set_situation_kill_fifty(int,int,int,int,struct Unit469*);
extern void dead_check(struct Unit469*,int);
static __inline__ int IsLost469(struct Unit469*p){int lost=0;if(p->mode<145){struct Battle469*b=&unit_group[DW2_SLOT(p->mode)];if(b->active&&((*b->flags&0x40)||!b->alive))lost=1;}else lost=p->dead!=0;return lost;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static __inline__ int Protected469(struct Unit469*p){return (DW2_REL(p->definition)->rank==1&&p->team==1)||p->units>=2;}
#else
static __inline__ int Protected469(struct Unit469*p){return (p->definition->rank==1&&p->team==1)||p->units>=2;}
#endif
static __inline__ int Min470(int a,int b){if(a>b)return b;return a;}
static __inline__ void HandleParentLoss(struct Unit469*p){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 if(p->moveMask!=4&&DW2_REL(p->definition)->linked&&((unsigned)(DW2_REL(p->definition)->rank-3)<2||(DW2_REL(p->definition)->character==4&&p->mode==145))){
#else
 if(p->moveMask!=4&&p->definition->linked&&((unsigned)(p->definition->rank-3)<2||(p->definition->character==4&&p->mode==145))){
#endif
  struct Unit469*leader;int lost=0;
  /* FAKEMATCH: the leader pointer first holds the byte offset, then gets &group_info added in place (one reused local keeps the sum in leader's register). */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  leader = (struct Unit469*)(p->team*sizeof(group_info.side[0]) + DW2_REL(p->definition)->parent*sizeof(struct Unit469)); leader = (struct Unit469*)((char*)leader + (__UINTPTR_TYPE__)&group_info);
#else
  leader = (struct Unit469*)(p->team*sizeof(group_info.side[0]) + p->definition->parent*sizeof(struct Unit469)); leader = (struct Unit469*)((char*)leader + (unsigned int)&group_info);
#endif
  if(leader->mode<145){struct Battle469*b=&unit_group[DW2_SLOT(leader->mode)];if(b->active&&((*b->flags&0x40)||!b->alive))lost=1;}else lost=leader->dead!=0;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  if(lost){unsigned char behavior=DW2_REL(leader->definition)->behavior;if((unsigned)(behavior-1)<2||behavior==4)lost=0;if(lost)p->moveMask=4;}
#else
  if(lost){unsigned char behavior=leader->definition->behavior;if((unsigned)(behavior-1)<2||behavior==4)lost=0;if(lost)p->moveMask=4;}
#endif
 }
}
void result_refrection(struct Unit469*p)
{
 if(p->dead)return;
 if(!MOD_ON(OFFICERS_STAY))HandleParentLoss(p);   /* (0x220b34: the leader's loss is not looked at) */
 if(p->mode<145){result_refrection_unit(p);return;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 if(((DW2_REL(p->definition)->rank==1&&p->team==1)||p->units>=2)&&p->max<=0)p->max=1;
#else
 if(((p->definition->rank==1&&p->team==1)||p->units>=2)&&p->max<=0)p->max=1;
#endif
 if(!(gGameMode&0x3e0)&&p->moveMask==4){p->hp=0;p->killer=255;p->max=0;}
 if(p->max>0){
  if(p->max<p->current){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
   if(((DW2_REL(p->definition)->rank==1&&p->team==1)||p->units>=2)){if(p->max<p->hp)p->max=p->hp;}
#else
   if(((p->definition->rank==1&&p->team==1)||p->units>=2)){if(p->max<p->hp)p->max=p->hp;}
#endif
   else p->hp-=p->hp*(p->current-p->max)/p->current;
   data_revision_for_dmg(p);
  }
 }else{
  if(p->units){
   struct Unit469*killer;
   set_and_change_unit_cnt(p->team,p->units);map_info[p->from[0]*16+p->from[1]].units[p->team]-=p->units;p->units=0;calc_army_morale_for_dead_unit(p,0,1);
   if(p->killer<255){
    killer=&group_info.side[p->team^1][p->killer];
    if(!killer->dead){
     killer->totalKills++;killer->kills++;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
     if(DW2_REL(killer->definition)->character){int score=killer->score+DW2_REL(p->definition)->value;killer->score=Min470(score,99999);}
#else
     if(killer->definition->character){int score=killer->score+p->definition->value;killer->score=Min470(score,99999);}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
     if(killer->kills>=50){set_situation_kill_fifty(killer->team,DW2_REL(killer->definition)->leader,DW2_REL(killer->definition)->rank,(short)killer->totalKills,killer);killer->kills-=50;}
#else
     if(killer->kills>=50){set_situation_kill_fifty(killer->team,killer->definition->leader,killer->definition->rank,(short)killer->totalKills,killer);killer->kills-=50;}
#endif
    }
   }
  }
  p->hp=0;p->max=0;
 }
 p->current=p->max;dead_check(p,0);
}
