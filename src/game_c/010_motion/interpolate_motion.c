#include "010_motion.h"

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
