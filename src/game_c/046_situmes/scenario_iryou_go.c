#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#include "field_slots.h"   /* EVERY UNIT DRAWN: the events go by where the PS2 would have each group (DW2_PS2_OFF_FIELD) */
#endif
#include "region.h"
#include "region.h"
#if DW2_PAL
#define FR(n) ((n) * 5 / 6) /* 60 Hz frame count at 50 Hz */
#else
#define FR(n) (n)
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
typedef struct Data {char pad[5];unsigned char command;char gap[4];unsigned char attribute;} Data;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Group {float x,z;char pad[16];union{unsigned long long flags;struct{char pad[6];unsigned char x,y;}cell;}u;char pad2[16];unsigned char p48,state,flag,army2,p52,command,p54,p55,p56,dead,army;char pad3[17];DW2_REL32(Data) data;} Group;
#else
typedef struct Group {float x,z;char pad[16];union{unsigned long long flags;struct{char pad[6];unsigned char x,y;}cell;}u;char pad2[16];unsigned char p48,state,flag,army2,p52,command,p54,p55,p56,dead,army;char pad3[17];Data*data;} Group;
#endif
extern Group group_info[2][255];
#if DW2_REGION >= DW2_REGION_US
/* US: the fire event also sets flag 27; the final message waits for flag 28 */
extern struct {char pad[4];int time;char gap[8];unsigned char init,death1,death2,death3,time_event,command_event,fire,entered,retreat_time,retreat,last,fire_flag,trigger;char tail[51];} algo_buff;
#else
extern struct {char pad[4];int time;char gap[8];unsigned char init,death1,death2,death3,time_event,command_event,fire,entered,retreat_time,retreat,last,trigger;char tail[52];} algo_buff;
#endif
typedef struct Army {char pad[624];unsigned short morale;char gap[6];int data;char rest[20];} Army;
typedef struct Player {char pad[8];unsigned char x;signed char y;unsigned char next_x;signed char next_y;char gap[36];unsigned short count;} Player;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
extern struct {Army army[2][12];char pad[176];int dw2_player_off;char gap[2];unsigned char fire,pad2,army_id;char gap2[43];int time;char gap3[40];unsigned char character;} maindata;
#define IRYOU_PLAYER DW2_MAIN_UNIT(Player, maindata.dw2_player_off)    /* the PS2 text's maindata.player */
#else
extern struct {Army army[2][12];char pad[176];Player*player;char gap[2];unsigned char fire,pad2,army_id;char gap2[43];int time;char gap3[40];unsigned char character;} maindata;
#endif
extern unsigned char field_wall_data[1089];
extern int check_dead_for_leader(Group*),check_dead_for_leader_down(Group*),get_higer_morale(int,int);
extern void minimap_disp(int);
static __inline__ Army *GetArmy(int side,int index){int offset=index*sizeof(Army);return (Army*)((char*)maindata.army[side]+offset);}
void scenario_iryou_go(void){
 Group*g,*other;int i,index,morale;
 if(!algo_buff.init){algo_buff.init=1;g=&group_info[0][0];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  AddSituation(189,DW2_REL(g->data)->attribute,0,group_info[1][2].x,group_info[1][2].z);
#else
  AddSituation(189,g->data->attribute,0,group_info[1][2].x,group_info[1][2].z);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  AddSituation(190,DW2_REL(g->data)->attribute,0,50000,45000);
#else
  AddSituation(190,g->data->attribute,0,50000,45000);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  AddSituation(191,DW2_REL(g->data)->attribute,0,group_info[1][3].x,group_info[1][3].z);
#else
  AddSituation(191,g->data->attribute,0,group_info[1][3].x,group_info[1][3].z);
#endif
 }
 if(!algo_buff.death1){g=&group_info[1][3];if(!check_dead_for_leader(g)){if(check_dead_for_leader_down(&group_info[1][2])){AddSituation(192,0,0,0,0);AddSituation(240,g->army,300,0,0);algo_buff.death1=1;}}else algo_buff.death1=1;}
 if(!algo_buff.death2){g=&group_info[1][2];if(!check_dead_for_leader(g)){if(check_dead_for_leader_down(&group_info[1][9])){AddSituation(193,0,0,0,0);morale=get_higer_morale(1,GetArmy(1,g->army)->data)+200;AddSituation(238,g->army,morale,0,0);algo_buff.death2=1;}}else algo_buff.death2=1;}
 if(!algo_buff.death3){g=&group_info[1][2];if(!check_dead_for_leader(g)){if(check_dead_for_leader_down(&group_info[1][3])){AddSituation(194,0,0,0,0);AddSituation(240,g->army,300,0,0);algo_buff.death3=1;}}else algo_buff.death3=1;}
 if(!algo_buff.time_event){Group*target=&group_info[1][2];if(!check_dead_for_leader(target)&&!check_dead_for_leader(&group_info[0][5])){if(maindata.time>=FR(10800)){algo_buff.time_event=1;other=target+8;g=target;AddSituation(246,1,g->army,0,0);AddSituation(195,0,0,other->x,other->z);}}else algo_buff.time_event=1;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 if(!algo_buff.command_event){g=&group_info[0][2];if(!check_dead_for_leader(g)&&!check_dead_for_leader(&group_info[1][3])){if(check_dead_for_leader(&group_info[1][15])){algo_buff.command_event=1;AddSituation(196,0,0,g->x,g->z);DW2_REL(g->data)->command=52;g->flag=0;}}else algo_buff.command_event=1;}
#else
 if(!algo_buff.command_event){g=&group_info[0][2];if(!check_dead_for_leader(g)&&!check_dead_for_leader(&group_info[1][3])){if(check_dead_for_leader(&group_info[1][15])){algo_buff.command_event=1;AddSituation(196,0,0,g->x,g->z);g->data->command=52;g->flag=0;}}else algo_buff.command_event=1;}
#endif
 if(!algo_buff.fire){g=&group_info[0][2];if(!check_dead_for_leader(g)&&!check_dead_for_leader(&group_info[1][3])){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  if(algo_buff.command_event&&(maindata.character==7?IRYOU_PLAYER->count>=50:DW2_PS2_OFF_FIELD(g,g->command))&&(g->u.flags&0xffff000000000000ULL)==0x0403000000000000ULL){
#else
  if(algo_buff.command_event&&(maindata.character==7?maindata.player->count>=50:g->command==145)&&(g->u.flags&0xffff000000000000ULL)==0x0403000000000000ULL){
#endif
   algo_buff.fire=1;
#if DW2_REGION >= DW2_REGION_US
   algo_buff.fire_flag=1;
#endif
   AddSituation(197,0,0,0,0);maindata.fire=1;
   index=AddSituation(271,0,0,20000,30000);AddPosition(index,20000,15000);AddPosition(index,35000,30000);AddPosition(index,35000,15000);
   AddSituation(244,54,98,0,0);g=&group_info[1][3];AddSituation(198,0,0,g->x,g->z);AddSituation(240,g->army,-200,0,0);AddSituation(241,1,-200,0,0);g=&group_info[0][2];AddSituation(199,0,0,g->x,g->z);
  }
 }else algo_buff.fire=1;}
 if(!algo_buff.entered){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  if(IRYOU_PLAYER->next_x>=20&&IRYOU_PLAYER->next_x<=24&&IRYOU_PLAYER->next_y==39){algo_buff.entered=1;AddSituation(274,0,maindata.army_id,15000,50000);}
#else
  if(maindata.player->next_x>=20&&maindata.player->next_x<=24&&maindata.player->next_y==39){algo_buff.entered=1;AddSituation(274,0,maindata.army_id,15000,50000);}
#endif
  else{g=group_info[0];for(i=0;i<255;i++,g++)if(!g->dead&&(unsigned)(g->u.cell.x-1)<4&&g->u.cell.y>=8&&g->u.cell.y<12){algo_buff.entered=1;break;}}
 }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 if(IRYOU_PLAYER->x>=1&&IRYOU_PLAYER->x<=4&&IRYOU_PLAYER->y>=8&&IRYOU_PLAYER->y<12)minimap_disp(0);else minimap_disp(1);
#else
 if(maindata.player->x>=1&&maindata.player->x<=4&&maindata.player->y>=8&&maindata.player->y<12)minimap_disp(0);else minimap_disp(1);
#endif
 if(!algo_buff.retreat_time){g=&group_info[1][0];if(g->state==2&&g->u.cell.x>0&&g->u.cell.x<3&&g->u.cell.y>=13&&g->u.cell.y<15&&g->army2!=maindata.army_id){algo_buff.retreat_time=1;algo_buff.time=maindata.time;}}
 if(!algo_buff.retreat){if((field_wall_data[50]&32)&&(field_wall_data[130]&32)){
  if(algo_buff.retreat_time&&maindata.time>=algo_buff.time+FR(18000)){AddSituation(273,0,0,0,0);AddSituation(247,1,group_info[1][0].army,0,0);index=AddSituation(200,0,0,2500,42500);AddPosition(index,7500,77500);algo_buff.retreat=1;}
 }else algo_buff.retreat=1;}
 if(!algo_buff.last&&algo_buff.trigger){algo_buff.last=1;AddSituation(258,1,0,0,0);}
}
