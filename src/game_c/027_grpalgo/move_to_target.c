#include "ee_macros.h"

typedef unsigned char u8;

typedef struct Group {
    float x, z, targetX, targetZ;
    char pad0[8];
    float direction;
    char pad1[2];
    u8 cell[2];
    char pad2[6];
    signed char side;
    char pad3[9];
    u8 kind;
} Group;

extern int get_direction(float *direction, float *from, float *to);
extern int fptosi(float value);
extern int check_field_cant_move(Group *group, u8 *cell, int a, int b, u8 speed);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void change_map_info_group(u8 *from, u8 *to, int kind, signed char side);   /* as defined */
#define change_map_info_group(f, t, k, s) (change_map_info_group)(f, t, (u8)(k), s)   /* the caller passes a byte */
#else
extern void change_map_info_group(u8 *from, u8 *to, u8 kind, signed char side);
#endif

int move_to_target(Group *group, u8 speed)
{
    float to[4], from[4], target[2];
    u8 oldcell[2], newcell[2];
    float dx, dz, ax, az, distance, scale;
    int result = 1;
    int cx;

    from[0] = group->x;
    from[2] = group->z;
    target[0] = group->targetX;
    target[1] = group->targetZ;
    to[0] = group->targetX;
    to[2] = group->targetZ;
    get_direction(&group->direction, from, to);
    from[0] = group->x;
    from[2] = group->z;
    dx = target[0] - from[0];
    dz = target[1] - from[2];
    ax = ee_fabs_mask(dx);
    az = ee_fabs_mask(dz);
    if (ax < az) {
        distance = ax + az - ax * 0.5f;
    } else {
        distance = ax + az - az * 0.5f;
    }
    scale = distance / 48.0f;
    if (scale >= 1.0f) {
        group->x += dx / scale;
        group->z += dz / scale;
    } else {
        group->x = target[0];
        group->z = target[1];
    }
    cx = fptosi(group->x) / 5000;
    newcell[0] = cx;
    newcell[1] = fptosi(group->z) / 5000;
    oldcell[0] = group->cell[0];
    oldcell[1] = group->cell[1];
    if ((u8)cx != oldcell[0] || newcell[1] != oldcell[1]) {
        if (check_field_cant_move(group, newcell, 0, 0, speed)) {
            result = 0;
            group->x = from[0];
            group->z = from[2];
        } else {
            change_map_info_group(oldcell, newcell, group->kind, group->side);
            group->cell[0] = newcell[0];
            group->cell[1] = newcell[1];
        }
    }
    return result;
}
