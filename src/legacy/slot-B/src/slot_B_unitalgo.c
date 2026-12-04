#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "mods.h"   /* the PC build's Modifications (PC only: a legacy unit has no include path) */
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Unit{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char pad[0x14];unsigned char active;unsigned char pad2[6];unsigned char kind,flag1,flag2;unsigned char pad3[82]; void *dw2_p70; void *dw2_p74; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; unsigned char dw2_pad3_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_pad3_8c_90[16];float pos[4];unsigned char pad4[96]; void *dw2_p110[3]; unsigned char dw2_pad4_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad4_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad4_1a0[64];unsigned char hidden;unsigned char pad5[3];int state,pad6;short timer1,timer2;unsigned char tail[12]; void *dw2_p1fc; unsigned char dw2_tail_200[28]; void *dw2_p21c; unsigned char dw2_tail_220[48];}Unit;
#else
typedef struct Unit{unsigned char pad[0x14];unsigned char active;unsigned char pad2[6];unsigned char kind,flag1,flag2;unsigned char pad3[0x82];float pos[4];unsigned char pad4[0x130];unsigned char hidden;unsigned char pad5[3];int state,pad6;short timer1,timer2;unsigned char tail[0x60];}Unit;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Group{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));Unit unit[9];unsigned char side,pad;short index;unsigned short disabled;unsigned char tail[6]; void *dw2_p14dc;}Group;
#else
typedef struct Group{Unit unit[9];unsigned char side,pad;short index;unsigned short disabled;unsigned char tail[10];}Group;
#endif
typedef struct GroupInfo{unsigned char data[80];}GroupInfo;
extern GroupInfo group_info[2][255];extern unsigned int gGameMode;
extern void player_algo_manual(Unit*,GroupInfo*,Group*),unit_algo_one(Unit*,GroupInfo*,Group*),player_isolation_check_and_mes(GroupInfo*,Unit*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: ENABLE SOME CPU FEATURES (0x23bd38): the player's unit is run by the routine of the others */
void unit_algo(Group*g){GroupInfo*info=&group_info[g->side][g->index];Unit*u=g->unit;int i;for(i=0;i<9;i++,u++){if(u->kind==144&&MOD_PICK(CPU_FEATURES,!u->active,0)){if(!(gGameMode&0x3e0)){player_algo_manual(u,info,g);player_isolation_check_and_mes(info,u);}}else{if(!(gGameMode&0x3e0))unit_algo_one(u,info,g);else{u->timer1=0;u->timer2=0;u->state=0;}}}}
#else
void unit_algo(Group*g){GroupInfo*info=&group_info[g->side][g->index];Unit*u=g->unit;int i;for(i=0;i<9;i++,u++){if(u->kind==144&&!u->active){if(!(gGameMode&0x3e0)){player_algo_manual(u,info,g);player_isolation_check_and_mes(info,u);}}else{if(!(gGameMode&0x3e0))unit_algo_one(u,info,g);else{u->timer1=0;u->timer2=0;u->state=0;}}}}
#endif
