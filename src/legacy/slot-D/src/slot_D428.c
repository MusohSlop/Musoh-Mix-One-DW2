#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "mods.h"   /* the PC build's Modifications (PC only: a legacy unit has no include path) */
#endif
struct Def424{unsigned short x,y,pad4,pad6,hp;unsigned char leader,kind,pad12[4],rank,pad17,character,pad19[13];};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Unit424{float pos[2],prev[2],target[2];unsigned char pad0[6],from[2],pad1[2],dest[2],pad2[2],units,bit;unsigned short timer;short hp,current,max;unsigned char team,moveMask,wait,killer,pad3,mode,flags,unknown,targetUnit,dead,pad4,kills;unsigned short timer2,totalKills;int score;unsigned char pad5[8];DW2_REL32(struct Def424) definition;};
#else
struct Unit424{float pos[2],prev[2],target[2];unsigned char pad0[6],from[2],pad1[2],dest[2],pad2[2],units,bit;unsigned short timer;short hp,current,max;unsigned char team,moveMask,wait,killer,pad3,mode,flags,unknown,targetUnit,dead,pad4,kills;unsigned short timer2,totalKills;int score;unsigned char pad5[8];struct Def424*definition;};
#endif
struct Cell424{unsigned char departures[2],arrivals[2],pad[4],groups[2],units[2];int mask;};
extern struct Unit424 group_info[2][255];extern struct Cell424 map_info[256];
extern int rand(void);extern void set_and_change_unit_cnt(int,int),calc_army_morale_for_dead_unit(struct Unit424*,int,int),set_situation_kill_fifty(int,int,int,int,struct Unit424*);
static __inline__ int Min425(int a,int b){if(a>b)return b;return a;}
void data_revision_for_dmg(struct Unit424 *p)
{
 int threshold,damage;
 if(p->hp<=0){
  if(p->units){set_and_change_unit_cnt(p->team,p->units);map_info[p->from[0]*16+p->from[1]].units[p->team]-=p->units;p->units=0;}
  p->max=0;p->current=0;p->hp=0;
 }else{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  threshold=DW2_REL(p->definition)->hp*2/3;
#else
  threshold=p->definition->hp*2/3;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  damage=threshold*(p->units-1)+DW2_REL(p->definition)->hp-p->max-(DW2_REL(p->definition)->hp-p->hp);
#else
  damage=threshold*(p->units-1)+p->definition->hp-p->max-(p->definition->hp-p->hp);
#endif
  if(damage>=threshold&&p->units){
   if(rand()%(p->units*2)<=damage/threshold-1){
    struct Unit424 *killer;
    p->units--;calc_army_morale_for_dead_unit(p,1,1);
    if(p->killer<255){
     killer=&group_info[p->team^1][p->killer];
     if(!killer->dead){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
      /* OFFICERS GET MORE K.O.S (0x2202fc, 0x220304): five for one */
      killer->totalKills+=MOD_PICK(OFFICER_KOS,1,5);killer->kills+=MOD_PICK(OFFICER_KOS,1,5);
#else
      killer->totalKills++;killer->kills++;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
      if(DW2_REL(killer->definition)->character){int score=killer->score;if(score>99999)score=99999;killer->score=score;}
#else
      if(killer->definition->character){int score=killer->score;if(score>99999)score=99999;killer->score=score;}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
      if(killer->kills>=50){set_situation_kill_fifty(killer->team,DW2_REL(killer->definition)->leader,DW2_REL(killer->definition)->rank,(short)killer->totalKills,killer);killer->kills-=50;}
#else
      if(killer->kills>=50){set_situation_kill_fifty(killer->team,killer->definition->leader,killer->definition->rank,(short)killer->totalKills,killer);killer->kills-=50;}
#endif
     }
    }
    set_and_change_unit_cnt(p->team,1);map_info[p->from[0]*16+p->from[1]].units[p->team]--;
   }
  }
 }
}
