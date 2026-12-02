#include "005_texture.h"

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: as its callers pass them: the CLUT address as the u64 it is in gulTexData (the EE read its low word) and
   where LoadClut0ToAdr writes the next address */
u64 load_color_to_adr(char *data, u64 n64, u64 tex0, u64 *adr)
#else
u64 load_color_to_adr(char *data, int n, u64 tex0, int adr)
#endif
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    int n = (int)n64;
#endif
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
