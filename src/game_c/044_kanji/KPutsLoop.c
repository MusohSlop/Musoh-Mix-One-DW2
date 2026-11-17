#include "044_kanji.h"
extern void KPutsLoopPlConvert(int, unsigned int);
extern void KPutsFade(unsigned int, int, int);

void KPutsLoop(char *text)
{
    int seat = kc.loop_mode;
    unsigned int id, i, count, oldest, maximum;
    if (seat >= 4) {
        for (i = 0; i < 4; i++) {
            if (!kc.seat[i].used) {
                seat = i;
                break;
            }
        }
        if (i == 4) seat = 4;
    }
    id = KPutsMain(text, 0, 256);
    seat = KPutsSeatSub(seat, 0, (kc.y * gResV_div - 16) / gResV_div,
                       640, (kc.moji_h + 32) / (unsigned int)gResV_div, 16);
    if (id < 256 && kc.entry[id].active)
        KPutsLoopPlConvert(id, 180);
    if (kc.loop_id != 256) {
        unsigned int previous;
        KPutsFade(kc.loop_id, 1, 16);
        previous = kc.loop_id;
        if (previous < 256 && kc.entry[previous].active) {
            SpAnim *p = &kc.str_anim[previous];
            p->active = 1;
            p->mode = 3;
            p->time = 16;
            p->counter = 0;
        }
        count = 0;
        maximum = 0;
        oldest = 0;
        for (i = 0; i < 257; i++) {
            if (kc.entry[i].active) {
                SpAnim *p = &kc.str_anim[i];
                if (p->active && p->mode == 3) {
                unsigned int counter = p->counter;
                count++;
                if (counter >= maximum) {
                    maximum = counter;
                    oldest = i;
                }
            }
        }
        }
        if (count >= 4)
            kc.str_anim[oldest].counter = kc.str_anim[oldest].time;
    }
    *(unsigned int *)&kc.loop_id = (seat << 16) | id;
}
