#include "010_motion.h"

extern float fmodf(float, float);

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct InterpolateModel { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char pad0[8]; void *dw2_p8;
    MotionBone *bones;
    unsigned char pad10[0]; void *dw2_p10[4]; unsigned char dw2_pad10_20[16]; char dw2_a30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad10_30[896]; char dw2_a3b0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad10_3b0[3760]; void *dw2_p1260[2]; unsigned char dw2_pad10_1268[8]; char dw2_a1270[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad10_1270[3760]; void *dw2_p2120[2]; unsigned char dw2_pad10_2128[8]; char dw2_a2130[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad10_2130[24]; void *dw2_p2148; unsigned char dw2_pad10_214c[28]; void *dw2_p2168; unsigned char dw2_pad10_216c[28]; void *dw2_p2188; unsigned char dw2_pad10_218c[28]; void *dw2_p21a8; unsigned char dw2_pad10_21ac[20]; char dw2_a21c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_pad10_21c0[4]; char dw2_a21c4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_pad10_21c4[12];
    float root_height;
} InterpolateModel;
#else
typedef struct InterpolateModel {
    unsigned char pad0[12];
    MotionBone *bones;
    unsigned char pad10[0x21d0 - 0x10];
    float root_height;
} InterpolateModel;
#endif

/* Decoded channel and current polynomial segment. Coefficients begin at 0x20. */
typedef struct MotionCurve {
    float *key;
    unsigned int channel;
    unsigned int mode;
    int stride;
    float start;
    float end;
    float current;
    float coeff[4] __attribute__((aligned(16)));
} MotionCurve;

static __inline__ float wrap_motion_angle(float angle)
{
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else if (angle <= -3.1415927f)
        angle += 6.2831855f;
    return angle;
}

static __inline__ float nearest_motion_angle(float target, float base)
{
    float d = target - base;
    if (d > 3.1415927f)
        return target - (d - 6.2831855f);
    if (d <= -3.1415927f)
        return target - (d + 6.2831855f);
    return target - d;
}

static __inline__ float motion_angle_distance(MotionBone *bone, float *base)
{
    float x = ee_fabs_mask(wrap_motion_angle(bone->target_trans[0] - base[0]));
    float y = ee_fabs_mask(wrap_motion_angle(bone->target_trans[1] - base[1]));
    float z = ee_fabs_mask(wrap_motion_angle(bone->target_trans[2] - base[2]));
    return x + y + z;
}

static __inline__ void choose_motion_base(float direct, MotionBone *bone, float *base)
{
    float alternate;
    base[0] = wrap_motion_angle(bone->trans[0] + 3.1415927f);
    base[1] = wrap_motion_angle(3.1415927f - bone->trans[1]);
    base[2] = wrap_motion_angle(bone->trans[2] + 3.1415927f);
    alternate = motion_angle_distance(bone, base);
    if (direct < alternate) {
        base[0] = bone->trans[0];
        base[1] = bone->trans[1];
        base[2] = bone->trans[2];
        base[3] = bone->trans[3];
    }
}

void set_interpolate_motion(int *motion, InterpolateModel *model, int first, int last, float frame)
{
    MotionCurve curve;
    float base[4];
    int duration;
    int i, count;
    float *values;
    MotionBone *bone;
    float t, value;

    i = first;
    bone = &model->bones[i];
    for (; i <= last; i++, bone++)
        bone->mask = 0;
    count = motion[0];
    values = (float *)(motion + 2);
    duration = motion[1];
    for (i = 0; i < count; i++) {
        unsigned int packed = *(unsigned int *)values++;
        unsigned int id = packed & 0xff;
        int keys = packed >> 18;
        curve.channel = (packed >> 8) & 0x1f;
        curve.mode = (packed >> 16) & 3;
        curve.stride = (packed >> 13) & 7;
        if (id >= (unsigned int)first && id <= (unsigned int)last) {
            {
                int index;
                curve.key = values;
                index = 0;
                curve.start = 0.0f;
                if (curve.stride == 1) {
                    curve.coeff[0] = 0.0f;
                    curve.coeff[3] = values[0];
                    curve.end = duration;
                    curve.coeff[1] = 0.0f;
                    curve.coeff[2] = 0.0f;
                } else {
                    if (values[0] <= frame) {
                        float *p = values;
                        float previous;
                        do {
                            previous = *p;
                            p += curve.stride;
                            index += curve.stride;
                        } while (*p <= frame);
                        curve.start = previous;
                    }
                    curve.key += index;
                    curve.end = values[index];
                    curve.coeff[0] = values[index + 1];
                    curve.coeff[1] = values[index + 2];
                    curve.coeff[2] = values[index + 3];
                    curve.coeff[3] = values[index + 4];
                }
            }
            curve.current = curve.start;
            t = (frame - curve.start) / (curve.end - curve.start);
            value = curve.coeff[0] * t * t * t + curve.coeff[1] * t * t + curve.coeff[2] * t + curve.coeff[3];
            bone = &model->bones[id];
            bone->mask |= 1 << curve.channel;
            switch (curve.channel) {
            case 0: bone->target_trans[0] = fmodf(value, 6.2831855f); break;
            case 1: bone->target_trans[1] = fmodf(value, 6.2831855f); break;
            case 2: bone->target_trans[2] = fmodf(value, 6.2831855f); break;
            case 3: bone->target_rot[0] = value; break;
            case 4:
                bone->target_rot[1] = value;
                if (id == 0)
                    bone->target_rot[1] = value * model->root_height;
                break;
            case 5: bone->target_rot[2] = value; break;
            }
        }
        values += curve.stride * keys;
    }
    i = first;
    bone = &model->bones[i];
    for (; i <= last; i++) {
        if (bone->mask & 7) {
            int j;
            bone->trans[0] = fmodf(bone->trans[0], 6.2831855f);
            bone->trans[1] = fmodf(bone->trans[1], 6.2831855f);
            bone->trans[2] = fmodf(bone->trans[2], 6.2831855f);
            value = motion_angle_distance(bone, bone->trans);
            choose_motion_base(value, bone, base);
            for (j = 0; j < 3; j++) {
                float *p = &bone->trans[j];
                float target = bone->target_trans[j];
                *p = nearest_motion_angle(target, base[j]);
            }
        }
        bone++;
    }
}
