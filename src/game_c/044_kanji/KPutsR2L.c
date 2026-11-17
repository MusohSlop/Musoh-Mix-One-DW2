#include "044_kanji.h"

static __inline__ void SetWindowPosition(int x,int y){kc.x=x;kc.y=y/gResV_div;kc.cursor_x=0;kc.cursor_y=0;kc.offset_x=0;kc.offset_y=0;}
static __inline__ int SetSeat(int seat,int y,int height){return KPutsSeatSub(seat,0,(y*gResV_div-16)/gResV_div,640,(height+32)/gResV_div,16);}
int KPutsR2L(char *str, unsigned int arg)
{
    unsigned int id = arg, seat;
    int main;
    int found = 0;
    unsigned int i;

    seat = id >> 16;
    id &= 0xffff;
    SetWindowPosition(kc.x,kc.y*gResV_div);
    KWindowCentering(str);
    main = KPutsMain(str, 12, 256);
    seat = SetSeat(seat,kc.y,(kc.offset_y+1)*(int)kc.moji_h);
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
    return (seat << 16) | main;
}
