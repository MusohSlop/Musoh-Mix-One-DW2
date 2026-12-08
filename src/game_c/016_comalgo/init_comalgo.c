#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#include "field_slots.h"   /* EVERY UNIT DRAWN: every group on the field */
#endif
#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
#include "region.h"
#if DW2_PAL
#define FR(n) ((n)*5/6)
#else
#define FR(n) (n)
#endif
#include "016_comalgo.h"
typedef unsigned char u8;typedef unsigned short u16;
enum { GROUPS_PER_SIDE = 255, ARMIES_PER_SIDE = 12, PLAYER_ARMY = 11,
       ARMY_ROSTER_SIZE = 200, ARMY_TIME_PENDING = FR(360000),
       PLAYER_DEPLOYMENT_SLOT = 144, NO_DEPLOYMENT_SLOT = 145,
       NO_GROUP_INDEX = 255 };
typedef struct Def {
    u16 x, z;
    u8 direction, dest, pad6[2];
    u16 hp;
    u8 character, state, pad12[2];
    u8 unit_count, leader, category, pad17, type, appearance, pad20, target, pad22[10];
} Def;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Group {float x,z,oldx,oldz,targetx,targetz,angle;u8 direction,pad29,from[2],near[2],dest[2],oldDest[2],unit_count,pad39;short timer,hp,current,max;u8 side,move,wait,killer,index,slot,flags,field,target,inactive,army,kills;short timer2,totalKills;int score;short a44,a46,a48;u8 a4a,level;DW2_REL32(Def) def;}Group;
#else
typedef struct Group {float x,z,oldx,oldz,targetx,targetz,angle;u8 direction,pad29,from[2],near[2],dest[2],oldDest[2],unit_count,pad39;short timer,hp,current,max;u8 side,move,wait,killer,index,slot,flags,field,target,inactive,army,kills;short timer2,totalKills;int score;short a44,a46,a48;u8 a4a,level;Def*def;}Group;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Unit { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));u8 pad[112]; void *dw2_p70; void *dw2_p74; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; u8 dw2_pad_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_90[128]; void *dw2_p110[3]; u8 dw2_dw2_pad_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_pad_90_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_1a0[92]; void *dw2_p1fc; u8 dw2_pad_200[28]; void *dw2_p21c; u8 dw2_pad_220[160]; void *dw2_p2c0; void *dw2_p2c4; void *dw2_p2c8; void *dw2_p2cc; void *dw2_p2d0; void *dw2_p2d4; void *dw2_p2d8; u8 dw2_pad_2dc[4]; char dw2_a2e0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_2e0[128]; void *dw2_p360[3]; u8 dw2_dw2_pad_2e0_36c[4]; char dw2_a370[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_pad_2e0_370[128]; char dw2_a3f0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_3f0[92]; void *dw2_p44c; u8 dw2_pad_450[28]; void *dw2_p46c; u8 dw2_pad_470[160]; void *dw2_p510; void *dw2_p514; void *dw2_p518; void *dw2_p51c; void *dw2_p520; void *dw2_p524; void *dw2_p528; u8 dw2_pad_52c[4]; char dw2_a530[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_530[128]; void *dw2_p5b0[3]; u8 dw2_dw2_pad_530_5bc[4]; char dw2_a5c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_pad_530_5c0[128]; char dw2_a640[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_640[92]; void *dw2_p69c; u8 dw2_pad_6a0[28]; void *dw2_p6bc; u8 dw2_pad_6c0[160]; void *dw2_p760; void *dw2_p764; void *dw2_p768; void *dw2_p76c; void *dw2_p770; void *dw2_p774; void *dw2_p778; u8 dw2_pad_77c[4]; char dw2_a780[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_780[128]; void *dw2_p800[3]; u8 dw2_dw2_pad_780_80c[4]; char dw2_a810[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_pad_780_810[128]; char dw2_a890[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_890[92]; void *dw2_p8ec; u8 dw2_pad_8f0[28]; void *dw2_p90c; u8 dw2_pad_910[160]; void *dw2_p9b0; void *dw2_p9b4; void *dw2_p9b8; void *dw2_p9bc; void *dw2_p9c0; void *dw2_p9c4; void *dw2_p9c8; u8 dw2_pad_9cc[4]; char dw2_a9d0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_9d0[128]; void *dw2_pa50[3]; u8 dw2_dw2_pad_9d0_a5c[4]; char dw2_aa60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_pad_9d0_a60[128]; char dw2_aae0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_ae0[92]; void *dw2_pb3c; u8 dw2_pad_b40[28]; void *dw2_pb5c; u8 dw2_pad_b60[160]; void *dw2_pc00; void *dw2_pc04; void *dw2_pc08; void *dw2_pc0c; void *dw2_pc10; void *dw2_pc14; void *dw2_pc18; u8 dw2_pad_c1c[4]; char dw2_ac20[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_c20[128]; void *dw2_pca0[3]; u8 dw2_dw2_pad_c20_cac[4]; char dw2_acb0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_pad_c20_cb0[128]; char dw2_ad30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_d30[92]; void *dw2_pd8c; u8 dw2_pad_d90[28]; void *dw2_pdac; u8 dw2_pad_db0[160]; void *dw2_pe50; void *dw2_pe54; void *dw2_pe58; void *dw2_pe5c; void *dw2_pe60; void *dw2_pe64; void *dw2_pe68; u8 dw2_pad_e6c[4]; char dw2_ae70[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_e70[128]; void *dw2_pef0[3]; u8 dw2_dw2_pad_e70_efc[4]; char dw2_af00[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_pad_e70_f00[128]; char dw2_af80[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_f80[92]; void *dw2_pfdc; u8 dw2_pad_fe0[28]; void *dw2_pffc; u8 dw2_pad_1000[160]; void *dw2_p10a0; void *dw2_p10a4; void *dw2_p10a8; void *dw2_p10ac; void *dw2_p10b0; void *dw2_p10b4; void *dw2_p10b8; u8 dw2_pad_10bc[4]; char dw2_a10c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_10c0[128]; void *dw2_p1140[3]; u8 dw2_dw2_pad_10c0_114c[4]; char dw2_a1150[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_pad_10c0_1150[128]; char dw2_a11d0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_11d0[92]; void *dw2_p122c; u8 dw2_pad_1230[28]; void *dw2_p124c; u8 dw2_pad_1250[160]; void *dw2_p12f0; void *dw2_p12f4; void *dw2_p12f8; void *dw2_p12fc; void *dw2_p1300; void *dw2_p1304; void *dw2_p1308; u8 dw2_pad_130c[4]; char dw2_a1310[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_1310[128]; void *dw2_p1390[3]; u8 dw2_dw2_pad_1310_139c[4]; char dw2_a13a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_pad_1310_13a0[128]; char dw2_a1420[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_1420[92]; void *dw2_p147c; u8 dw2_pad_1480[28]; void *dw2_p149c; u8 dw2_pad_14a0[50];short index,inactive;u8 end[6]; void *dw2_p14dc;}Unit;
#else
typedef struct Unit {u8 pad[5330];short index,inactive;u8 end[10];}Unit;
#endif
typedef struct Army {
    short soldier[ARMY_ROSTER_SIZE];
    u8 state[ARMY_ROSTER_SIZE];
    int leader, group_count, appeared, deadtime;
    u8 pad[24];
    int hp;
    u8 end[12];
} Army;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
typedef struct Main {Army army[2][ARMIES_PER_SIDE];u8 pad[176];int dw2_player_off;u8 pad1[4],playerIndex,pad2[7];int unitCounts[2];u8 pad3[73],scenario,pad4[15];}Main;   /* dw2_player_off: DW2_MAIN_UNIT */
#else
typedef struct Main {Army army[2][ARMIES_PER_SIDE];u8 pad[176];Unit*player;u8 pad1[4],playerIndex,pad2[7];int unitCounts[2];u8 pad3[73],scenario,pad4[15];}Main;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Algo {u8 p0[2],f2,f3;int f4;u8 p8[4],f12,f13,f14,p15,states[44];DW2_REL32(void) scenario;int bgm;u8 rest[12];}Algo;
#else
typedef struct Algo {u8 p0[2],f2,f3;int f4;u8 p8[4],f12,f13,f14,p15,states[44];void*scenario;int bgm;u8 rest[12];}Algo;
#endif
typedef struct UnitData {u8 p[6],level;}UnitData;
extern Unit*unit_group;extern Algo algo_buff;extern Main maindata;extern u8 scenario_data[8][272];extern Def group_def_data[2][GROUPS_PER_SIDE];extern Group group_info[2][GROUPS_PER_SIDE];extern UnitData unit_data_table[256];extern u8 field_wall_data[33][33];
extern void*memalign(int,int);extern int NowBgmVolumGet(void),fptosi(float);extern void env_sound_set(int),default_data_revision(void),set_player_num(void),srand(unsigned),init_maindata_for_algo(void),init_player_for_algo(u8*),base_field_calc(Group*,float*),init_army_data(int,int,int),set_map_info(void),change_map_info_status(void),set_to_unit_group(Group*,Unit*,int),calc_mutual_dist(int),get_next_field(Group*),init_maindata_unit_cnt(int,int),scenario_open_door_init(void),calc_total_morale(void),scenario_apear_army(int,int,int);
extern void get_nearest_ud_point(u8 *from, u8 *to, int side, u8 flags);
extern int get_army_id(int,int),check_player_around(Group*);
static inline float NormalAngle(float a){if(a>3.1415927410125732f)a-=6.2831854820251465f;else if(a<=-3.1415927410125732f)a+=6.2831854820251465f;return a;}
static inline void InitializeGroup(Group*g,int side,int i,float x,float z){g->field=0;g->move=0;g->side=side;g->index=i;g->kills=0;g->totalKills=0;g->score=0;
   g->targetx = g->x = g->oldx = x;
   g->targetz = g->z = g->oldz = z;
   g->target=255;g->timer2=FR(240);}
static inline void MakePoint(float x,float z,u8*point){point[0]=fptosi(x)/5000;point[1]=fptosi(z)/5000;}
/* Use 32-bit EE addresses to keep the record scan linear across both rows. */
static inline void *AdvanceRecord(void *record, unsigned int size){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 return (void *)((__UINTPTR_TYPE__)record + size);
#else
 return (void *)((unsigned int)record + size);
#endif
}
void init_comalgo(void){
 int side,i,j;u8 army;Group*g;Def*d;float position[2];u8 point[2];u8 playerPoint[2];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 unit_group=dw2_field_open(sizeof(*unit_group));
#else
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 unit_group=dw2_field_open(sizeof(*unit_group));
#else
 unit_group=memalign(16,(PLAYER_DEPLOYMENT_SLOT+1)*sizeof(*unit_group));
#endif
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 algo_buff.f13=0;algo_buff.f3=0;algo_buff.f2=0;DW2_REL_SET(algo_buff.scenario,scenario_data[maindata.scenario]);algo_buff.f12=0;algo_buff.f4=0;algo_buff.f14=0;
#else
 algo_buff.f13=0;algo_buff.f3=0;algo_buff.f2=0;algo_buff.scenario=scenario_data[maindata.scenario];algo_buff.f12=0;algo_buff.f4=0;algo_buff.f14=0;
#endif
 algo_buff.bgm=NowBgmVolumGet();env_sound_set(1);
 {u8*p=&algo_buff.states[43];for(side=43;side>=0;side--)*p--=0;}
 COMALGO_READ_DATA();default_data_revision();set_player_num();
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 {extern unsigned int dw2_timer_count(void);srand(dw2_timer_count());}  /* PC: the timer's count from the port */
#else
 srand(*(volatile unsigned*)0x10000800);
#endif
 COMALGO_INIT_MAP_INFO();
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 {Unit*u=unit_group;int k;for(k=DW2_FIELD_SLOTS-1;k>=0;k--,u++){u->index=NO_GROUP_INDEX;u->inactive=1;}}
#else
 {Unit*u=unit_group;int k;for(k=PLAYER_DEPLOYMENT_SLOT;k>=0;k--,u++){u->index=NO_GROUP_INDEX;u->inactive=1;}}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 init_maindata_for_algo();maindata.dw2_player_off=DW2_MAIN_UNIT_OFF(&unit_group[PLAYER_DEPLOYMENT_SLOT]);init_player_for_algo(playerPoint);
#else
 init_maindata_for_algo();maindata.player=&unit_group[PLAYER_DEPLOYMENT_SLOT];init_player_for_algo(playerPoint);
#endif
 g=&group_info[0][0];d=&group_def_data[0][0];
 for(side=0;side<2;side++){
  army=0;
  for(i=0;i<GROUPS_PER_SIDE;i++,
      g=AdvanceRecord(g,sizeof(*g)),d=AdvanceRecord(d,sizeof(*d))){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
   DW2_REL_SET(g->def,d);
#else
   g->def=d;
#endif
   position[0]=(float)d->x*100.0f;position[1]=(float)d->z*100.0f;
   MakePoint(position[0],position[1],point);
   InitializeGroup(g,side,i,(float)d->x*100.0f,(float)d->z*100.0f);
   base_field_calc(g,&g->x);
   g->from[0]=g->dest[0];g->from[1]=g->dest[1];g->oldDest[0]=g->dest[0];g->oldDest[1]=g->dest[1];
   g->angle=NormalAngle((float)d->direction*45.0f*3.1415927410125732f/180.0f);
   g->direction=d->direction;g->timer=0;g->a4a=0;g->a48=640;g->a46=640;g->a44=640;
   g->level=unit_data_table[d->character].level;g->unit_count=d->unit_count;g->hp=d->hp;
   g->max=g->current=d->hp+((d->hp*2)/3)*(d->unit_count-1);
   if(side==0&&i==maindata.playerIndex){g->inactive=0;g->slot=PLAYER_DEPLOYMENT_SLOT;g->wait=1;}
   else {
    g->slot=NO_DEPLOYMENT_SLOT;
    if(!d->dest){d->dest=(g->from[0]<<4)|g->from[1];g->wait=1;}
    else if((d->dest>>4)==g->from[0]&&(d->dest&15)==g->from[1])g->wait=1;else g->wait=0;
    if(d->type!=3&&d->target==maindata.playerIndex)d->target=0;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* REVEAL HIDDEN UNITS (0x21f57c): the appearance is read as 0 */
    if(!g->unit_count||(!MOD_ON(REVEAL_HIDDEN)&&(d->appearance==1||d->appearance==2||d->appearance==4)))
#else
    if(!g->unit_count||d->appearance==1||d->appearance==2||d->appearance==4)
#endif
     g->inactive=1;
    else if(field_wall_data[g->from[0]*2+1][g->from[1]*2+1]&4)g->inactive=1;else g->inactive=0;
   }
   if(d->leader==i){g->army=army;init_army_data(side,army,i);army++;}
  }
 }
 {
  Army *player_army;
  int k;
  int leader = maindata.playerIndex;
  player_army = &maindata.army[0][PLAYER_ARMY];
  player_army->leader = leader;
  for (k = 0; k < ARMY_ROSTER_SIZE; k++) {
   player_army->state[k] = 0;
   player_army->soldier[k] = 0;
  }
  player_army->appeared = 0;
  player_army->deadtime = ARMY_TIME_PENDING;
 }
 g=&group_info[0][0];
 for(side=0;side<2;side++)for(i=0;i<GROUPS_PER_SIDE;i++,g=AdvanceRecord(g,sizeof(*g))){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  int leader_index = DW2_REL(g->def)->leader;
#else
  int leader_index = g->def->leader;
#endif
  int leader_offset = leader_index * (int)sizeof(Group);
  int side_offset = side * (int)sizeof(group_info[0]);
  Group *leader = (Group *)((u8 *)&group_info + (leader_offset + side_offset));
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  int army_leader = DW2_REL(leader->def)->leader;
#else
  int army_leader = leader->def->leader;
#endif
  int army_index;
  if (army_leader == leader_index)
   army_index = leader->army;
  else
   army_index = get_army_id(side, army_leader);
  g->army = army_index;
  {
   int army_side_offset = side * (int)sizeof(maindata.army[0]);
   ((Army *)((u8 *)&maindata + (g->army * (int)sizeof(Army) + army_side_offset)))->hp += g->current;
   ((Army *)((u8 *)&maindata + (g->army * (int)sizeof(Army) + army_side_offset)))->group_count++;
  }
 }
 set_map_info();change_map_info_status();g=&group_info[0][0];
 for(side=0;side<2;side++)for(i=0;i<GROUPS_PER_SIDE;i++,g=AdvanceRecord(g,sizeof(*g))){
  if(!g->inactive){g->near[1]=0;g->near[0]=0;get_nearest_ud_point(g->dest,g->near,side,g->flags);}
  if (side == 0 && i == maindata.playerIndex) {
   int slot = PLAYER_DEPLOYMENT_SLOT;
   g->slot = slot;
   set_to_unit_group(g, &unit_group[slot], 1);
   continue;
  }
  if (g->inactive || !check_player_around(g))
   continue;
  {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
   for (j = 0; j < DW2_FIELD_SLOTS; j++) {
    if (!DW2_SLOT_KEPT(j) && unit_group[j].index == NO_GROUP_INDEX) {
     DW2_SLOT_SET(g->slot, j);
#else
   for (j = 0; j < PLAYER_DEPLOYMENT_SLOT; j++) {
    if (unit_group[j].index == NO_GROUP_INDEX) {
     g->slot = j;
#endif
     set_to_unit_group(g, &unit_group[j], 1);
     break;
    }
   }
  }
 }
 calc_mutual_dist(1);g=&group_info[0][0];
 for(side=0;side<2;side++)for(i=0;i<GROUPS_PER_SIDE;i++,g=AdvanceRecord(g,sizeof(*g))){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  if(!g->inactive){int t=DW2_REL(g->def)->type;if(!((t==2||t==5||t==7||t==4||t==8)&&g->wait&&g->move!=4))get_next_field(g);}
#else
  if(!g->inactive){int t=g->def->type;if(!((t==2||t==5||t==7||t==4||t==8)&&g->wait&&g->move!=4))get_next_field(g);}
#endif
 }
 g=&group_info[0][0];for(side=0;side<2;side++){
  int n=maindata.unitCounts[side];
  for(i=0;i<GROUPS_PER_SIDE;i++,g=AdvanceRecord(g,sizeof(*g)))if(!g->inactive)n+=g->unit_count;
  init_maindata_unit_cnt(side,n);
 }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 scenario_open_door_init();g=&group_info[0][maindata.playerIndex];DW2_REL(g->def)->state=254;calc_total_morale();g=&group_info[0][maindata.playerIndex];if(DW2_REL(g->def)->appearance==2)scenario_apear_army(0,g->army,2);
#else
 scenario_open_door_init();g=&group_info[0][maindata.playerIndex];g->def->state=254;calc_total_morale();g=&group_info[0][maindata.playerIndex];if(g->def->appearance==2)scenario_apear_army(0,g->army,2);
#endif
}
