#include "010_motion.h"

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_display_layout.h"
typedef struct FrameMotionModel {
    unsigned char pad0[8];
    void *owner;
    MotionBone *bones;
    void *packet[2], *motion, *model;
    unsigned char pad20[16];
    Dw2DisplayGeometry geometry;
    Dw2DisplayMotionBlock face_motion;
    unsigned char pad21c4[0x21d0 - 0x21c4];
    float scale;
} FrameMotionModel;
DW2_DISPLAY_CHECK(FrameMotionModelSize, sizeof(FrameMotionModel) == (__SIZEOF_POINTER__ == 8 ? 0x2240 : 0x21d4));
DW2_DISPLAY_CHECK(FrameMotionModelScale, DW2_DISPLAY_AT(FrameMotionModel, scale, 0x21d0, 0x2234));
#else
typedef struct FrameMotionModel {
    unsigned char pad0[12];
    MotionBone *bones;          /* 0x0c */
    unsigned char pad10[0x21d0 - 0x10];
    float scale;                /* 0x21d0 */
} FrameMotionModel;
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8 && !defined(DW2_TEST_LINEAR_MOTION)
/* Different soldiers use the same read-only motion file and often the same
   exact sample. Record only writes, in order, so a partial pose never
   overwrites a channel that belongs to another animation. */
typedef struct MotionWrite {
    unsigned short bone, channel;
    float value;
} MotionWrite;
typedef struct MotionSample {
    const int *motion;
    unsigned int heap, frame, first, last;
    int count, used;
    MotionWrite writes[128];
} MotionSample;

static __inline__ void motion_write(MotionBone *bone, unsigned int index, unsigned int channel,
                                    float value, const FrameMotionModel *model)
{
    bone->dirty = 0;
    if (channel < 3)
        bone->trans[channel] = value;
    else if (channel < 6)
        bone->rot[channel - 3] = channel == 4 && !index ? value * model->scale : value;
}
#endif

void run_frame_motion(int *motion, FrameMotionModel *model, unsigned int first, unsigned int last, float frame)
{
    int count = motion[0];
    unsigned int *data = (unsigned int *)(motion + 2);
    int i;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8 && !defined(DW2_TEST_LINEAR_MOTION)
    extern unsigned int dw2_heap_changes;
    extern int dw2_in_heap(__UINTPTR_TYPE__);
    extern void *dw2_big_alloc(unsigned int);
    static MotionSample *cache;
    MotionSample *sample = 0;
    if (count > 0 && count <= 128 && dw2_in_heap((__UINTPTR_TYPE__)motion)) {
        unsigned int bits = dw2n_bits(frame);
        unsigned int key = (unsigned int)((__UINTPTR_TYPE__)motion >> 4) ^ bits ^ (bits >> 16);
        if (!cache)
            cache = dw2_big_alloc(2048 * sizeof *cache);
        sample = &cache[(key * 2654435761u) >> 21];
        if (sample->motion == motion && sample->heap == dw2_heap_changes &&
            sample->frame == bits && sample->count == count && sample->first == first && sample->last == last) {
            for (i = 0; i < sample->used; i++) {
                const MotionWrite *w = &sample->writes[i];
                motion_write(model->bones + w->bone, w->bone, w->channel, w->value, model);
            }
            return;
        }
        sample->motion = motion;
        sample->heap = dw2_heap_changes;
        sample->frame = bits;
        sample->first = first;
        sample->last = last;
        sample->count = count;
        sample->used = 0;
    }
#endif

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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8 && !defined(DW2_TEST_LINEAR_MOTION)
            if (sample) {
                MotionWrite *w = &sample->writes[sample->used++];
                w->bone = bone_no;
                w->channel = channel;
                w->value = value;
            }
            motion_write(bone, bone_no, channel, value, model);
#else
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
#endif
        }
        data += stride * keys;
    }
}

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8 && !defined(DW2_TEST_LINEAR_MOTION)
#include "dw2_scene.h"
/* The display times increase within one tick. Walk each channel's keys
   once for the entire batch. Use the same cubic expression, root scale
   and ordered writes as run_frame_motion. The caller seeds untouched
   channels from the original skeleton. */
void dw2_scene_clip(const int *motion, const void *model, float (*rows)[4][4],
                    unsigned int bones, unsigned int pitch, const float *times, unsigned int samples)
{
    const unsigned int *data = (const unsigned int *)(motion + 2);
    int i;
    for (i = 0; i < motion[0]; ++i) {
        unsigned int desc = *data++;
        unsigned int index = desc & 255, channel = (desc >> 8) & 31;
        unsigned int stride = (desc >> 13) & 7, keys = desc >> 18;
        if (index < bones && channel < 6) {
            const float *key = (const float *)data;
            float prev = 0;
            unsigned int j;
            for (j = 0; j < samples; ++j) {
                float v;
                if (stride == 1) {
                    v = key[0];
                } else {
                    float t, t2;
                    while (*key <= times[j]) {
                        prev = *key;
                        key += stride;
                    }
                    t = (times[j] - prev) / (*key - prev);
                    t2 = t * t;
                    v = t2 * t * key[1] + t2 * key[2] + t * key[3] + key[4];
                }
                if (channel == 4 && !index)
                    v *= ((const FrameMotionModel *)model)->scale;
                rows[j * pitch + index][channel / 3][channel % 3] = v;
            }
        }
        data += stride * keys;
    }
}
#endif
