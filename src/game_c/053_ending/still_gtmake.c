#include "053_ending.h"

void still_gtmake(int index)
{
    int frame;

    for (frame = 0; frame < 2; frame++) {
        StillPacket *packet = (StillPacket *)((char *)ecp + index * 144 + frame * 1152 + 0x140);
        int x, y;

        still_init_packet(packet);
        packet->body.texture = ecp->texture[index];
        packet->body.primitive = 0x35c;
        still_color(&packet->body, 0x100808080ULL);
        x = gScreenX + 640;
        x -= still_wxy[index][0];
        y = gScreenY + ((index & 1) ? 448 - still_wxy[index][1] : 0) / gResV_div;
        still_coordinates(&packet->body, x, y, still_wxy[index][0], still_wxy[index][1] / gResV_div);
        still_uv(&packet->body, still_wxy[index][0], still_wxy[index][1]);
    }
}
