typedef unsigned long long U64;
extern float vFlareStq[8][4][4];
extern unsigned uiFlareSize[16][2];
extern "C" unsigned fptoui(float);
unsigned *_SetFlareScreenPacket(unsigned *pkt, int id, int x, int y, int alpha)
{
    U64 *p;
    float *uv;
    float w = 256.0f;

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
}
