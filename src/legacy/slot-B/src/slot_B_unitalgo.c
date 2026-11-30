#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "mods.h"   /* the PC build's Modifications (PC only: a legacy unit has no include path) */
#endif
typedef struct Unit{unsigned char pad[0x14];unsigned char active;unsigned char pad2[6];unsigned char kind,flag1,flag2;unsigned char pad3[0x82];float pos[4];unsigned char pad4[0x130];unsigned char hidden;unsigned char pad5[3];int state,pad6;short timer1,timer2;unsigned char tail[0x60];}Unit;
typedef struct Group{Unit unit[9];unsigned char side,pad;short index;unsigned short disabled;unsigned char tail[10];}Group;
typedef struct GroupInfo{unsigned char data[80];}GroupInfo;
extern GroupInfo group_info[2][255];extern unsigned int gGameMode;
extern void player_algo_manual(Unit*,GroupInfo*,Group*),unit_algo_one(Unit*,GroupInfo*,Group*),player_isolation_check_and_mes(GroupInfo*,Unit*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: ENABLE SOME CPU FEATURES (0x23bd38): the player's unit is run by the routine of the others */
void unit_algo(Group*g){GroupInfo*info=&group_info[g->side][g->index];Unit*u=g->unit;int i;for(i=0;i<9;i++,u++){if(u->kind==144&&MOD_PICK(CPU_FEATURES,!u->active,0)){if(!(gGameMode&0x3e0)){player_algo_manual(u,info,g);player_isolation_check_and_mes(info,u);}}else{if(!(gGameMode&0x3e0))unit_algo_one(u,info,g);else{u->timer1=0;u->timer2=0;u->state=0;}}}}
#else
void unit_algo(Group*g){GroupInfo*info=&group_info[g->side][g->index];Unit*u=g->unit;int i;for(i=0;i<9;i++,u++){if(u->kind==144&&!u->active){if(!(gGameMode&0x3e0)){player_algo_manual(u,info,g);player_isolation_check_and_mes(info,u);}}else{if(!(gGameMode&0x3e0))unit_algo_one(u,info,g);else{u->timer1=0;u->timer2=0;u->state=0;}}}}
#endif
