#include "005_texture.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif

/* One A+D pair: TEST_1 (0x47) = 0x5000f. */
void AddTest(void *packet)
{
    GifTag tag;
    u64 *data;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
{   /* (the GIF channel's block as the renderer's draws: TEST_1) */
    d2_open_inline();
    d2_tag(0, 0);
    d2_ad(0x47, 0x5000f);
    d2_tag_end();
    d2_close_gif(packet);
    (void)tag;
    (void)data;
}
#else
    sceGifPkCnt(packet, 0, 0, 0);
    tag.q = (u128){0};
    tag.b.eop = 1;
    tag.b.nreg = 1;
    tag.b.reg0 = 14;
    sceGifPkOpenGifTag(packet, tag.q);
    {
        u64 test = 0x5000f;
        data = *(u64 **)packet;
        data[1] = 0x47;
        data[0] = test;
    }
    sceGifPkReserve(packet, 4);
    sceGifPkCloseGifTag(packet);
    sceGifPkTerminate(packet);
#endif
}
