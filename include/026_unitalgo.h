#ifndef DW2_026_UNITALGO_H
#define DW2_026_UNITALGO_H
/* Shared declarations for /home/asuzuki/act3/sc/unitalgo.c (TU 026). Field names are
   reconstructions; only offsets are evidenced by the original code. */

typedef unsigned int U32;
typedef struct { float v[4]; } __attribute__((aligned(16))) UVector;
typedef struct { UVector m[4]; } UMatrix;

typedef struct {
    char pad0[0x3c];
    unsigned short kind;        /* 0x3c */
    char pad3e[6];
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
    unsigned char base[2];      /* 0x24 */
    char pad26[0x0a];
    unsigned char side;         /* 0x30 */
    unsigned char mode;         /* 0x31 */
} Group;

extern UVector formation_data[][9];
extern unsigned char block_data[80][80];
extern int fptosi(float);
extern void sceVu0ApplyMatrix(UVector *, UMatrix *, UVector *);
extern int reach_pos_unit(Unit *, float *);
extern void move_to_target_org(Unit *, float *, int);
extern int rotate_direction_unit(Unit *, float);
extern void move_base(Group *, unsigned char *, int);

#define UA_PI 3.1415927410125732f
#define UA_PI2 6.2831854820251465f

static __inline__ float normalize_angle(float a)
{
    if (a > UA_PI) a -= UA_PI2;
    else if (a <= -UA_PI) a += UA_PI2;
    return a;
}

static __inline__ float group_angle(Group *g)
{
    return normalize_angle(g->dir * 45.0f * UA_PI / 180.0f);
}

/* Place every living follower of a group at its formation slot around center,
   rotated by the leader heading. ee_* primitives: include/ee_macros.h. */
static __inline__ void set_formation_target(Units *units, float *center, float angle, int type)
{
    UVector v;
    UMatrix m;
    Unit *u;
    int j;

    units->unit[0].dst[0] = angle;
    ee_unit_matrix(&m);
    ee_vu0_rot_matrix_y(&m, &m, angle);
    for (j = 1, u = &units->unit[1]; j < 9; j++, u++) {
        if (u->dead) continue;
        sceVu0ApplyMatrix(&v, &m, &formation_data[type][j]);
        u->dst[0] = center[0] + v.v[0];
        u->dst[1] = center[1] + v.v[2];
    }
}

#endif
