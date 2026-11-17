#include "044_kanji.h"
#include "069_setprim.h"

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

extern unsigned int OFontSize[3];

void OptionAnimeCommandTSMove(int frame, OptionAnimation *animation, OptionSprite *sprite)
{
    int width = 0, height = 0;
    int x, y, bottom;
    unsigned int divisor;

    if (animation->time <= animation->duration) {
        x = Kajyuu(animation->x0, animation->duration - animation->time,
                   animation->x1, animation->time);
        y = Kajyuu(animation->y0, animation->duration - animation->time,
                   animation->y1, animation->time);
        divisor = 1;
        if (animation->half_size)
            divisor = 2;
        switch (animation->type) {
        case 3:
            width = Kajyuu(OFontSize[2] / divisor, animation->duration - animation->time,
                           OFontSize[1] / divisor, animation->time);
            height = Kajyuu(OFontSize[2] / divisor, animation->duration - animation->time,
                            OFontSize[1] / divisor, animation->time);
            break;
        case 4:
            width = Kajyuu(OFontSize[1] / divisor, animation->duration - animation->time,
                           OFontSize[2] / divisor, animation->time);
            height = Kajyuu(OFontSize[1] / divisor, animation->duration - animation->time,
                            OFontSize[2] / divisor, animation->time);
            break;
        }

        x += gScreenX;
        y = gScreenY + y / gResV_div;
        sprite->vertex[3].xyz.z = 65535;
        sprite->vertex[0].xyz.z = 65535;
        sprite->vertex[1].xyz.z = 65535;
        sprite->vertex[2].xyz.z = 65535;
        sprite->vertex[2].xyz.x = x << 4;
        sprite->vertex[3].xyz.x = (x + width) << 4;
        sprite->vertex[0].xyz.x = x << 4;
        sprite->vertex[1].xyz.x = (x + width) << 4;
        sprite->vertex[0].xyz.y = y << 4;
        sprite->vertex[1].xyz.y = y << 4;
        bottom = y + height / gResV_div;
        sprite->vertex[2].xyz.y = bottom << 4;
        sprite->vertex[3].xyz.y = bottom << 4;
        animation->time++;
    } else {
        divisor = 1;
        if (animation->half_size)
            divisor = 2;
        animation->active = 0;
        x = animation->x1;
        y = animation->y1;
        switch (animation->type) {
        case 3:
            width = height = OFontSize[1] / divisor;
            break;
        case 4:
            width = height = OFontSize[2] / divisor;
            break;
        }

        x += gScreenX;
        y = gScreenY + y / gResV_div;
        sprite->vertex[3].xyz.z = 65535;
        sprite->vertex[2].xyz.x = x << 4;
        sprite->vertex[3].xyz.x = (x + width) << 4;
        sprite->vertex[0].xyz.x = x << 4;
        sprite->vertex[0].xyz.z = 65535;
        sprite->vertex[1].xyz.x = (x + width) << 4;
        sprite->vertex[1].xyz.z = 65535;
        sprite->vertex[2].xyz.z = 65535;
        sprite->vertex[0].xyz.y = y << 4;
        sprite->vertex[1].xyz.y = y << 4;
        bottom = y + height / gResV_div;
        sprite->vertex[2].xyz.y = bottom << 4;
        sprite->vertex[3].xyz.y = bottom << 4;
    }
}
