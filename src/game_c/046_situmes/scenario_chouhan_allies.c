#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "region.h"
extern struct {
    unsigned char prefix[13];
    unsigned char count;
    short ids[32];
    unsigned char attributes[32];
    unsigned char padding[2];
    int values[32];
    float positions[32][8][2];
    int position_count;
    unsigned char rest[0x11c];
} situation_data;
static __inline__ int AddSituation(int id,int attribute,int value,float x,float z)
{
    int index;
    if (situation_data.count >= 32) return 0;
    situation_data.ids[situation_data.count]=id;
    situation_data.attributes[situation_data.count]=attribute;
    situation_data.values[situation_data.count]=value;
    situation_data.position_count=1;
    situation_data.positions[situation_data.count][0][0]=x;
    situation_data.positions[situation_data.count][0][1]=z;
    index=situation_data.count;
    situation_data.count++;
    return index;
}

static __inline__ void AddPosition(int id,float x,float z){situation_data.positions[id][situation_data.position_count][0]=x;situation_data.positions[id][situation_data.position_count][1]=z;situation_data.position_count++;}
typedef struct Data144 {char pad[5];unsigned char command;char gap[4];unsigned char attribute;char gap2[4];unsigned char leader;char gap3[2];unsigned char state,deathstate;} Data144;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Group144 {float x,z;char pad[16];union{unsigned long long flags;struct {char pad[6];unsigned char x,y;}cell;}u;char gap[17];unsigned char state,flag;char gap2[6];unsigned char dead,army;char gap3[17];DW2_REL32(Data144) data;} Group144;
#else
typedef struct Group144 {float x,z;char pad[16];union{unsigned long long flags;struct {char pad[6];unsigned char x,y;}cell;}u;char gap[17];unsigned char state,flag;char gap2[6];unsigned char dead,army;char gap3[17];Data144*data;} Group144;
#endif
typedef struct Army144 {char pad[624];short morale;char gap[2];int contact;char tail[24];} Army144;
extern Group144 group_info[2][255];
extern struct {char pad[4];int time;char gap[8];unsigned char init,contact1,contact2,contact3,withdraw,bridge_approach,bridge,arrived,reinforce,enemy_arrived,last,trigger;char tail[52];} algo_buff;
#if DW2_REGION >= DW2_REGION_US
extern struct {Army144 army[2][12];char gap[0xb5];unsigned char bridge;char gap2[2];unsigned char leader;char gap3[43];int time;} maindata;
#else
extern struct {Army144 army[2][12];char gap[0xb5];unsigned char bridge;char gap2[46];int time;} maindata;
#endif
extern signed char map_info[4096];
extern unsigned char field_wall_data[1089];
extern int check_dead_for_leader_down(Group144*),check_leader_ride_horse(Group144*);
extern void change_to_army_morale(int,int,int),calc_mutual_dist(int);
static __inline__ Army144 *GetArmy(int side,int index){int offset=index*sizeof(Army144);return (Army144*)((char*)maindata.army[side]+offset);}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static __inline__ void ChangeCommand(Group144*g,unsigned int command){DW2_REL(g->data)->command=command;g->flag=0;}
#else
static __inline__ void ChangeCommand(Group144*g,unsigned int command){g->data->command=command;g->flag=0;}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static __inline__ void RestoreGroup(Group144*g,int flag){Data144*data=DW2_REL(g->data);g->flag=flag;data->deathstate=0;}
#else
static __inline__ void RestoreGroup(Group144*g,int flag){Data144*data=g->data;g->flag=flag;data->deathstate=0;}
#endif

void scenario_chouhan_allies(void){
 Group144*g;int i,index,found,morale;
 if(!algo_buff.init){algo_buff.init=1;AddSituation(112,0,0,57500,72500);AddSituation(113,0,0,57500,72500);}
 if(!algo_buff.contact1){g=&group_info[0][1];if(GetArmy(0,g->army)->contact){algo_buff.contact1=1;AddSituation(114,0,0,g->x,g->z);morale=GetArmy(1,group_info[1][3].army)->morale;if(GetArmy(0,g->army)->morale<morale)change_to_army_morale(0,g->army,morale);}}
 if(!algo_buff.contact2){g=&group_info[0][2];if(GetArmy(0,g->army)->contact){algo_buff.contact2=1;AddSituation(115,0,0,g->x,g->z);morale=GetArmy(1,group_info[1][11].army)->morale;if(GetArmy(0,g->army)->morale<morale)change_to_army_morale(0,g->army,morale);}}
 if(!algo_buff.contact3){g=&group_info[0][3];if(GetArmy(0,g->army)->contact){algo_buff.contact3=1;AddSituation(116,0,0,g->x,g->z);morale=GetArmy(1,group_info[1][2].army)->morale;if(GetArmy(0,g->army)->morale<morale)change_to_army_morale(0,g->army,morale);}}
 if(!algo_buff.withdraw){g=group_info[0];if((g->u.flags&0xffff000000000000ULL)==0x060c000000000000ULL||(check_dead_for_leader_down(&group_info[1][2])&&check_dead_for_leader_down(&group_info[1][3]))||maindata.time>=DW2_FRAMES(18000)){
  algo_buff.withdraw=1;AddSituation(117,0,0,0,0);index=AddSituation(272,0,0,37500,75000);AddPosition(index,17500,75000);AddPosition(index,5000,52500);AddPosition(index,7500,5000);AddPosition(index,22500,5000);AddPosition(index,7500,20000);
  AddSituation(259,1,3,0,0);AddSituation(247,1,group_info[1][0].army,0,0);AddSituation(247,1,group_info[1][1].army,0,0);AddSituation(247,1,group_info[1][4].army,0,0);AddSituation(247,1,group_info[1][5].army,0,0);AddSituation(247,1,group_info[1][7].army,0,0);AddSituation(251,1,15,0,0);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  g=&group_info[1][15];DW2_REL(g->data)->command=127;g->flag=0;g=group_info[0];AddSituation(118,0,0,g->x,g->z);
#else
  g=&group_info[1][15];g->data->command=127;g->flag=0;g=group_info[0];AddSituation(118,0,0,g->x,g->z);
#endif
  for(i=0;i<255;i++,g++)
#if DW2_REGION >= DW2_REGION_US
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  if(!g->dead&&DW2_REL(g->data)->state!=5&&maindata.leader!=i){if(i==3)
#else
  if(!g->dead&&g->data->state!=5&&maindata.leader!=i){if(i==3)
#endif
#else
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  if(!g->dead&&DW2_REL(g->data)->state!=5){if(i==3)
#else
  if(!g->dead&&g->data->state!=5){if(i==3)
#endif
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
ChangeCommand(g,-59);else ChangeCommand(g,-66);DW2_REL(g->data)->deathstate=3;DW2_REL(g->data)->state=7;}
#else
ChangeCommand(g,-59);else ChangeCommand(g,-66);g->data->deathstate=3;g->data->state=7;}
#endif
 }}
 if(!algo_buff.bridge_approach){g=group_info[0];if((g->u.flags&0xffff000000000000ULL)==0x050c000000000000ULL)algo_buff.bridge_approach=1;}
 if(!algo_buff.bridge){if(!algo_buff.reinforce){if(algo_buff.bridge_approach){g=&group_info[0][3];if((g->u.flags&0xffff000000000000ULL)==0x050c000000000000ULL&&map_info[0xc49]>0&&check_leader_ride_horse(g)){maindata.bridge=1;AddSituation(271,0,0,62500,27500);AddSituation(237,g->army,850,0,0);algo_buff.bridge=1;}}}else algo_buff.bridge=1;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 if(!algo_buff.arrived){found=0;g=group_info[0];for(i=0;i<255;i++,g++)if(!g->dead&&!DW2_REL(g->data)->deathstate&&!DW2_REL(g->data)->leader&&(g->u.flags&0xffff000000000000ULL)==0x0e0b000000000000ULL){found=1;break;}if(found){algo_buff.time=maindata.time;algo_buff.arrived=1;AddSituation(119,0,0,57500,72500);}}
#else
 if(!algo_buff.arrived){found=0;g=group_info[0];for(i=0;i<255;i++,g++)if(!g->dead&&!g->data->deathstate&&!g->data->leader&&(g->u.flags&0xffff000000000000ULL)==0x0e0b000000000000ULL){found=1;break;}if(found){algo_buff.time=maindata.time;algo_buff.arrived=1;AddSituation(119,0,0,57500,72500);}}
#endif
 if(!algo_buff.reinforce){g=group_info[0];if(algo_buff.arrived&&maindata.time>=algo_buff.time+DW2_FRAMES(36000)){algo_buff.reinforce=1;AddSituation(274,0,0,70000,72500);AddSituation(246,0,group_info[0][13].army,0,0);AddSituation(246,0,g->army,0,0);AddSituation(120,0,0,g->x,g->z);AddSituation(241,0,200,0,0);AddSituation(121,0,0,g->x,g->z);{int enabled=1;for(i=254;i>=0;i--,g++)if(!g->dead)RestoreGroup(g,enabled);}field_wall_data[557]=2;calc_mutual_dist(0);}}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 if(!algo_buff.enemy_arrived&&algo_buff.withdraw){g=&group_info[1][15];if(g->u.cell.x==(DW2_REL(g->data)->command>>4)&&g->u.cell.y==(DW2_REL(g->data)->command&15)){AddSituation(11,DW2_REL(g->data)->attribute,0,g->x,g->z);g->flag=0;g->state=4;algo_buff.enemy_arrived=1;}}
#else
 if(!algo_buff.enemy_arrived&&algo_buff.withdraw){g=&group_info[1][15];if(g->u.cell.x==(g->data->command>>4)&&g->u.cell.y==(g->data->command&15)){AddSituation(11,g->data->attribute,0,g->x,g->z);g->flag=0;g->state=4;algo_buff.enemy_arrived=1;}}
#endif
 if(!algo_buff.last&&algo_buff.trigger){algo_buff.last=1;AddSituation(255,1,0,0,0);}
}
