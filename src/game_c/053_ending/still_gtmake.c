#include "053_ending.h"
#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define ENDING_STILL_HEIGHT 512
#elif DW2_REGION >= DW2_REGION_US
#define ENDING_STILL_HEIGHT 448
#else
#define ENDING_STILL_HEIGHT 448
#endif

#if DW2_REGION >= DW2_REGION_EU
#define STILL_SCREEN_HEIGHT 512    /* PAL screen */
#else
#define STILL_SCREEN_HEIGHT 448
#endif

void still_gtmake(int index)
{
    int frame;

    for (frame = 0; frame < 2; frame++) {
        EndingWork *w = (EndingWork *)((StillPacket *)ecp + frame * 8 + index);
        int x, y, width;

        w->packet[0][0].header[0] = 0x11000000;
        w->packet[0][0].header[1] = 0;
        w->packet[0][0].header[2] = 0;
        w->packet[0][0].header[3] = 0x50000008;
        w->packet[0][0].tag[0] = VGT_TAG[0];
        w->packet[0][0].tag[1] = VGT_TAG[1];
        x = gScreenX;
        x += 640;
        x -= still_wxy[index][0];
        w->packet[0][0].body.texture = ecp->texture[index];
        w->packet[0][0].body.primitive = 0x35c;
        {
            u64 color = 0x100808080ULL;
            w->packet[0][0].body.vertex[0].color = color;
            w->packet[0][0].body.vertex[1].color = color;
            w->packet[0][0].body.vertex[2].color = color;
            w->packet[0][0].body.vertex[3].color = color;
        }
        y = gScreenY + ((index & 1) ? STILL_SCREEN_HEIGHT - still_wxy[index][1] : 0) / gResV_div;
        {
            int cx = x, cy = y, height, x1, y1;

            width = still_wxy[index][0];
            height = still_wxy[index][1] / gResV_div;
            x1 = (cx + width) << 4;
            y1 = (cy + height) << 4;

            cx <<= 4;
            cy <<= 4;
            w->packet[0][0].body.vertex[0].x = cx;
            w->packet[0][0].body.vertex[0].y = cy;
            w->packet[0][0].body.vertex[0].z = 65535;
            w->packet[0][0].body.vertex[1].x = x1;
            w->packet[0][0].body.vertex[1].y = cy;
            w->packet[0][0].body.vertex[1].z = 65535;
            w->packet[0][0].body.vertex[2].x = cx;
            w->packet[0][0].body.vertex[2].y = y1;
            w->packet[0][0].body.vertex[2].z = 65535;
            w->packet[0][0].body.vertex[3].x = x1;
            w->packet[0][0].body.vertex[3].y = y1;
            w->packet[0][0].body.vertex[3].z = 65535;
        }
        {
            int height, u, v;

            width = still_wxy[index][0];
            height = still_wxy[index][1];
            u = width << 4;
            v = height << 4;

            w->packet[0][0].body.vertex[0].u = 0;
            w->packet[0][0].body.vertex[0].v = 0;
            w->packet[0][0].body.vertex[1].u = u;
            w->packet[0][0].body.vertex[1].v = 0;
            w->packet[0][0].body.vertex[2].u = 0;
            w->packet[0][0].body.vertex[2].v = v;
            w->packet[0][0].body.vertex[3].u = u;
            w->packet[0][0].body.vertex[3].v = v;
        }
    }
}
