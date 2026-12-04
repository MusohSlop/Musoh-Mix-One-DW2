#include "010_motion.h"

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct RunMotionModel { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char pad0[8]; void *dw2_p8;
    MotionBone *bones;          /* 0x0c */
    unsigned char pad10[0]; void *dw2_p10[4]; unsigned char dw2_pad10_20[2];
    short bone_count;           /* 0x22 */
    unsigned char pad24[3];
    signed char interpolated;   /* 0x27 */
    unsigned char pad28[8]; char dw2_a30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad28_30[896]; char dw2_a3b0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad28_3b0[3760]; void *dw2_p1260[2]; unsigned char dw2_pad28_1268[8]; char dw2_a1270[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad28_1270[3760]; void *dw2_p2120[2]; unsigned char dw2_pad28_2128[8]; char dw2_a2130[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad28_2130[24]; void *dw2_p2148; unsigned char dw2_pad28_214c[28]; void *dw2_p2168; unsigned char dw2_pad28_216c[28]; void *dw2_p2188; unsigned char dw2_pad28_218c[28]; void *dw2_p21a8; unsigned char dw2_pad28_21ac[20]; char dw2_a21c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_pad28_21c0[4]; char dw2_a21c4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_pad28_21c4[20];
    int custom;                 /* 0x21d8 */
} RunMotionModel;
#else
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
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct MotionPlayer { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    float frame;                /* 0x00 */
    unsigned char pad4[4];
    float step;                 /* 0x08 EU: frames per tick, read by the interpolation */
    unsigned char padc[20]; void *dw2_p20;
    int *flags;                 /* 0x24 */
    unsigned char pad28[0]; void *dw2_p28[2];
    int *data;                  /* 0x30 */
} MotionPlayer;
#else
typedef struct MotionPlayer {
    float frame;                /* 0x00 */
    unsigned char pad4[4];
    float step;                 /* 0x08 EU: frames per tick, read by the interpolation */
    unsigned char padc[0x18];
    int *flags;                 /* 0x24 */
    unsigned char pad28[8];
    int *data;                  /* 0x30 */
} MotionPlayer;
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void set_interpolate_motion(int *motion, RunMotionModel *model, int first, int last, float rate);
#define set_interpolate_motion(m, md, f, l, flag, r) (set_interpolate_motion)(m, md, f, l, r)   /* (the definition takes no flag) */
#else
extern void set_interpolate_motion(int *motion, RunMotionModel *model, int first, int last, int flag, float rate);
#endif
/* The float precedes integer setup at this call site; the EE uses separate argument banks. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void run_frame_motion(int *motion, RunMotionModel *model, unsigned int first, unsigned int last, float frame);
#define run_frame_motion(fr, m, md, f, l, flag) (run_frame_motion)(m, md, f, l, fr)   /* (as the definition: no flag) */
#else
extern void run_frame_motion(float frame, int *motion, RunMotionModel *model, int first, int last, int flag);
#endif
extern void RunFaceMotion(RunMotionModel *model);

void run_motion(MotionPlayer *player, RunMotionModel *model)
{
    int done, first, last, flag, interpolated;
    float frame;
#if DW2_REGION >= DW2_REGION_EU
    float player_step, step;
#endif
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
#if DW2_REGION >= DW2_REGION_EU
    player_step = player->step;
#endif
    data = player->data;
    if (frame < 0.0f) {
        if (interpolated == 0) {
            set_interpolate_motion(data, model, first, last, flag, 0.0f);
            done = 1;
        }
#if DW2_REGION >= DW2_REGION_EU
        step = player_step;
        if (-frame < step)
            step = -frame;
#endif
        {
            int index = first;
            int component;
            MotionBone *bone = &model->bones[index];
            for (; index <= last; index++, bone++) {
                float *p, *q;
                float divisor;
                for (component = 0, p = bone->rot; component < 3; p++) {
                    if ((bone->mask >> (component++ + 3)) & 1)
                        *p += ee_div_s(MOTION_STEP_MUL(p[8] - *p, step), -frame);
                }
                component = 0;
                divisor = -frame;
                q = bone->trans;
                for (; component < 3; q++) {
                    if ((bone->mask >> component++) & 1)
                        *q += ee_div_s(MOTION_STEP_MUL(q[8] - *q, step), divisor);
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
