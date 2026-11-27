#define OC_REGION_ONLY
#include "047_option.h"
#include "069_setprim.h"

typedef struct LineColor {
    int red, green, blue;
} LineColor;

enum {
    LINE_CLOSING_VERTEX = 4,
    LINE_VERTEX_COUNT = LINE_CLOSING_VERTEX + 1
};

typedef struct LinePacket {
    unsigned int vif[4];
    u_long64 tag[2];
    u_long64 primitive;
    GsprmGourVtx vertex[LINE_VERTEX_COUNT];
    u_long64 padding;
} LinePacket;

enum {
    OPTION_FRAME_COUNT = 2,
    OPTION_MESSAGE_COUNT = OC_PACKETS,
    OPTION_LINE_COUNT = 24,
    GS_OPAQUE_ALPHA = 128,
    LINE_Q = 1
};

typedef struct OptionLineWork {
    unsigned char environment[2][0xa0];
    unsigned char messages[OPTION_FRAME_COUNT][OPTION_MESSAGE_COUNT][0x90];
    LinePacket packets[OPTION_FRAME_COUNT][OPTION_LINE_COUNT];
} OptionLineWork;

extern LineColor opedl_rgb[16];
extern OptionLineWork *ocp;

static inline LinePacket *GetLinePacket(int frame, unsigned int index)
{
    int frame_offset = frame * (int)sizeof(ocp->packets[0]);
    int line_offset = sizeof(ocp->environment) + sizeof(ocp->messages);

    return (LinePacket *)((unsigned char *)ocp + (frame_offset + line_offset)) + index;
}

void Ls5MakeRGB(int frame, unsigned int index, int color)
{
    if (index < OPTION_LINE_COUNT) {
        LinePacket *packet = GetLinePacket(frame, index);

        /* Each vertex re-reads the palette entry; the stores block load CSE, so the
           original keeps five separate packing chains. */
        packet->vertex[0].rgbaq = GSPRM_RGBAQ(opedl_rgb[color].red, opedl_rgb[color].green,
                                              opedl_rgb[color].blue, GS_OPAQUE_ALPHA, LINE_Q);
        packet->vertex[1].rgbaq = GSPRM_RGBAQ(opedl_rgb[color].red, opedl_rgb[color].green,
                                              opedl_rgb[color].blue, GS_OPAQUE_ALPHA, LINE_Q);
        packet->vertex[2].rgbaq = GSPRM_RGBAQ(opedl_rgb[color].red, opedl_rgb[color].green,
                                              opedl_rgb[color].blue, GS_OPAQUE_ALPHA, LINE_Q);
        packet->vertex[3].rgbaq = GSPRM_RGBAQ(opedl_rgb[color].red, opedl_rgb[color].green,
                                              opedl_rgb[color].blue, GS_OPAQUE_ALPHA, LINE_Q);
        packet->vertex[LINE_CLOSING_VERTEX].rgbaq =
            GSPRM_RGBAQ(opedl_rgb[color].red, opedl_rgb[color].green, opedl_rgb[color].blue,
                        GS_OPAQUE_ALPHA, LINE_Q);
    }
}
