#include "003_system.h"

typedef struct OptionAnimation {
    int active, type, data[8];
} OptionAnimation;

typedef struct OptionMessage {
    int active, style, packet;
    OptionAnimation animation[2];
    struct OptionMessage *next;
} OptionMessage;

typedef struct OptionMessageList {
    int active;
    OptionMessage *head;
} OptionMessageList;

typedef struct OptionVertex {
    u64 rgba, uv;
    unsigned short x, y;
    unsigned int z;
} OptionVertex;

typedef struct OptionSprite {
    u64 texture, primitive;
    OptionVertex vertex[4];
} OptionSprite;

typedef struct OptionPacket {
    unsigned char header[32];
    OptionSprite sprite;
} OptionPacket;

typedef struct OptionWork {
    unsigned char header[0x140];
    OptionPacket packets[2][754];
    unsigned char gap[0x38eec - 0x35180];
    OptionMessageList lists[173];
} OptionWork;

extern OptionWork *ocp;
extern unsigned int OFontSize[3];

static __inline__ void SetSpritePos(OptionSprite *sprite, int x, int y,
                                    int width, int height, int z)
{
    int x0 = gScreenX + x;
    int x1 = x0 + width;
    int y0 = gScreenY + y / gResV_div;
    int y1 = y0 + height / gResV_div;

    sprite->vertex[0].x = x0 << 4;
    sprite->vertex[0].y = y0 << 4;
    sprite->vertex[0].z = z;
    sprite->vertex[1].x = x1 << 4;
    sprite->vertex[1].y = y0 << 4;
    sprite->vertex[1].z = z;
    sprite->vertex[2].x = x0 << 4;
    sprite->vertex[2].y = y1 << 4;
    sprite->vertex[2].z = z;
    sprite->vertex[3].x = x1 << 4;
    sprite->vertex[3].y = y1 << 4;
    sprite->vertex[3].z = z;
}

void OCommandMsgSetPosMcps2(int frame, int index, int startx, int starty, int fontindex, int special)
{
    if (index < 173) {
        OptionMessage *message = ocp->lists[index].head;
        int count = 0;
        int allow_compact = special != 0;

        if (message) {
            OptionPacket *base = ocp->packets[frame];
            const unsigned int *font = &OFontSize[fontindex];

            do {
                OptionSprite *sprite = &base[message->packet].sprite;
                int width, height, y;
                int small = 0;

                if (allow_compact) {
                    small = 1;
                    if (count < 11)
                        small = 0;
                }
                if (small) {
                    width = *font >> 1;
                    height = width;
                    y = starty + width;
                } else {
                    width = *font;
                    height = width;
                    y = starty;
                }
                SetSpritePos(sprite, startx, y, width, height, 65535);
                startx += width;
                count++;
                message = message->next;
            } while (message);
        }
    }
}
