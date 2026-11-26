/* horse.c: SearchHorse */
#include "ee_macros.h"
#include "034_horse.h"

extern unsigned char field_wall_data[33][33];
extern int fptosi(float);
extern void sceVu0ApplyMatrix(float *out, float (*m)[4], float *in);
extern int CollisionDetectLine(float *hit, float *normal, float *from, float *to, int mode);

HorseInfo *SearchHorse(float *position)
{
    HorseInfo *horse = gHorseInfoTop;
    int i;

    for (i = 0; i < HORSE_MAX; i++, horse++) {
        if (!horse->used || !horse->displayed || horse->rider)
            continue;
        if (!(horse->motion->flags & 1))
            continue;
        if (!(ee_vu0_dist2d(position, horse->previous) <= 180.0f))
            continue;
        if (!(ee_fabs_mask(horse->height - position[1]) < 40.0f))
            continue;
        {
            float matrix[4][4] __attribute__((aligned(16)));
            HorseVector hit, normal;
            HorseVector offset = { 0.0f, 0.0f, 40.0f, 1.0f };
            int x, z;

            ee_unit_matrix(matrix);
            ee_vu0_rot_matrix_y(matrix, matrix, horse->rotation[1]);
            sceVu0ApplyMatrix(offset, matrix, offset);
            ee_vadd_xyzw(offset, horse->previous, offset);
            x = fptosi(ee_div_s((float)fptosi(horse->previous[0]), 5000.0f));
            z = fptosi(ee_div_s((float)fptosi(horse->previous[2]), 5000.0f));
            if (field_wall_data[x * 2 + 1][z * 2 + 1] & 4)
                continue;
            if (!CollisionDetectLine(hit, normal, position, offset, 2))
                break;
        }
    }
    if (i < HORSE_MAX)
        return horse;
    return 0;
}
