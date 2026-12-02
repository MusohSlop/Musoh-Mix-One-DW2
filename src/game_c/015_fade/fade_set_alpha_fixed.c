#include "015_fade.h"

void fade_set_alpha_fixed(void *pk, int id, int alpha)
{
    SetAlphaEnv(fade_buff_NoPri[id].alpha, 3, 128, 128, 1);
    /* through the tile address: the original indexes from &tile, not the packet */
    (&fade_buff_NoPri[id].tile)->rgbaq = ((u64)alpha << 24) | 0x100808080ULL;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    fade_record(pk, &fade_buff_NoPri[id]);
#else
    sceVif1PkRef(pk, &fade_buff_NoPri[id], 11, 0, 0, 0);
#endif
}
