#ifndef DW2_026_UNITALGO_H
#define DW2_026_UNITALGO_H
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
/* Shared declarations for /home/asuzuki/act3/sc/unitalgo.c (TU 026). Field names are
   reconstructions; only offsets are evidenced by the original code. */

typedef unsigned int U32;
typedef struct { float v[4]; } __attribute__((aligned(16))) UVector;
typedef struct { UVector m[4]; } UMatrix;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the horse's frame (021_frame.h Frame: its motion at 0x58, its angle at 0x64) */
typedef struct {
    char pad0[__SIZEOF_POINTER__ == 8 ? 0x58 : 0x3c];
    unsigned short kind;        /* 0x3c */
    char pad3e[__SIZEOF_POINTER__ == 8 ? 10 : 6];
    float heading;              /* 0x44 */
} Mount;
#else
typedef struct {
    char pad0[0x3c];
    unsigned short kind;        /* 0x3c */
    char pad3e[6];
    float heading;              /* 0x44 */
} Mount;
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the unit's ground, a collision object (040_cobcon.h Cobject: five pointers first, its flags at 0x2a) */
typedef struct {
    char pad0[__SIZEOF_POINTER__ == 8 ? 0x2a : 0x16];
    unsigned short flags;       /* 0x16 */
} UnitExtra;
#else
typedef struct {
    char pad0[0x16];
    unsigned short flags;       /* 0x16 */
} UnitExtra;
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    float dst[2];               /* 0x00: formation target x,z (leader: heading) */
    signed char cell[2];        /* 0x08: 5000-unit map cell */
    unsigned char block[2];     /* 0x0a: 1000-unit block */
    char pad0c[8];
    unsigned char index;        /* 0x14: slot in its group */
    unsigned char side;         /* 0x15 */
    unsigned char kind;         /* 0x16 */
    unsigned char action;       /* 0x17 */
    unsigned char target;       /* 0x18: unit slot inside the enemy group */
    unsigned char enemy;        /* 0x19: enemy group */
    unsigned char mode;         /* 0x1a */
    char pad1b;
    unsigned char dead;         /* 0x1c */
    unsigned char visible;      /* 0x1d */
    char pad1e[2];
    unsigned char attack;       /* 0x20 */
    unsigned char aflags;       /* 0x21 */
    char pad22[0x0a];
    unsigned char stance;       /* 0x2c */
    char pad2d[5];
    short wait;                 /* 0x32 */
    char pad34[8];
    float range;                /* 0x3c */
    float face;                 /* 0x40 */
    float pitch;                /* 0x44 */
    int value;                  /* 0x48 */
    unsigned char speed;        /* 0x4c */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC (64-bit): every pointer of the unit is a pointer member in every view of it (m64_views.py); the motion
       frame (the Frame of check_chara_coregion.c and the motion units) starts at 0x50: its pointers are 0x70-0x88,
       0x1fc and 0x21c of the unit */
    char pad4d[0x23];
    void *dw2_p70;              /* 0x70: frame motions */
    U32 *status;                /* 0x74: frame entry */
    void *dw2_p78;              /* 0x78: frame animations */
    void *dw2_p7c;              /* 0x7c: frame animation */
    void *dw2_p80;              /* 0x80: frame motion set */
    void *dw2_p84;              /* 0x84: frame ride */
#else
    char pad4d[0x27];
    U32 *status;                /* 0x74 */
    char pad78[0x10];
#endif
    Mount *mount;               /* 0x88 */
    short motion;               /* 0x8c */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC: 0x90 (the frame's 0x40) and 0x1a0 16-aligned in 64-bit, as the views that read vectors there have them
       (no-ops in 32-bit) */
    char pad8e[2];
    char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    char pad90[4];
    float desiredHeading;       /* 0x94 */
    char pad98[8];
    float wx, wy, wz;           /* 0xa0 */
    char padac[100]; void *dw2_p110[3]; char dw2_padac_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_padac_120[128];
    char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
#else
    char pad8e[6];
    float desiredHeading;       /* 0x94 */
    char pad98[8];
    float wx, wy, wz;           /* 0xa0 */
    char padac[0xf4];
#endif
    float pos[4];               /* 0x1a0 */
    char pad1b0[0x30];
    unsigned char active;       /* 0x1e0 */
    char pad1e1[3];
    U32 order;                  /* 0x1e4 */
    char pad1e8[4];
    short moveX, moveZ;         /* 0x1ec, 0x1ee */
    char pad1f0[0x0c];
    UnitExtra *extra;           /* 0x1fc */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    char pad200[0x1c];
    void *dw2_p21c;             /* 0x21c: frame partner */
    char pad220[0x30];
#else
    char pad200[0x50];
#endif
} Unit;                         /* 0x250 */
#else
typedef struct {
    float dst[2];               /* 0x00: formation target x,z (leader: heading) */
    signed char cell[2];        /* 0x08: 5000-unit map cell */
    unsigned char block[2];     /* 0x0a: 1000-unit block */
    char pad0c[8];
    unsigned char index;        /* 0x14: slot in its group */
    unsigned char side;         /* 0x15 */
    unsigned char kind;         /* 0x16 */
    unsigned char action;       /* 0x17 */
    unsigned char target;       /* 0x18: unit slot inside the enemy group */
    unsigned char enemy;        /* 0x19: enemy group */
    unsigned char mode;         /* 0x1a */
    char pad1b;
    unsigned char dead;         /* 0x1c */
    unsigned char visible;      /* 0x1d */
    char pad1e[2];
    unsigned char attack;       /* 0x20 */
    unsigned char aflags;       /* 0x21 */
    char pad22[0x0a];
    unsigned char stance;       /* 0x2c */
    char pad2d[5];
    short wait;                 /* 0x32 */
    char pad34[8];
    float range;                /* 0x3c */
    float face;                 /* 0x40 */
    float pitch;                /* 0x44 */
    int value;                  /* 0x48 */
    unsigned char speed;        /* 0x4c */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC (64-bit): every pointer of the unit is a pointer member in every view of it (m64_views.py); the motion
       frame (the Frame of check_chara_coregion.c and the motion units) starts at 0x50: its pointers are 0x70-0x88,
       0x1fc and 0x21c of the unit */
    char pad4d[0x23];
    void *dw2_p70;              /* 0x70: frame motions */
    U32 *status;                /* 0x74: frame entry */
    void *dw2_p78;              /* 0x78: frame animations */
    void *dw2_p7c;              /* 0x7c: frame animation */
    void *dw2_p80;              /* 0x80: frame motion set */
    void *dw2_p84;              /* 0x84: frame ride */
#else
    char pad4d[0x27];
    U32 *status;                /* 0x74 */
    char pad78[0x10];
#endif
    Mount *mount;               /* 0x88 */
    short motion;               /* 0x8c */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC: 0x90 (the frame's 0x40) and 0x1a0 16-aligned in 64-bit, as the views that read vectors there have them
       (no-ops in 32-bit) */
    char pad8e[2];
    char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    char pad90[4];
    float desiredHeading;       /* 0x94 */
    char pad98[8];
    float wx, wy, wz;           /* 0xa0 */
    char padac[0xf4];
    char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
#else
    char pad8e[6];
    float desiredHeading;       /* 0x94 */
    char pad98[8];
    float wx, wy, wz;           /* 0xa0 */
    char padac[0xf4];
#endif
    float pos[4];               /* 0x1a0 */
    char pad1b0[0x30];
    unsigned char active;       /* 0x1e0 */
    char pad1e1[3];
    U32 order;                  /* 0x1e4 */
    char pad1e8[4];
    short moveX, moveZ;         /* 0x1ec, 0x1ee */
    char pad1f0[0x0c];
    UnitExtra *extra;           /* 0x1fc */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    char pad200[0x1c];
    void *dw2_p21c;             /* 0x21c: frame partner */
    char pad220[0x30];
#else
    char pad200[0x50];
#endif
} Unit;                         /* 0x250 */
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    Unit unit[9];
    unsigned char side;         /* 0x14d0 */
    unsigned char leader;       /* 0x14d1 */
    short index;                /* 0x14d2: group_info[side][index] */
    char pad14d4[8];
    unsigned char *data;        /* 0x14dc */
} Units;                        /* 0x14e0 */
#else
typedef struct {
    Unit unit[9];
    unsigned char side;         /* 0x14d0 */
    unsigned char leader;       /* 0x14d1 */
    short index;                /* 0x14d2: group_info[side][index] */
    char pad14d4[8];
    unsigned char *data;        /* 0x14dc */
} Units;                        /* 0x14e0 */
#endif

extern Units *unit_group;

typedef struct {
    float px, pz;               /* 0x00: current position */
    float ex, ez;               /* 0x08: enemy position */
    float x, z;                 /* 0x10: destination */
    float angle;                /* 0x18 */
    unsigned char dir;          /* 0x1c: heading in 45-degree steps */
    char pad1d;
    unsigned char cell[2];      /* 0x1e */
    char pad20[2];
    unsigned char cell2[2];     /* 0x22 */
    unsigned char base[2];      /* 0x24 */
    signed char kind;           /* 0x26 */
    char pad27;
    short retreat;              /* 0x28 */
    char pad2a[6];
    unsigned char side;         /* 0x30 */
    unsigned char mode;         /* 0x31 */
    unsigned char unknown;      /* 0x32 */
    unsigned char target;       /* 0x33 */
    unsigned char index;        /* 0x34 */
    unsigned char unit_index;   /* 0x35 */
    unsigned char health;       /* 0x36 */
    unsigned char locked;       /* 0x37 */
    unsigned char lock_target;  /* 0x38 */
    unsigned char lost;         /* 0x39 */
    char pad3a[2];
    short timer;                /* 0x3c */
    char pad3e[2];
    int value;                  /* 0x40 */
    char pad44[8];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL32(unsigned char) data;        /* 0x4c */
#else
    unsigned char *data;        /* 0x4c */
#endif
} Group;                        /* 0x50 */

extern Group group_info[2][255];

typedef struct {
    unsigned char active;       /* 0x00 */
    char pad01[3];
    unsigned char speed;        /* 0x04 */
    unsigned char busy;         /* 0x05 */
    char pad06[2];
    float x, z;                 /* 0x08 */
} EnemyCheck;                   /* 0x10 */

extern EnemyCheck *enemy_for_check;
extern U32 gGameMode;
extern UVector formation_data[][9];
extern unsigned char block_data[80][80];
extern int fptosi(float);
extern void sceVu0ApplyMatrix(UVector *, UMatrix *, UVector *);
extern int reach_pos_unit(Unit *, float *);
extern void move_to_target_org(Unit *, float *, int);
extern int rotate_direction_unit(Unit *, float);
extern int move_base(Group *, unsigned char *, int);
extern int check_near_group_detour(Group *, int, unsigned char *, unsigned char *, int, float);
extern int check_start_battle(Group *, int, int);
extern int check_contact_group(Group *, int, int);
extern int check_influence(Group *, EnemyCheck *, int);
extern int get_move_target(Group *, float *, int);
extern int get_direction(float *, float *, float *);
int check_contact_unit(Group *, Unit *, Units *, Unit *);
extern int check_near_unit(Unit *, Units *, int);
extern void shift_move_90_same_dir(Unit *);
extern unsigned char dir_to_block[][4];
extern unsigned char field_wall_data[33][33];
extern int CollisionDetectUnitLine(float *, float *, int);
void battle_algo_unit(Group *, Unit *, Units *, Unit *);
void battle_algo_unit_archer(Group *, Unit *, Units *, Unit *);
void battle_algo_unit_cavarly(Group *, Unit *, Units *, Unit *);

/* Heading wrap written as a statement macro: SRC is evaluated again for the lower bound. */
#define WRAP_ANGLE(dst, src) \
    if ((src) > UA_PI) (dst) = (src) - UA_PI2; \
    else { (dst) = (src); if ((src) <= -UA_PI) (dst) += UA_PI2; }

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
    return normalize_angle(ee_div_s(g->dir * 45.0f * UA_PI, 180.0f));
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

/* Walk a leader toward target; once there, turn it to angle. Nonzero when it faces angle. */
static __inline__ int move_leader_to(Unit *u, float *target, float dir)
{
    signed char cell[2];
    int mode, arrived, done;
    float angle = dir;

    mode = 2;
    done = 0;
    arrived = 0;
    cell[0] = fptosi(target[0]) / 1000;
    cell[1] = fptosi(target[2]) / 1000;
    if (block_data[cell[0]][cell[1]] & 0x82) mode = 1;
    if (!reach_pos_unit(u, target)) move_to_target_org(u, target, mode);
    else arrived = 1;
    if (arrived) {
        if (*u->status & 0x08000000) {
            if (u->mount->kind < 7 && rotate_direction_unit(u, angle)) done = 1;
        } else if (rotate_direction_unit(u, angle)) done = 1;
    }
    return done;
}

#endif
