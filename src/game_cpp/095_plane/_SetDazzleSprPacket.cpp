typedef unsigned long long U64;
struct Rect164 { int x0, y0, x1, y1; };
struct Display164 { int width, height, x, y; };
extern Display164 *g_pDisplayInfo;
static inline Rect164 ScreenRectangle()
{
    Rect164 r;
    r.x0 = g_pDisplayInfo->x - g_pDisplayInfo->width / 2;
    r.y0 = g_pDisplayInfo->y - g_pDisplayInfo->height / 2;
    r.x1 = g_pDisplayInfo->x + g_pDisplayInfo->width / 2;
    r.y1 = g_pDisplayInfo->y + g_pDisplayInfo->height / 2;
    return r;
}
unsigned *_SetDazzleSprPacket(unsigned *pkt, int alpha)
{
    Rect164 xy = ScreenRectangle();
    static const Rect164 full = { 0, 0, 64, 64 };
    Rect164 uv = full;
    U64 *p;
    unsigned *v;

    *pkt++ = 0x10000006;
    *pkt++ = 0;
    *pkt++ = 0x13000000;
    *pkt++ = 0x50000006;
    p = (U64 *)pkt;
    *p++ = 0x50ab400000008001ULL;
    *p++ = 0x43431;
    v = (unsigned *)p;
    v[1] = 255; v[2] = 128; v[3] = alpha > 9 ? alpha : 10;
    v[4] = uv.x0 << 4; v[0] = 255; v[5] = uv.y0 << 4; v[8] = xy.x0 << 5; v[9] = xy.y0 << 5;
    v[12] = uv.x1 << 4; v[13] = uv.y1 << 4; v[16] = xy.x1 << 5; v[17] = xy.y1 << 5;
    v[6] = 0; v[7] = 0; v[10] = 0; v[11] = 0; v[14] = 0; v[15] = 0; v[18] = 0; v[19] = 0;
    return v + 20;
}
