#include "032_fobcon.h"

static __inline__ void AccumulateLineBounds(float *point, float *minimum, float *maximum)
{
    int i;

    for (i = 0; i < 3; minimum++, maximum++, i++, point++) {
        if (*point > *maximum)
            *maximum = *point;
        if (*point < *minimum)
            *minimum = *point;
    }
}

void CalcLineMinMax(LineRef *ref, float *minimum, float *maximum, int mode)
{
    LineHeader *header = ref->header;
    int count = ref->count;
    int start = ref->start;
    LineSeg *line;
    int i, j;

    if (mode == 1) {
        if (ref->kind == 2)
            count -= ref->first;
        else
            count = ref->last - ref->first;
        start += ref->first;
    } else if (mode == 2) {
        count -= ref->last;
        start += ref->last;
    }
    line = &header->lines[start];
    for (i = 0; i < count; i++, line++) {
        for (j = 0; j < 2; j++) {
            AccumulateLineBounds((&line->start)[j].f, minimum, maximum);
        }
    }
}
