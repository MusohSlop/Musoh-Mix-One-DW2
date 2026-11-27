#include "ee_macros.h"
#include "049_item.h"
#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
/* PAL: the 60 Hz steps x 1.2f */
#define ITEM_SPIN 0.020943952724337578f /* 0x3cab92a7, one ulp above 1.2 x the US step */
#define ITEM_FALL 1.2f
#else
#define ITEM_SPIN 0.01745329238474369f
#define ITEM_FALL 1.0f
#endif

static ItemBuf gItemBuf[64];

void MoveItem(void)
{
    ItemVector normal;
    ItemBuf *item = gItemBuf;
    float floor;
    int i;

    for (i = 0; i < 64; i++, item++) {
        if (!item->active)
            continue;
        if (item->holder) {
            ItemHolder *holder = item->holder;
            if (!holder->alive || holder->busy)
                continue;
            ee_copy16(item->pos, holder->pos);
            item->ground = get_height2(item->pos, normal, &item->f6c, 0);
            item->holder = 0;
            continue;
        }
        if (item->timer != -1) {
            if (--item->timer <= 0) {
                item->active = 0;
                continue;
            }
        }
        if (maindata[16017] == 4)
            item->ground = get_height2(item->pos, normal, &item->f6c, 0);
        item->roty += ITEM_SPIN;
        if (item->roty >= 3.1415927410125732f)
            item->roty -= 6.2831854820251465f;
        floor = item->ground - 50.0f;
        item->pos[1] -= item->vy;
        if (item->pos[1] >= floor) {
            if (item->vy < -0.2f)
                item->vy = -0.2f;
            if (item->pos[1] >= floor + 30.0f)
                item->vy = 0.2f;
            else if (item->pos[1] <= floor)
                item->vy = -0.2f;
            item->pos[1] -= item->vy;
        } else {
            item->vy -= ITEM_FALL;
        }
        ee_unit_matrix(item->matrix);
        ee_vu0_rot_matrix_y(item->matrix, item->matrix, item->roty);
        TransMatrix(item->matrix, item->pos);
    }
}
