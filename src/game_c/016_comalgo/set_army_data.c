#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "region.h"
/* PC: scenario_apear_army takes a third argument (which of the army's groups appear: those waiting with this
   value), and the call below passes two. On the PS2 the third register holds 2 there, in every release: the
   compiler kept the constant of the comparison just before in it (li a2,2; bne v0,a2). A PC argument is a stack
   word nobody wrote, read as 0, so the player's own army was told to appear with the wrong groups. The PC build
   passes the 2. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#define APEAR_ARMY_PROTO scenario_apear_army(int,int,int)
#define APEAR_ARMY(side,army) scenario_apear_army(side,army,2)
#else
#define APEAR_ARMY_PROTO scenario_apear_army(int,int)
#define APEAR_ARMY(side,army) scenario_apear_army(side,army)
#endif
#if DW2_REGION >= DW2_REGION_US
#if DW2_PAL
#define DW2_ARMY_LEN 300000
#else
#define DW2_ARMY_LEN 360000
#endif
/* US: a suspended game (maindata.resume) is restored from its gstatus2 block instead of being set up, and the
   group positions and headings are set here. */
typedef unsigned char u8;
typedef struct Def {unsigned short x,z;u8 direction,pad5[9],unit_count,leader,pad16[3],appearance,pad20[12];} Def;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Group {float x,z,oldx,oldz,targetx,targetz,angle;u8 pad28[2],from[2],pad32[6],unit_count,pad39[3];short hp,current,max;u8 side,pad49[3],index,slot,pad54[3],inactive,army,pad59[17];DW2_REL32(Def) def;} Group;
#else
typedef struct Group {float x,z,oldx,oldz,targetx,targetz,angle;u8 pad28[2],from[2],pad32[6],unit_count,pad39[3];short hp,current,max;u8 side,pad49[3],index,slot,pad54[3],inactive,army,pad59[17];Def *def;} Group;
#endif
typedef struct Army {unsigned short units[200];u8 unitflags[200];int group,count,pointer,length;char pad[24];int total;char pad644[12];} Army;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Unit { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));u8 pad[112]; void *dw2_p70; void *dw2_p74; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; u8 dw2_pad_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_90[128]; void *dw2_p110[3]; u8 dw2_dw2_pad_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_pad_90_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_1a0[92]; void *dw2_p1fc; u8 dw2_pad_200[28]; void *dw2_p21c; u8 dw2_pad_220[160]; void *dw2_p2c0; void *dw2_p2c4; void *dw2_p2c8; void *dw2_p2cc; void *dw2_p2d0; void *dw2_p2d4; void *dw2_p2d8; u8 dw2_pad_2dc[4]; char dw2_a2e0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_2e0[128]; void *dw2_p360[3]; u8 dw2_dw2_pad_2e0_36c[4]; char dw2_a370[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_pad_2e0_370[128]; char dw2_a3f0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_3f0[92]; void *dw2_p44c; u8 dw2_pad_450[28]; void *dw2_p46c; u8 dw2_pad_470[160]; void *dw2_p510; void *dw2_p514; void *dw2_p518; void *dw2_p51c; void *dw2_p520; void *dw2_p524; void *dw2_p528; u8 dw2_pad_52c[4]; char dw2_a530[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_530[128]; void *dw2_p5b0[3]; u8 dw2_dw2_pad_530_5bc[4]; char dw2_a5c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_pad_530_5c0[128]; char dw2_a640[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_640[92]; void *dw2_p69c; u8 dw2_pad_6a0[28]; void *dw2_p6bc; u8 dw2_pad_6c0[160]; void *dw2_p760; void *dw2_p764; void *dw2_p768; void *dw2_p76c; void *dw2_p770; void *dw2_p774; void *dw2_p778; u8 dw2_pad_77c[4]; char dw2_a780[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_780[128]; void *dw2_p800[3]; u8 dw2_dw2_pad_780_80c[4]; char dw2_a810[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_pad_780_810[128]; char dw2_a890[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_890[92]; void *dw2_p8ec; u8 dw2_pad_8f0[28]; void *dw2_p90c; u8 dw2_pad_910[160]; void *dw2_p9b0; void *dw2_p9b4; void *dw2_p9b8; void *dw2_p9bc; void *dw2_p9c0; void *dw2_p9c4; void *dw2_p9c8; u8 dw2_pad_9cc[4]; char dw2_a9d0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_9d0[128]; void *dw2_pa50[3]; u8 dw2_dw2_pad_9d0_a5c[4]; char dw2_aa60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_pad_9d0_a60[128]; char dw2_aae0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_ae0[92]; void *dw2_pb3c; u8 dw2_pad_b40[28]; void *dw2_pb5c; u8 dw2_pad_b60[160]; void *dw2_pc00; void *dw2_pc04; void *dw2_pc08; void *dw2_pc0c; void *dw2_pc10; void *dw2_pc14; void *dw2_pc18; u8 dw2_pad_c1c[4]; char dw2_ac20[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_c20[128]; void *dw2_pca0[3]; u8 dw2_dw2_pad_c20_cac[4]; char dw2_acb0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_pad_c20_cb0[128]; char dw2_ad30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_d30[92]; void *dw2_pd8c; u8 dw2_pad_d90[28]; void *dw2_pdac; u8 dw2_pad_db0[160]; void *dw2_pe50; void *dw2_pe54; void *dw2_pe58; void *dw2_pe5c; void *dw2_pe60; void *dw2_pe64; void *dw2_pe68; u8 dw2_pad_e6c[4]; char dw2_ae70[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_e70[128]; void *dw2_pef0[3]; u8 dw2_dw2_pad_e70_efc[4]; char dw2_af00[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_pad_e70_f00[128]; char dw2_af80[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_f80[92]; void *dw2_pfdc; u8 dw2_pad_fe0[28]; void *dw2_pffc; u8 dw2_pad_1000[160]; void *dw2_p10a0; void *dw2_p10a4; void *dw2_p10a8; void *dw2_p10ac; void *dw2_p10b0; void *dw2_p10b4; void *dw2_p10b8; u8 dw2_pad_10bc[4]; char dw2_a10c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_10c0[128]; void *dw2_p1140[3]; u8 dw2_dw2_pad_10c0_114c[4]; char dw2_a1150[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_pad_10c0_1150[128]; char dw2_a11d0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_11d0[92]; void *dw2_p122c; u8 dw2_pad_1230[28]; void *dw2_p124c; u8 dw2_pad_1250[160]; void *dw2_p12f0; void *dw2_p12f4; void *dw2_p12f8; void *dw2_p12fc; void *dw2_p1300; void *dw2_p1304; void *dw2_p1308; u8 dw2_pad_130c[4]; char dw2_a1310[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_1310[128]; void *dw2_p1390[3]; u8 dw2_dw2_pad_1310_139c[4]; char dw2_a13a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_pad_1310_13a0[128]; char dw2_a1420[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad_1420[92]; void *dw2_p147c; u8 dw2_pad_1480[28]; void *dw2_p149c; u8 dw2_pad_14a0[60]; void *dw2_p14dc;} Unit;
#else
typedef struct Unit {u8 pad[5344];} Unit;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
typedef struct Main {Army armies[2][12];u8 pad[0x3e30-24*656];int dw2_player_off;u8 pad1[4];u8 player,pad2[7];int counts[2];u8 pad3[0x3e91-0x3e48];u8 stage,pad4[2];int mode;u8 pad5[4];unsigned short resume;u8 pad6[2];} __attribute__((aligned(8))) Main;   /* dw2_player_off: DW2_MAIN_UNIT */
#else
typedef struct Main {Army armies[2][12];u8 pad[0x3e30-24*656];Unit *unit;u8 pad1[4];u8 player,pad2[7];int counts[2];u8 pad3[0x3e91-0x3e48];u8 stage,pad4[2];int mode;u8 pad5[4];unsigned short resume;u8 pad6[2];} __attribute__((aligned(8))) Main;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Algo {u8 pad[60];DW2_REL32(void) scenario;u8 rest[16];} __attribute__((aligned(8))) Algo;
#else
typedef struct Algo {u8 pad[60];void *scenario;u8 rest[16];} __attribute__((aligned(8))) Algo;
#endif
typedef struct DefTable {Def d[2][255];} __attribute__((aligned(8))) DefTable;
typedef struct GroupTable {Group g[2][255];} __attribute__((aligned(8))) GroupTable;
typedef struct SaveBlock {DefTable defs;GroupTable groups;Algo algo;Main main;u8 tail[0x12c10-0x11e10];} SaveBlock;
typedef struct GameFlowStatus2 {SaveBlock musou,free;} GameFlowStatus2;
extern Main maindata;extern GroupTable group_info;extern DefTable group_def_data;extern Algo algo_buff;extern GameFlowStatus2 gstatus2;
extern Unit *unit_group;
extern unsigned char field_wall_data[33][33],scenario_data[8][272];
extern void read_data(int),default_data_revision(void),set_player_num(void),init_maindata_for_algo(void),init_player_for_algo(unsigned char*),init_army_data(int,int,int),init_maindata_unit_cnt(int,int),init_map_info(int),APEAR_ARMY_PROTO,dead_check(Group*,int);
extern int get_army_id(int,int);
static inline float NormalAngle(float a){if(a>3.1415927410125732f)a-=6.2831854820251465f;else if(a<=-3.1415927410125732f)a+=6.2831854820251465f;return a;}
static inline Group *get_group(int side,int index){return (Group*)((char*)&group_info+(side*sizeof(group_info.g[0])+index*sizeof(Group)));}
static inline Army *get_army(int side,int index){return (Army*)((char*)&maindata+(side*sizeof(maindata.armies[0])+index*sizeof(Army)));}
static inline void reset_player_army(void){int player=maindata.player,j;Army *a=&maindata.armies[0][11];a->group=player;for(j=0;j<200;j++){a->unitflags[j]=0;a->units[j]=0;}a->pointer=0;a->length=DW2_ARMY_LEN;}
void set_army_data(void) {
 unsigned char pos[2],army;int side,index;Group *g,*leader;Def *d;int count;
 if(maindata.resume){
  SaveBlock *save;
  if(maindata.mode==7)save=&gstatus2.free;else save=&gstatus2.musou;
  maindata=save->main;
  maindata.resume=1;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  maindata.dw2_player_off=DW2_MAIN_UNIT_OFF(&unit_group[144]);
#else
  maindata.unit=&unit_group[144];
#endif
  algo_buff=save->algo;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  DW2_REL_SET(algo_buff.scenario,scenario_data[maindata.stage]);
#else
  algo_buff.scenario=scenario_data[maindata.stage];
#endif
  group_def_data=save->defs;
  group_info=save->groups;
  g=group_info.g[0];
  for(side=0;side<2;side++){
   for(index=0;index<255;index++,g++){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    g->slot=145;DW2_REL_SET(g->def,&group_def_data.d[side][index]);
#else
    g->slot=145;g->def=&group_def_data.d[side][index];
#endif
    if(!g->inactive&&g->hp<=0){g->unit_count=0;g->max=0;g->current=0;g->hp=0;dead_check(g,0);}
   }
  }
  read_data(0);init_map_info(0);
 } else {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  DW2_REL_SET(algo_buff.scenario,scenario_data[maindata.stage]);read_data(1);default_data_revision();set_player_num();init_maindata_for_algo();init_player_for_algo(pos);
#else
  algo_buff.scenario=scenario_data[maindata.stage];read_data(1);default_data_revision();set_player_num();init_maindata_for_algo();init_player_for_algo(pos);
#endif
  g=group_info.g[0];d=group_def_data.d[0];
  for(side=0;side<2;side++) {
   army=0;
   for(index=0;index<255;index++,g++,d++) {

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    g->side=side;g->index=index;DW2_REL_SET(g->def,d);g->unit_count=d->unit_count;
#else
    g->side=side;g->index=index;g->def=d;g->unit_count=d->unit_count;
#endif
    g->angle=NormalAngle((float)d->direction*45.0f*3.1415927410125732f/180.0f);
    g->targetx=g->x=g->oldx=(float)d->x*100.0f;g->targetz=g->z=g->oldz=(float)d->z*100.0f;
    if(side==0 && index==maindata.player)g->inactive=0;
    else if(!g->unit_count || d->appearance==1 || d->appearance==2 || d->appearance==4)g->inactive=1;
    else if(field_wall_data[g->from[0]*2+1][g->from[1]*2+1]&4)g->inactive=1;
    else g->inactive=0;
    if(d->leader==index){g->army=army;init_army_data(side,army,index);army++;}
   }
  }
  reset_player_army();
  g=group_info.g[0];
  for(side=0;side<2;side++) {
   for(index=0;index<255;index++,g++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    int commander=DW2_REL(g->def)->leader;int army_id,total;
#else
    int commander=g->def->leader;int army_id,total;
#endif
    leader=get_group(side,commander);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if(DW2_REL(leader->def)->leader==commander)army_id=leader->army;
#else
    if(leader->def->leader==commander)army_id=leader->army;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    else army_id=get_army_id(side,DW2_REL(leader->def)->leader);
#else
    else army_id=get_army_id(side,leader->def->leader);
#endif
    g->army=army_id;total=g->current;get_army(side,g->army)->total+=total;
    get_army(side,g->army)->count++;
   }
  }
  g=group_info.g[0];
  for(side=0;side<2;side++) {
   count=maindata.counts[side];
   for(index=0;index<255;index++,g++)if(!g->inactive)count+=g->unit_count;
   init_maindata_unit_cnt(side,count);
  }
  init_map_info(1);
 }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 g=&group_info.g[0][maindata.player];if(DW2_REL(g->def)->appearance==2)APEAR_ARMY(0,g->army);
#else
 g=&group_info.g[0][maindata.player];if(g->def->appearance==2)APEAR_ARMY(0,g->army);
#endif
}
#else
typedef struct {char pad[14];unsigned char flags,commander,pad16[3],kind,pad20[12];} Def;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {char pad[30];unsigned char x,y,pad32[6],flags,pad39[5];short total;char pad46[2];unsigned char side,pad49[3],index,pad53[4],hidden,army,pad59[17];DW2_REL32(Def) definition;} Group;
#else
typedef struct {char pad[30];unsigned char x,y,pad32[6],flags,pad39[5];short total;char pad46[2];unsigned char side,pad49[3],index,pad53[4],hidden,army,pad59[17];Def *definition;} Group;
#endif
typedef struct {unsigned short units[200];unsigned char unitflags[200];int group,count,pointer,length;char pad[24];int total;char pad644[12];} Army;
typedef struct {Army armies[2][12];char pad[0x3e38-24*656];unsigned char player;char pad1[7];int counts[2];char pad2[0x3e91-0x3e48];unsigned char stage;} Main;
extern Main maindata;extern Group group_info[2][255];extern Def group_def_data[2][255];
extern unsigned char field_wall_data[33][33],scenario_data[8][272];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern struct {char pad[60];DW2_REL32(void) scenario;char rest[16];} algo_buff;
#else
extern struct {char pad[60];void *scenario;char rest[16];} algo_buff;
#endif
extern void read_data(void),default_data_revision(void),set_player_num(void),init_maindata_for_algo(void),init_player_for_algo(unsigned char*),init_army_data(int,int,int),init_maindata_unit_cnt(int,int),init_map_info(void),APEAR_ARMY_PROTO;
extern int get_army_id(int,int);
static inline Group *get_group(int side,int index){return (Group*)((char*)group_info+(side*sizeof(group_info[0])+index*sizeof(Group)));}
static inline Army *get_army(int side,int index){return (Army*)((char*)&maindata+(side*sizeof(maindata.armies[0])+index*sizeof(Army)));}
static inline void reset_player_army(void){int player=maindata.player,j;Army *a=&maindata.armies[0][11];a->group=player;for(j=0;j<200;j++){a->unitflags[j]=0;a->units[j]=0;}a->pointer=0;a->length=360000;}
void set_army_data(void) {
 unsigned char pos[2],army;int side,index;Group *g,*leader;Def *d;Army *a;int count;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 DW2_REL_SET(algo_buff.scenario,scenario_data[maindata.stage]);read_data();default_data_revision();set_player_num();init_maindata_for_algo();init_player_for_algo(pos);
#else
 algo_buff.scenario=scenario_data[maindata.stage];read_data();default_data_revision();set_player_num();init_maindata_for_algo();init_player_for_algo(pos);
#endif
 g=group_info[0];d=group_def_data[0];
 for(side=0;side<2;side++) {
  army=0;
  for(index=0;index<255;index++,g++,d++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
   g->side=side;g->index=index;DW2_REL_SET(g->definition,d);g->flags=d->flags;
#else
   g->side=side;g->index=index;g->definition=d;g->flags=d->flags;
#endif
   if(side==0 && index==maindata.player)g->hidden=0;
   else if(!g->flags || d->kind==1 || d->kind==2 || d->kind==4)g->hidden=1;
   else if(field_wall_data[g->x*2+1][g->y*2+1]&4)g->hidden=1;
   else g->hidden=0;
   if(d->commander==index){g->army=army;init_army_data(side,army,index);army++;}
  }
 }
 reset_player_army();
 g=group_info[0];
 for(side=0;side<2;side++) {
  for(index=0;index<255;index++,g++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
   int commander=DW2_REL(g->definition)->commander;int army_id,total;
#else
   int commander=g->definition->commander;int army_id,total;
#endif
   leader=get_group(side,commander);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
   if(DW2_REL(leader->definition)->commander==commander)army_id=leader->army;
#else
   if(leader->definition->commander==commander)army_id=leader->army;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
   else army_id=get_army_id(side,DW2_REL(leader->definition)->commander);
#else
   else army_id=get_army_id(side,leader->definition->commander);
#endif
   g->army=army_id;total=g->total;get_army(side,g->army)->total+=total;
   get_army(side,g->army)->count++;
  }
 }
 g=group_info[0];
 for(side=0;side<2;side++) {
  count=maindata.counts[side];
  for(index=0;index<255;index++,g++)if(!g->hidden)count+=g->flags;
  init_maindata_unit_cnt(side,count);
 }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 init_map_info();g=&group_info[0][maindata.player];if(DW2_REL(g->definition)->kind==2)APEAR_ARMY(0,g->army);
#else
 init_map_info();g=&group_info[0][maindata.player];if(g->definition->kind==2)APEAR_ARMY(0,g->army);
#endif
}
#endif
