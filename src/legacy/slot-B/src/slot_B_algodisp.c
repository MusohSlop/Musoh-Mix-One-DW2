#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "field_slots.h"   /* EVERY UNIT DRAWN: a slot of up to 16 bits */
#else
#define DW2_SLOT(lv) (lv)          /* the PS2: the byte (a legacy unit has no include path) */
#define DW2_SLOT_SET(lv, v) ((lv) = (v))
#define DW2_FIELD_SLOTS 145
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Unit{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char pad[0x14];unsigned char active;unsigned char pad2[6];unsigned char kind,flag1,flag2;unsigned char pad3[82]; void *dw2_p70; void *dw2_p74; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; unsigned char dw2_pad3_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_pad3_8c_90[16];float pos[4];unsigned char pad4[96]; void *dw2_p110[3]; unsigned char dw2_pad4_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad4_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad4_1a0[64];unsigned char hidden;unsigned char pad5[27]; void *dw2_p1fc; unsigned char dw2_pad5_200[28]; void *dw2_p21c; unsigned char dw2_pad5_220[48];}Unit;
#else
typedef struct Unit{unsigned char pad[0x14];unsigned char active;unsigned char pad2[6];unsigned char kind,flag1,flag2;unsigned char pad3[0x82];float pos[4];unsigned char pad4[0x130];unsigned char hidden;unsigned char pad5[0x6f];}Unit;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Group{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));Unit unit[9];unsigned char side,pad;short index;unsigned short disabled;unsigned char tail[6]; void *dw2_p14dc;}Group;
#else
typedef struct Group{Unit unit[9];unsigned char side,pad;short index;unsigned short disabled;unsigned char tail[10];}Group;
#endif
extern Group*unit_group;
extern int bInViewVolumeXZ(const float*);
extern void SetDispList(Unit*,int);
void algo_disp_check(void){int i,j;Group*g=unit_group;for(i=0;i<DW2_FIELD_SLOTS;i++,g++){if(!g->disabled&&g->index<255){Unit*u=g->unit;for(j=0;j<9;j++,u++){if((u->kind!=144||u->active)&&(!u->flag1||u->flag2)&&!u->hidden){int v=bInViewVolumeXZ(u->pos);if(v)SetDispList(u,v);}}}}}
