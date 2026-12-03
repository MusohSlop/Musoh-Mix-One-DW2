#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif
typedef unsigned long long U64;
extern float vFlareStq[8][4][4];
extern unsigned uiFlareSize[16][2];
extern "C" unsigned fptoui(float);
unsigned *_SetFlareScreenPacket(unsigned *pkt, int id, int x, int y, int alpha)
{
    U64 *p;
    float *uv;
    float w = 256.0f;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC: the sprite recorded into the opening's list (port/include/dw2_draw2d.h): SPRITE, textured, blended, by
       texels; RGBAQ, then UV and XYZF2 of two corners */
    (void)p;
    uv = vFlareStq[id][0];
    d2_list_begin();
    d2_direct();
    d2_tag(1, 0x156);
    d2_p_rgba(128, 255, 128, alpha);
    d2_p_uv(fptoui(uv[0] * w) << 4, fptoui(uv[1] * 128.0f) << 4);
    d2_p_xyzf((x - uiFlareSize[id][0] / 2) << 4, (y - uiFlareSize[id][1] / 2) << 4, 0, 0);
    d2_p_uv(fptoui(uv[12] * w) << 4, fptoui(uv[13] * 128.0f) << 4);
    d2_p_xyzf((x + uiFlareSize[id][0] / 2) << 4, (y + uiFlareSize[id][1] / 2) << 4, 0, 0);
    d2_tag_end();
    d2_list_end(pkt);
    return pkt;
#else
    *pkt++ = 0x10000006;
    *pkt++ = 0;
    *pkt++ = 0x13000000;
    *pkt++ = 0x50000006;
    uv = vFlareStq[id][0];
    p = (U64 *)pkt;
    *p++ = 0x50ab400000008001ULL;
    *p++ = 0x43431;
    pkt = (unsigned *)p;
    *pkt++ = 128;
    *pkt++ = 255;
    *pkt++ = 128;
    *pkt++ = alpha;
    *pkt++ = fptoui(uv[0] * w) << 4;
    *pkt++ = fptoui(uv[1] * 128.0f) << 4;
    *pkt++ = 0;
    *pkt++ = 0;
    *pkt++ = (x - uiFlareSize[id][0] / 2) << 4;
    *pkt++ = (y - uiFlareSize[id][1] / 2) << 4;
    *pkt++ = 0;
    *pkt++ = 0;
    *pkt++ = fptoui(uv[12] * w) << 4;
    *pkt++ = fptoui(uv[13] * 128.0f) << 4;
    *pkt++ = 0;
    *pkt++ = 0;
    *pkt++ = (x + uiFlareSize[id][0] / 2) << 4;
    *pkt++ = (y + uiFlareSize[id][1] / 2) << 4;
    *pkt++ = 0;
    *pkt++ = 0;
    return pkt;
#endif
}
