#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "field_slots.h"   /* EVERY UNIT DRAWN: a slot of up to 16 bits */
#else
#define DW2_SLOT(lv) (lv)          /* the PS2: the byte (a legacy unit has no include path) */
#define DW2_SLOT_SET(lv, v) ((lv) = (v))
#define DW2_FIELD_SLOTS 145
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "mods.h"   /* the PC build's Modifications (PC only: a legacy unit has no include path) */
#endif
typedef unsigned long long U64;
typedef union State{U64 packed;struct{unsigned char killer,killgroup,mode,p,dead,visible,p2[2];}b;}State;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Unit{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char p[8];signed char x,z;unsigned char p1[2];short hp;unsigned char p2[8],type,p3;State state;unsigned char p4[5],id,p5[7],ko,p6[2];unsigned short kills;unsigned char p7[0x16];unsigned int value;unsigned char p8[36]; void *dw2_p70;unsigned int*flags;unsigned char p9[0]; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84;void*horse;unsigned char p10[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_p10_90[128]; void *dw2_p110[3]; unsigned char dw2_dw2_p10_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_p10_90_120[128];char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); float pos[4];unsigned char p11[0x30];unsigned char airborne;unsigned char p12[27]; void *dw2_p1fc; unsigned char dw2_p12_200[28]; void *dw2_p21c; unsigned char dw2_p12_220[48];}Unit;
#else
typedef struct Unit{unsigned char p[8];signed char x,z;unsigned char p1[2];short hp;unsigned char p2[8],type,p3;State state;unsigned char p4[5],id,p5[7],ko,p6[2];unsigned short kills;unsigned char p7[0x16];unsigned int value;unsigned char p8[0x28];unsigned int*flags;unsigned char p9[0x10];void*horse;unsigned char p10[0x114];float pos[4];unsigned char p11[0x30];unsigned char airborne;unsigned char p12[0x6f];}Unit;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Units{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));Unit unit[9];unsigned char p,leader;short id;unsigned char p1[8]; void *dw2_p14dc;}Units;
#else
typedef struct Units{Unit unit[9];unsigned char p,leader;short id;unsigned char p1[12];}Units;
#endif
typedef struct Meta{unsigned char p[6],spawn,p1[9],type,p2,style;}Meta;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Group{unsigned char p[0x1e],x,z,p1[6],count,p2;short timer,leaderhp,total,hp;unsigned char side,mode,p3[3],index,p4[5],ko,p5[2];unsigned short kills;unsigned int value;unsigned char p6[8];DW2_REL32(Meta) meta;}Group;
#else
typedef struct Group{unsigned char p[0x1e],x,z,p1[6],count,p2;short timer,leaderhp,total,hp;unsigned char side,mode,p3[3],index,p4[5],ko,p5[2];unsigned short kills;unsigned int value;unsigned char p6[8];Meta*meta;}Group;
#endif
typedef struct Cell{unsigned char p[10],count[2],p1[4];}Cell;
extern Units*unit_group;extern unsigned int gGameMode;extern unsigned char field_wall_data[33][33];extern Cell map_info[256];
extern int rand(void),check_player_around_unit(Unit*);extern void set_situation_data(int,int,int,float,float),change_player_service_point(int),calc_army_morale_for_dead_unit(Group*,int,int),set_situation_morale_dead(Group*,int),close_io_field(Group*),KillHorse(void*),leader_change(Group*,Units*),set_and_change_unit_cnt(int,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void result_refrection_unit(Group*g){Units*units=&unit_group[DW2_SLOT(g->index)];Unit*u=units->unit;int i,total=0,count=0;g->leaderhp=u->hp;for(i=0;i<9;i++,u++){if(!u->state.b.dead){if(u->hp>0)total+=u->hp;else{u->state.b.dead=1;if(!DW2_REL(g->meta)->type&&i){if(!(rand()&3))set_situation_data(rand()%3+41,u->id,units->unit[0].id,u->pos[0],u->pos[2]);set_situation_data(40,u->id,0,u->pos[0],u->pos[2]);change_player_service_point(-500);}calc_army_morale_for_dead_unit(g,i,1);u->hp=0;if(units->leader==i){if((unsigned char)i==0){set_situation_morale_dead(g,unit_group[DW2_SLOT(units->unit[0].state.b.killgroup)].id);if(DW2_REL(g->meta)->style==5)close_io_field(g);if(DW2_REL(g->meta)->spawn&&!(rand()&1))
#else
void result_refrection_unit(Group*g){Units*units=&unit_group[g->index];Unit*u=units->unit;int i,total=0,count=0;g->leaderhp=u->hp;for(i=0;i<9;i++,u++){if(!u->state.b.dead){if(u->hp>0)total+=u->hp;else{u->state.b.dead=1;if(!g->meta->type&&i){if(!(rand()&3))set_situation_data(rand()%3+41,u->id,units->unit[0].id,u->pos[0],u->pos[2]);set_situation_data(40,u->id,0,u->pos[0],u->pos[2]);change_player_service_point(-500);}calc_army_morale_for_dead_unit(g,i,1);u->hp=0;if(units->leader==i){if((unsigned char)i==0){set_situation_morale_dead(g,unit_group[units->unit[0].state.b.killgroup].id);if(g->meta->style==5)close_io_field(g);if(g->meta->spawn&&!(rand()&1))
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
g->mode=MOD_PICK(GUARDS_STAY,4,0);   /* GUARDS DO NOT RETREAT (0x23ba70) */
#else
g->mode=4;
#endif
}if(g->mode==4)units->unit[units->leader].state.b.mode=5;}}if((u->state.packed&0xff00ff0000ULL)==0x50000ULL){if(!(gGameMode&0xf2)&&!check_player_around_unit(u)&&!u->airborne)goto remove_unit;if(field_wall_data[u->x*2+1][u->z*2+1]&4){if(!u->airborne&&(*u->flags&1)){remove_unit:u->state.b.killgroup=145;u->state.b.killer=9;u->hp=0;u->state.b.dead=1;if(u->type==4)KillHorse(u->horse);u->state.b.visible=0;}}}if(!u->state.b.dead){count++;continue;}}if(u->state.b.visible)count++;else if(units->leader==i)leader_change(g,units);}if(g->count!=count){map_info[g->x*16+g->z].count[g->side]-=g->count-count;set_and_change_unit_cnt(g->side,g->count-count);g->count=count;}if(total<g->total&&g->mode==3){g->mode=0;if(g->timer>3000)g->timer=3000;}g->hp=total;g->total=total;g->kills=units->unit[0].kills;g->ko=units->unit[0].ko;g->value=units->unit[0].value;}
