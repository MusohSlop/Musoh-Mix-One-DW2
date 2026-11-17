#include "044_kanji.h"
extern void KPutsLoopPlConvert(int, unsigned int);
extern void KPutsFade(unsigned int, int, int);

static __inline__ int FindFreeSeat(void)
{
    unsigned int i;
    for (i=0;i<4;i++)
        if (!kc.seat[i].used) return i;
    return 4;
}

typedef union LoopHandle {
    unsigned int packed;
    struct { unsigned short id, seat; } halves;
} LoopHandle;
typedef struct LoopContext {
    unsigned char prefix[0x12e38];
    LoopHandle handle;
} LoopContext;

int KPutsLoop(char *text)
{
    int seat = ((LoopContext *)&kc)->handle.halves.seat;
    unsigned int id, i, count, oldest, maximum;
    unsigned short previous;
    if (seat >= 4) seat = FindFreeSeat();
    id = KPutsMain(text, 0, 256);
    seat = KPutsSeatSub(seat, 0, (kc.y * gResV_div - 16) / gResV_div,
                       640, (kc.moji_h + 32) / (unsigned int)gResV_div, 16);
    if (id < 256 && kc.entry[id].active)
        KPutsLoopPlConvert(id, 180);
    previous = ((LoopContext *)&kc)->handle.halves.id;
    if (previous != 256) {
        KPutsFade(previous, 1, 16);
        previous = ((LoopContext *)&kc)->handle.halves.id;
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
        if (count >= 4) {
            SpAnim *p = &kc.str_anim[oldest];
            p->counter = p->time;
        }
    }
    return ((LoopContext *)&kc)->handle.packed = ((unsigned int)seat << 16) | id;
}
