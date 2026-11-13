#include "033_locus.h"

void InitTraceData(TraceData *trace, int type)
{
    int i, j, k;
    int *point;
    LocusVertex *vertex;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            for (k = 7; k >= 0; k--)
                trace->history[i][j][k] = 0;
            point = trace->point[i][j];
            point[0] = 0;
            point[1] = 0;
            point[2] = 0;
            point[3] = 0;
        }
    }
    trace->count = 0;
    trace->color[0] = gLocusColor[type][0];
    trace->color[1] = gLocusColor[type][1];
    trace->color[2] = gLocusColor[type][2];
    trace->color[3] = gLocusColor[type][3];
    for (i = 0; i < 2; i++) {
        trace->locus[i].tbp = (int)(gLocusTex0 >> 32) + (type << 6);
        for (j = 0; j < 34; j++) {
            vertex = &trace->locus[i].vertex[j];
            vertex->r = gLocusColor[type][0];
            vertex->g = gLocusColor[type][1];
            vertex->b = gLocusColor[type][2];
        }
    }
}
