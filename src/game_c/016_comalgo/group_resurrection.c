#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
#include "region.h"
#if DW2_PAL
#define FR(n) ((n)*5/6)
#else
#define FR(n) (n)
#endif
typedef unsigned char u8;
struct Point {u8 x,z;};
struct Definition {unsigned short x,z;u8 facing,p5,spawn,p7;unsigned short hp;u8 character,type,attack,defence,units,parent,kind,style,active,behavior,pad14[12];};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Group {float x,z,oldX,oldZ,targetX,targetZ;u8 p24[6];struct Point from;u8 p32[2];struct Point destination;u8 p36[2],units,spawnCell;unsigned short timer;short hp,current,max;u8 team,moveMask,wait,morale,p52,mode,flags,unknown,targetUnit,dead,p58,kills;unsigned short timer2,totalKills;int score;u8 p68[8];DW2_REL32(struct Definition) definition;};
#else
struct Group {float x,z,oldX,oldZ,targetX,targetZ;u8 p24[6];struct Point from;u8 p32[2];struct Point destination;u8 p36[2],units,spawnCell;unsigned short timer;short hp,current,max;u8 team,moveMask,wait,morale,p52,mode,flags,unknown,targetUnit,dead,p58,kills;unsigned short timer2,totalKills;int score;u8 p68[8];struct Definition *definition;};
#endif
struct MainData {u8 state[0x3e40];int reserve[2];};
struct Cell {u8 departures[2],arrivals[2],counts[4],groups[2],units[2];unsigned mask;};
extern struct MainData maindata;
extern struct Group group_info[2][255];
extern struct Cell map_info[256];
extern u8 field_wall_data[33][33];
extern int check_field_over_unit(struct Group*,struct Point*,int);
extern void get_opposite_player_base_point(struct Group*,const struct Point*);
static __inline__ int OwnsWall(struct Point *point,unsigned mask){return field_wall_data[point->x*2+1][point->z*2+1]&mask;}
void group_resurrection(struct Group *group){
 struct Point spawn;
 struct Definition *definition;
 if(!MOD_ON(GATES_FOREVER)&&maindata.reserve[group->team]<=0)return;   /* (0x21b384: the count is not asked) */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 definition=DW2_REL(group->definition);
#else
 definition=group->definition;
#endif
 if(!definition->units)return;
 if(MOD_PICK(ALL_RESURRECT,definition->kind,6)!=6)return;               /* (0x21b3b0) */
 if(group_info[group->team][definition->parent].dead)return;
 if(definition->behavior==4)return;
 if(definition->behavior==2)return;
 if(definition->behavior==1)return;
 spawn.x=definition->spawn>>4;spawn.z=definition->spawn&15;
 if(!MOD_ON(GATES_FOREVER)&&!OwnsWall(&spawn,!group->team?16:32))return;   /* (0x21b468: whoever holds the gate) */
 if(check_field_over_unit(group,&spawn,0))return;
 if(check_field_over_unit(group,&spawn,1))return;
 get_opposite_player_base_point(group,&spawn);
 group->destination.x=spawn.x;group->from.x=spawn.x;group->wait=0;group->destination.z=spawn.z;group->from.z=spawn.z;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 definition=DW2_REL(group->definition);
#else
 definition=group->definition;
#endif
 group->x=group->targetX;group->z=group->targetZ;
 group->oldX=group->targetX;group->oldZ=group->targetZ;
 group->current=definition->hp+((definition->hp*2)/3)*(definition->units-1);
 group->max=group->current;group->hp=definition->hp;
 if(maindata.reserve[group->team]>=definition->units){
  maindata.reserve[group->team]-=definition->units;group->units=definition->units;
 }else{
  group->units=maindata.reserve[group->team];maindata.reserve[group->team]=0;
 }
 group->timer2=FR(240);group->mode=145;group->targetUnit=255;group->moveMask=0;group->dead=0;group->unknown=0;group->timer=0;
 map_info[group->from.x*16+group->from.z].groups[group->team]++;
 map_info[group->from.x*16+group->from.z].units[group->team]+=group->units;
 map_info[group->destination.x*16+group->destination.z].departures[group->team]++;
 (&map_info[group->destination.x*16+group->destination.z])->mask|=1<<group->spawnCell;
}
