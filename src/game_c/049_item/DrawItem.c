#include "049_item.h"
#include "region.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif
#if DW2_PAL
#define ITEM_FADE 100 /* PAL: 120 frames x 5/6 */
#else
#define ITEM_FADE 120
#endif

static void *pgItemModelData = 0;
static ItemBuf gItemBuf[64];

void DrawItem(void)
{
    u_long64 data[2];
    void *packet;
    ItemBuf *item;
    float scale;
    int i;

    disp_item_shadow();
    packet = gVif1Packet[ITEM_DBUF_ID];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    d2_open_inline();                   /* (the block the frame held: TEST_2, TEXA) */
    d2_tag(0, 0);
    d2_ad(72, 0x5000d);
    d2_ad(59, 0x8000008080ULL);
    d2_tag_end();
    d2_close(packet);
    item = gItemBuf;
    for (i = 63; i >= 0; i--, item++) {
        if (!item->active)
            continue;
        if (item->holder)
            continue;
        if (bInViewVolume(item->pos)) {
            if (item->timer >= ITEM_FADE) {
                data[0] = 136;
                scale = 128.0f;
            } else {
                data[0] = 68;
                scale = item->timer * 128.0f / ITEM_FADE;
            }
            d2_open_inline();           /* (ALPHA_2) */
            d2_tag(0, 0);
            d2_ad(67, data[0]);
            d2_tag_end();
            d2_close(packet);
            draw_model2(packet, pgItemModelData, *(int *)item->active, item, scale);
            item->f5e = 1;
        } else {
            item->f5e = 0;
#else
    sceVif1PkCnt(packet, 0);
    sceVif1PkAlign(packet, 2, 0);
    sceVif1PkAddCode(packet, 0x11000000);
    sceVif1PkAlign(packet, 2, 3);
    sceVif1PkOpenDirectCode(packet, 0);
    data[0] = 0x1000000000008002ULL;
    data[1] = 14;
    sceVif1PkAddDirectDataN(packet, data, 1);
    data[0] = 0x5000d;
    data[1] = 72;
    sceVif1PkAddDirectDataN(packet, data, 1);
    data[0] = 0x8000008080ULL;
    data[1] = 59;
    sceVif1PkAddDirectDataN(packet, data, 1);
    sceVif1PkCloseDirectCode(packet);
    sceVif1PkTerminate(packet);
    item = gItemBuf;
    for (i = 63; i >= 0; i--, item++) {
        if (!item->active)
            continue;
        if (item->holder)
            continue;
        if (bInViewVolume(item->pos)) {
            sceVif1PkCnt(packet, 0);
            sceVif1PkAlign(packet, 2, 0);
            sceVif1PkAlign(packet, 2, 3);
            sceVif1PkOpenDirectCode(packet, 0);
            data[0] = 0x1000000000008001ULL;
            data[1] = 14;
            sceVif1PkAddDirectDataN(packet, data, 1);
            if (item->timer >= ITEM_FADE) {
                data[0] = 136;
                scale = 128.0f;
            } else {
                data[0] = 68;
                scale = item->timer * 128.0f / ITEM_FADE;
            }
            data[1] = 67;
            sceVif1PkAddDirectDataN(packet, data, 1);
            sceVif1PkCloseDirectCode(packet);
            sceVif1PkTerminate(packet);
            draw_model2(packet, pgItemModelData, *(int *)item->active, item, scale);
            item->f5e = 1;
        } else {
            item->f5e = 0;
#endif
        }
    }
}
