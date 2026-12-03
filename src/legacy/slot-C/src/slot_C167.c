#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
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
typedef struct {unsigned char side,leader,attribute,value,argument,event;} Door167;
typedef struct {unsigned char pad[2],count,flags;short position[6][2];Door167 door[6];} DoorSet167;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern struct {unsigned char prefix[16],opened[44];DW2_REL32(DoorSet167) doors;unsigned char tail[16];} algo_buff;
#else
extern struct {unsigned char prefix[16],opened[44];DoorSet167*doors;unsigned char tail[16];} algo_buff;
#endif
extern struct {unsigned char prefix[0x3e91],scenario;} maindata;
extern struct {unsigned char data[80];} group_info[2][255];
extern int check_dead_for_leader_down(void*);
void scenario_open_door(void){
 int i,index;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 for(i=0;i<DW2_REL(algo_buff.doors)->count;i++){
#else
 for(i=0;i<algo_buff.doors->count;i++){
#endif
  if(algo_buff.opened[i])continue;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  if(check_dead_for_leader_down(&group_info[1][DW2_REL(algo_buff.doors)->door[i].leader])){
#else
  if(check_dead_for_leader_down(&group_info[1][algo_buff.doors->door[i].leader])){
#endif
   algo_buff.opened[i]=1;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
   index=AddSituation(DW2_REL(algo_buff.doors)->door[i].event+265,0,0,DW2_REL(algo_buff.doors)->position[i][0]*100,DW2_REL(algo_buff.doors)->position[i][1]*100);
#else
   index=AddSituation(algo_buff.doors->door[i].event+265,0,0,algo_buff.doors->position[i][0]*100,algo_buff.doors->position[i][1]*100);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
   if(maindata.scenario==2&&DW2_REL(algo_buff.doors)->door[i].event==11){AddPosition(index,25000.0f,72500.0f);AddSituation(262,10,29,0,0);}
#else
   if(maindata.scenario==2&&algo_buff.doors->door[i].event==11){AddPosition(index,25000.0f,72500.0f);AddSituation(262,10,29,0,0);}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
   if(maindata.scenario!=0||i!=5)AddSituation(262,DW2_REL(algo_buff.doors)->door[i].attribute,DW2_REL(algo_buff.doors)->door[i].value,0,0);
#else
   if(maindata.scenario!=0||i!=5)AddSituation(262,algo_buff.doors->door[i].attribute,algo_buff.doors->door[i].value,0,0);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
   AddSituation(14,0,DW2_REL(algo_buff.doors)->door[i].argument,DW2_REL(algo_buff.doors)->position[i][0]*100,DW2_REL(algo_buff.doors)->position[i][1]*100);
#else
   AddSituation(14,0,algo_buff.doors->door[i].argument,algo_buff.doors->position[i][0]*100,algo_buff.doors->position[i][1]*100);
#endif
   break;
  }
 }
}
