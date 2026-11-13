#include "ee_macros.h"
#include "049_item.h"

static ItemBuf gItemBuf[64];

/* Blocker: the original computes the distance with the VU0 DistVector3D sequence
   (lqc2 vf1/vf2, vsub vf3, vmuly/vmulz with vf31, vmula/vmadda, vsqrt Q,vf4x), which has no
   ee_macros.h primitive yet; the dot/sqrt primitives below are a stand-in. */
void GetItem(ItemPicker *picker)
{
    ItemVector delta;
    ItemBuf *item = gItemBuf;
    int i;

    for (i = 63; i >= 0; i--, item++) {
        if (!item->active)
            continue;
        if (item->holder)
            continue;
        ee_vsub_xyzw(delta, item->pos, picker->unit->pos);
        if (ee_vu0_sqrt(ee_vdot3(delta, delta)) < 110.0f) {
            msSeOn(8, 6, 127, 64, 60);
            SetItemResult(item->f68, picker->id);
            item->active = 0;
        }
    }
}
