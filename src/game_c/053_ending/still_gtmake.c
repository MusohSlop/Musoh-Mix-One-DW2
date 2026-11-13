#include "053_ending.h"

void still_gtmake(int index)
{
    int frame;

    for (frame = 0; frame < 2; frame++) {
        StillPacket *packet = &ecp->packet[frame][index];
        StillBody *p = &packet->body;
        int x, y;

        still_init_packet(packet);
        x = gScreenX + 640 - still_wxy[index][0];
        y = gScreenY + ((index & 1) ? 448 - still_wxy[index][1] : 0) / gResV_div;
        p->texture = ecp->texture[index];
        p->primitive = 0x35c;
        still_color(p, 0x100808080ULL);
        still_coordinates(p, x, y, still_wxy[index][0], still_wxy[index][1] / gResV_div);
        still_uv(p, still_wxy[index][0], still_wxy[index][1]);
    }
}
