#include "010_motion.h"

typedef struct RootMotionStream {
    int channel_count;
    unsigned int frames;
    unsigned int channel_words[0];
} RootMotionStream;

void GetRootTrans(float time, const RootMotionStream *motion, float trans[3])
{
    int count = motion->channel_count;
    const unsigned int *channel = motion->channel_words;
    int mask = 0, i;

    for (i = 0; i < count; i++) {
        unsigned int head = *channel++;
        unsigned int keys = head >> 18;
        int type = (head >> 8) & 0x1f;
        int stride = (head >> 13) & 7;

        if (!(head & 0xff) && type >= 3 && type < 6) {
            float value;
            if (stride == 1) {
                value = *(const float *)channel;
            } else {
                const float *key;
                float prev = 0.0f, u, u2;
                int j = 0;

                if (*(const float *)channel <= time) {
                    const float *k = (const float *)channel;

                    do {
                        prev = *k;
                        k += stride;
                        j += stride;
                    } while (*k <= time);
                }
                key = (const float *)channel;
                u = (time - prev) / (key[j] - prev);
                u2 = u * u;
                value = u2 * u * key[j + 1] + u2 * key[j + 2] + u * key[j + 3] + key[j + 4];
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
