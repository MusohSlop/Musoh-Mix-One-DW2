#include "044_kanji.h"
#include "069_setprim.h"
#include "region.h"
#if DW2_REGION >= DW2_REGION_FR
#define OC_GW(w) ((w) * 24 >> 5)   /* FR/DE: a glyph is 24/32 of the font size wide (as 047_option.h) */
#else
#define OC_GW(w) (w)
#endif

typedef struct OptionAnimation {
    int active, type;
    int x0, y0, x1, y1;
    int half_size, reserved;
    int duration, time;
} OptionAnimation;

typedef struct OptionSprite {
    u64 texture, primitive;
    GsprmGourTexVtx vertex[4];
} OptionSprite;

enum {
    GLYPH_TOP_LEFT,
    GLYPH_TOP_RIGHT,
    GLYPH_BOTTOM_LEFT,
    GLYPH_BOTTOM_RIGHT
};

enum {
    SHRINK_GLYPH = 3,
    ENLARGE_GLYPH = 4,
    MEDIUM_FONT = 1,
    LARGE_FONT = 2,
    GLYPH_DEPTH = 65535
};

extern unsigned int OFontSize[3];

void OptionAnimeCommandTSMove(int frame, OptionAnimation *animation, OptionSprite *sprite)
{
    int width = 0, height = 0;
    int x, y;
    unsigned int font_divisor;

    if (animation->time <= animation->duration) {
        int scaled_y, origin_y, height_divisor, bottom;

        x = Kajyuu(animation->x0, animation->duration - animation->time,
                   animation->x1, animation->time);
        y = Kajyuu(animation->y0, animation->duration - animation->time,
                   animation->y1, animation->time);
        font_divisor = 1;
        if (animation->half_size)
            font_divisor = 2;
        switch (animation->type) {
        case SHRINK_GLYPH:
            width = Kajyuu(OC_GW(OFontSize[LARGE_FONT]) / font_divisor,
                           animation->duration - animation->time,
                           OC_GW(OFontSize[MEDIUM_FONT]) / font_divisor, animation->time);
            height = Kajyuu(OFontSize[LARGE_FONT] / font_divisor,
                            animation->duration - animation->time,
                            OFontSize[MEDIUM_FONT] / font_divisor, animation->time);
            break;
        case ENLARGE_GLYPH:
            width = Kajyuu(OC_GW(OFontSize[MEDIUM_FONT]) / font_divisor,
                           animation->duration - animation->time,
                           OC_GW(OFontSize[LARGE_FONT]) / font_divisor, animation->time);
            height = Kajyuu(OFontSize[MEDIUM_FONT] / font_divisor,
                            animation->duration - animation->time,
                            OFontSize[LARGE_FONT] / font_divisor, animation->time);
            break;
        }

        x += gScreenX;
        scaled_y = y / gResV_div;
        origin_y = gScreenY;
        y = origin_y + scaled_y;
        height_divisor = gResV_div;
        bottom = y + height / height_divisor;
        sprite->vertex[GLYPH_TOP_LEFT].xyz.z = GLYPH_DEPTH;
        sprite->vertex[GLYPH_TOP_RIGHT].xyz.z = GLYPH_DEPTH;
        sprite->vertex[GLYPH_BOTTOM_LEFT].xyz.z = GLYPH_DEPTH;
        sprite->vertex[GLYPH_BOTTOM_RIGHT].xyz.z = GLYPH_DEPTH;
        sprite->vertex[GLYPH_TOP_LEFT].xyz.x = (unsigned int)x << 4;
        sprite->vertex[GLYPH_TOP_RIGHT].xyz.x = (unsigned int)(x + width) << 4;
        sprite->vertex[GLYPH_BOTTOM_LEFT].xyz.x = (unsigned int)x << 4;
        sprite->vertex[GLYPH_BOTTOM_RIGHT].xyz.x = (unsigned int)(x + width) << 4;
        sprite->vertex[GLYPH_TOP_LEFT].xyz.y = (unsigned int)y << 4;
        sprite->vertex[GLYPH_TOP_RIGHT].xyz.y = (unsigned int)y << 4;
        sprite->vertex[GLYPH_BOTTOM_LEFT].xyz.y = (unsigned int)bottom << 4;
        sprite->vertex[GLYPH_BOTTOM_RIGHT].xyz.y = (unsigned int)bottom << 4;
        animation->time++;
    } else {
        int scaled_y, origin_y, height_divisor, bottom;

        font_divisor = 1;
        if (animation->half_size)
            font_divisor = 2;
        animation->active = 0;
        x = animation->x1;
        y = animation->y1;
        switch (animation->type) {
        case SHRINK_GLYPH:
#if DW2_REGION >= DW2_REGION_FR
            width = OC_GW(OFontSize[MEDIUM_FONT]) / font_divisor;
            height = OFontSize[MEDIUM_FONT] / font_divisor;
#else
            width = height = OFontSize[MEDIUM_FONT] / font_divisor;
#endif
            break;
        case ENLARGE_GLYPH:
#if DW2_REGION >= DW2_REGION_FR
            width = OC_GW(OFontSize[LARGE_FONT]) / font_divisor;
            height = OFontSize[LARGE_FONT] / font_divisor;
#else
            width = height = OFontSize[LARGE_FONT] / font_divisor;
#endif
            break;
        }

        x += gScreenX;
        scaled_y = y / gResV_div;
        origin_y = gScreenY;
        y = origin_y + scaled_y;
        sprite->vertex[GLYPH_BOTTOM_RIGHT].xyz.z = GLYPH_DEPTH;
        sprite->vertex[GLYPH_BOTTOM_LEFT].xyz.x = (unsigned int)x << 4;
        sprite->vertex[GLYPH_BOTTOM_RIGHT].xyz.x = (unsigned int)(x + width) << 4;
        height_divisor = gResV_div;
        bottom = y + height / height_divisor;
        sprite->vertex[GLYPH_TOP_LEFT].xyz.x = (unsigned int)x << 4;
        sprite->vertex[GLYPH_TOP_RIGHT].xyz.z = GLYPH_DEPTH;
        sprite->vertex[GLYPH_BOTTOM_LEFT].xyz.z = GLYPH_DEPTH;
        sprite->vertex[GLYPH_TOP_LEFT].xyz.z = GLYPH_DEPTH;
        sprite->vertex[GLYPH_TOP_RIGHT].xyz.x = (unsigned int)(x + width) << 4;
        sprite->vertex[GLYPH_TOP_LEFT].xyz.y = (unsigned int)y << 4;
        sprite->vertex[GLYPH_TOP_RIGHT].xyz.y = (unsigned int)y << 4;
        sprite->vertex[GLYPH_BOTTOM_LEFT].xyz.y = (unsigned int)bottom << 4;
        sprite->vertex[GLYPH_BOTTOM_RIGHT].xyz.y = (unsigned int)bottom << 4;
    }
}
