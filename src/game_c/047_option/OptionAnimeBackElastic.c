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

static __inline__ u64 PackHalf(unsigned int red, unsigned int green, unsigned int blue, int alpha)
{
    return (u64)(red / 2) | ((u64)(green / 2) << 8) | ((u64)(blue / 2) << 16) | ((u64)alpha << 24) | 0x100000000ULL;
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
    unsigned int p, ticks, rem, phase, pulse, r, g, b, c0, c1, c2, c3, c4, c5, i;

    if (message->animation[0].active != 1)
        return;
    ticks = ocp->ticks;
    phase = ticks % 600;
    rem = phase % 200;
    i = phase / 200;
    p = ticks % 400;
    pulse = (p / 200) ? 400 - p : p;
    c0 = c1 = c2 = c3 = c4 = c5 = 0;
    switch (i) {
    case 0:
        c0 = 32;
        c1 = 32;
        c2 = 128;
        c3 = 80;
        c4 = 32;
        c5 = 128;
        break;
    case 1:
        c0 = 80;
        c1 = 32;
        c2 = 128;
        c3 = 0;
        c4 = 80;
        c5 = 96;
        break;
    case 2:
        c0 = 0;
        c1 = 80;
        c2 = 96;
        c3 = 32;
        c4 = 32;
        c5 = 128;
        break;
    }
    r = Kajyuu(c0, 200 - rem, c3, rem);
    g = Kajyuu(c1, 200 - rem, c4, rem);
    b = Kajyuu(c2, 200 - rem, c5, rem);
    r = Kajyuu(r, 200 - pulse, r / 5, pulse);
    g = Kajyuu(g, 200 - pulse, g / 5, pulse);
    b = Kajyuu(b, 200 - pulse, b / 5, pulse);
    sprite->vertex[2].rgbaq = PackColor(r, g, b, GetAlpha(sprite->vertex[2].rgbaq));
    sprite->vertex[3].rgbaq = PackHalf(r, g, b, GetAlpha(sprite->vertex[3].rgbaq));
    r = Kajyuu(c0, 200 - rem, c3, rem);
    g = Kajyuu(c1, 200 - rem, c4, rem);
    b = Kajyuu(c2, 200 - rem, c5, rem);
    r = Kajyuu(r / 5, 200 - pulse, r, pulse);
    g = Kajyuu(g / 5, 200 - pulse, g, pulse);
    b = Kajyuu(b / 5, 200 - pulse, b, pulse);
    sprite->vertex[0].rgbaq = PackColor(r, g, b, GetAlpha(sprite->vertex[0].rgbaq));
    sprite->vertex[1].rgbaq = PackHalf(r, g, b, GetAlpha(sprite->vertex[1].rgbaq));
}
