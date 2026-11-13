#include "044_kanji.h"

int KPutsR2L(char *str, unsigned int arg)
{
    unsigned int seat = arg >> 16;
    unsigned int id = arg & 0xffff;
    int main, sub;
    int found = 0;
    unsigned int i;

    kc.cursor_x = 0;
    kc.cursor_y = 0;
    kc.offset_x = 0;
    kc.offset_y = 0;
    kc.y = kc.y * gResV_div / gResV_div;
    KWindowCentering(str);
    main = KPutsMain(str, 12, 256);
    sub = KPutsSeatSub(seat, 0, (kc.y * gResV_div - 16) / gResV_div, 640,
                       ((kc.offset_y + 1) * (int)kc.moji_h + 32) / gResV_div, 16);
    if (id < 256 && kc.entry[id].active) {
        found = 1;
        for (i = kc.entry[id].start; i <= kc.entry[id].end; i++)
            KPutsSpAnimeSet(i, 2, 12, 0, 0, 0, 0, 0, 0);
        if (found && kc.entry[id].active) {
            SpAnim *p = &kc.str_anim[id];

            p->active = 1;
            p->mode = 3;
            p->time = 12;
            p->counter = 0;
        }
    }
    return (sub << 16) | main;
}
