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
        if (ee_vu0_dist3d(picker->unit->pos, item->pos) < 110.0f) {
            msSeOn(8, 6, 127, 64, 60);
            SetItemResult(item->f68, picker->id);
            item->active = 0;
        }
    }
}
