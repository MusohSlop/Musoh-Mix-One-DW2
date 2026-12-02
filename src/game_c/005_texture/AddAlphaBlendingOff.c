#include "005_texture.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif

/* Three A+D pairs: ALPHA_1 (0x42), TEST_1 (0x49 = PABE), FBA_1 (0x4a). */
void AddAlphaBlendingOff(void *packet)
{
    GifTag tag;
    u64 *data;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
{   /* (the GIF channel's block as the renderer's draws: ALPHA_1, PABE, FBA_1) */
    d2_open_inline();
    d2_tag(0, 0);
    d2_ad(0x42, 0x8000000064ULL);
    d2_ad(0x49, 0);
    d2_ad(0x4a, 0);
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
        u64 alpha = 0x8000000064ULL;
        data = *(u64 **)packet;
        data[1] = 0x42;
        data[0] = alpha;
        data[3] = 0x49;
        data[2] = 0;
        data[5] = 0x4a;
        data[4] = 0;
    }
    sceGifPkReserve(packet, 12);
    sceGifPkCloseGifTag(packet);
    sceGifPkTerminate(packet);
#endif
}
