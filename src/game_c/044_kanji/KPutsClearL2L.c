#include "044_kanji.h"

typedef struct {
    int active, mode;
    int from_alpha, to_alpha;
    int clear_on_finish;
    int reserved[3];
    int time, counter;
} SeatFade;

static __inline__ void StringAnimeSet(unsigned int id, int active, int mode, int time)
{
    if (kc.entry[id].active) {
        SpAnim *p = &kc.str_anim[id];
        /* FAKEMATCH: the original has a scheduling barrier (loop notes) between the
           record address and the first store, so li 1 issues after the addu instead
           of filling the mult stall; an empty loop (e.g. a no-op debug macro) gives it. */
        do {
        } while (0);
        p->active = active;
        p->mode = mode;
        p->time = time;
        p->counter = 0;
    }
}

static __inline__ void SeatFadeSet(unsigned int seat, int active, int mode, int from, int to, int clear)
{
    if (kc.seat[seat].used) {
        /* The four seat fades immediately precede kc.sp_enabled. */
        SeatFade *p = (SeatFade *)&kc.unknown_15680[KC_SEAT_FADES - KC_SPRITE_END] + seat;

        p->active = active;
        p->mode = mode;
        p->from_alpha = from;
        p->to_alpha = to;
        p->clear_on_finish = clear;
        p->time = 12;
        p->counter = 0;
    }
}

void KPutsClearL2L(unsigned int handle)
{
    unsigned int id = handle, seat, i;
    int found = 0;

    seat = id >> 16;
    id &= 0xffff;
    if (id < KC_ENTRIES && kc.entry[id].active) {
        found = 1;
        for (i = kc.entry[id].start; i <= kc.entry[id].end; i++)
            KPutsSpAnimeSet(i, 2, 12, 0, 0, 0, 0, 0, 0);
        if (found)
            StringAnimeSet(id, 1, 3, 12);
    }
    if (seat < 4)
        SeatFadeSet(seat, 1, 1, 48, 0, 1);
}
