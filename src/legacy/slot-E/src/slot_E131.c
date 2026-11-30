#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "mods.h"   /* the PC build's Modifications (PC only: a legacy unit has no include path) */
#endif
extern int fptosi(float);
extern unsigned char weather[16][16];
int g_GetWeatherType(const float *position) {
    int x=fptosi(position[0]*0.0002f),z;
    if((unsigned int)x>=16)return 0;
    z=fptosi(position[2]*0.0002f);
    if((unsigned int)z>=16)return 0;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (MOD_VALUE(WEATHER)) return MOD_VALUE(WEATHER) - 1;   /* WEATHER (0x2b3964) */
#endif
    return weather[z][x];
}
