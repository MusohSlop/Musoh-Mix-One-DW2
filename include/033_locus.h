#ifndef DW2_033_LOCUS_H
#define DW2_033_LOCUS_H
/* 033_locus.c (weapon trail) shared declarations */
typedef unsigned long long u64;
typedef struct LocusVertex { float position[4]; int r, g, b, a; float extra[4]; } LocusVertex;
typedef struct Locus { char head[0x24]; int tbp; char head2[0x38]; LocusVertex vertex[34]; } Locus;
typedef struct TraceData {
    int history[2][3][8];
    int point[2][3][4];
    Locus locus[2];
    int count;
    unsigned char color[4];
} TraceData;
extern unsigned char gLocusColor[][4];
extern u64 gLocusTex0;
#endif
