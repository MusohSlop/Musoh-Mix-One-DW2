#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "mods.h"   /* the PC build's Modifications (PC only: a legacy unit has no include path) */
#endif
typedef struct Leader{unsigned char pad[0x12];unsigned char state,kind,pad2,target;}Leader;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Group{unsigned char pad[0x30];unsigned char side,state,mode;unsigned char pad2[6];unsigned char inactive;unsigned char pad3[18];DW2_REL32(Leader) leader;}Group;
#else
typedef struct Group{unsigned char pad[0x30];unsigned char side,state,mode;unsigned char pad2[6];unsigned char inactive;unsigned char pad3[18];Leader*leader;}Group;
#endif
extern Group group_info[2][255];extern unsigned char maindata[];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: ARMY ADVANCE (0x23cfe8): a group gives up its target whether that is beaten or not */
void change_to_normal(Group*g){if(DW2_REL(g->leader)->kind==3&&g->mode)DW2_REL(g->leader)->kind=0;switch(DW2_REL(g->leader)->state){case 1:case 6:if(DW2_REL(g->leader)->target&&group_info[g->side^1][DW2_REL(g->leader)->target].inactive){if(DW2_REL(group_info[g->side^1]->leader)->kind==1||DW2_REL(group_info[g->side^1]->leader)->kind==2)DW2_REL(g->leader)->target=maindata[0x3e38];else DW2_REL(g->leader)->target=0;}break;case 2:case 7:case 8:if(MOD_ON(ARMY_ADVANCE)||group_info[g->side^1][DW2_REL(g->leader)->target].inactive){DW2_REL(g->leader)->state=1;if(DW2_REL(group_info[g->side^1]->leader)->kind==1||DW2_REL(group_info[g->side^1]->leader)->kind==2)DW2_REL(g->leader)->target=maindata[0x3e38];else DW2_REL(g->leader)->target=0;}break;case 3:if(group_info[g->side][DW2_REL(g->leader)->target].inactive){DW2_REL(g->leader)->state=1;if(DW2_REL(group_info[g->side^1]->leader)->kind==1||DW2_REL(group_info[g->side^1]->leader)->kind==2)DW2_REL(g->leader)->target=maindata[0x3e38];else DW2_REL(g->leader)->target=0;}break;}}
#else
void change_to_normal(Group*g){if(g->leader->kind==3&&g->mode)g->leader->kind=0;switch(g->leader->state){case 1:case 6:if(g->leader->target&&group_info[g->side^1][g->leader->target].inactive){if(group_info[g->side^1]->leader->kind==1||group_info[g->side^1]->leader->kind==2)g->leader->target=maindata[0x3e38];else g->leader->target=0;}break;case 2:case 7:case 8:if(group_info[g->side^1][g->leader->target].inactive){g->leader->state=1;if(group_info[g->side^1]->leader->kind==1||group_info[g->side^1]->leader->kind==2)g->leader->target=maindata[0x3e38];else g->leader->target=0;}break;case 3:if(group_info[g->side][g->leader->target].inactive){g->leader->state=1;if(group_info[g->side^1]->leader->kind==1||group_info[g->side^1]->leader->kind==2)g->leader->target=maindata[0x3e38];else g->leader->target=0;}break;}}
#endif
