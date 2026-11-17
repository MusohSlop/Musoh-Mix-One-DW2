typedef unsigned long long u64;
typedef unsigned int u32;
typedef struct { u32 size; unsigned short x, y; short width, height; } TimImage;
typedef struct { u32 size; unsigned short x, y, width; short height; } TimClutBlock;

extern u64 LoadPixelToAdr(TimImage *data, int type, u64 address);
extern u64 LoadClut0ToAdr(TimClutBlock *data, u32 is8, short index, u64 address, long long mode, u64 *next);

u64 load_tim_clut_to_adr(u32 *data, u64 address, u64 *next)
{
    TimClutBlock *palette = 0;
    int is8 = 0;
    u32 type;
    int has_palette;
    u64 tex, end;
    data++;
    type = *data++;
    has_palette = type & 8;
    if (has_palette) {
        palette = (TimClutBlock *)data;
        data += palette->size / sizeof(*data);
    }
    tex = LoadPixelToAdr((TimImage *)data, type, address);
    {
        int tw = (tex >> 26) & 15;
        int th = (tex >> 30) & 15;
        int format = (tex >> 20) & 63;
        u64 base = (tex & 0x3fff) << 6;
        unsigned short width = 1, height;
        u64 size;
        while (tw > 0) { width *= 2; tw--; }
        height = 1;
        while (th > 0) { height *= 2; th--; }
        size = 0;
        switch (format) {
        case 0: case 1: case 48: case 49: size = width * height; break;
        case 2: case 10: case 50: case 58: size = width * height / 2; break;
        case 19: size = width * height / 4; break;
        case 20: size = width * height / 8; break;
        }
        end = base + size;
    }
    if (has_palette) {
        u64 format = (tex >> 20) & 63;
        if (format == 19) is8 = 1;
        else if (format == 20) is8 = 0;
        return (tex & 0x1fffffffffULL) |
            (LoadClut0ToAdr(palette, is8, 0, end, 2, next) & 0xffffffe000000000ULL);
    }
    if (next) *next = end;
    return tex;
}
