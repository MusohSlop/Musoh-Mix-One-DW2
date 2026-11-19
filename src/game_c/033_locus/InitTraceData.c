#include "033_locus.h"

enum {
    TracePointWord = sizeof(((TraceData *)0)->history) / sizeof(int),
    TraceTex0HighWord = (unsigned int)&((TraceData *)0)->locus[0].tbp / sizeof(int),
    TraceRedWord = (unsigned int)&((TraceData *)0)->locus[0].vertex[0].r / sizeof(int)
};

void InitTraceData(TraceData *trace, int type)
{
    int i, j, k;
    int *point;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            for (k = 7; k >= 0; k--)
                trace->history[i][j][k] = 0;
            point = (int *)(i * sizeof(trace->point[0]) + (unsigned int)trace) + j * 4;
            point[TracePointWord] = 0;
            point[TracePointWord + 1] = 0;
            point[TracePointWord + 2] = 0;
            point[TracePointWord + 3] = 0;
        }
    }
    trace->count = 0;
    trace->color[0] = gLocusColor[type][0];
    trace->color[1] = gLocusColor[type][1];
    trace->color[2] = gLocusColor[type][2];
    trace->color[3] = gLocusColor[type][3];
    for (i = 0; i < 2; i++) {
        ((int *)((unsigned int)trace + i * sizeof(Locus)))[TraceTex0HighWord] =
            (int)(gLocusTex0 >> 32) + (type << 6);
        for (j = 0; j < 34; j++) {
            point = (int *)((unsigned int)trace + (i * sizeof(Locus) + j * sizeof(LocusVertex)));
            point += 4;
            point[TraceRedWord - 4] = gLocusColor[type][0];
            point[TraceRedWord - 3] = gLocusColor[type][1];
            point[TraceRedWord - 2] = gLocusColor[type][2];
        }
    }
}
