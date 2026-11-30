#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
#include "ee_macros.h"
#include "049_item.h"

static ItemBuf gItemBuf[64];

void GetItem(ItemPicker *picker)
{
    ItemBuf *item = gItemBuf;
    int i;

    for (i = 63; i >= 0; i--, item++) {
        if (!item->active)
            continue;
        if (item->holder)
            continue;
        /* PICK UP ITEMS MOUNTED (0x287f70): from 191 away, a rider's height */
        if (ee_vu0_dist3d(picker->unit->pos, item->pos) < MOD_PICK(MOUNTED_PICKUP, 110.0f, 191.0f)) {
            msSeOn(8, 6, 127, 64, 60);
            SetItemResult(item->f68, picker->id);
            item->active = 0;
        }
    }
}
