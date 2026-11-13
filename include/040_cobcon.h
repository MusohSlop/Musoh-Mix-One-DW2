#ifndef DW2_040_COBCON_H
#define DW2_040_COBCON_H
/* Shared declarations for /home/asuzuki/act3/sc/cobcon.c (TU 040). Names are reconstructions;
   offsets are evidenced by the original code. */

typedef struct __attribute__((aligned(16))) { float x, y, z, w; } Vector;
typedef struct { Vector columns[4]; } Matrix;

typedef struct {
    Vector normal;              /* 0x00 */
    Vector *vertices;           /* 0x10 */
    int count;                  /* 0x14 */
    Vector *original;           /* 0x18 */
    int reserved;               /* 0x1c */
} Polygon;                      /* 0x20 */

typedef struct {
    int reserved[2];
    Polygon *polygons;          /* 0x08 */
    int padding[2];
    unsigned short count;       /* 0x14 */
    unsigned short flags;       /* 0x16 */
    int more[2];
    Vector position;            /* 0x20 */
    Vector rotation;            /* 0x30 */
} Object;

extern void sceVu0TransMatrix(Matrix *, const Matrix *, const Vector *);
extern void sceVu0ApplyMatrix(Vector *, const Matrix *, const Vector *);
extern void sceVu0OuterProduct(Vector *, const Vector *, const Vector *);
extern void sceVu0Normalize(Vector *, const Vector *);
extern void *memcpy(void *, const void *, unsigned int);
extern void SetBoundingBox(Object *, int);

#endif
