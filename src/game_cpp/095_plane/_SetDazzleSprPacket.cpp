/* plane.cpp: send a packed GIF sprite for the dazzle overlay. */
typedef unsigned long long U64;

struct GifPackedRgbaq { unsigned r, g, b, a; };
struct GifPackedUv { unsigned u, v, reserved[2]; };
struct GifPackedXyzf2 { unsigned x, y, z, fog_and_adc; };
struct GifPackedSprite {
    GifPackedRgbaq rgbaq;
    GifPackedUv uv0;
    GifPackedXyzf2 xyz0;
    GifPackedUv uv1;
    GifPackedXyzf2 xyz1;
};

struct GifTag {
    U64 control, registers;
};

enum {
    SpriteRegisterCount = sizeof(GifPackedSprite) / 16,
    SpriteQwords = sizeof(GifTag) / 16 + SpriteRegisterCount,
    DmaCnt = 0x10000000,
    VifFlusha = 0x13000000,
    VifDirect = 0x50000000,
    GsSprite = 6,
    GsTexture = 1 << 4,
    GsAlphaBlend = 1 << 6,
    GsFixedUv = 1 << 8,
    GifRgbaq = 1,
    GifUv = 3,
    GifXyzf2 = 4
};

/* One complete loop with PRE set, followed by the packed register payloads. */
static const U64 SpriteTag = 1ULL | (1ULL << 15) | (1ULL << 46) |
    ((U64)(GsSprite | GsTexture | GsAlphaBlend | GsFixedUv) << 47) |
    ((U64)SpriteRegisterCount << 60);
static const U64 SpriteRegisters = GifRgbaq | (GifUv << 4) | (GifXyzf2 << 8) |
    (GifUv << 12) | (GifXyzf2 << 16);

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

    *pkt++ = DmaCnt | SpriteQwords;
    *pkt++ = 0;
    *pkt++ = VifFlusha;
    *pkt++ = VifDirect | SpriteQwords;
    GifTag *tag = reinterpret_cast<GifTag *>(pkt);
    /* FAKEMATCH: never & 2 is always 0. cse cannot fold it, so v stays opaque to cse1 and v->rgbaq.r
       and the return keep v as their base (the original's sw 0(v1) and addiu v0,v1,80). combine then
       folds it, so v is plain tag + 1 again by sched1, with its alias base intact. */
    int never = alpha != 0;
    GifPackedSprite *v = reinterpret_cast<GifPackedSprite *>(reinterpret_cast<char *>(tag + 1) + (never & 2));
    tag->control = SpriteTag;
    v->rgbaq.r = 255;
    v->xyz1.z = 0;
    tag->registers = SpriteRegisters;
    v->rgbaq.g = 255;
    v->uv1.reserved[1] = 0;
    v->uv0.u = uv.x0 << 4;
    v->rgbaq.a = alpha > 9 ? alpha : 10;
    v->rgbaq.b = 128;
    v->xyz1.fog_and_adc = 0;
    v->uv0.v = uv.y0 << 4;
    v->xyz0.x = xy.x0 << 5;
    v->xyz0.z = 0;
    v->uv0.reserved[1] = 0;
    v->xyz0.y = xy.y0 << 5;
    v->uv1.u = uv.x1 << 4;
    v->uv1.v = uv.y1 << 4;
    v->xyz1.x = xy.x1 << 5;
    v->uv1.reserved[0] = 0;
    v->xyz0.fog_and_adc = 0;
    v->xyz1.y = xy.y1 << 5;
    v->uv0.reserved[0] = 0;
    return reinterpret_cast<unsigned *>(v + 1);
}
