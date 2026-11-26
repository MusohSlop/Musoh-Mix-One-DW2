#include "069_setprim.h"
typedef struct LineColor { int red, green, blue; } LineColor;
typedef struct LinePacket {
    unsigned int vif[4]; u_long64 tag[2]; u_long64 primitive;
    GsprmGourVtx vertex[5]; u_long64 padding;
} LinePacket;
typedef struct OptionLineWork {
    unsigned char environment[2][0xa0];
    unsigned char messages[2][754][0x90];
    LinePacket packets[2][24];
    unsigned char gap[0x4af14 - 0x36980];
    int active[24];
} OptionLineWork;
extern LineColor opedl_rgb[16];
extern OptionLineWork *ocp;
extern volatile int gScreenX, gScreenY, gResV_div;
extern u_long64 LS5_TAG[2];
static inline LinePacket *GetLinePacket(int frame, unsigned int index)
{
    int frame_offset = frame * (int)sizeof(ocp->packets[0]);
    int line_offset = sizeof(ocp->environment) + sizeof(ocp->messages);
    return (LinePacket *)((unsigned char *)ocp + (frame_offset + line_offset)) + index;
}
void Ls5Make(int frame, unsigned int index, int on, int x0, int y0, int x1, int y1, int x2, int y2, int x3, int y3, int color, int alpha)
{
    int x, y;
    if (index < 24) {
        LinePacket *p = GetLinePacket(frame, index);
        ocp->active[index] = on;
        p->vif[0] = 0x11000000; p->vif[1] = 0; p->vif[2] = 0; p->vif[3] = 0x50000007;
        p->tag[0] = LS5_TAG[0]; p->tag[1] = LS5_TAG[1]; p->primitive = 0x34a;
        p->vertex[0].rgbaq = GSPRM_RGBAQ(opedl_rgb[color].red, opedl_rgb[color].green, opedl_rgb[color].blue, alpha, 1);
        p->vertex[1].rgbaq = GSPRM_RGBAQ(opedl_rgb[color].red, opedl_rgb[color].green, opedl_rgb[color].blue, alpha, 1);
        p->vertex[2].rgbaq = GSPRM_RGBAQ(opedl_rgb[color].red, opedl_rgb[color].green, opedl_rgb[color].blue, alpha, 1);
        p->vertex[3].rgbaq = GSPRM_RGBAQ(opedl_rgb[color].red, opedl_rgb[color].green, opedl_rgb[color].blue, alpha, 1);
        p->vertex[4].rgbaq = GSPRM_RGBAQ(opedl_rgb[color].red, opedl_rgb[color].green, opedl_rgb[color].blue, alpha, 1);
        {
            int q;
            int x;
            y = gScreenX + x0;
            x = y << 4;
            q = y0 / gResV_div;
            y = gScreenY + q;
            y <<= 4;
            p->vertex[0].xyz.x = x;
            p->vertex[0].xyz.y = y;
            p->vertex[0].xyz.z = 0xffff;
            p->vertex[4].xyz.x = p->vertex[0].xyz.x;
            p->vertex[4].xyz.y = p->vertex[0].xyz.y;
            p->vertex[4].xyz.z = p->vertex[0].xyz.z;
        }
        {
            int q;
            x = (gScreenX + x1) << 4;
            q = y1 / gResV_div;
            y = gScreenY + q;
            y <<= 4;
            p->vertex[1].xyz.x = x;
            p->vertex[1].xyz.y = y;
            p->vertex[1].xyz.z = 0xffff;
        }
        {
            int q;
            x = (gScreenX + x2) << 4;
            q = y2 / gResV_div;
            y = gScreenY + q;
            y <<= 4;
            p->vertex[2].xyz.x = x;
            p->vertex[2].xyz.y = y;
            p->vertex[2].xyz.z = 0xffff;
        }
        {
            int q;
            x = (x3 + gScreenX) << 4;
            q = y3 / gResV_div;
            y = gScreenY + q;
            y <<= 4;
            p->vertex[3].xyz.x = x;
            p->vertex[3].xyz.y = y;
            p->vertex[3].xyz.z = 0xffff;
        }
    }
}
