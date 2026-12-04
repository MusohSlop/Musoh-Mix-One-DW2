#ifndef DW2_040_COBCON_H
#define DW2_040_COBCON_H
/* Shared declarations for /home/asuzuki/act3/sc/cobcon.c (TU 040). Names are reconstructions;
   offsets are evidenced by the original code. */

typedef struct __attribute__((aligned(16))) { float x, y, z, w; } Vector;
typedef struct { Vector columns[4]; } Matrix;
typedef float FVector[4] __attribute__((aligned(16)));   /* libvu0 sceVu0FVECTOR */

typedef struct {
    Vector normal;              /* 0x00 */
    Vector *vertices;           /* 0x10 */
    unsigned int count;         /* 0x14 */
    Vector *original;           /* 0x18 */
    int reserved;               /* 0x1c */
} Polygon;                      /* 0x20 */

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {
    int reserved[0]; void *dw2_p0[2];
    Polygon *polygons;          /* 0x08 */
    int padding[0]; void *dw2_pc[2];
    unsigned short count;       /* 0x14 */
    unsigned short flags;       /* 0x16 */
    int more[2];
    Vector position;            /* 0x20 */
    Vector rotation;            /* 0x30 */
    float minimum[4];           /* 0x40 bounding box */
    float maximum[4];           /* 0x50 */
} Object;
#else
typedef struct {
    int reserved[2];
    Polygon *polygons;          /* 0x08 */
    int padding[2];
    unsigned short count;       /* 0x14 */
    unsigned short flags;       /* 0x16 */
    int more[2];
    Vector position;            /* 0x20 */
    Vector rotation;            /* 0x30 */
    float minimum[4];           /* 0x40 bounding box */
    float maximum[4];           /* 0x50 */
} Object;
#endif

typedef struct CobjGobj {
    struct CobjGobj *prev;      /* 0x00 */
    struct CobjGobj *next;      /* 0x04 */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    void *pad;                  /* 0x08: the Gobject's Pobject (030_gobcon.h), a pointer */
#else
    unsigned char pad[4];
#endif
    unsigned short id;          /* 0x0c */
    unsigned char pad2[2];
    unsigned char no;           /* 0x10 */
    unsigned char pad3;
    unsigned char connect[2];   /* 0x12 numbers of the connected objects */
} CobjGobj;

typedef struct Cobject {
    struct Cobject *prev;       /* 0x00 */
    struct Cobject *next;       /* 0x04 */
    Polygon *poly;              /* 0x08 polygon array (SetCobjPoly) */
    CobjGobj *link;             /* 0x0c */
    void *polygons;             /* 0x10 */
    unsigned short count;       /* 0x14 */
    unsigned short flags;       /* 0x16 */
    unsigned short id;          /* 0x18 */
    unsigned short state;       /* 0x1a */
    unsigned char type;         /* 0x1c */
    unsigned char kind;         /* 0x1d */
    unsigned char subtype;      /* 0x1e */
    unsigned char number;       /* 0x1f */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    char dw2_a20[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));   /* the vectors: 16-aligned */
#endif
    float position[4];          /* 0x20 */
    float rotation[4];          /* 0x30 */
    float minimum[4];           /* 0x40 */
    float maximum[4];           /* 0x50 */
} Cobject;                      /* 0x60 */

typedef struct {
    int sector;
    int sectors;
    int pad[2];
} CobjFile;

typedef struct {
    short count;                /* 0x00 -> Cobject.count */
    short id;                   /* 0x02 */
    unsigned short flags;       /* 0x04 */
    short pad;
    unsigned char type, kind, number, subtype;  /* 0x08 */
    float position[3];          /* 0x0c */
    float rotation[3];          /* 0x18 */
} CobjRecord;                   /* 0x24, followed by the polygon data */

typedef struct CobjMobj {
    unsigned char pad[0x44];
    struct CobjMobj *next;      /* 0x44 */
    Cobject *cobj[3];           /* 0x48 [0] owner, [1..2] connected objects */
    unsigned char number;       /* 0x54 */
    unsigned char kind;         /* 0x55 */
} CobjMobj;

/* struct-tag spelling: same alias set as the link fields (see LinkCobj). */
extern struct Cobject *pCobjHead, *pCobjTail;
extern CobjFile cobjFile[];
extern unsigned char *pCobjHeap, *pCobjHeapHead;
extern void *sec_read(int, int);
extern void *malloc(unsigned int);
extern void free(void *);
extern Cobject *NewCobject(void);
extern void FreeAllCobject(void);
extern void *SetCobjPoly(Cobject *, void *);
extern void SetCobj2Others(Cobject *);
extern void SetCobj2MobjConnect(void);
extern void sceVu0RotMatrix(Matrix *, const Matrix *, const Vector *);
extern void sceVu0FTOI0Vector(int *, const Vector *);
extern void sceVu0ITOF0Vector(Vector *, const int *);
extern CobjMobj *pMobjHead;

extern void sceVu0TransMatrix(Matrix *, const Matrix *, const Vector *);
extern void sceVu0ApplyMatrix(Vector *, const Matrix *, const Vector *);
extern void sceVu0OuterProduct(Vector *, const Vector *, const Vector *);
extern void sceVu0Normalize(Vector *, const Vector *);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memcpy(void *, const void *, __SIZE_TYPE__);
#else
extern void *memcpy(void *, const void *, unsigned int);
#endif
extern int SetBoundingBox(Object *, int);
extern int SetCobjList(Object *, int, int);
extern int fptosi(float);

#endif
