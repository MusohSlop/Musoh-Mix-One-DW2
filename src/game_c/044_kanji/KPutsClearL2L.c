#include "044_kanji.h"

typedef struct {
    int active, mode;
    int from_alpha, to_alpha;
    int clear_on_finish;
    int reserved[3];
    int time, counter;
} SeatFade;

static __inline__ void SetSeatFade(SeatFade *p, int clear, int time, int alpha)
{
    p->from_alpha = alpha;
    p->clear_on_finish = clear;
    p->time = time;
    p->counter = 0;
    p->active = 1;
    p->mode = 1;
    p->to_alpha = 0;
}

static __inline__ void SetStringFade(SpAnim *p, int time)
{
    p->active = 1;
    p->mode = 3;
    p->time = time;
    p->counter = 0;
}

void KPutsClearL2L(unsigned int handle)
{
    unsigned int id = handle, seat, i;
    int found = 0;

    seat = id >> 16;
    id &= 0xffff;
    if (id < 256 && kc.entry[id].active) {
        found = 1;
        for (i = kc.entry[id].start; i <= kc.entry[id].end; i++)
            KPutsSpAnimeSet(i, 2, 12, 0, 0, 0, 0, 0, 0);
        if (found && kc.entry[id].active) {
            SpAnim *p = kc.str_anim;
            p += id;

            SetStringFade(p, 12);
        }
    }
    if (seat < 4 && kc.seat[seat].used) {
        /* The four seat fades immediately precede kc.sp_enabled. */
        SeatFade *base = (SeatFade *)&kc.unknown_15680[0x17624 - 0x15680];
        SetSeatFade(base + seat, 1, 12, 48);
    }
}
