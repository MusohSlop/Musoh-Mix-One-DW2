#ifndef DW2_026_UNITALGO_H
#define DW2_026_UNITALGO_H
/* Shared declarations for /home/asuzuki/act3/sc/unitalgo.c (TU 026). Field names are
   reconstructions; only offsets are evidenced by the original code. */

typedef unsigned int U32;
typedef struct { float v[4]; } __attribute__((aligned(16))) UVector;
typedef struct { UVector m[4]; } UMatrix;

typedef struct {
    char pad0[0x44];
    float heading;              /* 0x44 */
} Mount;

typedef struct {
    float dst[2];               /* 0x00: formation target x,z (leader: heading) */
    char pad08[0x0e];
    unsigned char kind;         /* 0x16 */
    char pad17[5];
    unsigned char dead;         /* 0x1c */
    unsigned char visible;      /* 0x1d */
    char pad1e[0x56];
    U32 *status;                /* 0x74 */
    char pad78[0x10];
    Mount *mount;               /* 0x88 */
    char pad8c[8];
    float desiredHeading;       /* 0x94 */
    char pad98[8];
    float wx, wy, wz;           /* 0xa0 */
    char padac[0xf4];
    float pos[4];               /* 0x1a0 */
    char pad1b0[0x30];
    unsigned char active;       /* 0x1e0 */
    char pad1e1[11];
    short moveX, moveZ;         /* 0x1ec, 0x1ee */
    char pad1f0[0x60];
} Unit;                         /* 0x250 */

typedef struct {
    Unit unit[9];
    unsigned char pad;
    unsigned char leader;       /* 0x14d1 */
} Units;

typedef struct {
    char pad0[0x10];
    float x, z;                 /* 0x10 */
    char pad18[4];
    unsigned char dir;          /* 0x1c: heading in 45-degree steps */
    char pad1d[5];
    unsigned char cell[2];      /* 0x22 */
    char pad24[0x0c];
    unsigned char side;         /* 0x30 */
    unsigned char mode;         /* 0x31 */
} Group;

extern UVector formation_data[][9];
extern int fptosi(float);
extern void sceVu0ApplyMatrix(UVector *, UMatrix *, UVector *);

#endif
