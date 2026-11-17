#include "003_system.h"

typedef struct OptionAnimation {
    int active, type;
    int x0, y0, x1, y1;
    int half, pad;
    int duration, time;
} OptionAnimation;

typedef struct OptionVertex {
    u64 rgba, uv;
    unsigned short x, y;
    unsigned int z;
} OptionVertex;

typedef struct OptionSprite {
    u64 texture, primitive;
    OptionVertex vertex[4];
} OptionSprite;

extern int Kajyuu(int, int, int, int);

void OptionAnimeCommandMove(int frame, OptionAnimation *animation, OptionSprite *sprite)
{
    int x, y, width, height;
    unsigned int depth;

    if (animation->time <= animation->duration) {
        x = Kajyuu(animation->x0, animation->duration - animation->time,
                   animation->x1, animation->time);
        y = Kajyuu(animation->y0, animation->duration - animation->time,
                   animation->y1, animation->time);
        x = gScreenX + x;
        height = (sprite->vertex[3].y >> 4) - (sprite->vertex[0].y >> 4);
        y = gScreenY + y / gResV_div;
        width = (sprite->vertex[3].x >> 4) - (sprite->vertex[0].x >> 4);
        depth = sprite->vertex[0].z;
        sprite->vertex[0].y = y << 4;
        sprite->vertex[1].x = (x + width) << 4;
        sprite->vertex[1].z = depth;
        sprite->vertex[0].x = x << 4;
        sprite->vertex[1].y = y << 4;
        sprite->vertex[3].x = (x + width) << 4;
        sprite->vertex[2].z = depth;
        sprite->vertex[2].x = x << 4;
        sprite->vertex[2].y = (y + height) << 4;
        sprite->vertex[3].z = depth;
        sprite->vertex[3].y = (y + height) << 4;
        animation->time++;
    } else {
        y = gScreenY + animation->y1 / gResV_div;
        x = gScreenX + animation->x1;
        width = (sprite->vertex[3].x >> 4) - (sprite->vertex[0].x >> 4);
        height = (sprite->vertex[3].y >> 4) - (sprite->vertex[0].y >> 4);
        depth = sprite->vertex[0].z;
        sprite->vertex[1].z = depth;
        sprite->vertex[0].y = y << 4;
        sprite->vertex[2].z = depth;
        sprite->vertex[3].z = depth;
        sprite->vertex[2].y = (y + height) << 4;
        sprite->vertex[3].y = (y + height) << 4;
        sprite->vertex[1].x = (x + width) << 4;
        sprite->vertex[0].x = x << 4;
        sprite->vertex[3].x = (x + width) << 4;
        sprite->vertex[1].y = y << 4;
        sprite->vertex[2].x = x << 4;
        animation->active = 0;
    }
}
