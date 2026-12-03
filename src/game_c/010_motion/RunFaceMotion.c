#include "010_motion.h"

typedef struct FaceMotion {     /* 0x20 bytes */
    float frame;                /* 0x00 */
    float rate;                 /* 0x04 */
    int *data;                  /* 0x08 */
    int interpolated;           /* 0x0c */
    int first;                  /* 0x10 */
    int last;                   /* 0x14 */
    int pad18[2];
} FaceMotion;

typedef struct FaceMotionSet {
    FaceMotion face[4];         /* 0x00 */
    int count;                  /* 0x80 */
} FaceMotionSet;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct FaceMotionModel { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char pad0[8]; void *dw2_p8;
    MotionBone *bones;          /* 0x0c */
    unsigned char pad10[0]; void *dw2_p10[4]; unsigned char dw2_pad10_20[16]; char dw2_a30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad10_30[896]; char dw2_a3b0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad10_3b0[3760]; void *dw2_p1260[2]; unsigned char dw2_pad10_1268[8]; char dw2_a1270[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad10_1270[3760]; void *dw2_p2120[2]; unsigned char dw2_pad10_2128[8]; char dw2_a2130[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad10_2130[16];
    FaceMotionSet faces;        char dw2_a21c4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); /* 0x2140 */
    unsigned char pad21c4[0x21d8 - 0x21c4];
    int custom;                 /* 0x21d8 */
} FaceMotionModel;
#else
typedef struct FaceMotionModel {
    unsigned char pad0[12];
    MotionBone *bones;          /* 0x0c */
    unsigned char pad10[0x2140 - 0x10];
    FaceMotionSet faces;        /* 0x2140 */
    unsigned char pad21c4[0x21d8 - 0x21c4];
    int custom;                 /* 0x21d8 */
} FaceMotionModel;
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void set_interpolate_motion(int *motion, FaceMotionModel *model, int first, int last, float rate);
#define set_interpolate_motion(m, md, f, l, flag, r) (set_interpolate_motion)(m, md, f, l, r)   /* (the definition takes no flag) */
#else
extern void set_interpolate_motion(int *motion, FaceMotionModel *model, int first, int last, int flag, float rate);
#endif
#if DW2_REGION >= DW2_REGION_EU
/* Europe: the float precedes integer setup at this call site (as in run_motion); the EE uses separate argument banks. */
extern void run_frame_motion(float frame, int *motion, FaceMotionModel *model, int first, int last);
#else
extern void run_frame_motion(int *motion, FaceMotionModel *model, int first, int last, float frame);
#endif

void RunFaceMotion(FaceMotionModel *model)
{
    FaceMotionSet *faces;
    FaceMotion *face;
    int i;

    if (model->custom == 1)
        return;
    faces = &model->faces;
#if DW2_REGION >= DW2_REGION_EU
    for (i = 0, face = faces->face; i < faces->count;) {
        FaceMotion *next_face = face + 1;
        int next_index = i + 1;
#else
    for (i = 0, face = faces->face; i < faces->count; face++) {
        int next_index = i + 1;
#endif
        if (face->frame < 0.0f) {
            int interpolated = face->interpolated;
            float frame = face->frame;
            float rate = face->rate;
            int done = 0;
            int *data = face->data;
            int first = face->first;
            int last = face->last;
#if DW2_REGION >= DW2_REGION_EU
            float step;
#endif

            if (frame < 0.0f) {
                if (interpolated == 0) {
                    set_interpolate_motion(data, model, first, last, 0, rate);
                    done = 1;
                }
#if DW2_REGION >= DW2_REGION_EU
                step = MOTION_FRAME_STEP;
                if (-frame < step)
                    step = -frame;
#endif
                {
                    int index = first;
                    int component;
                    MotionBone *bone = &model->bones[index];
                    for (; index <= last; index++) {
                        MotionBone *next;
                        float *p, *q;
#if DW2_REGION >= DW2_REGION_EU
                        float divisor;
#endif
                        component = 0;
                        next = bone + 1;
                        for (p = bone->rot; component < 3; p++) {
                            if ((bone->mask >> (component++ + 3)) & 1)
                                *p += ee_div_s(MOTION_STEP_MUL(p[8] - *p, step), -frame);
                        }
#if DW2_REGION >= DW2_REGION_EU
                        component = 0;
                        divisor = -frame;
                        q = bone->trans;
                        for (; component < 3; q++) {
                            if ((bone->mask >> component++) & 1)
                                *q += ee_div_s(MOTION_STEP_MUL(q[8] - *q, step), divisor);
                        }
#else
                        for (component = 0, q = bone->trans; component < 3; q++) {
                            if ((bone->mask >> component++) & 1)
                                *q += ee_div_s(MOTION_STEP_MUL(q[8] - *q, step), -frame);
                        }
#endif
                        bone->dirty = 0;
                        bone = next;
                    }
                }
            } else {
#if DW2_REGION >= DW2_REGION_EU
                run_frame_motion(frame, data, model, first, last);
#else
                run_frame_motion(data, model, first, last, frame);
#endif
            }
            if (done)
                face->interpolated = 1;
            face->frame += MOTION_FRAME_STEP;
        }
        i = next_index;
#if DW2_REGION >= DW2_REGION_EU
        face = next_face;
#endif
    }
}
