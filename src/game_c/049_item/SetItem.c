/* SetItem: from the SDK-assisted proof slot-C/C316_typelastsource (sdk_copy.h redirected to ee_macros.h). */
#include "ee_macros.h"
#include "region.h"

/* US (SLUS_200.79): 25 item kinds (JP 24). */
#if DW2_REGION >= DW2_REGION_US
#define SETITEM_KINDS 25
#else
#define SETITEM_KINDS 24
#endif
typedef unsigned int u128 __attribute__((mode(TI)));
typedef struct { int unknown, amount; void (*apply)(int,void*); } ItemData;
typedef struct {
    unsigned char prefix[0x40];
    u128 position;
    int timer;
    float radius,height;
    short param, field5e;
    ItemData *data;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    __INTPTR_TYPE__ flags;          /* PC (64-bit): the unit that dropped it (ItemBuf's holder at 0x68) */
    int type,ground;
#else
    int flags,type,ground;
#endif
    unsigned char tail[0x370];
} Item;
extern Item gItemBuf[64];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && DW2_REGION >= DW2_REGION_US
extern ItemData gItemData[25];  /* Entry 24 is the battle save pickup. */
#else
extern ItemData gItemData[24];
#endif
extern float get_height2(u128*,u128*,int*,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the units that drop an item pass themselves here (the item keeps the low word, as the PS2 did) */
int SetItem(unsigned int type,const u128 *position,int param,__INTPTR_TYPE__ flags)
#else
int SetItem(unsigned int type,const u128 *position,int param,int flags)
#endif
{
    int i;
    Item *item;
    u128 pos;
    if (type>=SETITEM_KINDS) return 0;
    item=gItemBuf;
    for (i=0;i<64;i++,item++) if (!item->data) break;
    if (i<64) {
        sdk_copy16(&item->position,position);
        {float height=get_height2(&item->position,&pos,&item->ground,0);
        item->height=height;}
        item->radius=20.0f;
        item->data=&gItemData[type];
        item->flags=flags;
        item->param=param;
        item->timer=0;
        item->type=type;
        return 1;
    }
    return 0;
}
