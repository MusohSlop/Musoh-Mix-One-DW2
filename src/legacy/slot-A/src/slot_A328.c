struct Vector {float x,y,z,w;};
struct Definition {unsigned short x,z;unsigned char facing;};
struct Group {float position[2],previous[2],target[2];unsigned char state[52];struct Definition *definition;};
struct MainData {unsigned char state[0x3e38],player;};
extern struct MainData maindata;
extern struct Group group_info[510];
static __inline__ struct Group *PlayerGroup(struct Group *groups,unsigned index){return groups+index;}
void init_player_pos(struct Vector *position,struct Vector *rotation){
 float angle;
 position->x=PlayerGroup(group_info,maindata.player)->definition->x*100.0f;
 position->y=0.0f;
 position->z=PlayerGroup(group_info,maindata.player)->definition->z*100.0f;
 position->w=1.0f;
 angle=PlayerGroup(group_info,maindata.player)->definition->facing*45.0f*3.14159265358979323846f/180.0f;
 if(angle>3.14159265358979323846f)angle=angle-6.28318530717958647692f;
 else if(angle<=-3.14159265358979323846f)angle=angle+6.28318530717958647692f;
 rotation->y=angle;
}
