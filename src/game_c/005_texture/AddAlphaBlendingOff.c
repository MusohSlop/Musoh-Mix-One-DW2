#include "005_texture.h"

/* Three A+D pairs: ALPHA_1 (0x42), TEST_1 (0x49 = PABE), FBA_1 (0x4a). */
void AddAlphaBlendingOff(void *packet)
{
    GifTag tag;
    u64 *data;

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
}
