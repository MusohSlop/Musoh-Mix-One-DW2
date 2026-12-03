#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
typedef struct Leader{unsigned char pad[0x12];unsigned char state,kind;}Leader;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Group{unsigned char pad[0x30];unsigned char side,state,mode;unsigned char pad2[25];DW2_REL32(Leader) leader;}Group;
#else
typedef struct Group{unsigned char pad[0x30];unsigned char side,state,mode;unsigned char pad2[25];Leader*leader;}Group;
#endif
extern void spart_move_algo_normal(Group*,int),common_algo_normal(Group*,int),guard_algo_normal(Group*,int),common_algo_attack(Group*,int),common_algo_battle(Group*,int),common_algo_retreat(Group*,int),guard_algo_retreat(Group*,int),evacuate_algo(Group*,int),change_to_normal(Group*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void group_algo(Group*g){int side=g->side^1;switch(g->state){case 0:if(DW2_REL(g->leader)->kind==3)spart_move_algo_normal(g,side);else if(!g->mode||DW2_REL(g->leader)->state==1||DW2_REL(g->leader)->state==3||DW2_REL(g->leader)->state==6)common_algo_normal(g,side);else if(DW2_REL(g->leader)->state==2||DW2_REL(g->leader)->state==7||DW2_REL(g->leader)->state==5||DW2_REL(g->leader)->state==4||DW2_REL(g->leader)->state==8)guard_algo_normal(g,side);break;case 1:common_algo_attack(g,side);break;case 2:common_algo_battle(g,side);break;case 3:if(!g->mode||DW2_REL(g->leader)->kind==3||DW2_REL(g->leader)->state==1||DW2_REL(g->leader)->state==3||DW2_REL(g->leader)->state==6)common_algo_retreat(g,side);else if(DW2_REL(g->leader)->state==2||DW2_REL(g->leader)->state==5||DW2_REL(g->leader)->state==7||DW2_REL(g->leader)->state==4||DW2_REL(g->leader)->state==8)guard_algo_retreat(g,side);break;case 4:evacuate_algo(g,side);break;}if(g->state!=4)change_to_normal(g);}
#else
void group_algo(Group*g){int side=g->side^1;switch(g->state){case 0:if(g->leader->kind==3)spart_move_algo_normal(g,side);else if(!g->mode||g->leader->state==1||g->leader->state==3||g->leader->state==6)common_algo_normal(g,side);else if(g->leader->state==2||g->leader->state==7||g->leader->state==5||g->leader->state==4||g->leader->state==8)guard_algo_normal(g,side);break;case 1:common_algo_attack(g,side);break;case 2:common_algo_battle(g,side);break;case 3:if(!g->mode||g->leader->kind==3||g->leader->state==1||g->leader->state==3||g->leader->state==6)common_algo_retreat(g,side);else if(g->leader->state==2||g->leader->state==5||g->leader->state==7||g->leader->state==4||g->leader->state==8)guard_algo_retreat(g,side);break;case 4:evacuate_algo(g,side);break;}if(g->state!=4)change_to_normal(g);}
#endif
