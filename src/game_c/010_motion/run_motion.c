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
extern void run_frame_motion(int *motion, RunMotionModel *model, int first, int last, int flag, float frame);
extern void RunFaceMotion(RunMotionModel *model);

void run_motion(MotionPlayer *player, RunMotionModel *model)
{
    int done, first, last, flag;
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
    data = player->data;
    if (frame < 0.0f) {
        if (model->interpolated == 0) {
            set_interpolate_motion(data, model, first, last, flag, 0.0f);
            done = 1;
        }
        motion_interpolate_bones(&model->bones[first], first, last, frame);
    } else {
        run_frame_motion(data, model, first, last, flag, frame);
    }
    if (done)
        model->interpolated = 1;
    if (player->frame >= 0.0f)
        model->interpolated = 0;
    RunFaceMotion(model);
}
