#include "056_eventini.h"
void read_event_motion(int stage, int no)
{
    struct EventMotion *m = &gEventMotion;
    SetSectorReadList(event_motion_sec[stage][no].sec,
                      event_motion_sec[stage][no].ofs + event_mov_sec[stage][no].ofs,
                      &m->buf);
    m->flag = 0;
    gEventMotion.num = event_mov_sec[stage][no].size >> 4;
    m->list = (struct EventMotEnt *)((char *)m->buf + (event_motion_sec[stage][no].ofs << 11));
}
