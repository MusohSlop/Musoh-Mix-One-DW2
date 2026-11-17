#include "033_locus.h"

void InitTraceData(TraceData *trace, int type)
{
    int i, j, k;
    int *point;
    unsigned char *vertex_base;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            for (k = 7; k >= 0; k--)
                trace->history[i][j][k] = 0;
            /* Coefficients start 48 words beyond the trace base. */
            point = (int *)trace + i*12 + j*4;
            point[48] = 0;
            point[49] = 0;
            point[50] = 0;
            point[51] = 0;
        }
    }
    trace->count = 0;
    trace->color[0] = gLocusColor[type][0];
    trace->color[1] = gLocusColor[type][1];
    trace->color[2] = gLocusColor[type][2];
    trace->color[3] = gLocusColor[type][3];
    vertex_base = (unsigned char *)trace + 16;
    for (i = 0; i < 2; i++) {
        /* TEX0 upper word is at trace offset 0x144 in each packet. */
        ((int *)((unsigned int)trace + i*sizeof(Locus)))[81] = (int)(gLocusTex0 >> 32) + (type << 6);
        for (j = 0; j < 34; j++) {
            /* The packet vertex payload starts at trace offset 0x180. */
            point = (int *)((unsigned int)vertex_base + i*sizeof(Locus) + j*sizeof(LocusVertex));
            point[96] = gLocusColor[type][0];
            point[97] = gLocusColor[type][1];
            point[98] = gLocusColor[type][2];
        }
    }
}
