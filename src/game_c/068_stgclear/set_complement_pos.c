#include "region.h"
#if DW2_REGION == DW2_REGION_FR
#define CL0_GROW 0x120 /* France: the Clear0 work area before the replay matrices is 288 B larger */
#elif DW2_REGION == DW2_REGION_DE
#define CL0_GROW 0x900 /* Germany: 2304 B larger */
#else
#define CL0_GROW 0
#endif
typedef float ReplayVector[4] __attribute__((aligned(16)));
typedef float ReplayMatrix[4][4] __attribute__((aligned(16)));

struct Replay {
    char pad[0x7ab0 + CL0_GROW];
    ReplayMatrix matrix[54];
    ReplayVector rotation[54], position[54];
    ReplayMatrix light_matrix[54];
    float scale[54];
    int state, x, y, time, has_player;
    int count[2];
    int replay_index[2][12], leaders[2][12], indices[2][12], ranks[2][12], opponent[2][12];
    int stars[6][12], code[4][12], direction[4][12];
    int power[6], flags[54], models[54];
};

extern struct Replay *cl0buf;
extern void g_IntMinMaxClip(int *, int, int);
extern float g_get_smallmap_height(int, float, float);
extern void g_set_objMatrix(float [4][4], float *, float *, float [4][4], float);

#define WORLD_POS(p, cell, model) \
    { \
        float z, x; \
        c = (cell); \
        z = (c & 15) * 50 - 400.0f + 25.0f; \
        x = ((c >> 4) & 15) * 50 - 400.0f + 25.0f; \
        (p)[0] = x; \
        (p)[2] = z; \
        (p)[1] = g_get_smallmap_height((model), x, z); \
    }

void set_complement_pos(int time)
{
    int group, i, c;
    ReplayVector p; /* sceVu0TransMatrix loads the full vector through g_set_objMatrix. */

    g_IntMinMaxClip(&time, 1, 89);
    for (group = 0; group < 2; group++) {
        int index = group * 12;
        float ftime = (float)time;

        for (i = 0; i < cl0buf->count[group]; i++, index++) {
            cl0buf->stars[group][i] = cl0buf->stars[group + 4][i] +
                (cl0buf->stars[group + 2][i] - cl0buf->stars[group + 4][i]) * time / 90;

            WORLD_POS(p, cl0buf->code[group][i], cl0buf->models[index]);
            WORLD_POS(cl0buf->position[index], cl0buf->code[group + 2][i], cl0buf->models[index]);

            p[0] += (cl0buf->position[index][0] - p[0]) * ftime / 90.0f;
            p[1] += (cl0buf->position[index][1] - p[1]) * ftime / 90.0f;
            p[2] += (cl0buf->position[index][2] - p[2]) * ftime / 90.0f;
            g_set_objMatrix(cl0buf->matrix[index], cl0buf->rotation[index], p,
                            cl0buf->light_matrix[index], cl0buf->scale[index]);
        }

        cl0buf->power[group] = cl0buf->power[group + 4] +
            (cl0buf->power[group + 2] - cl0buf->power[group + 4]) * time / 90;
    }
}
