#include "056_eventini.h"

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

void init_event_motion(void)
{
    int i;
    int n;
    int j;
    int k;
    const char *base;
    const char *p;
    const unsigned int *q;
    struct EventMotEnt *e;

    e = gEventMotion.list;
    p = (const char *)gEventMotion.buf;
    n = ((const EventMotionFile *)p)->count;
    base = p + ((n + 4) / 4) * 16;
    for (i = 0; i < gEventMotion.num; i++, e++) {
        j = e->data;
        if (j >= n) j = 0;
        p = base;
        q = ((const EventMotionFile *)gEventMotion.buf)->sizes;
        for (k = 0; k < j; k++) {
            p += (q[k] >> 2) * 4;
        }
        if (((const EventMotionClip *)p)->stream.curve_count == 0)
            p = base;
        e->data = (int)&((const EventMotionClip *)p)->stream;
    }
}
