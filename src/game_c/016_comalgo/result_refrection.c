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
struct Battle469 { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char pad[0x1c],active,alive,pad2[82]; void *dw2_p70;unsigned int*flags;unsigned char pad3[0]; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; unsigned char dw2_pad3_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad3_90[128]; void *dw2_p110[3]; unsigned char dw2_dw2_pad3_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_pad3_90_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad3_1a0[92]; void *dw2_p1fc; unsigned char dw2_pad3_200[28]; void *dw2_p21c; unsigned char dw2_pad3_220[160]; void *dw2_p2c0; void *dw2_p2c4; void *dw2_p2c8; void *dw2_p2cc; void *dw2_p2d0; void *dw2_p2d4; void *dw2_p2d8; unsigned char dw2_pad3_2dc[4]; char dw2_a2e0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad3_2e0[128]; void *dw2_p360[3]; unsigned char dw2_dw2_pad3_2e0_36c[4]; char dw2_a370[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_pad3_2e0_370[128]; char dw2_a3f0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad3_3f0[92]; void *dw2_p44c; unsigned char dw2_pad3_450[28]; void *dw2_p46c; unsigned char dw2_pad3_470[160]; void *dw2_p510; void *dw2_p514; void *dw2_p518; void *dw2_p51c; void *dw2_p520; void *dw2_p524; void *dw2_p528; unsigned char dw2_pad3_52c[4]; char dw2_a530[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad3_530[128]; void *dw2_p5b0[3]; unsigned char dw2_dw2_pad3_530_5bc[4]; char dw2_a5c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_pad3_530_5c0[128]; char dw2_a640[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad3_640[92]; void *dw2_p69c; unsigned char dw2_pad3_6a0[28]; void *dw2_p6bc; unsigned char dw2_pad3_6c0[160]; void *dw2_p760; void *dw2_p764; void *dw2_p768; void *dw2_p76c; void *dw2_p770; void *dw2_p774; void *dw2_p778; unsigned char dw2_pad3_77c[4]; char dw2_a780[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad3_780[128]; void *dw2_p800[3]; unsigned char dw2_dw2_pad3_780_80c[4]; char dw2_a810[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_pad3_780_810[128]; char dw2_a890[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad3_890[92]; void *dw2_p8ec; unsigned char dw2_pad3_8f0[28]; void *dw2_p90c; unsigned char dw2_pad3_910[160]; void *dw2_p9b0; void *dw2_p9b4; void *dw2_p9b8; void *dw2_p9bc; void *dw2_p9c0; void *dw2_p9c4; void *dw2_p9c8; unsigned char dw2_pad3_9cc[4]; char dw2_a9d0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad3_9d0[128]; void *dw2_pa50[3]; unsigned char dw2_dw2_pad3_9d0_a5c[4]; char dw2_aa60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_pad3_9d0_a60[128]; char dw2_aae0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad3_ae0[92]; void *dw2_pb3c; unsigned char dw2_pad3_b40[28]; void *dw2_pb5c; unsigned char dw2_pad3_b60[160]; void *dw2_pc00; void *dw2_pc04; void *dw2_pc08; void *dw2_pc0c; void *dw2_pc10; void *dw2_pc14; void *dw2_pc18; unsigned char dw2_pad3_c1c[4]; char dw2_ac20[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad3_c20[128]; void *dw2_pca0[3]; unsigned char dw2_dw2_pad3_c20_cac[4]; char dw2_acb0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_pad3_c20_cb0[128]; char dw2_ad30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad3_d30[92]; void *dw2_pd8c; unsigned char dw2_pad3_d90[28]; void *dw2_pdac; unsigned char dw2_pad3_db0[160]; void *dw2_pe50; void *dw2_pe54; void *dw2_pe58; void *dw2_pe5c; void *dw2_pe60; void *dw2_pe64; void *dw2_pe68; unsigned char dw2_pad3_e6c[4]; char dw2_ae70[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad3_e70[128]; void *dw2_pef0[3]; unsigned char dw2_dw2_pad3_e70_efc[4]; char dw2_af00[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_pad3_e70_f00[128]; char dw2_af80[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad3_f80[92]; void *dw2_pfdc; unsigned char dw2_pad3_fe0[28]; void *dw2_pffc; unsigned char dw2_pad3_1000[160]; void *dw2_p10a0; void *dw2_p10a4; void *dw2_p10a8; void *dw2_p10ac; void *dw2_p10b0; void *dw2_p10b4; void *dw2_p10b8; unsigned char dw2_pad3_10bc[4]; char dw2_a10c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad3_10c0[128]; void *dw2_p1140[3]; unsigned char dw2_dw2_pad3_10c0_114c[4]; char dw2_a1150[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_pad3_10c0_1150[128]; char dw2_a11d0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad3_11d0[92]; void *dw2_p122c; unsigned char dw2_pad3_1230[28]; void *dw2_p124c; unsigned char dw2_pad3_1250[160]; void *dw2_p12f0; void *dw2_p12f4; void *dw2_p12f8; void *dw2_p12fc; void *dw2_p1300; void *dw2_p1304; void *dw2_p1308; unsigned char dw2_pad3_130c[4]; char dw2_a1310[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad3_1310[128]; void *dw2_p1390[3]; unsigned char dw2_dw2_pad3_1310_139c[4]; char dw2_a13a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_pad3_1310_13a0[128]; char dw2_a1420[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad3_1420[92]; void *dw2_p147c; unsigned char dw2_pad3_1480[28]; void *dw2_p149c; unsigned char dw2_pad3_14a0[60]; void *dw2_p14dc;};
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
