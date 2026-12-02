#include "015_fade.h"

void fade_set_alpha(void *pk, int id)
{
    unsigned char alpha;

    if (fade_data[2])
        alpha = 255 - fade_data[0] * 255 / fade_data[1];
    else
        alpha = fade_data[0] * 255 / fade_data[1];
    if (fade_data[3])
        SetAlphaEnv(fade_buff[id].alpha, 1, 128, 128, 1);
    else
        SetAlphaEnv(fade_buff[id].alpha, 3, 128, 128, 1);
    /* through the tile address: the original indexes from &tile, not the packet */
    (&fade_buff[id].tile)->rgbaq = ((u64)alpha << 24) | 0x100808080ULL;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    fade_record(pk, &fade_buff[id]);
#else
    sceVif1PkRef(pk, &fade_buff[id], 11, 0, 0, 0);
#endif
}
