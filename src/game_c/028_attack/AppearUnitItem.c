#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
#include "region.h"
#if DW2_PAL
#define DW2_ITEM_LIFE 1000
#else
#define DW2_ITEM_LIFE 1200
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Unit{unsigned char p[0x14],active,p1[0x16],item,p2[3],level,p3[64]; void *dw2_p70; void *dw2_p74; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; unsigned char dw2_p3_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_p3_8c_90[128]; void *dw2_p110[3]; unsigned char dw2_p3_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_p3_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));float pos[4];}Unit;
#else
typedef struct Unit{unsigned char p[0x14],active,p1[0x16],item,p2[3],level,p3[0x170];float pos[4];}Unit;
#endif
extern int rand(void);extern void SetItem(int,float*,int,Unit*);
void AppearUnitItem(Unit*u){int item=u->item,base,value,limit;if(u->level<8&&item==255)return;if(item==255){base=(rand()%2)*4;if(!u->active){item=(u->level>>3)-1;if(item>3)item=3;}else item=0;item+=base;}else if(item<16){if(!u->active){base=item<8?0:item%4;limit=3-item%4;value=(u->level>>3)-base;if(value<0)value=0;if(value>limit)value=limit;item+=value;}}else if(u->active)item=(rand()%2)*4;SetItem(item,u->pos,MOD_PICK(ITEMS_60S,DW2_ITEM_LIFE,3600),u);   /* (0x23ebfc) */}
