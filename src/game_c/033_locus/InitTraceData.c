#include "033_locus.h"

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the members' offsets as offsetof (no pointer kept in an int) */
enum {
    TracePointWord = sizeof(((TraceData *)0)->history) / sizeof(int),
    TraceTex0HighWord = __builtin_offsetof(TraceData, locus[0].tbp) / sizeof(int),
    TraceRedWord = __builtin_offsetof(TraceData, locus[0].vertex[0].r) / sizeof(int)
};
#else
enum {
    TracePointWord = sizeof(((TraceData *)0)->history) / sizeof(int),
    TraceTex0HighWord = (unsigned int)&((TraceData *)0)->locus[0].tbp / sizeof(int),
    TraceRedWord = (unsigned int)&((TraceData *)0)->locus[0].vertex[0].r / sizeof(int)
};
#endif

void InitTraceData(TraceData *trace, int type)
{
    int i, j, k;
    int *point;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            for (k = 7; k >= 0; k--)
                trace->history[i][j][k] = 0;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            point = (int *)(i * sizeof(trace->point[0]) + (__UINTPTR_TYPE__)trace) + j * 4;
#else
            point = (int *)(i * sizeof(trace->point[0]) + (unsigned int)trace) + j * 4;
#endif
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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        ((int *)((__UINTPTR_TYPE__)trace + i * sizeof(Locus)))[TraceTex0HighWord] =
#else
        ((int *)((unsigned int)trace + i * sizeof(Locus)))[TraceTex0HighWord] =
#endif
            (int)(gLocusTex0 >> 32) + (type << 6);
        for (j = 0; j < 34; j++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            point = (int *)((__UINTPTR_TYPE__)trace + (i * sizeof(Locus) + j * sizeof(LocusVertex)));
#else
            point = (int *)((unsigned int)trace + (i * sizeof(Locus) + j * sizeof(LocusVertex)));
#endif
            point += 4;
            point[TraceRedWord - 4] = gLocusColor[type][0];
            point[TraceRedWord - 3] = gLocusColor[type][1];
            point[TraceRedWord - 2] = gLocusColor[type][2];
        }
    }
}
