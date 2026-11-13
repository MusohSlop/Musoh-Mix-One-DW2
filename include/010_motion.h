#ifndef DW2_010_MOTION_H
#define DW2_010_MOTION_H
/* Shared declarations for /home/asuzuki/act3/sc/motion.c (TU 010). */
#include "ee_macros.h"

/* One bone of a motion model (0x90 bytes). */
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
