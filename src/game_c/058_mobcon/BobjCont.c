#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
#include "ee_macros.h"
#include "058_mobcon.h"

extern Bobj *pBobjHead;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void SetItem(int, float *, int, __INTPTR_TYPE__);   /* (the unit that drops it: 0 here) */
#else
extern void SetItem(int, float *, int, int);
#endif
extern void msSeOn3D(unsigned int, unsigned int, unsigned char, float *);

/* Inline copy of SetFragment. */
static __inline__ void mobcon_set_fragment(FragEntry *frag, int count, MobjVector base,
                                           MobjVector *pos, int stride, int index)
{
    MobjVector bounds = {20.0f, 20.0f, 20.0f, 1.0f};
    MobjVector rot;
    Gobj *gobj;
    int i;

    memset(rot, 0, 16);
    if (frag) {
        frag += index;
        for (i = 0; i < count; i++) {
            gobj = frag->gobj;
            if (!frag->active) {
                frag->active = 1;
                frag->generation++;
                frag->index = index;
                SetTableState(frag->table, index);
                gobj->gap18[2] = 128;
                gobj->attr &= ~0x20000U;
                ee_vadd_xyzw(gobj->pos, pos[i], base);
                ee_copy16(gobj->rot, rot);
                ee_copy16(gobj->min, base);
                ee_copy16(gobj->max, base);
                ee_vadd_xyzw(gobj->max, gobj->max, bounds);
                ee_vsub_xyzw(gobj->min, gobj->min, bounds);
                ResetGobjPos(gobj);
            }
            frag += stride;
        }
    }
}

void BobjCont(void)
{
    Bobj *bobj;
    Cobj *cobj;
    Gobj *gobj;
    int index;
    /* FAKEMATCH: a constant local instead of the literal 1200. It adds one insn before gcse
       (PRE hash table 181 -> 183 buckets), which numbers the pot stride, base and box stride
       pseudos in the original spill-slot order; gcse propagates the constant back. */
    int item_range = MOBCON_HZ(1200, 1000);

    for (bobj = pBobjHead; bobj; bobj = bobj->next) {
        switch (bobj->flag) {
        case 0:
            if (mobcon_check_event_flag(bobj->type)) {
                cobj = bobj->cobj;
                gobj = cobj->gobj;
                cobj->flags |= 1;
                gobj->attr &= ~0x20000;
                bobj->flag = 1;
            }
            break;
        case 2:
            cobj = bobj->cobj;
            gobj = cobj->gobj;
            gobj->attr |= 0x20000;
            switch (bobj->kind) {
            case 0:
                index = mobcon_get_free_frag_box();
                if (index != -1) {
                    mobcon_init_fragment(pFragBoxHead, index, fragBoxAc, fragBoxRot, 16, fragBoxNum / 16);
                    mobcon_set_fragment(pFragBoxHead, 16, gobj->pos, fragBoxOffset, fragBoxNum / 16, index);
                }
                msSeOn3D(0, 24, 60, gobj->pos);
                break;
            case 1:
                index = mobcon_get_free_frag_pot();
                if (index != -1) {
                    mobcon_init_fragment(pFragPotHead, index, fragPotAc, fragPotRot, 8, fragPotNum / 8);
                    mobcon_set_fragment(pFragPotHead, 8, gobj->pos, fragPotOffset, fragPotNum / 8, index);
                }
                msSeOn3D(0, 25, 60, gobj->pos);
                break;
            }
            bobj->active = 0;
            if (gobj->gap11[0] < MOBCON_ITEM_NONE)
                SetItem(gobj->gap11[0], gobj->pos, MOD_PICK(ITEMS_60S, item_range, 3600), 0);   /* (0x29d368) */
            bobj->count = 0;
            bobj->flag = 3;
            break;
        case 1:
            break;
        case 3:
            if (bobj->count++ >= 31) {
                cobj = bobj->cobj;
                bobj->flag = 4;
                cobj->flags &= ~1;
            }
            break;
        case 4:
            break;
        }
    }
}
