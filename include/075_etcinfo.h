#include "frame_parity.h"
#ifndef DW2_075_ETCINFO_H
#define DW2_075_ETCINFO_H
/* etcinfo.c: on-field banner (ban) sprite. */
typedef unsigned long long u_long64;
typedef float EVec4[4] __attribute__((aligned(16)));

/* Current double-buffer index, kept in scratchpad RAM. */
#define EINF_DBUF_ID (DW2_FRAME_PARITY)

#define EINF_GS_RGBAQ(r, g, b, a, q) \
    ((u_long64)(r) | ((u_long64)(g) << 8) | ((u_long64)(b) << 16) | ((u_long64)(a) << 24) | ((u_long64)(q) << 32))
#define EINF_GS_CLAMP(wms, wmt, minu, maxu, minv, maxv) \
    ((u_long64)(wms) | ((u_long64)(wmt) << 2) | ((u_long64)(minu) << 4) | ((u_long64)(maxu) << 14) \
     | ((u_long64)(minv) << 24) | ((u_long64)(maxv) << 34))

typedef struct BanSprite {
    u_long64 head[4];
    u_long64 clamp;             /* 0x20 */
    u_long64 pad28[13];
    u_long64 tex0;              /* 0x90 */
    u_long64 pad98;
    u_long64 rgbaq;             /* 0xa0 */
    unsigned short u0, v0;      /* 0xa8 */
    unsigned int pad_ac;
    unsigned short x0, y0;      /* 0xb0 */
    int z0;
    unsigned short u1, v1;      /* 0xb8 */
    unsigned int pad_bc;
    unsigned short x1, y1;      /* 0xc0 */
    int z1;
    unsigned int pad_c8[2];
} BanSprite;                    /* 208 bytes */

typedef struct BanPacket {
    u_long64 vif[2];
    BanSprite sprite[2];
} BanPacket;                    /* 432 bytes */

typedef struct BanManager {
    int active;                 /* 0x00 */
    int timer;                  /* 0x04 */
    int type;                   /* 0x08 */
    int frame;                  /* 0x0c */
    float position[4];          /* 0x10 */
} BanManager;

typedef struct EinfClut {
    u_long64 words[4];
} EinfClut;

typedef struct EinfFog {
    float f[8];
} EinfFog;

/* etcinfo.c statics (resolved by name through .mdebug) */
extern BanManager EInf_BanMan;
extern BanPacket EInf_BanPkt[2];
extern EVec4 EInf_BanVert;

extern EinfFog Fog_inf;
extern EVec4 GSPRM_ClipMinv, GSPRM_ClipMaxv;
extern float GsWSMATRIX[4][4];
extern volatile int gResV_div; /* PROCESS v2 route B; same screen register as003_system/044_kanji. */
extern u_long64 gVif1Packet[][4];
extern EinfClut *gulClutData;
extern u_long64 sprt_tex0;

extern void GetViewRot(float *rotation);
extern void sceVu0TransMatrix(float m0[4][4], float m1[4][4], float *tv);
extern void sceVu0MulMatrix(float m0[4][4], float m1[4][4], float m2[4][4]);
extern int sceVu0ClipAll(float *minv, float *maxv, float ms[4][4], float *vinterval, int n);
extern void sceVu0ApplyMatrix(float *v0, float m0[4][4], float *v1);
extern void sceVu0ScaleVector(float *v0, float *v1, float s);
extern void sceVu0FTOI4Vector(int *v0, float *v1);
extern void sceVif1PkRef(void *packet, void *addr, int size, int opt1, int opt2, int irq);
#endif
