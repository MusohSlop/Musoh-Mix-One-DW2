#include "010_motion.h"

void GetRootTrans(int *motion, float *trans, float time)
{
    int count = motion[0];
    unsigned int *channel = (unsigned int *)(motion + 2);
    int mask = 0, i;

    for (i = 0; i < count; i++) {
        unsigned int head = *channel++;
        unsigned int keys = head >> 18;
        int type = (head >> 8) & 0x1f;
        int stride = (head >> 13) & 7;

        if (!(head & 0xff) && type >= 3 && type < 6) {
            float *key = (float *)channel;
            float value = key[0];

            if (stride != 1) {
                float prev = 0.0f, u, u2;
                int j = 0;

                if (key[0] <= time) {
                    float *k = key;

                    do {
                        prev = *k;
                        k += stride;
                        j += stride;
                    } while (*k <= time);
                }
                key += j;
                u = ee_div_s(time - prev, key[0] - prev);
                u2 = u * u;
                value = u2 * u * key[1] + u2 * key[2] + u * key[3] + key[4];
            }
            switch (type) {
            case 3:
                trans[0] = value;
                mask |= 1;
                break;
            case 4:
                trans[1] = value;
                mask |= 2;
                break;
            case 5:
                trans[2] = value;
                mask |= 4;
                break;
            }
            if (mask == 7)
                return;
        }
        channel += stride * keys;
    }
}
