#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "field_slots.h"   /* EVERY UNIT DRAWN: a slot of up to 16 bits */
#else
#define DW2_SLOT(lv) (lv)          /* the PS2: the byte (a legacy unit has no include path) */
#define DW2_SLOT_SET(lv, v) ((lv) = (v))
#define DW2_FIELD_SLOTS 145
#endif
typedef unsigned char u8;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));u8 pad[25];u8 target;u8 gap[2];u8 dead;u8 rest[83]; void *dw2_p70; void *dw2_p74; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; u8 dw2_rest_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_rest_8c_90[128]; void *dw2_p110[3]; u8 dw2_dw2_dw2_rest_8c_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_dw2_rest_8c_90_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_rest_8c_1a0[92]; void *dw2_p1fc; u8 dw2_rest_200[28]; void *dw2_p21c; u8 dw2_rest_220[48];} Unit;
#else
typedef struct {u8 pad[25];u8 target;u8 gap[2];u8 dead;u8 rest[563];} Unit;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));Unit units[9];u8 side,selected;short id;unsigned short detached;u8 pad[6];u8*state;} Group;
#else
typedef struct {Unit units[9];u8 side,selected;short id;unsigned short detached;u8 pad[6];u8*state;} Group;
#endif
typedef struct {u8 pad[38];u8 active;u8 gap[3];short soldiers,wounded;u8 gap2[5];u8 target;u8 gap3;u8 group;u8 end[26];} Info;
extern Group *unit_group;
extern Info group_info[2][255];
extern void dead_check(Info*,int),set_from_unit_group(Info*,Group*);
extern int check_player_around(Info*);
void unit_to_group(Group*g){Info*p;if(g->detached||g->id>=255)return;p=&group_info[g->side][g->id];if(!p->active||(!g->state[18]&&p->soldiers<=0)){p->active=0;p->wounded=0;p->soldiers=0;g->id=255;g->detached=1;p->group=145;p->target=(u8)unit_group[DW2_SLOT(g->units[0].target)].id;if(!g->units[g->selected].dead)return dead_check(p,g->selected);else return dead_check(p,9);}if(check_player_around(p))return;if(!g->state[18])return;return set_from_unit_group(p,g);}
