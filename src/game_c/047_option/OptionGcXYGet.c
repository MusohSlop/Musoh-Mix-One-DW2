#define OC_REGION_ONLY
#include "047_option.h"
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
    int active;
    OptionMessage *head;
} OptionMessageList;

typedef struct OptionSprite {
    u_long64 texture, primitive;
    GsprmGourTexVtx vertex[4];
} OptionSprite;

typedef struct OptionPacket {
    unsigned int vif[4];
    u_long64 tag[2];
    OptionSprite sprite;
} OptionPacket;

typedef struct OptionWork {
    unsigned char header[0x140];
    OptionPacket packets[2][OC_PACKETS];
    unsigned char gap[(0x38eec + OC_GROW) - 0x35180];
    OptionMessageList lists[OC_LISTS];
} OptionWork;

enum {
    GLYPH_TOP_LEFT,
    GLYPH_TOP_RIGHT
};

extern OptionWork *ocp;

static __inline__ OptionSprite *sprite_at(OptionWork *base, int frame, int index)
{
    return &base->packets[frame][index].sprite;
}

static __inline__ OptionMessageList *list_at(OptionWork *base, int index)
{
    return &base->lists[index];
}

void OptionGcXYGet(int frame, int index, int *outx, int *outy, int first)
{
    if (index < OC_LISTS) {
        OptionMessageList *entry = &ocp->lists[index];
        OptionWork *base = ocp;
        int y = 0, x = 0;

        if (entry->active == 1) {
            OptionMessage *message;
            OptionSprite *sprite;

            if (first) {
                OptionMessage *head = entry->head;
                sprite = sprite_at(base, frame, head->packet);
                *outx = (unsigned short)sprite->vertex[GLYPH_TOP_LEFT].xyz.x >> 4;
                *outy = (unsigned short)sprite->vertex[GLYPH_TOP_LEFT].xyz.y >> 4;
                return;
            }
            for (message = entry->head; message;) {
                int packet = message->packet;

                message = message->next;
                sprite = sprite_at(base, frame, packet);
                x = (unsigned short)sprite->vertex[GLYPH_TOP_RIGHT].xyz.x >> 4;
                y = (unsigned short)sprite->vertex[GLYPH_TOP_RIGHT].xyz.y >> 4;
            }
            if (index >= 6) {
                if (index < 10) {
                    OptionMessage *head;

                    entry = list_at(base, 8);
                    head = entry->head;
                    sprite = sprite_at(base, frame, head->packet);
                    x = (unsigned short)sprite->vertex[GLYPH_TOP_RIGHT].xyz.x >> 4;
                    y = (unsigned short)sprite->vertex[GLYPH_TOP_RIGHT].xyz.y >> 4;
                } else if (index < 14) {
                    OptionMessage *head;

                    entry = list_at(base, 12);
                    head = entry->head;
                    sprite = sprite_at(base, frame, head->packet);
                    x = (unsigned short)sprite->vertex[GLYPH_TOP_RIGHT].xyz.x >> 4;
                    y = (unsigned short)sprite->vertex[GLYPH_TOP_RIGHT].xyz.y >> 4;
                }
            }
            *outx = x;
            *outy = y;
        } else {
            *outx = 0;
            *outy = 0;
        }
    }
}
