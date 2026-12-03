#ifndef DW2_009_GSFUNC_H
#define DW2_009_GSFUNC_H
/* gsfunc.c: coordinate hierarchy (144-byte GsCOORDINATE2-like node). */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct GsCoord { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    float angles[4];            /* 0x00 */
    float translation[4];       /* 0x10 */
    char pad20[32];             /* 0x20 */
    float matrix[4][4];         /* 0x40 */
    float (*workm[2])[4];       /* 0x80: world matrix per frame buffer */
    struct GsCoord *parent;     /* 0x88 */
    unsigned char dirty;        /* 0x8c */
    char tail[3];
} GsCoord;
#else
typedef struct GsCoord {
    float angles[4];            /* 0x00 */
    float translation[4];       /* 0x10 */
    char pad20[32];             /* 0x20 */
    float matrix[4][4];         /* 0x40 */
    float (*workm[2])[4];       /* 0x80: world matrix per frame buffer */
    struct GsCoord *parent;     /* 0x88 */
    unsigned char dirty;        /* 0x8c */
    char tail[3];
} GsCoord;
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct GsMotion { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    char pad0[32]; void *dw2_p20;
    int *flags;                 /* 0x24 */
    char pad28[0]; void *dw2_p28[5]; char dw2_pad28_3c[4];
    GsCoord coordinate;         char dw2_ad0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); /* 0x40 */
    char padd0[220]; void *dw2_p1ac; char dw2_padd0_1b0[28]; void *dw2_p1cc; char dw2_padd0_1d0[16];
    float direction[4];         /* 0x1e0 */
} GsMotion;
#else
typedef struct GsMotion {
    char pad0[0x24];
    int *flags;                 /* 0x24 */
    char pad28[0x18];
    GsCoord coordinate;         /* 0x40 */
    char padd0[0x110];
    float direction[4];         /* 0x1e0 */
} GsMotion;
#endif

typedef struct GsDraw {
    char pad0[12];
    GsCoord *coordinates;       /* 0x0c */
    char pad10[8];
    GsMotion *motion;           /* 0x18 */
    char pad1c[4];
    short count;                /* 0x20 */
} GsDraw;

extern int gGameMode;
#endif
