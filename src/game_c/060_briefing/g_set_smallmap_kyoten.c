#include "ee_macros.h"
#include "060_briefing.h"

#define WALL(x, z) field_wall_data[x][z]

static inline void SetObjectMatrices(float m[4][4], float *rot, float *trans, float light[4][4], float scale)
{
    float work[4][4] __attribute__((aligned(16)));
    float unit[4][4] __attribute__((aligned(16)));
    float normal[4][4] __attribute__((aligned(16)));

    bri_set_matrix(m, rot, trans, scale);
    ee_unit_matrix(unit);
    sceVu0RotMatrix(work, unit, rot);
    sceVu0NormalLightMatrix(normal, bf_light0, bf_light1, bf_light2);
    sceVu0MulMatrix(light, normal, work);
}

void g_set_smallmap_kyoten(float (*model)[4][4], BfVec4 *rot, BfVec4 *pos, float *scale,
                           int *kind, int *disp, KyotenPos *list, float (*light)[4][4])
{
    int x, z, n, dir, k, type;
    float px, pz;

    for (n = 0; n < 29; n++)
        list[n].x = -1;
    n = 0;
    for (z = 0; z < 16; z++) {
        for (x = 0; x < 16; x++) {
            unsigned char cell = WALL(2 * x + 1, 2 * z + 1);
            if (!(cell & 4))
                continue;
            k = n + 24;
            type = (cell & 0x10) ? 3 : 2;
            kind[k] = type;
            disp[k] = 1;
            scale[k] = 0.33333334f;
            if (z < 15 && !(WALL(2 * x + 1, 2 * z + 2) & 1))
                dir = 0;
            else if (z > 0 && !(WALL(2 * x + 1, 2 * z) & 1))
                dir = 4;
            else if (x < 15 && !(WALL(2 * x + 2, 2 * z + 1) & 1))
                dir = 2;
            else if (x > 0 && !(WALL(2 * x, 2 * z + 1) & 1))
                dir = 6;
            else if (x < 15 && z < 15 && !(WALL(2 * x + 2, 2 * z + 2) & 1))
                dir = 1;
            else if (x < 15 && z > 0 && !(WALL(2 * x + 2, 2 * z) & 1))
                dir = 3;
            else if (x > 0 && z > 0 && !(WALL(2 * x, 2 * z) & 1))
                dir = 5;
            else if (x > 0 && z < 15 && !(WALL(2 * x, 2 * z + 2) & 1))
                dir = 7;
            else
                dir = 0;
            px = x * 50 - 375;
            pz = z * 50 - 375;
            rot[k][0] = 0.0f;
            rot[k][1] = bf_obj_dir[dir];
            rot[k][2] = 0.0f;
            rot[k][3] = 1.0f;
            pos[k][0] = px;
            pos[k][2] = pz;
            pos[k][1] = g_get_smallmap_height(type, px, pz);
            SetObjectMatrices(model[k],rot[k],pos[k],light[k],scale[k]);
            list[n].x = x;
            list[n].z = z;
            n++;
            if (n >= 29)
                break;
        }
        if (n >= 29)
            break;
    }
    for (n = 0; n < 29; n++) {
        if (list[n].x >= 0 && !(WALL(2 * list[n].x + 1, 2 * list[n].z + 1) & 0x30)) {
            list[n].x = -1;
            disp[24 + n] = 0;
        }
    }
}
