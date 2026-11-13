#include "005_texture.h"

u64 load_color(char *data, int n, u64 tex0)
{
    int is8 = 0;
    int psm = (tex0 >> 20) & 0x3f;

    if (psm == 0x13)
        is8 = 1;
    return (tex0 & 0x1fffffffffULL) | (LoadClut0(data + 8, is8, 0, n) & 0xffffffe000000000ULL);
}
