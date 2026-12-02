#include "frame_parity.h"
#ifndef DW2_039_SHADOW_H
#define DW2_039_SHADOW_H
/* shadow.c: round blob shadows drawn as a VIF1 packet referenced from the frame packet. */

typedef float ShadowVector[4] __attribute__((aligned(16)));
typedef float ShadowMatrix[4][4] __attribute__((aligned(16)));
typedef union ShadowQuad {
    unsigned int w[4];
    unsigned long long d[2];
    float f[4];
} __attribute__((aligned(16))) ShadowQuad;

typedef struct ShadowPacket {
    ShadowQuad quad[22];
} ShadowPacket;

typedef struct Shadow {
    ShadowPacket packets[2];    /* double buffered */
    float radius;               /* 0x2c0 */
    unsigned int reserved[3];
    ShadowVector points[10];    /* 0x2d0: centre, then the ring */
} Shadow;

typedef struct FogInfo {
    unsigned char prefix[16];
    float base, scale;
} FogInfo;

extern unsigned char gVif1Packet[];
extern ShadowMatrix GsWSMATRIX;
extern FogInfo Fog_inf;
extern void sceVu0TransMatrix(ShadowMatrix, ShadowMatrix, ShadowVector);
extern void sceVu0MulMatrix(ShadowMatrix, ShadowMatrix, ShadowMatrix);
extern void sceVu0RotTransPers(ShadowQuad *, ShadowMatrix, ShadowVector, int);
extern void sceVif1PkRef(void *, void *, int, int, int, int);

#define SHADOW_DBUF_ID (DW2_FRAME_PARITY)

#endif
