#include "005_texture.h"

u64 load_color_to_adr(char *data, int n, u64 tex0, int adr)
{
    int is8 = 0;
    u64 psm;
    data += 8;
    psm = (tex0 >> 20) & 0x3f;

    if (psm == 0x13)
        is8 = 1;
    else if (psm == 0x14)
        is8 = 0;
    return (tex0 & 0x1fffffffffULL) | (LoadClut0ToAdr(data, is8, 0, n, 2, adr) & 0xffffffe000000000ULL);
}
