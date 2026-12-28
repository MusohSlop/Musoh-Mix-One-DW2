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

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the draw block as set_draw_model (025_dispunit) lays it out, which in 64-bit moves every field after the
   first pointer (motion 0x28, count 0x38: read at the 32-bit places, the count was half a pointer and the Options
   EDIT screen never left set_coordinate); the 32-bit offsets are the PS2's */
typedef struct GsDraw {
    char pad0[8];
    void *dw2_owner;            /* 0x08 / 0x08 */
    GsCoord *coordinates;       /* 0x0c / 0x10 */
    void *dw2_packet[2];        /* 0x10 / 0x18 */
    GsMotion *motion;           /* 0x18 / 0x28 */
    void *dw2_model;            /* 0x1c / 0x30 */
    short count;                /* 0x20 / 0x38 */
} GsDraw;
#ifndef __cplusplus
_Static_assert(__builtin_offsetof(GsDraw, motion) == (__SIZEOF_POINTER__ == 8 ? 0x28 : 0x18), "GsDraw motion");
_Static_assert(__builtin_offsetof(GsDraw, count) == (__SIZEOF_POINTER__ == 8 ? 0x38 : 0x20), "GsDraw count");
#endif
#else
typedef struct GsDraw {
    char pad0[12];
    GsCoord *coordinates;       /* 0x0c */
    char pad10[8];
    GsMotion *motion;           /* 0x18 */
    char pad1c[4];
    short count;                /* 0x20 */
} GsDraw;
#endif

extern int gGameMode;
#endif
