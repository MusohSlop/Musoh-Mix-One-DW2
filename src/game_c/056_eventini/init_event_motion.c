#include "056_eventini.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
#endif

typedef struct EventMotionFile {
    int count;
    unsigned int sizes[0];
} EventMotionFile;

typedef struct EventMotionStream {
    int curve_count;
    unsigned int frame_count;
} EventMotionStream;

typedef struct EventMotionClip {
    unsigned int prefix;
    EventMotionStream stream;
} EventMotionClip;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (native plan Step 9, 64-bit): the sizes these have in the event motion file */
typedef char dw2_size_EventMotionFile[sizeof(EventMotionFile) == 4 ? 1 : -1];
typedef char dw2_size_EventMotionStream[sizeof(EventMotionStream) == 8 ? 1 : -1];
typedef char dw2_size_EventMotionClip[sizeof(EventMotionClip) == 12 ? 1 : -1];
#endif

void init_event_motion(void)
{
    int i;
    int n;
    int j;
    int k;
    const char *base;
    const char *p;
    const unsigned int *q;
    const unsigned int *s;
    struct EventMotEnt *e;

    e = gEventMotion.list;
    p = (const char *)gEventMotion.buf;
    n = ((const EventMotionFile *)p)->count;
    base = p + ((n + 4) / 4) * 16;
    for (i = 0; i < gEventMotion.num; i++, e++) {
        j = e->data;
        if (j >= n) j = 0;
        p = base;
        s = ((const EventMotionFile *)gEventMotion.buf)->sizes;
        if (j > 0) {
            k = j;
            q = s;
            do {
                p += (*q >> 2) * 4;
            /* FAKEMATCH: the arm is never taken (never is 0 or 1). combine folds its test, but the
               dead backward goto is still there when cc1's short-loop pass runs, which pads it with
               the original's two NOPs; jump2 then deletes the arm. The original is the plain loop. */
        again:
            {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                int never = (__INTPTR_TYPE__)p != 0;
#else
                int never = (int)p != 0;
#endif
                if (never & 2) {
                    e->data = 0;
                    k = 0;
                    q = (const unsigned int *)0;
                    goto again;
                }
            }
                k--;
                q++;
            } while (k != 0);
        }
        if (((const EventMotionClip *)p)->stream.curve_count == 0)
            p = base;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* PC (64-bit): the entry (a MotionEntry: param) keeps the stream's offset from itself (set_motion) */
        e->data = DW2_FILE_OFF(e, &((const EventMotionClip *)p)->stream);
#else
        e->data = (int)&((const EventMotionClip *)p)->stream;
#endif
    }
}
