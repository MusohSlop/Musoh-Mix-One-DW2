#include "053_ending.h"

void KLMake(u64 left, u64 right)
{
    int frame, half;

    for (frame = 0; frame < 2; frame++) {
        for (half = 0; half < 2; half++) {
            StillPacket *packet = (StillPacket *)klp->tile[frame][half];
            StillBody *p = &packet->body;
            int x;

            still_init_packet(packet);
            x = gScreenX;
            x = half == 0 ? x : x + 320;
            p->texture = half == 0 ? left : right;
            p->primitive = 0x35c;
            still_color(p, 0x180808080ULL);
            still_coordinates(p, x, gScreenY + 0 / gResV_div, 320, 448 / gResV_div);
            still_uv(p, 320, 448);
        }
    }
}
