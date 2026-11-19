/* briefing.c: g_SelLR_init */
#include "069_setprim.h"

typedef struct GourPacket {
    u_long64 tag;
    GsprmGourVtx vertex[4];
    u_long64 pad;            /* packet stride is 0x50 */
} GourPacket;

typedef struct SelStyle {
    short x, y, right, bottom;
    short uv[4];
    short texture;
} SelStyle;

extern int selgifcnt;

void g_SelLR_init(u_long64 *tag, GourPacket *gour, const SelStyle *pos, int count, int z)
{
    int i;
    int x, x0, x2, y0, y1, y3, origin_y, bottom;

    tag[0] = GR_TAG[0] + count;
    selgifcnt = count >> 1;
    tag[1] = GR_TAG[1];
    for (i = 0; i < count; i++) {
        init_gour(&gour->tag, 1);
        {
            int style_x;
            x = gScreenX;
            style_x = pos->x;
            if (i < selgifcnt) {
                x += style_x;
            } else {
                style_x += 16;
                x += style_x;
            }
        }
        if (i < selgifcnt) {
            x0 = (x + 16) * 16;
        } else {
            x0 = x * 16;
        }
        if (i < selgifcnt) {
            x2 = x * 16;
        } else {
            x2 = (x + 16) * 16;
        }
        y0 = pos->y / gResV_div;
        gour->vertex[0].xyz.x = x0;
        gour->vertex[0].xyz.z = z;
        gour->vertex[0].xyz.y = (y0 + gScreenY) * 16;
        origin_y = pos->y;
        bottom = origin_y + 32;
        y1 = (origin_y + 16) / gResV_div;
        y1 += gScreenY;
        y3 = bottom / gResV_div;
        y3 += gScreenY;
        gour->vertex[2].xyz.x = x2;
        {
            const GsprmGourVtx *first = &gour->vertex[0];
            gour->vertex[3].xyz.x = gour->vertex[1].xyz.x = first->xyz.x;
        }
        gour->vertex[1].xyz.z = z;
        gour->vertex[2].xyz.z = z;
        gour->vertex[3].xyz.z = z;
        gour->vertex[3].rgbaq = GSPRM_RGBAQ(0, 0, 0, 0, 1);
        gour->vertex[2].rgbaq = GSPRM_RGBAQ(0, 0, 0, 0, 1);
        gour->vertex[1].rgbaq = GSPRM_RGBAQ(0, 0, 0, 0, 1);
        gour->vertex[0].rgbaq = GSPRM_RGBAQ(0, 0, 0, 0, 1);
        x0 = y1 * 16;   /* reuse of x0 makes y1*16 a multi-block (global) pseudo: a2, untied */
        gour->vertex[1].xyz.y = x0;
        gour->vertex[3].xyz.y = y3 * 16;
        gour->vertex[2].xyz.y = x0;
        pos++;
        gour++;
    }
}
