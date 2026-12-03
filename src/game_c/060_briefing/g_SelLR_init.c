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
    int x, x0, x2, y0, y3;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    selgifcnt = count >> 1;     /* PC: no GIF tag (the arrows' recorder reads the quads) */
#else
    tag[0] = GR_TAG[0] + count;
    selgifcnt = count >> 1;
    tag[1] = GR_TAG[1];
#endif
    for (i = 0; i < count; i++) {
        init_gour(&gour->tag, 1);
        {
            int gx = gScreenX;
            int style_x = pos->x;
            if (i >= selgifcnt) {
                int t = style_x + 16;
                x = gx + t;
            } else
                x = gx + style_x;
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
        y0 = pos->y / gResV_div + gScreenY;
        gour->vertex[0].xyz.x = x0;
        /* FAKEMATCH: x and x0 are reused for the first and second Y values (global registers); the
         * original presumably used its own Y locals. */
        x = y0 << 4;
        gour->vertex[0].xyz.y = x;
        gour->vertex[0].xyz.z = z;
        x = pos->y + 16;
        x0 = (x / gResV_div + gScreenY) << 4;
        y3 = ((pos->y + 32) / gResV_div + gScreenY) << 4;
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
        gour->vertex[1].xyz.y = x0;
        gour->vertex[2].xyz.y = x0;
        gour->vertex[3].xyz.y = y3;
        pos++;
        gour++;
    }
}
