/* stage_init.c: init_stage_fog */
#include "042_maindata.h"

typedef struct FogInfo {
    float min_alpha;    /* 0x00 */
    float max_alpha;    /* 0x04 */
    float near_z;       /* 0x08 */
    float far_z;        /* 0x0c */
    float base;         /* 0x10 */
    float scale;        /* 0x14 */
} FogInfo;

extern FogInfo Fog_inf;

void init_stage_fog(void)
{
    Fog_inf.base = 255.0f;
    Fog_inf.max_alpha = 255.0f;
    Fog_inf.near_z = 4000.0f;
    Fog_inf.far_z = 5000.0f;
    Fog_inf.scale = 0.0f;
    Fog_inf.min_alpha = 0.0f;
    if (maindata.scenario == 3) {
        Fog_inf.near_z = 3500.0f;
    } else if (maindata.scenario == 4 || maindata.scenario == 6 || maindata.scenario == 7 || maindata.scenario == 2) {
        Fog_inf.near_z = 2500.0f;
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    {   /* Keep this stage's own range as the 100% end of the fog slider. */
        extern void dw2_mod_fog_game(void);
        dw2_mod_fog_game();
    }
#endif
}
