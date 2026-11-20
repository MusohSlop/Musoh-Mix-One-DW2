#include "044_kanji.h"
#include "069_setprim.h"

typedef struct OptionAnimation {
    int active, type, data[8];
} OptionAnimation;

typedef struct OptionMessage {
    int active, style, packet;
    OptionAnimation animation[2];
    struct OptionMessage *next;
} OptionMessage;

typedef struct OptionMessageList {
    int flags;
    OptionMessage *head;
} OptionMessageList;

typedef struct OptionSprite {
    u64 texture, primitive;
    GsprmGourTexVtx vertex[4];
} OptionSprite;

typedef struct OptionPacket {
    unsigned char header[32];
    OptionSprite sprite;
} OptionPacket;

typedef struct OptionWork {
    unsigned char header[0x140];
    OptionPacket packets[2][754];
    unsigned char gap[0x38d70 - 0x35180];
    int ended;
    unsigned int ticks;
    unsigned char tail[0x38eec - 0x38d78];
    OptionMessageList list[173];
} OptionWork;

extern OptionWork *ocp;

static __inline__ u64 PackColor(unsigned int red, unsigned int green, unsigned int blue, int alpha)
{
    return (u64)red | ((u64)green << 8) | ((u64)blue << 16) | ((u64)alpha << 24) | 0x100000000ULL;
}

static __inline__ int GetAlpha(u64 color)
{
    return (long long)(color & 0xff000000ULL) >> 24;
}

static inline OptionMessage *ListHead(OptionMessageList *list)
{
    return list->head;
}

void OptionAnimeBackElastic(int frame)
{
    OptionMessage *message = ListHead(&ocp->list[1]);
    OptionSprite *sprite = &ocp->packets[frame][message->packet].sprite;
    unsigned int color[6];
    unsigned int ticks, rem, phase, pulse, r, g, b, c;

    if (message->animation[0].active != 1)
        return;
    ticks = ocp->ticks;
    phase = ticks % 600;
    rem = phase % 200;
    pulse = ticks % 400;
    if (pulse / 200)
        pulse = 400 - pulse;
    color[0] = color[1] = color[2] = color[3] = color[4] = color[5] = 0;
    switch (phase / 200) {
    case 0:
        c = 80;
        color[3] = c;
        c = 32;
        color[4] = c;
        c = 128;
        color[2] = c;
        c = 128;
        color[5] = c;
        c = 32;
        color[1] = c;
        c = 32;
        color[0] = c;
        break;
    case 1:
        c = 0;
        color[3] = c;
        c = 80;
        color[4] = c;
        c = 32;
        color[1] = c;
        c = 80;
        color[0] = c;
        c = 128;
        color[2] = c;
        c = 96;
        color[5] = c;
        break;
    case 2:
        c = 0;
        color[0] = c;
        c = 80;
        color[1] = c;
        c = 32;
        color[4] = c;
        c = 32;
        color[3] = c;
        c = 128;
        color[5] = c;
        c = 96;
        color[2] = c;
        break;
    }
    r = Kajyuu(color[0], 200 - rem, color[3], rem);
    g = Kajyuu(color[1], 200 - rem, color[4], rem);
    b = Kajyuu(color[2], 200 - rem, color[5], rem);
    r = Kajyuu(r, 200 - pulse, r / 5, pulse);
    g = Kajyuu(g, 200 - pulse, g / 5, pulse);
    b = Kajyuu(b, 200 - pulse, b / 5, pulse);
    sprite->vertex[2].rgbaq = PackColor(r, g, b, GetAlpha(sprite->vertex[2].rgbaq));
    sprite->vertex[3].rgbaq = PackColor(r / 2, g / 2, b / 2, GetAlpha(sprite->vertex[3].rgbaq));
    r = Kajyuu(color[0], 200 - rem, color[3], rem);
    g = Kajyuu(color[1], 200 - rem, color[4], rem);
    b = Kajyuu(color[2], 200 - rem, color[5], rem);
    r = Kajyuu(r / 5, 200 - pulse, r, pulse);
    g = Kajyuu(g / 5, 200 - pulse, g, pulse);
    b = Kajyuu(b / 5, 200 - pulse, b, pulse);
    sprite->vertex[0].rgbaq = PackColor(r, g, b, GetAlpha(sprite->vertex[0].rgbaq));
    sprite->vertex[1].rgbaq = PackColor(r / 2, g / 2, b / 2, GetAlpha(sprite->vertex[1].rgbaq));
}
