#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "mods.h"   /* the PC build's Modifications (PC only: a legacy unit has no include path) */
#endif
extern int gGameMode;
extern struct {unsigned char pad[13],ended;unsigned char tail[66];} algo_buff;
struct Main57 {unsigned char pad[0x1e94];int death_time;unsigned char gap0[0x1fa0];unsigned char leader;unsigned char gap1[0x2b];int time;unsigned char gap2[0x29];unsigned char mode;unsigned char gap3[6];int difficulty;unsigned char tail[4];};
extern struct Main57 maindata;
extern unsigned char group_info[2][255][80];
extern int check_dead_for_leader_down(void *);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void set_situation_minimap(int,void*),scenario_game_dead(void),scenario_game_over(void);
#else
extern void set_situation_minimap(int,int),scenario_game_dead(void),scenario_game_over(void);
#endif
extern int set_situation_data_priority(int,int,int,float,float);
void check_game_end(void) {
 if(gGameMode&0xf0)return;
 if(gGameMode&8)return;
 if(algo_buff.ended)return;
 if(check_dead_for_leader_down(group_info[0][maindata.leader])) {
  set_situation_minimap(0,0);maindata.death_time=maindata.time;scenario_game_dead();algo_buff.ended=3;
 } else if(maindata.leader&&check_dead_for_leader_down(group_info[0][0])) {
  set_situation_minimap(0,0);
  set_situation_data_priority(0x108,0,0,0.0f,0.0f);
  set_situation_data_priority(0x10b,0,0,0.0f,0.0f);
  algo_buff.ended=1;
 } else if(check_dead_for_leader_down(group_info[1][0])) {
  int ending;
  set_situation_minimap(0,0);
  set_situation_data_priority(0x107,0,0,0.0f,0.0f);
  ending=2;
  if(maindata.mode==3||maindata.mode==4) {if(!maindata.difficulty)ending=1;}
  set_situation_data_priority(ending+0x109,1,0,0.0f,0.0f);
  algo_buff.ended=2;
 }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 /* INFINITE TIME LIMIT (0x2772a4): no end by the clock */
 else if(MOD_PICK(INF_TIME,maindata.time>359999,0)) {
#else
 else if(maindata.time>359999) {
#endif

  set_situation_minimap(0,0);scenario_game_over();algo_buff.ended=4;
 }
}
