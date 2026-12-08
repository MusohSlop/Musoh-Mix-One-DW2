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
typedef struct Unit{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char p[8];signed char bx,bz,cx,cz;unsigned char p1[9],side,p2[2],state,group,mode,p3[5],range,p4[0x1b];float distance,direction;unsigned char p5[44]; void *dw2_p70; void *dw2_p74; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; unsigned char dw2_p5_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_p5_8c_90[16];float pos[4];unsigned char p6[96]; void *dw2_p110[3]; unsigned char dw2_p6_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_p6_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_p6_1a0[92]; void *dw2_p1fc; unsigned char dw2_p6_200[28]; void *dw2_p21c; unsigned char dw2_p6_220[48];}Unit;
#else
typedef struct Unit{unsigned char p[8];signed char bx,bz,cx,cz;unsigned char p1[9],side,p2[2],state,group,mode,p3[5],range,p4[0x1b];float distance,direction;unsigned char p5[0x5c];float pos[4];unsigned char p6[0x1a0];}Unit;
#endif
typedef struct Meta{unsigned char p[0x12],style;}Meta;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Units{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));Unit unit[9];unsigned char p,leader;short id;unsigned char p1[8];Meta*meta;}Units;
#else
typedef struct Units{Unit unit[9];unsigned char p,leader;short id;unsigned char p1[8];Meta*meta;}Units;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Group{unsigned char p[0x31],mode,p1[0x1a];DW2_REL32(Meta) meta;}Group;
#else
typedef struct Group{unsigned char p[0x31],mode,p1[0x1a];Meta*meta;}Group;
#endif
extern int fptosi(float);extern void slave_move_to_form(Unit*,Units*),common_algo_battle1_unit(Group*,Unit*,Units*,int),common_algo_battle2_unit(Group*,Unit*,Units*,int);
static __inline__ void reset_mode(Unit*u,unsigned char mode){u->state=9;u->mode=mode;u->range=4;u->distance=1000000.0f;u->direction=0;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void slave_algo(Group*g,Unit*u,Units*units){int side;u->bx=fptosi(u->pos[0])/5000;u->bz=fptosi(u->pos[2])/5000;u->cx=fptosi(u->pos[0])/1000;u->cz=fptosi(u->pos[2])/1000;side=!u->side;if(g->mode==2){if(u->mode<2||u->mode>3){u->mode=2;DW2_SLOT_SET(u->group,DW2_SLOT(units->unit[units->leader].group));}}else{if(units->unit[units->leader].mode<2||units->unit[units->leader].mode==4||units->unit[units->leader].mode==5){reset_mode(u,units->unit[units->leader].mode);}else if((u->mode==4||u->mode==5)&&u->mode!=units->unit[units->leader].mode)u->mode=units->unit[units->leader].mode;}switch(u->mode){case 0:if(DW2_REL(g->meta)->style!=4)slave_move_to_form(u,units);break;case 1:if(DW2_REL(g->meta)->style!=4)slave_move_to_form(u,units);if(units->unit[units->leader].mode>=2&&units->unit[units->leader].mode<=3){DW2_SLOT_SET(u->group,DW2_SLOT(units->unit[units->leader].group));u->mode=2;}break;case 2:common_algo_battle1_unit(g,u,units,side);break;case 3:common_algo_battle2_unit(g,u,units,side);break;case 4:slave_move_to_form(u,units);break;case 5:slave_move_to_form(u,units);break;}}
#else
void slave_algo(Group*g,Unit*u,Units*units){int side;u->bx=fptosi(u->pos[0])/5000;u->bz=fptosi(u->pos[2])/5000;u->cx=fptosi(u->pos[0])/1000;u->cz=fptosi(u->pos[2])/1000;side=!u->side;if(g->mode==2){if(u->mode<2||u->mode>3){u->mode=2;DW2_SLOT_SET(u->group,DW2_SLOT(units->unit[units->leader].group));}}else{if(units->unit[units->leader].mode<2||units->unit[units->leader].mode==4||units->unit[units->leader].mode==5){reset_mode(u,units->unit[units->leader].mode);}else if((u->mode==4||u->mode==5)&&u->mode!=units->unit[units->leader].mode)u->mode=units->unit[units->leader].mode;}switch(u->mode){case 0:if(g->meta->style!=4)slave_move_to_form(u,units);break;case 1:if(g->meta->style!=4)slave_move_to_form(u,units);if(units->unit[units->leader].mode>=2&&units->unit[units->leader].mode<=3){DW2_SLOT_SET(u->group,DW2_SLOT(units->unit[units->leader].group));u->mode=2;}break;case 2:common_algo_battle1_unit(g,u,units,side);break;case 3:common_algo_battle2_unit(g,u,units,side);break;case 4:slave_move_to_form(u,units);break;case 5:slave_move_to_form(u,units);break;}}
#endif
