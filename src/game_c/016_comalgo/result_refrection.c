#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
struct Def469 {unsigned char p0[6],linked,p7;unsigned short hp;unsigned char leader,p11[4],parent,rank,p17,character,behavior,p20[6];unsigned short value;unsigned char p28[4];};
struct Unit469 {float pos[2],prev[2],target[2];unsigned char pad0[6],from[2],pad1[2],dest[2],pad2[2],units,bit;unsigned short timer;short hp,current,max;unsigned char team,moveMask,wait,killer,pad3,mode,flags,unknown,targetUnit,dead,pad4,kills;unsigned short timer2,totalKills;int score;unsigned char pad5[8];struct Def469*definition;};
struct Cell469 {unsigned char departures[2],arrivals[2],pad[4],groups[2],units[2];int mask;};
struct Battle469 {unsigned char pad[0x1c],active,alive,pad2[0x56];unsigned int*flags;unsigned char pad3[0x1468];};
struct GroupTable {struct Unit469 side[2][255];};extern struct GroupTable group_info;extern struct Cell469 map_info[256];extern struct Battle469*unit_group;extern unsigned int gGameMode;
extern void result_refrection_unit(struct Unit469*),data_revision_for_dmg(struct Unit469*),set_and_change_unit_cnt(int,int),calc_army_morale_for_dead_unit(struct Unit469*,int,int),set_situation_kill_fifty(int,int,int,int,struct Unit469*);
extern void dead_check(struct Unit469*,int);
static __inline__ int IsLost469(struct Unit469*p){int lost=0;if(p->mode<145){struct Battle469*b=&unit_group[p->mode];if(b->active&&((*b->flags&0x40)||!b->alive))lost=1;}else lost=p->dead!=0;return lost;}
static __inline__ int Protected469(struct Unit469*p){return (p->definition->rank==1&&p->team==1)||p->units>=2;}
static __inline__ int Min470(int a,int b){if(a>b)return b;return a;}
static __inline__ void HandleParentLoss(struct Unit469*p){
 if(p->moveMask!=4&&p->definition->linked&&((unsigned)(p->definition->rank-3)<2||(p->definition->character==4&&p->mode==145))){
  struct Unit469*leader;int lost=0;
  /* FAKEMATCH: the leader pointer first holds the byte offset, then gets &group_info added in place (one reused local keeps the sum in leader's register). */
  leader = (struct Unit469*)(p->team*sizeof(group_info.side[0]) + p->definition->parent*sizeof(struct Unit469)); leader = (struct Unit469*)((char*)leader + (unsigned int)&group_info);
  if(leader->mode<145){struct Battle469*b=&unit_group[leader->mode];if(b->active&&((*b->flags&0x40)||!b->alive))lost=1;}else lost=leader->dead!=0;
  if(lost){unsigned char behavior=leader->definition->behavior;if((unsigned)(behavior-1)<2||behavior==4)lost=0;if(lost)p->moveMask=4;}
 }
}
void result_refrection(struct Unit469*p)
{
 if(p->dead)return;
 if(!MOD_ON(OFFICERS_STAY))HandleParentLoss(p);   /* (0x220b34: the leader's loss is not looked at) */
 if(p->mode<145){result_refrection_unit(p);return;}
 if(((p->definition->rank==1&&p->team==1)||p->units>=2)&&p->max<=0)p->max=1;
 if(!(gGameMode&0x3e0)&&p->moveMask==4){p->hp=0;p->killer=255;p->max=0;}
 if(p->max>0){
  if(p->max<p->current){
   if(((p->definition->rank==1&&p->team==1)||p->units>=2)){if(p->max<p->hp)p->max=p->hp;}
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
     if(killer->definition->character){int score=killer->score+p->definition->value;killer->score=Min470(score,99999);}
     if(killer->kills>=50){set_situation_kill_fifty(killer->team,killer->definition->leader,killer->definition->rank,(short)killer->totalKills,killer);killer->kills-=50;}
    }
   }
  }
  p->hp=0;p->max=0;
 }
 p->current=p->max;dead_check(p,0);
}
