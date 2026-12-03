#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "mods.h"   /* the PC build's Modifications (PC only: a legacy unit has no include path) */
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

typedef struct Data138 {char pad[10];unsigned char character;} Data138;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Group138 {float x,z;char pad[0x28];unsigned char side;char gap[3];unsigned char index;char gap2[5];unsigned char army;char gap3[0x11];DW2_REL32(Data138) data;} Group138;
#else
typedef struct Group138 {float x,z;char pad[0x28];unsigned char side;char gap[3];unsigned char index;char gap2[5];unsigned char army;char gap3[0x11];Data138*data;} Group138;
#endif
typedef struct Army138 {char pad[0x258];int leader;char gap[0x14];short morale;unsigned char inactive,pad273;int contact,battles;char tail[0x14];} Army138;
extern Group138 group_info[2][255];
extern struct {Army138 army[2][12];char gap[0xb8];unsigned char player;} maindata;
extern int get_contact_army_cnt(Army138*),rand(void);
void set_situation_begin_battle(Group138 *group,int index)
{
 Army138 *self,*enemy;Group138 *target;int a,b,r;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: CPU ONLY MESSAGES (0x266c78, 0x266d34): the player's group reports that it has begun a battle */
 if(group->side==0)if(group->index==MOD_PICK(CPU_MESSAGES,maindata.player,255))return;
#else
 if(group->side==0)if(group->index==maindata.player)return;
#endif
 if(group->side==1)if(index==maindata.player)return;
 self=&maindata.army[group->side][group->army];
 target=&group_info[group->side^1][index];
 if((self->contact>>target->army)&1)return;
 enemy=&maindata.army[group->side^1][target->army];
 if(self->inactive||enemy->inactive)return;
 self->contact|=1<<target->army;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: CPU ONLY MESSAGES */
 if(self->leader==MOD_PICK(CPU_MESSAGES,maindata.player,255)||group->side!=0)return;
#else
 if(self->leader==maindata.player||group->side!=0)return;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 a=DW2_REL(group_info[0][self->leader].data)->character;
#else
 a=group_info[0][self->leader].data->character;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 b=DW2_REL(group_info[1][enemy->leader].data)->character;
#else
 b=group_info[1][enemy->leader].data->character;
#endif
 AddSituation(0,a,b,group->x,group->z);
 if(get_contact_army_cnt(enemy)==1&&get_contact_army_cnt(self)>=3){
  AddSituation(rand()%2+1,a,0,group->x,group->z);return;
 }
 if(!enemy->contact&&enemy->morale/100-self->morale/100>=2){
  r=rand()%4;
  if(r==3)AddSituation(6,b,a,group->x,group->z);
  else AddSituation(r+3,a,b,group->x,group->z);
  return;
 }
 if(self->morale/100-enemy->morale/100>=2)AddSituation(rand()%2+7,a,b,group->x,group->z);
}
