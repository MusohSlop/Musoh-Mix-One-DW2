#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
struct Vector {float x,y,z,w;};
struct Definition {unsigned short x,z;unsigned char facing;};
#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Group {float position[2],previous[2],target[2],direction;unsigned char state[48];DW2_REL32(struct Definition) definition;};
#else
struct Group {float position[2],previous[2],target[2],direction;unsigned char state[48];struct Definition *definition;};
#endif
#else
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Group {float position[2],previous[2],target[2];unsigned char state[52];DW2_REL32(struct Definition) definition;};
#else
struct Group {float position[2],previous[2],target[2];unsigned char state[52];struct Definition *definition;};
#endif
#endif
struct MainData {unsigned char state[0x3e38],player;};
extern struct MainData maindata;
extern struct Group group_info[510];
static __inline__ struct Group *PlayerGroup(struct Group *groups,unsigned index){return groups+index;}
#if DW2_REGION >= DW2_REGION_US
void init_player_pos(struct Vector *position,struct Vector *rotation){
 position->x=PlayerGroup(group_info,maindata.player)->position[0];
 position->y=0.0f;
 position->z=PlayerGroup(group_info,maindata.player)->position[1];
 position->w=1.0f;
 rotation->y=PlayerGroup(group_info,maindata.player)->direction;
}
#else
void init_player_pos(struct Vector *position,struct Vector *rotation){
 float angle;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 position->x=DW2_REL(PlayerGroup(group_info,maindata.player)->definition)->x*100.0f;
#else
 position->x=PlayerGroup(group_info,maindata.player)->definition->x*100.0f;
#endif
 position->y=0.0f;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 position->z=DW2_REL(PlayerGroup(group_info,maindata.player)->definition)->z*100.0f;
#else
 position->z=PlayerGroup(group_info,maindata.player)->definition->z*100.0f;
#endif
 position->w=1.0f;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 angle=DW2_REL(PlayerGroup(group_info,maindata.player)->definition)->facing*45.0f*3.14159265358979323846f/180.0f;
#else
 angle=PlayerGroup(group_info,maindata.player)->definition->facing*45.0f*3.14159265358979323846f/180.0f;
#endif
 if(angle>3.14159265358979323846f)angle=angle-6.28318530717958647692f;
 else if(angle<=-3.14159265358979323846f)angle=angle+6.28318530717958647692f;
 rotation->y=angle;
}
#endif
