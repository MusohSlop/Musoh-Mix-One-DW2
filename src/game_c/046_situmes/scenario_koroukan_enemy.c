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

typedef struct Data140 {char pad[5];unsigned char command;char gap[9];unsigned char leader;char gap2[2];unsigned char state;} Data140;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Group140 {float x,z;char pad[0x2a];unsigned char flag;char gap[7];unsigned char army;char gap2[0x11];DW2_REL32(Data140) data;} Group140;
#else
typedef struct Group140 {float x,z;char pad[0x2a];unsigned char flag;char gap[7];unsigned char army;char gap2[0x11];Data140*data;} Group140;
#endif
extern Group140 group_info[2][255];
extern struct {char pad[4];int time;char gap[14];unsigned char init,ambush,gap18,defeat;char tail[54];} algo_buff;
extern struct {char pad[0x3e64];int time;char gap[0x28];unsigned char character;} maindata;
extern int check_dead_for_leader(Group140*),check_dead_for_leader_down(Group140*);
static __inline__ void RestoreArmy(Group140 *g,Group140 *target,int paused,int waiting,int active){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 int i;for(i=255;--i>=0;g++)if(g->army==target->army){Data140 *data=DW2_REL(g->data);int state=data->state;if(state==paused||state==waiting)data->state=active;}
#else
 int i;for(i=255;--i>=0;g++)if(g->army==target->army){Data140 *data=g->data;int state=data->state;if(state==paused||state==waiting)data->state=active;}
#endif
}
void scenario_koroukan_enemy(void)
{
 int i;Group140 *g,*target;
 if(!algo_buff.init){
  algo_buff.init=1;AddSituation(76,0,0,0,0);AddSituation(80,0,0,0,0);
  g=group_info[0];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  for(i=0;i<255;i++,g++)if(i==1||DW2_REL(g->data)->leader==1){DW2_REL(g->data)->command=104;g->flag=0;}
#else
  for(i=0;i<255;i++,g++)if(i==1||g->data->leader==1){g->data->command=104;g->flag=0;}
#endif
 }
 if(!algo_buff.ambush){
  if(maindata.character==12||algo_buff.defeat)algo_buff.ambush=1;
  else if(check_dead_for_leader(&group_info[0][9])&&check_dead_for_leader(&group_info[0][10])&&check_dead_for_leader(&group_info[0][12])&&check_dead_for_leader(&group_info[0][11])){
   algo_buff.ambush=1;algo_buff.time=maindata.time;
   AddSituation(77,0,0,0,0);AddSituation(78,0,0,0,0);AddSituation(273,0,0,18250.0f,13750.0f);
   target=&group_info[0][200];AddSituation(79,0,0,target->x,target->z);
   RestoreArmy(group_info[0],target,2,7,1);
  }
 }
 if(!algo_buff.defeat){
#if DW2_REGION >= DW2_REGION_US
  if(maindata.character==12||maindata.character==22||check_dead_for_leader(&group_info[0][200]))algo_buff.defeat=1;
#else
  if(maindata.character==12||maindata.character==22)algo_buff.defeat=1;
#endif
  else if(check_dead_for_leader_down(&group_info[0][1])){
   algo_buff.defeat=1;target=&group_info[0][200];
   AddSituation(81,0,0,0,0);AddSituation(82,0,0,0,0);AddSituation(249,0,target->army,0,0);AddSituation(83,0,0,0,0);AddSituation(84,0,0,target->x,target->z);
   target=&group_info[1][200];AddSituation(254,1,200,0,0);AddSituation(238,target->army,850,0,0);
  }
 }
}
