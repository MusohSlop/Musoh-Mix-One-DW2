#ifndef DW2_010_MOTION_H
#define DW2_010_MOTION_H
/* Shared declarations for /home/asuzuki/act3/sc/motion.c (TU 010). */
#include "ee_macros.h"
#include "region.h"

/* Europe runs at 50 Hz: a motion frame advances 1.2 (60/50) game frames, and interpolation toward the
   target pose moves by step/-rate per frame instead of 1/-rate. */
#if DW2_PAL
#define MOTION_FRAME_STEP 1.2f
#define MOTION_STEP_MUL(d, step) ((d) * (step))
#else
#define MOTION_FRAME_STEP 1.0f
#define MOTION_STEP_MUL(d, step) (d)
#endif

/* One bone of a motion model (0x90 bytes). */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct MotionBone { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    float trans[4];             /* 0x00 */
    float rot[4];               /* 0x10 */
    float target_trans[4];      /* 0x20 */
    float target_rot[4];        /* 0x30 */
    unsigned char pad40[64]; void *dw2_p80[3];
    unsigned char dirty;        /* 0x8c */
    unsigned char mask;         /* 0x8d */
    unsigned char pad8e[2];
} MotionBone;
#else
typedef struct MotionBone {
    float trans[4];             /* 0x00 */
    float rot[4];               /* 0x10 */
    float target_trans[4];      /* 0x20 */
    float target_rot[4];        /* 0x30 */
    unsigned char pad40[0x4c];
    unsigned char dirty;        /* 0x8c */
    unsigned char mask;         /* 0x8d */
    unsigned char pad8e[2];
} MotionBone;
#endif

typedef struct MotionModel {
    unsigned char pad0[12];
    MotionBone *bones;          /* 0x0c */
} MotionModel;

/* Bone interpolation toward the target pose (body of interpolate_motion, inlined by run_motion). */
static __inline__ void motion_interpolate_bones(MotionBone *bone, int first, int last, float rate)
{
    int i;

    for (; first <= last; first++, bone++) {
        float *p, *q;

        for (i = 0, p = bone->rot; i < 3; p++) {
            if ((bone->mask >> (i++ + 3)) & 1)
                *p += ee_div_s(p[8] - *p, -rate);
        }
        for (i = 0, q = bone->trans; i < 3; q++) {
            if ((bone->mask >> i++) & 1)
                *q += ee_div_s(q[8] - *q, -rate);
        }
        bone->dirty = 0;
    }
}

#endif
