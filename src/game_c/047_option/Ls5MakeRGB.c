#include "069_setprim.h"

typedef struct LineColor {
    int red, green, blue;
} LineColor;

typedef struct LinePacket {
    unsigned int vif[4];
    u_long64 tag[2];
    u_long64 primitive;
    GsprmGourVtx vertex[5];
    u_long64 padding;
} LinePacket;

enum { LINE_AREA_OFFSET = 0x35180 };

typedef struct OptionLineWork {
    unsigned char prefix[LINE_AREA_OFFSET];
    LinePacket packets[2][24];
} OptionLineWork;

extern LineColor opedl_rgb[16];
extern OptionLineWork *ocp;

static inline LinePacket *GetLinePacket(int frame, unsigned int index)
{
    int frame_offset = frame * (int)sizeof(ocp->packets[0]);

    return (LinePacket *)((unsigned char *)ocp + (frame_offset + LINE_AREA_OFFSET)) + index;
}

void Ls5MakeRGB(int frame, unsigned int index, int color)
{
    if (index < 24) {
        const LineColor *entry = &opedl_rgb[color];
        int red = entry->red;
        int green = entry->green;
        int blue = entry->blue;
        LinePacket *packet = GetLinePacket(frame, index);

        packet->vertex[4].rgbaq =
            packet->vertex[0].rgbaq =
            packet->vertex[1].rgbaq =
            packet->vertex[2].rgbaq =
            packet->vertex[3].rgbaq = GSPRM_RGBAQ(red, green, blue, 128, 1);
    }
}
