/* briefing.c: g_init_briefing_stage -- stage model, light and colour matrices */
#include "ee_macros.h"
#include "060_briefing.h"

extern BfVec4 bf_color0, bf_color1, bf_color2, bf_ambient;   /* briefing.c statics */
extern void g_set_Matrix(float m[4][4], float *rot, float *trans, float scale);
extern void sceVu0LightColorMatrix(float m[4][4], float *c0, float *c1, float *c2, float *a);
extern int FlushCache(int mode);

void g_init_briefing_stage(float m[4][4], float *rot, float *trans, float light[4][4], float color[4][4])
{
    float work[4][4] __attribute__((aligned(16)));
    float unit[4][4] __attribute__((aligned(16)));
    float normal[4][4] __attribute__((aligned(16)));

    rot[0] = 0.0f;
    rot[1] = 0.0f;
    rot[2] = 0.0f;
    rot[3] = 1.0f;
    trans[0] = -400.0f;
    trans[1] = 0.0f;
    trans[2] = -400.0f;
    trans[3] = 1.0f;
    g_set_Matrix(m, rot, trans, 1.0f);
    ee_unit_matrix(unit);
    sceVu0RotMatrix(work, unit, rot);
    sceVu0NormalLightMatrix(normal, bf_light0, bf_light1, bf_light2);
    sceVu0MulMatrix(light, normal, work);
    sceVu0LightColorMatrix(color, bf_color0, bf_color1, bf_color2, bf_ambient);
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
    FlushCache(0);
#endif
}
