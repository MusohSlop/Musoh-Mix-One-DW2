#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define FR(n) ((n) * 5 / 6) /* 60 Hz frame count at 50 Hz */
#else
#define FR(n) (n)
#endif
typedef struct Leader{unsigned char pad[0x11];unsigned char type,state;}Leader;
typedef struct Group{unsigned char pad[0x31];unsigned char state,pad2,target;unsigned char pad3[2];unsigned char direction,pad4[2],inactive;unsigned char pad5[2];unsigned short time;unsigned char pad6[14];Leader*leader;}Group;
typedef struct Influence{unsigned char data[16];}Influence;
extern Group group_info[2][255];extern Influence*enemy_for_check;
extern int check_influence(Group*,Influence*,int),get_move_target(Group*,Group*,int),check_start_battle(Group*,int,int);
extern void move_to_target(Group*,int);
void common_algo_attack(Group*g,int side){Group*t=&group_info[side][g->target];int reset=0;if(!t->inactive&&check_influence(g,enemy_for_check+g->target,0)){if(get_move_target(g,t,0)){if(g->leader->state!=4)move_to_target(g,t->direction);}else{if(g->leader->type!=2&&g->leader->type!=3)reset=1;}}else reset=1;if(reset)g->state=0;if(check_start_battle(g,side,0)){g->state=2;g->time=FR(240);}}
