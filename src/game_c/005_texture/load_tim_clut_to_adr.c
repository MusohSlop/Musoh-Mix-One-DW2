typedef unsigned long long u64;
typedef unsigned int u32;
typedef struct { u32 size; unsigned short x, y; short width, height; } TimImage;
typedef struct { u32 size; unsigned short x, y, width; short height; } TimClutBlock;

enum {
    TIM_HAS_CLUT = 8,
    TEX0_TBP_MASK = 0x3fff,
    TEX0_TBP_SHIFT = 6,
    TEX0_PSM_SHIFT = 20,
    TEX0_PSM_MASK = 63,
    TEX0_TW_SHIFT = 26,
    TEX0_TH_SHIFT = 30,
    TEX0_EXPONENT_MASK = 15
};
#define TEX0_IMAGE_MASK 0x1fffffffffULL
#define TEX0_CLUT_MASK (~TEX0_IMAGE_MASK)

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
    has_palette = type & TIM_HAS_CLUT;
    if (has_palette) {
        palette = (TimClutBlock *)data;
        data += palette->size / sizeof(*data);
    }
    tex = LoadPixelToAdr((TimImage *)data, type, address);
    {
        int tw = (tex >> TEX0_TW_SHIFT) & TEX0_EXPONENT_MASK;
        int th = (tex >> TEX0_TH_SHIFT) & TEX0_EXPONENT_MASK;
        int format = (tex >> TEX0_PSM_SHIFT) & TEX0_PSM_MASK;
        u64 base = (tex & TEX0_TBP_MASK) << TEX0_TBP_SHIFT;
        unsigned short width = 1, height;
        long long size;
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
        u64 format = (tex >> TEX0_PSM_SHIFT) & TEX0_PSM_MASK;
        if (format == 19) is8 = 1;
        else if (format == 20) is8 = 0;
        return (tex & TEX0_IMAGE_MASK) |
            (LoadClut0ToAdr(palette, is8, 0, end, 2, next) & TEX0_CLUT_MASK);
    }
    if (next) *next = end;
    return tex;
}
