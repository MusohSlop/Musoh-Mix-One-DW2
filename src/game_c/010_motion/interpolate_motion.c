#include "010_motion.h"

#if DW2_REGION >= DW2_REGION_EU
/* Europe: the 50 Hz step is clamped to the frames left (-rate) and scales each interpolation step; the bone
   index runs in a copy of first, as in RunFaceMotion's inline expansion. */
void interpolate_motion(MotionModel *model, int first, int last, float rate, float step)
{
    MotionBone *bone;
    int i;
    int index;

    if (-rate < step)
        step = -rate;
    index = first;
    bone = &model->bones[index];
    for (; index <= last; index++) {
        MotionBone *next;
        float *p, *q;

        i = 0;
        next = bone + 1;
        for (p = bone->rot; i < 3; p++) {
            if ((bone->mask >> (i++ + 3)) & 1)
                *p += ee_div_s(MOTION_STEP_MUL(p[8] - *p, step), -rate);
        }
        for (i = 0, q = bone->trans; i < 3; q++) {
            if ((bone->mask >> i++) & 1)
                *q += ee_div_s(MOTION_STEP_MUL(q[8] - *q, step), -rate);
        }
        bone->dirty = 0;
        bone = next;
    }
}
#else
void interpolate_motion(MotionModel *model, int first, int last, float rate)
{
    MotionBone *bone = &model->bones[first];
    int i;

    for (; first <= last; first++) {
        MotionBone *next = bone + 1;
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
        bone = next;
    }
}
#endif
