#include "ee_macros.h"
#include "058_mobcon.h"

void SetFragment(void *data, int count, MobjVector base,
                                           MobjVector *pos, int stride, int index)
{
    FragEntry *frag = data;
    MobjVector bounds = {20.0f, 20.0f, 20.0f, 1.0f};
    MobjVector rot;
    Gobj *gobj;
    int i;

    memset(rot, 0, 16);
    if (frag) {
        frag += index;
        for (i = 0; i < count; i++, frag += stride) {
            gobj = frag->gobj;
            if (!frag->active) {
                frag->active = 1;
                frag->generation++;
                frag->index = index;
                SetTableState(frag->table, index);
                gobj->attr &= ~0x20000U;
                gobj->gap18[2] = 128;
                ee_vadd_xyzw(gobj->pos, pos[i], base);
                ee_copy16(gobj->rot, rot);
                ee_copy16(gobj->min, base);
                ee_copy16(gobj->max, base);
                ee_vadd_xyzw(gobj->max, gobj->max, bounds);
                ee_vsub_xyzw(gobj->min, gobj->min, bounds);
                ResetGobjPos(gobj);
            }
        }
    }
}
