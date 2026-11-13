#include "010_motion.h"

void SetRootMotion(int *motion, MotionModel *model, float frame)
{
    int count = motion[0];
    unsigned int *data = (unsigned int *)(motion + 2);
    int found = 0;
    int i;

    for (i = 0; i < count; i++) {
        unsigned int desc = *data++;
        unsigned int channel = (desc >> 8) & 0x1f;
        int stride = (desc >> 13) & 7;
        unsigned int keys = desc >> 18;

        if ((desc & 0xff) == 0) {
            float value;
            MotionBone *bone;

            if (stride == 1) {
                value = *(float *)data;
            } else {
                float prev = 0.0f, t, *key;
                int n = 0;

                if (*(float *)data <= frame) {
                    float *p = (float *)data;
                    do {
                        prev = *p;
                        p += stride;
                        n += stride;
                    } while (*p <= frame);
                }
                key = (float *)data + n;
                t = ee_div_s(frame - prev, key[0] - prev);
                value = t * t * t * key[1] + t * t * key[2] + t * key[3] + key[4];
            }
            bone = model->bones;
            bone->dirty = 0;
            switch (channel) {
            case 0: bone->trans[0] = value; break;
            case 1: bone->trans[1] = value; break;
            case 2: bone->trans[2] = value; break;
            case 3: bone->rot[0] = value; break;
            case 4: bone->rot[1] = value; break;
            case 5: bone->rot[2] = value; break;
            }
            if (++found >= 6)
                return;
        }
        data += stride * keys;
    }
}
