#include "010_motion.h"

typedef struct RunMotionModel {
    unsigned char pad0[12];
    MotionBone *bones;          /* 0x0c */
    unsigned char pad10[0x22 - 0x10];
    short bone_count;           /* 0x22 */
    unsigned char pad24[3];
    signed char interpolated;   /* 0x27 */
    unsigned char pad28[0x21d8 - 0x28];
    int custom;                 /* 0x21d8 */
} RunMotionModel;

typedef struct MotionPlayer {
    float frame;                /* 0x00 */
    unsigned char pad4[0x20];
    int *flags;                 /* 0x24 */
    unsigned char pad28[8];
    int *data;                  /* 0x30 */
} MotionPlayer;

extern void set_interpolate_motion(int *motion, RunMotionModel *model, int first, int last, int flag, float rate);
/* The float precedes integer setup at this call site; the EE uses separate argument banks. */
extern void run_frame_motion(float frame, int *motion, RunMotionModel *model, int first, int last, int flag);
extern void RunFaceMotion(RunMotionModel *model);

void run_motion(MotionPlayer *player, RunMotionModel *model)
{
    int done, first, last, flag, interpolated;
    float frame;
    int *data;

    if (model->custom == 0) {
        first = 0;
        last = 33;
        flag = *player->flags & 0x4000;
    } else {
        first = 0;
        flag = 0;
        last = model->bone_count - 1;
    }
    frame = player->frame;
    done = 0;
    interpolated = model->interpolated;
    data = player->data;
    if (frame < 0.0f) {
        if (interpolated == 0) {
            set_interpolate_motion(data, model, first, last, flag, 0.0f);
            done = 1;
        }
        {
            int index = first;
            int component;
            MotionBone *bone = &model->bones[index];
            for (; index <= last; index++, bone++) {
                float *p, *q;
                float divisor;
                for (component = 0, p = bone->rot; component < 3; p++) {
                    if ((bone->mask >> (component++ + 3)) & 1)
                        *p += ee_div_s(p[8] - *p, -frame);
                }
                component = 0;
                divisor = -frame;
                q = bone->trans;
                for (; component < 3; q++) {
                    if ((bone->mask >> component++) & 1)
                        *q += ee_div_s(q[8] - *q, divisor);
                }
                bone->dirty = 0;
            }
        }
    } else {
        run_frame_motion(frame, data, model, first, last, flag);
    }
    if (done)
        model->interpolated = 1;
    if (player->frame >= 0.0f)
        model->interpolated = 0;
    RunFaceMotion(model);
}
