#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif
/* plane.cpp: build the packed GIF sprite that covers the screen for the sun dazzle. */
typedef unsigned long long U64;
struct Display { int width, height, x, y; };
extern Display *g_pDisplayInfo;

unsigned *_SetDazzleSprPacket(unsigned *pkt, int alpha)
{
    U64 *p;
    int xy[2][2] = {
        { g_pDisplayInfo->x - g_pDisplayInfo->width / 2, g_pDisplayInfo->y - g_pDisplayInfo->height / 2 },
        { g_pDisplayInfo->x + g_pDisplayInfo->width / 2, g_pDisplayInfo->y + g_pDisplayInfo->height / 2 }
    };
    int uv[2][2] = { { 0, 0 }, { 64, 64 } };

    if (alpha < 10)
        alpha = 10;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC: the sprite recorded into the opening's list (port/include/dw2_draw2d.h): SPRITE, textured, blended, by
       texels; RGBAQ, then UV and XYZF2 of two corners */
    (void)p;
    d2_list_begin();
    d2_direct();
    d2_tag(1, 0x156);
    d2_p_rgba(255, 255, 128, alpha);
    d2_p_uv(uv[0][0] << 4, uv[0][1] << 4);
    d2_p_xyzf(xy[0][0] << 5, xy[0][1] << 5, 0, 0);
    d2_p_uv(uv[1][0] << 4, uv[1][1] << 4);
    d2_p_xyzf(xy[1][0] << 5, xy[1][1] << 5, 0, 0);
    d2_tag_end();
    d2_list_end(pkt);
    return pkt;
#else
    *pkt++ = 0x10000006;
    *pkt++ = 0;
    *pkt++ = 0x13000000;
    *pkt++ = 0x50000006;
    p = (U64 *)pkt;
    *p++ = 0x50ab400000008001ULL;
    *p++ = 0x43431;
    pkt = (unsigned *)p;
    *pkt++ = 255;
    *pkt++ = 255;
    *pkt++ = 128;
    *pkt++ = alpha;
    *pkt++ = uv[0][0] << 4;
    *pkt++ = uv[0][1] << 4;
    *pkt++ = 0;
    *pkt++ = 0;
    *pkt++ = xy[0][0] << 5;
    *pkt++ = xy[0][1] << 5;
    *pkt++ = 0;
    *pkt++ = 0;
    *pkt++ = uv[1][0] << 4;
    *pkt++ = uv[1][1] << 4;
    *pkt++ = 0;
    *pkt++ = 0;
    *pkt++ = xy[1][0] << 5;
    *pkt++ = xy[1][1] << 5;
    *pkt++ = 0;
    *pkt++ = 0;
    return pkt;
#endif
}
