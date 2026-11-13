#include "020_stage.h"
extern void draw_stage_by_link_base_main(void *pk, void *link);

void draw_stage_by_link_base(void *link0, void *link1)
{
    void *pk = &gVif1Packet[STAGE_DBUF_ID];

    init_env_packet(sceVif1PkReserve(pk, 76), 0, 0, 0);
    draw_stage_by_link_base_main(pk, link0);
    init_env_packet(sceVif1PkReserve(pk, 76), 0, 1, 0);
    draw_stage_by_link_base_main(pk, link1);
}
