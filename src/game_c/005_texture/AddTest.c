#include "005_texture.h"

/* One A+D pair: TEST_1 (0x47) = 0x5000f. */
void AddTest(void *packet)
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
        u64 test = 0x5000f;
        data = *(u64 **)packet;
        data[1] = 0x47;
        data[0] = test;
    }
    sceGifPkReserve(packet, 4);
    sceGifPkCloseGifTag(packet);
    sceGifPkTerminate(packet);
}
