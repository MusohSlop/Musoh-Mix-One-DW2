typedef struct Motion{int pad;unsigned int end;}Motion;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): (as slot_B_useitem, the US copy of this unit) the frame at 0x50: its motion pointer at 0x90, motion id at 0xa8 */
typedef struct Unit{unsigned char p[12];short hp;unsigned char p1[2];short maxhp;unsigned char p2[16];unsigned char items;unsigned char p3[0x2d];float frame;unsigned char p4[4];float delta;unsigned char p5[__SIZEOF_POINTER__ == 8 ? 0x34 : 0x24];Motion*motion;unsigned char p6[__SIZEOF_POINTER__ == 8 ? 0x10 : 8];short id;}Unit;
#else
typedef struct Unit{unsigned char p[12];short hp;unsigned char p1[2];short maxhp;unsigned char p2[16];unsigned char items;unsigned char p3[0x2d];float frame;unsigned char p4[4];float delta;unsigned char p5[0x24];Motion*motion;unsigned char p6[8];short id;}Unit;
#endif
#include "region.h"
extern int rand(void);extern int fptosi(float);extern void SetItemResult(int,Unit*);
void unit_use_item(Unit*u){int used,r;if(u->id!=54&&u->id!=56)return;
#if DW2_PAL
/* Europe compares whole frames. */
if(fptosi(u->frame)<fptosi((float)u->motion->end-u->delta))return;
#else
if(u->frame!=(float)u->motion->end-u->delta)return;
#endif
used=0;if(u->hp<=u->maxhp/4&&(u->items&0x70)){if(u->items&0x10){u->items^=0x10;SetItemResult(1,u);used=1;}else if(u->items&0x20){u->items^=0x20;SetItemResult(2,u);used=1;}else if(u->items&0x40){u->items^=0x40;SetItemResult(3,u);used=1;}}else if(u->hp<=u->maxhp/2){if(u->items&3){r=rand()%100;if(u->items&1){if(r<25){SetItemResult(19,u);used=1;}else if(r<50&&(u->items&2)){SetItemResult(20,u);used=1;}}else if(r<25){SetItemResult(20,u);used=1;}}if(!used&&(u->items&0x70)){if(u->items&0x10){u->items^=0x10;SetItemResult(1,u);used=1;}else if(u->items&0x20){u->items^=0x20;SetItemResult(2,u);used=1;}else if(u->items&0x40){u->items^=0x40;SetItemResult(3,u);used=1;}}}if(!used&&(u->items&12)){r=rand()%1000;if(u->items&4){if(r<250)SetItemResult(0,u);else if(r<450&&(u->items&8))SetItemResult(1,u);}else if(r<200)SetItemResult(1,u);}}
