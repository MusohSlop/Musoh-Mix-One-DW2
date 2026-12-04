#ifndef DW2_004_VIEW_H
#define DW2_004_VIEW_H
/* Shared declarations for /home/asuzuki/act3/sc/view.c (TU 004). */
#include "ee_macros.h"
#include "region.h"

/* pad_data bits of the debug camera (the pad word << 16). SLUS_200.79 swaps circle and cross as everywhere in
   the US build (054_charsel, 068_stgclear, 081_title): pause_camera_cont rotates on cross (JP circle) and
   MoveOfView lifts the camera on circle (JP cross). */
#if DW2_REGION >= DW2_REGION_US
#define VIEW_PAD_DECIDE 0x40000000
#define VIEW_PAD_CANCEL 0x20000000
#else
#define VIEW_PAD_DECIDE 0x20000000
#define VIEW_PAD_CANCEL 0x40000000
#endif

typedef union {
    ee_u128 q;
    float f[4];
    struct { float x, y, z, w; } v;
} ViewVec;

/* Camera state, 0xc0 bytes (GameView, StackView[4]). */
typedef struct View {
    ViewVec up;        /* 0x00 */
    ViewVec zd;        /* 0x10 */
    ViewVec rot;       /* 0x20 */
    ViewVec pos;       /* 0x30 */
    ViewVec at;        /* 0x40 */
    ViewVec v50;       /* 0x50 */
    ViewVec v60;       /* 0x60 */
    ViewVec v70;       /* 0x70 */
    ViewVec v80;       /* 0x80 */
    float f90;         /* 0x90 */
    float fov;         /* 0x94 */
    int i98;           /* 0x98 */
    int i9c;           /* 0x9c */
    int ia0;           /* 0xa0 */
    int ia4;           /* 0xa4 */
    int mode;          /* 0xa8 */
    float fac;         /* 0xac */
    float fb0;         /* 0xb0 */
    int tail[3];       /* 0xb4 */
} View;

typedef float VuVector[4] __attribute__((aligned(16)));
typedef float VuMatrix[4][4] __attribute__((aligned(16)));

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memset(void *dst, int value, __SIZE_TYPE__ size);
#else
extern void *memset(void *dst, int value, unsigned int size);
#endif
extern void sceVu0ApplyMatrix(VuVector v0, VuMatrix m, VuVector v1);

extern void sceVu0CameraMatrix(VuMatrix m, VuVector p, VuVector zd, VuVector yd);
extern VuMatrix GsWVMATRIX;

/* The nine quadwords of a view, through ee_copy16. */
#define COPY_VIEW_QUADS(d, s) { \
    ee_copy16(&(d)->up, &(s)->up); ee_copy16(&(d)->zd, &(s)->zd); \
    ee_copy16(&(d)->rot, &(s)->rot); ee_copy16(&(d)->pos, &(s)->pos); \
    ee_copy16(&(d)->at, &(s)->at); ee_copy16(&(d)->v50, &(s)->v50); \
    ee_copy16(&(d)->v60, &(s)->v60); ee_copy16(&(d)->v70, &(s)->v70); \
    ee_copy16(&(d)->v80, &(s)->v80); }

/* Whole-view copy: the quadwords, then the scalars in field order. */
#define COPY_VIEW(d, s) { \
    COPY_VIEW_QUADS(d, s) \
    (d)->f90 = (s)->f90; (d)->fov = (s)->fov; (d)->i98 = (s)->i98; \
    (d)->i9c = (s)->i9c; (d)->ia0 = (s)->ia0; (d)->ia4 = (s)->ia4; \
    (d)->mode = (s)->mode; (d)->fac = (s)->fac; (d)->fb0 = (s)->fb0; }

/* Push of a view whose mode is known to be 0: the saved copy gets mode 0. */
#define COPY_VIEW_MODE0(d, s) { \
    COPY_VIEW_QUADS(d, s) \
    (d)->mode = 0; \
    (d)->f90 = (s)->f90; (d)->fov = (s)->fov; (d)->i98 = (s)->i98; \
    (d)->i9c = (s)->i9c; (d)->ia0 = (s)->ia0; (d)->ia4 = (s)->ia4; \
    (d)->fac = (s)->fac; (d)->fb0 = (s)->fb0; }

extern View GameView;
extern View StackView[4];
extern int StackViewID;
extern int ViewDebFlag;
extern int gGameMode;

extern void SetViewAttackPoint(View *view, VuVector target, VuVector dir);
extern void SetViewOneShot(View *view, VuVector target, VuVector dir, float angle, float dist);
extern int rand(void);
extern void sceVu0Normalize(VuVector v0, VuVector v1);
extern float get_height2(VuVector pos, VuVector normal, int **ground, int mode);
extern void PushOfViewData(void);
extern void sceVu0ScaleVector(VuVector v0, VuVector v1, float s);
extern int ColliSetTransparent(void *unused, VuVector from, VuVector to, VuVector pos, VuVector normal, int force);
extern float DistVector3D(VuVector a, VuVector b);
extern float DistVector2D(VuVector a, VuVector b);

/* Collision object returned by the camera collision tests (fields used here only). */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a Gobject (attr at 0x28) and a Cobject (link at 0x18, flags at 0x2a) */
typedef struct ColliModel {
    void *dw2_p0[3];
    char pad0c[16];
    unsigned int flags;         /* 0x1c */
} ColliModel;
typedef struct ColliObj {
    void *dw2_p0[3];
    ColliModel *model;          /* 0x0c */
    void *dw2_p10;
    char pad14[2];
    unsigned short flags;       /* 0x16 */
} ColliObj;
#else
typedef struct ColliModel {
    char pad0[28];
    unsigned int flags;         /* 0x1c */
} ColliModel;
typedef struct ColliObj {
    char pad0[12];
    ColliModel *model;          /* 0x0c */
    char pad10[6];
    unsigned short flags;       /* 0x16 */
} ColliObj;
#endif
extern int CollisionDetectFobjCamera(VuVector hit, VuVector normal, VuVector from, VuVector to);
extern ColliObj *CollisionDetectCobjCameraTrans(VuVector hit, VuVector normal, VuVector from, VuVector to,
                                                float *dist);

/* Written asynchronously by main_callback (0x201b38), hence volatile. */
extern volatile unsigned long long pad_data;
extern float MAX_XZANG;
extern float MAX_YZANG;

/* Wrap an angle into [-pi, pi]. */
static __inline__ float wrap_angle(float a)
{
    if (a > 3.1415927f)
        a -= 6.2831855f;
    else if (a < -3.1415927f)
        a += 6.2831855f;
    return a;
}

/* Look-at point 300 units along the rotated view axis (body of View_rt2atp, also expanded
   inline by AngMovOfView). */
static __inline__ void view_rt2atp(View *view)
{
    VuVector dir;
    VuMatrix m;

    memset(dir, 0, sizeof(dir));
    dir[2] = 300.0f;
    ee_unit_matrix(m);
    ee_vu0_rot_matrix_z(m, m, view->rot.v.z);
    ee_vu0_rot_matrix_x(m, m, view->rot.v.x);
    ee_vu0_rot_matrix_y(m, m, view->rot.v.y);
    sceVu0ApplyMatrix(dir, m, dir);
    ee_vadd_xyzw(&view->at, &view->pos, dir);
}

/* Rotation from position -> look-at (body of View_atp2rt, also expanded inline). */
static __inline__ void view_atp2rt(View *view)
{
    VuVector d;
    float dx, dz, dist;

    ee_vsub_xyzw(d, &view->at, &view->pos);
    dx = d[0];
    dz = d[2];
    dist = ee_vu0_sqrt(dx * dx + dz * dz);
    view->rot.v.x = -ee_vu0_atan2(d[1], dist);
    view->rot.v.y = ee_vu0_atan2(dx, dz);
}

#endif
