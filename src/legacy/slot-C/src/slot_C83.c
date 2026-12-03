#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "mods.h"   /* the PC build's Modifications (PC only: a legacy unit has no include path) */
#endif
typedef struct Event83 {unsigned char side,group,event;} Event83;
typedef struct EventSet83 {unsigned char pad[0x82],start[2],count[2];Event83 entry[2][20];} EventSet83;
typedef struct Group83 {unsigned char pad[0x33],leader,other,unit,tail[0x1a];} Group83;
extern Group83 group_info[2][255];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern struct {unsigned char prefix[16],opened[44];DW2_REL32(EventSet83) events;unsigned char tail[16];} algo_buff;
#else
extern struct {unsigned char prefix[16],opened[44];EventSet83 *events;unsigned char tail[16];} algo_buff;
#endif
extern struct {unsigned char pad[0x3e38],leader,gap[0x5f];int side;} maindata;
extern int gGameMode;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void set_situation_minimap(int,void*),start_event(int,Group83 *,int);
#else
extern void set_situation_minimap(int,int),start_event(int,Group83 *,int);
#endif
extern int check_dead_for_leader_down(Group83 *),check_leader_killed_player(Group83 *);
void scenario_meet_dead(void)
{
 int i,state;
 Group83 *group;
 if(gGameMode&0xf2)return;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 state=DW2_REL(algo_buff.events)->start[maindata.side];
#else
 state=algo_buff.events->start[maindata.side];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 for(i=0;i<DW2_REL(algo_buff.events)->count[maindata.side];i++,state++) {
#else
 for(i=0;i<algo_buff.events->count[maindata.side];i++,state++) {
#endif
  if(!algo_buff.opened[state]) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
   group=&group_info[DW2_REL(algo_buff.events)->entry[maindata.side][i].side][DW2_REL(algo_buff.events)->entry[maindata.side][i].group];
#else
   group=&group_info[algo_buff.events->entry[maindata.side][i].side][algo_buff.events->entry[maindata.side][i].group];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
   if(DW2_REL(algo_buff.events)->entry[maindata.side][i].event==0) {
#else
   if(algo_buff.events->entry[maindata.side][i].event==0) {
#endif
    if(group->unit<145&&group->leader==maindata.leader) {
     algo_buff.opened[state]=1;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 /* NO MEET/DEFEAT EVENTS (0x268210): the event is marked as shown and not started */
 if(!MOD_ON(NO_MEET_EVENTS))
#endif
     {set_situation_minimap(0,0);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
     start_event(DW2_REL(algo_buff.events)->entry[maindata.side][i].event,group,16);}
#else
     start_event(algo_buff.events->entry[maindata.side][i].event,group,16);}
#endif
    }
   } else if(check_dead_for_leader_down(group)) {
    algo_buff.opened[state]=1;
    if(check_leader_killed_player(group)) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 /* NO MEET/DEFEAT EVENTS (0x268210): the event is marked as shown and not started */
 if(!MOD_ON(NO_MEET_EVENTS))
#endif
     {set_situation_minimap(0,0);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
     start_event(DW2_REL(algo_buff.events)->entry[maindata.side][i].event,group,16);}
#else
     start_event(algo_buff.events->entry[maindata.side][i].event,group,16);}
#endif
    }
   }
  }
 }
}
