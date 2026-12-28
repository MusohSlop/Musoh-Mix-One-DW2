#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
#include "field_slots.h"   /* EVERY UNIT DRAWN: a slot of up to 16 bits (DW2_SLOT: the byte on the PS2) */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Unit{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char p0[0x14];unsigned char active,side,p1,type,killeractive,killergroup,p2,group;unsigned char p3[9];unsigned char charid;unsigned char p4[7];unsigned char ko50;unsigned char p5[2];unsigned short kills;unsigned char p6[0x16];int value;unsigned char p7[36]; void *dw2_p70; void *dw2_p74; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; unsigned char dw2_p7_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_p7_8c_90[128]; void *dw2_p110[3]; unsigned char dw2_dw2_dw2_p7_8c_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_dw2_p7_8c_90_120[128];char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); float pos[4];}Unit;
#else
typedef struct Unit{unsigned char p0[0x14];unsigned char active,side,p1,type,killeractive,killergroup,p2,group;unsigned char p3[9];unsigned char charid;unsigned char p4[7];unsigned char ko50;unsigned char p5[2];unsigned short kills;unsigned char p6[0x16];int value;unsigned char p7[0x154];float pos[4];}Unit;
#endif
typedef struct Meta{unsigned char p[0x10];unsigned char type;unsigned char p1[9];unsigned short value;}Meta;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_field_layout.h"
typedef struct Group {
    Unit leader;                    /* this Unit view ends after pos */
    Dw2FieldMemberTail tail;
    Dw2FieldMember followers[DW2_FIELD_MEMBERS - 1];
    unsigned char side, leader_slot;
    short id;                       /* group_info index */
    short inactive;
    unsigned char pad14d6[6];
    Meta *meta;
} Group;
DW2_FIELD_GROUP_VIEW(Group);
DW2_FIELD_CHECK(KillLeaderTail, DW2_FIELD_OFFSET(Group, tail, 0x1b0, 0x1e0));
DW2_FIELD_CHECK(KillGroupIndex, DW2_FIELD_OFFSET(Group, id, 0x14d2, 0x1712));
DW2_FIELD_CHECK(KillGroupData, DW2_FIELD_OFFSET(Group, meta, 0x14dc, 0x1720));
#else
typedef struct Group{Unit leader;unsigned char p[0x1322];short id;unsigned char p1[8];Meta*meta;}Group;
#endif
typedef struct Info{unsigned char p[0x33];unsigned char last;unsigned char p1[0x1c];}Info;
typedef struct Main{unsigned char p[0x3df0];int value;unsigned char p1[0x18];int flag;unsigned char p2[0x81];unsigned char mode;}Main;
extern Group*unit_group;extern Info group_info[2][255];extern Main maindata;extern void pc_ko_inclease(Unit*,Unit*),set_situation_kill_fifty(int,int,int,int,float*);
int kill_unit(Unit*u,Unit*v,int skip){float pos[2];if(u->side==v->side)return;if(!u->type){if(!skip&&u->kills+1<10000){u->kills++;u->ko50++;if(u->ko50>=50){if(!u->active){pos[0]=u->pos[0];pos[1]=u->pos[2];set_situation_kill_fifty(u->side,u->charid,u->type,u->kills,pos);}u->ko50-=50;}if(!u->active){pc_ko_inclease(u,v);if(!maindata.flag&&maindata.mode==1&&u->kills>=1000)maindata.flag=1;}}if(!u->active&&!v->active){Meta*m=unit_group[DW2_SLOT(v->group)].meta;if(m->type<5)maindata.value+=m->value;}}else{Unit*leader=&unit_group[DW2_SLOT(u->group)].leader;if(leader->type){if(!skip&&leader->kills+1<10000){leader->kills++;leader->ko50++;if(leader->ko50>=50){pos[0]=leader->pos[0];pos[1]=leader->pos[2];set_situation_kill_fifty(leader->side,leader->charid,leader->type,leader->kills,pos);leader->ko50-=50;}}if(!v->active)leader->value+=unit_group[DW2_SLOT(v->group)].meta->value;}}DW2_SLOT_SET(v->killergroup,DW2_SLOT(u->group));v->killeractive=MOD_PICK(CPU_KILL_MSG,u->active,1);   /* CPU KILL UNIT MESSAGE (0x233304): never the player's */if(!v->active){int off=unit_group[DW2_SLOT(v->group)].id*sizeof(Info)+v->side*sizeof(group_info[0]);((Info*)((char*)group_info+off))->last=unit_group[DW2_SLOT(u->group)].id;}}
