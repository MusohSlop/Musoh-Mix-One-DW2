#include "032_fobcon.h"

typedef struct LineRef {
    unsigned char pad[48];
    LineHeader *header;     /* 0x30 */
    unsigned short start;   /* 0x34 */
    unsigned short count;   /* 0x36 */
    unsigned short kind;    /* 0x38 */
    unsigned short pad3a;
    short first;            /* 0x3c */
    short last;             /* 0x3e */
} LineRef;

void CalcLineMinMax(LineRef *ref, float *minimum, float *maximum, int mode)
{
    LineHeader *header = ref->header;
    int count = ref->count;
    int start = ref->start;
    LineSeg *line;
    int i, j, k;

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
            for (k = 0; k < 3; k++) {
                if (maximum[k] < (&line->start)[j].f[k])
                    maximum[k] = (&line->start)[j].f[k];
                if ((&line->start)[j].f[k] < minimum[k])
                    minimum[k] = (&line->start)[j].f[k];
            }
        }
    }
}
