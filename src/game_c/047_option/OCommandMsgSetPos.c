#define OC_REGION_ONLY
#include "047_option.h"
#include "003_system.h"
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
    u64 texture, primitive;
    GsprmGourTexVtx vertex[4];
} OptionSprite;

typedef struct OptionPacket {
    unsigned int vif[4];
    u64 tag[2];
    OptionSprite sprite;
} OptionPacket;

typedef struct OptionWork {
    unsigned char header[0x140];
    OptionPacket packets[2][OC_PACKETS];
    unsigned char gap[(0x38eec + OC_GROW) - 0x35180];
    OptionMessageList lists[OC_LISTS];
} OptionWork;

enum {
    COMPACT_GLYPH_LIST = 102,
#if DW2_REGION >= DW2_REGION_FR
    FULL_SIZE_GLYPHS = 13,
#else
    FULL_SIZE_GLYPHS = 11,
#endif
    GLYPH_DEPTH = 65535
};

extern OptionWork *ocp;
extern unsigned int OFontSize[3];

void OCommandMsgSetPos(int frame, int index, int startx, int starty, int fontindex)
{
    if (index < OC_LISTS) {
#if DW2_REGION >= DW2_REGION_EU
        OptionMessage *message = ocp->lists[index].head;
        int count = 0;
        int has_compact_glyphs = 0;   /* Europe: no half-size glyph run in message 102 */
#else
        int has_compact_glyphs = index == COMPACT_GLYPH_LIST;
        OptionMessage *message = ocp->lists[index].head;
        int count = 0;
#endif
        const unsigned int *table = OFontSize;
        const unsigned int *sizes = &table[fontindex];

        if (message) {
            OptionPacket *base = ocp->packets[frame];
            const unsigned int *font = sizes;
            do {
                OptionSprite *sprite = &base[message->packet].sprite;
                unsigned int width;
                int height, y;
                int small = 0;

                if (has_compact_glyphs && count >= FULL_SIZE_GLYPHS)
                    small = 1;
#if DW2_REGION >= DW2_REGION_FR
                /* FR/DE: glyphs are 24/32 of the font size wide */
                if (small) {
                    height = *font >> 1;
                    width = *font * 24 >> 6;
                    y = starty + height;
                } else {
                    width = *font * 24 >> 5;
                    height = *font;
                    y = starty;
                }
#else
                if (small) {
                    width = *font >> 1;
                    height = width;
                    y = starty + width;
                } else {
                    width = *font;
                    height = width;
                    y = starty;
                }
#endif
                {
                    int x0 = gScreenX + startx;
                    int x1 = x0 + width;
                    int scaled_y = y / gResV_div;
                    int origin_y = gScreenY;
                    int height_divisor = gResV_div;
                    int y0 = origin_y + scaled_y;
                    int y1 = y0 + height / height_divisor;
                    unsigned int sx1 = (unsigned int)x1 << 4;
                    unsigned int sx0 = (unsigned int)x0 << 4;

                    sprite->vertex[0].xyz.x = sx0;
                    sprite->vertex[0].xyz.y = (unsigned int)y0 << 4;
                    sprite->vertex[0].xyz.z = GLYPH_DEPTH;
                    sprite->vertex[1].xyz.x = sx1;
                    sprite->vertex[1].xyz.y = (unsigned int)y0 << 4;
                    sprite->vertex[1].xyz.z = GLYPH_DEPTH;
                    sprite->vertex[2].xyz.x = sx0;
                    sprite->vertex[2].xyz.y = (unsigned int)y1 << 4;
                    sprite->vertex[2].xyz.z = GLYPH_DEPTH;
                    sprite->vertex[3].xyz.x = sx1;
                    sprite->vertex[3].xyz.y = (unsigned int)y1 << 4;
                    sprite->vertex[3].xyz.z = GLYPH_DEPTH;
                }
                startx += width;
                count++;
                message = message->next;
            } while (message);
        }
    }
}
