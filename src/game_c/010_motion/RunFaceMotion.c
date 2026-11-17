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

typedef struct FaceMotionModel {
    unsigned char pad0[12];
    MotionBone *bones;          /* 0x0c */
    unsigned char pad10[0x2140 - 0x10];
    FaceMotionSet faces;        /* 0x2140 */
    unsigned char pad21c4[0x21d8 - 0x21c4];
    int custom;                 /* 0x21d8 */
} FaceMotionModel;

extern void set_interpolate_motion(int *motion, FaceMotionModel *model, int first, int last, int flag, float rate);
extern void run_frame_motion(int *motion, FaceMotionModel *model, int first, int last, float frame);

void RunFaceMotion(FaceMotionModel *model)
{
    FaceMotionSet *faces = &model->faces;
    FaceMotion *face;
    int i;

    if (model->custom == 1)
        return;
    for (i = 0, face = faces->face; i < faces->count; i++, face++) {
        if (face->frame < 0.0f) {
            int interpolated = face->interpolated;
            float frame = face->frame;
            float rate = face->rate;
            int done = 0;
            int *data = face->data;
            int first = face->first;
            int last = face->last;

            if (frame < 0.0f) {
                if (interpolated == 0) {
                    set_interpolate_motion(data, model, first, last, 0, rate);
                    done = 1;
                }
                motion_interpolate_bones(&model->bones[first], first, last, frame);
            } else {
                run_frame_motion(data, model, first, last, frame);
            }
            if (done)
                face->interpolated = 1;
            face->frame += 1.0f;
        }
    }
}
