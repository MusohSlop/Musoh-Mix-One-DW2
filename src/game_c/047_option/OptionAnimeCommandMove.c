#include "003_system.h"
#include "069_setprim.h"

typedef struct OptionAnimation {
    int active, type;
    int x0, y0, x1, y1;
    int half_size, reserved;
    int duration;
    int time;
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

extern int Kajyuu(int, int, int, int);

void OptionAnimeCommandMove(int frame, OptionAnimation *animation, OptionSprite *sprite)
{
    int x, y, width, height;
    int depth;
    int sx;
    int ta, tb, tc, td;

    if (animation->time <= animation->duration) {
        x = Kajyuu(animation->x0, animation->duration - animation->time,
                   animation->x1, animation->time);
        y = Kajyuu(animation->y0, animation->duration - animation->time,
                   animation->y1, animation->time);
        x = gScreenX + x;
        y = gScreenY + y / gResV_div;
        ta = (unsigned short)sprite->vertex[GLYPH_BOTTOM_RIGHT].xyz.x >> 4;
        tc = (unsigned short)sprite->vertex[GLYPH_BOTTOM_RIGHT].xyz.y >> 4;
        tb = (unsigned short)sprite->vertex[GLYPH_TOP_LEFT].xyz.x >> 4;
        td = (unsigned short)sprite->vertex[GLYPH_TOP_LEFT].xyz.y >> 4;
        width = ta - tb;
        height = tc - td;
        depth = sprite->vertex[GLYPH_TOP_LEFT].xyz.z;
        sprite->vertex[GLYPH_TOP_LEFT].xyz.y = y << 4;
        sprite->vertex[GLYPH_TOP_RIGHT].xyz.z = depth;
        sprite->vertex[GLYPH_TOP_LEFT].xyz.x = x << 4;
        sprite->vertex[GLYPH_TOP_RIGHT].xyz.x = (x + width) << 4;
        sprite->vertex[GLYPH_TOP_RIGHT].xyz.y = y << 4;
        sprite->vertex[GLYPH_BOTTOM_RIGHT].xyz.x = (x + width) << 4;
        sprite->vertex[GLYPH_BOTTOM_LEFT].xyz.z = depth;
        sprite->vertex[GLYPH_BOTTOM_LEFT].xyz.x = x << 4;
        sprite->vertex[GLYPH_BOTTOM_LEFT].xyz.y = (y + height) << 4;
        sprite->vertex[GLYPH_BOTTOM_RIGHT].xyz.z = depth;
        sprite->vertex[GLYPH_BOTTOM_RIGHT].xyz.y = (y + height) << 4;
        animation->time++;
    } else {
        sx = gScreenX;
        x = sx + animation->x1;
        y = gScreenY + animation->y1 / gResV_div;
        width = ((unsigned short)sprite->vertex[GLYPH_BOTTOM_RIGHT].xyz.x >> 4) -
                 ((unsigned short)sprite->vertex[GLYPH_TOP_LEFT].xyz.x >> 4);
        height = ((unsigned short)sprite->vertex[GLYPH_BOTTOM_RIGHT].xyz.y >> 4) -
                 ((unsigned short)sprite->vertex[GLYPH_TOP_LEFT].xyz.y >> 4);
        depth = sprite->vertex[GLYPH_TOP_LEFT].xyz.z;
        sprite->vertex[GLYPH_TOP_RIGHT].xyz.z = depth;
        sprite->vertex[GLYPH_TOP_LEFT].xyz.y = y << 4;
        sprite->vertex[GLYPH_TOP_LEFT].xyz.x = x << 4;
        sprite->vertex[GLYPH_BOTTOM_LEFT].xyz.z = depth;
        sprite->vertex[GLYPH_BOTTOM_RIGHT].xyz.z = depth;
        sprite->vertex[GLYPH_BOTTOM_LEFT].xyz.y = (y + height) << 4;
        sprite->vertex[GLYPH_BOTTOM_RIGHT].xyz.y = (y + height) << 4;
        sprite->vertex[GLYPH_TOP_RIGHT].xyz.x = (x + width) << 4;
        sprite->vertex[GLYPH_BOTTOM_RIGHT].xyz.x = (x + width) << 4;
        sprite->vertex[GLYPH_TOP_RIGHT].xyz.y = y << 4;
        sprite->vertex[GLYPH_BOTTOM_LEFT].xyz.x = x << 4;
        animation->active = 0;
    }
}
