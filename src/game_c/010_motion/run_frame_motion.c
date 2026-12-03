#include "010_motion.h"

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct FrameMotionModel { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char pad0[8]; void *dw2_p8;
    MotionBone *bones;          /* 0x0c */
    unsigned char pad10[0]; void *dw2_p10[4]; unsigned char dw2_pad10_20[16]; char dw2_a30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad10_30[896]; char dw2_a3b0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad10_3b0[3760]; void *dw2_p1260[2]; unsigned char dw2_pad10_1268[8]; char dw2_a1270[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad10_1270[3760]; void *dw2_p2120[2]; unsigned char dw2_pad10_2128[8]; char dw2_a2130[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad10_2130[24]; void *dw2_p2148; unsigned char dw2_pad10_214c[28]; void *dw2_p2168; unsigned char dw2_pad10_216c[28]; void *dw2_p2188; unsigned char dw2_pad10_218c[28]; void *dw2_p21a8; unsigned char dw2_pad10_21ac[20]; char dw2_a21c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_pad10_21c0[4]; char dw2_a21c4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_pad10_21c4[12];
    float scale;                /* 0x21d0 */
} FrameMotionModel;
#else
typedef struct FrameMotionModel {
    unsigned char pad0[12];
    MotionBone *bones;          /* 0x0c */
    unsigned char pad10[0x21d0 - 0x10];
    float scale;                /* 0x21d0 */
} FrameMotionModel;
#endif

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
