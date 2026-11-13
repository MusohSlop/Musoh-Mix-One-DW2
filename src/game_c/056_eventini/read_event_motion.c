#include "056_eventini.h"
void read_event_motion(int stage, int no)
{
    int ofs;
    struct EventMotion *m = &gEventMotion;
    ofs = event_motion_sec[stage][no].ofs + event_mov_sec[stage][no].ofs;
    SetSectorReadList(event_motion_sec[stage][no].sec, ofs, &m->buf);
    m->flag = 0;
    gEventMotion.num = event_mov_sec[stage][no].size >> 4;
    m->list = (struct EventMotEnt *)((char *)m->buf + (event_motion_sec[stage][no].ofs << 11));
}
