/* texture.c: upload a TIM image and place its optional palette after it in GS memory. */
typedef unsigned long long u64;
typedef unsigned int u32;
typedef struct { u32 size; unsigned short x, y; short width, height; } TimImage;
typedef struct { u32 size; unsigned short x, y, width; short height; } TimClutBlock;

enum {
    TIM_HAS_CLUT = 8,
    TEX0_TBP_MASK = 0x3fff,
    GS_WORDS_PER_TEXTURE_BLOCK = 256 / sizeof(u32),
    TEX0_PSM_SHIFT = 20,
    TEX0_PSM_MASK = 63,
    TEX0_TW_SHIFT = 26,
    TEX0_TH_SHIFT = 30,
    TEX0_EXPONENT_MASK = 15,
    PSMCT32 = 0,
    PSMCT24 = 1,
    PSMCT16 = 2,
    PSMCT16S = 10,
    PSMT8 = 19,
    PSMT4 = 20,
    PSMZ32 = 48,
    PSMZ24 = 49,
    PSMZ16 = 50,
    PSMZ16S = 58
};
#define TEX0_IMAGE_MASK 0x1fffffffffULL
#define TEX0_CLUT_MASK (~TEX0_IMAGE_MASK)

extern u64 LoadPixelToAdr(const TimImage *data, u32 type, u64 address);
extern u64 LoadClut0ToAdr(TimClutBlock *data, u32 is8, short index, u64 address, long long mode, u64 *next);

u64 load_tim_clut_to_adr(u32 *data, u64 address, u64 *next)
{
    TimClutBlock *palette = 0;
    u32 is8 = 0;
    u32 type;
    u32 has_palette;
    int upload_palette;
    u64 tex, end, palette_address;
    data++;
    type = *data++;
    has_palette = type & TIM_HAS_CLUT;
    if (has_palette) {
        u32 palette_words = ((const TimClutBlock *)data)->size / sizeof(*data);
        palette = (TimClutBlock *)data;
        data += palette_words;
    }
    tex = LoadPixelToAdr((const TimImage *)data, type, address);
    upload_palette = has_palette;
    {
        u64 tw_bits = (tex >> TEX0_TW_SHIFT) & TEX0_EXPONENT_MASK;
        u64 th_bits = (tex >> TEX0_TH_SHIFT) & TEX0_EXPONENT_MASK;
        int format = (tex >> TEX0_PSM_SHIFT) & TEX0_PSM_MASK;
        u64 base = (tex & TEX0_TBP_MASK) * GS_WORDS_PER_TEXTURE_BLOCK;
        int tw = tw_bits, th = th_bits;
        unsigned short width = 1, height;
        long size;
        while (tw > 0) { width *= 2; tw--; }
        height = 1;
        while (th > 0) { height *= 2; th--; }
        size = 0;
        switch (format) {
        case PSMCT32:
        case PSMCT24:
        case PSMZ32:
        case PSMZ24:
            size = width * height;
            break;
        case PSMCT16:
        case PSMCT16S:
        case PSMZ16:
        case PSMZ16S:
            size = width * height / 2;
            break;
        case PSMT8:
            size = width * height / 4;
            break;
        case PSMT4:
            size = width * height / 8;
            break;
        }
        base += size;
        end = base;
    }
    palette_address = end;
    if (upload_palette) {
        u64 format = (tex >> TEX0_PSM_SHIFT) & TEX0_PSM_MASK;
        if (format != PSMT8) {
            if (format == PSMT4) is8 = 0;
        } else {
            is8 = 1;
        }
        return (tex & TEX0_IMAGE_MASK) |
            (LoadClut0ToAdr(palette, is8, 0, palette_address, PSMCT16, next) & TEX0_CLUT_MASK);
    }
    if (next) *next = end;
    return tex;
}
