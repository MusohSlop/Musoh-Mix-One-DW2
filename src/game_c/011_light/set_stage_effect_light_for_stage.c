#include "ee_macros.h"
#include "011_light.h"

typedef struct StageLight {
    sceVu0FVECTOR position;
    sceVu0FVECTOR color;
    float range;
    float pad0[3];
    unsigned int flags;
    unsigned int pad1[3];
} StageLight;

typedef struct StageLightTable {
    unsigned char header[64];
    StageLight light[1];
} StageLightTable;

extern StageLightTable *Stage_lightp;
extern sceVu0FVECTOR Light_stgeffc;
extern sceVu0FVECTOR Light_stgeffd;
extern sceVu0FVECTOR gZeroVector;
void sceVu0ScaleVector(float *dst, float *src, float scale);
void sceVu0ClampVector(float *dst, float *src, float min, float max);

void set_stage_effect_light_for_stage(float *position, int index)
{
    sceVu0FVECTOR color;
    StageLight *light, *previous;
    float distance;
    float range;

    if (index) {
        light = &Stage_lightp->light[index];
        previous = light - 1;
        previous->flags |= 1;
        distance = ee_vu0_dist3d(position, previous->position);
        range = previous->range;
        if (!(range < distance)) {
            ee_vsub_xyzw(color, position, previous->position);
            ee_copy16(Light_stgeffd, color);
            sceVu0ScaleVector(color, light[-1].color, ee_div_s(range - distance, range));
            sceVu0ClampVector(color, color, 0.0f, 2.0f);
            ee_copy16(Light_stgeffc, color);
            return;
        }
    }
    ee_copy16(Light_stgeffc, gZeroVector);
    ee_copy16(Light_stgeffd, gZeroVector);
}
