#include "010_motion.h"

typedef struct FrameMotionModel {
    unsigned char pad0[12];
    MotionBone *bones;          /* 0x0c */
    unsigned char pad10[0x21d0 - 0x10];
    float scale;                /* 0x21d0 */
} FrameMotionModel;

void run_frame_motion(int *motion, FrameMotionModel *model, unsigned int first, unsigned int last, float frame)
{
    int count = motion[0];
    unsigned int *data = (unsigned int *)(motion + 2);
    int i;

    for (i = 0; i < count; i++) {
        unsigned int desc = *data++;
        unsigned int bone_no = desc & 0xff;
        unsigned int channel = (desc >> 8) & 0x1f;
        int stride = (desc >> 13) & 7;
        unsigned int keys = desc >> 18;

        if (bone_no >= first && bone_no <= last) {
            float value;
            MotionBone *bone;

            if (stride == 1) {
                value = *(float *)data;
            } else {
                float prev = 0.0f, t, t2, *key;
                int n = 0;

                if (*(float *)data <= frame) {
                    float *p = (float *)data;
                    do {
                        prev = *p;
                        p += stride;
                        n += stride;
                    } while (*p <= frame);
                }
                key = (float *)data;
                t = ((frame - prev) / (key[n] - prev));
                t2 = t * t;
                value = t2 * t * key[n + 1] + t2 * key[n + 2] + t * key[n + 3] + key[n + 4];
            }
            bone = &model->bones[bone_no];
            bone->dirty = 0;
            switch (channel) {
            case 0: bone->trans[0] = value; break;
            case 1: bone->trans[1] = value; break;
            case 2: bone->trans[2] = value; break;
            case 3: bone->rot[0] = value; break;
            case 4:
                bone->rot[1] = value;
                if (bone_no == 0)
                    bone->rot[1] = value * model->scale;
                break;
            case 5: bone->rot[2] = value; break;
            }
        }
        data += stride * keys;
    }
}
