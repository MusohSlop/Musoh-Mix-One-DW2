/* stage_init.c: init_stage_fog */
#include "042_maindata.h"

typedef struct FogInfo {
    int enable;         /* 0x00 */
    float alpha;        /* 0x04 */
    float near_z;       /* 0x08 */
    float far_z;        /* 0x0c */
    float base;         /* 0x10 */
    float scale;        /* 0x14 */
} FogInfo;

extern FogInfo Fog_inf;

void init_stage_fog(void)
{
    Fog_inf.near_z = 4000.0f;
    Fog_inf.far_z = 5000.0f;
    Fog_inf.base = 255.0f;
    Fog_inf.scale = 0;
    Fog_inf.alpha = 255.0f;
    Fog_inf.enable = 0;
    if (maindata.scenario == 3) {
        Fog_inf.near_z = 3500.0f;
    } else if (maindata.scenario == 4 || maindata.scenario == 6 || maindata.scenario == 7 || maindata.scenario == 2) {
        Fog_inf.near_z = 2500.0f;
    }
}
