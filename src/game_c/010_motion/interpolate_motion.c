#include "010_motion.h"

#if DW2_REGION >= DW2_REGION_EU
void interpolate_motion(MotionModel *model, int first, int last, float rate, float step)
#else
void interpolate_motion(MotionModel *model, int first, int last, float rate)
#endif
{
#if DW2_REGION >= DW2_REGION_EU
    MotionBone *bone;
    int i;

    if (-rate < step)
        step = -rate;
    bone = &model->bones[first];
#else
    MotionBone *bone = &model->bones[first];
    int i;
#endif

    for (; first <= last; first++) {
#if DW2_REGION >= DW2_REGION_EU
        MotionBone *next;
        float *p, *q;

        i = 0;
        next = bone + 1;
        for (p = bone->rot; i < 3; p++) {
#else
        MotionBone *next = bone + 1;
        float *p, *q;

        for (i = 0, p = bone->rot; i < 3; p++) {
#endif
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
