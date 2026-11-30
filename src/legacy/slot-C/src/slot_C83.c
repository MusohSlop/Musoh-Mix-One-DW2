#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "mods.h"   /* the PC build's Modifications (PC only: a legacy unit has no include path) */
#endif
typedef struct Event83 {unsigned char side,group,event;} Event83;
typedef struct EventSet83 {unsigned char pad[0x82],start[2],count[2];Event83 entry[2][20];} EventSet83;
typedef struct Group83 {unsigned char pad[0x33],leader,other,unit,tail[0x1a];} Group83;
extern Group83 group_info[2][255];
extern struct {unsigned char prefix[16],opened[44];EventSet83 *events;unsigned char tail[16];} algo_buff;
extern struct {unsigned char pad[0x3e38],leader,gap[0x5f];int side;} maindata;
extern int gGameMode;
extern void set_situation_minimap(int,int),start_event(int,Group83 *,int);
extern int check_dead_for_leader_down(Group83 *),check_leader_killed_player(Group83 *);
void scenario_meet_dead(void)
{
 int i,state;
 Group83 *group;
 if(gGameMode&0xf2)return;
 state=algo_buff.events->start[maindata.side];
 for(i=0;i<algo_buff.events->count[maindata.side];i++,state++) {
  if(!algo_buff.opened[state]) {
   group=&group_info[algo_buff.events->entry[maindata.side][i].side][algo_buff.events->entry[maindata.side][i].group];
   if(algo_buff.events->entry[maindata.side][i].event==0) {
    if(group->unit<145&&group->leader==maindata.leader) {
     algo_buff.opened[state]=1;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 /* NO MEET/DEFEAT EVENTS (0x268210): the event is marked as shown and not started */
 if(!MOD_ON(NO_MEET_EVENTS))
#endif
     {set_situation_minimap(0,0);
     start_event(algo_buff.events->entry[maindata.side][i].event,group,16);}
    }
   } else if(check_dead_for_leader_down(group)) {
    algo_buff.opened[state]=1;
    if(check_leader_killed_player(group)) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 /* NO MEET/DEFEAT EVENTS (0x268210): the event is marked as shown and not started */
 if(!MOD_ON(NO_MEET_EVENTS))
#endif
     {set_situation_minimap(0,0);
     start_event(algo_buff.events->entry[maindata.side][i].event,group,16);}
    }
   }
  }
 }
}
