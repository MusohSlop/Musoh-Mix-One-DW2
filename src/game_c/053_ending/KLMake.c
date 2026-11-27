#include "053_ending.h"

#if DW2_REGION >= DW2_REGION_EU
#define KL_SCREEN_HEIGHT 512   /* PAL screen */
#else
#define KL_SCREEN_HEIGHT 448
#endif

void KLMake(u64 left, u64 right)
{
    int frame, half;

    for (frame = 0; frame < 2; frame++) {
        for (half = 0; half < 2; half++) {
            StillPacket *packet = (StillPacket *)klp->tile[frame][half];
            StillBody *p = &packet->body;
            int x;

            still_init_packet(packet);
            x = gScreenX + (half ? 320 : 0);
            p->texture = half ? right : left;
            p->primitive = 0x35c;
            still_color(p, 0x180808080ULL);
            still_coordinates(p, x, gScreenY + 0 / gResV_div, 320, KL_SCREEN_HEIGHT / gResV_div);
            still_uv(p, 320, 448);
        }
    }
}
