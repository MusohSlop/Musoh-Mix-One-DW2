#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "region.h"
#if DW2_PAL
#define FR(n) ((n) * 5 / 6) /* 60 Hz frame count at 50 Hz */
#else
#define FR(n) (n)
#endif
typedef struct Leader{unsigned char pad[0x11];unsigned char type,state;}Leader;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Group{unsigned char pad[0x31];unsigned char state,pad2,target;unsigned char pad3[2];unsigned char direction,pad4[2],inactive;unsigned char pad5[2];unsigned short time;unsigned char pad6[14];DW2_REL32(Leader) leader;}Group;
#else
typedef struct Group{unsigned char pad[0x31];unsigned char state,pad2,target;unsigned char pad3[2];unsigned char direction,pad4[2],inactive;unsigned char pad5[2];unsigned short time;unsigned char pad6[14];Leader*leader;}Group;
#endif
typedef struct Influence{unsigned char data[16];}Influence;
extern Group group_info[2][255];extern Influence*enemy_for_check;
extern int check_influence(Group*,Influence*,int),get_move_target(Group*,Group*,int),check_start_battle(Group*,int,int);
extern void move_to_target(Group*,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void common_algo_attack(Group*g,int side){Group*t=&group_info[side][g->target];int reset=0;if(!t->inactive&&check_influence(g,enemy_for_check+g->target,0)){if(get_move_target(g,t,0)){if(DW2_REL(g->leader)->state!=4)move_to_target(g,t->direction);}else{if(DW2_REL(g->leader)->type!=2&&DW2_REL(g->leader)->type!=3)reset=1;}}else reset=1;if(reset)g->state=0;if(check_start_battle(g,side,0)){g->state=2;g->time=FR(240);}}
#else
void common_algo_attack(Group*g,int side){Group*t=&group_info[side][g->target];int reset=0;if(!t->inactive&&check_influence(g,enemy_for_check+g->target,0)){if(get_move_target(g,t,0)){if(g->leader->state!=4)move_to_target(g,t->direction);}else{if(g->leader->type!=2&&g->leader->type!=3)reset=1;}}else reset=1;if(reset)g->state=0;if(check_start_battle(g,side,0)){g->state=2;g->time=FR(240);}}
#endif
