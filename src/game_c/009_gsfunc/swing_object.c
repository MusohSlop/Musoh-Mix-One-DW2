#include "ee_macros.h"
#include "009_gsfunc.h"

/* swing_object: swinging attachments (two per character, coordinate nodes 41 and 42) follow
   their parent node: the rest point (parent matrix * offset) is pulled toward the current
   position, scaled to the swing length and clamped to the maximum distance. */
typedef float SVec[4] __attribute__((aligned(16)));

typedef struct SwingParam {
    SVec offset;                /* 0x00 */
    float limit;                /* 0x10 */
    float pad14;
    float scale;                /* 0x18 */
    float lift;                 /* 0x1c */
} SwingParam;

typedef struct CharaParam {
    char pad000[0xf0];
    SwingParam swing[2];        /* 0xf0 */
} CharaParam;

typedef struct SwingInfo {
    char pad00[0x26];
    unsigned char chara;        /* 0x26 */
} SwingInfo;

typedef struct SwingObject {
    char pad0000[8];
    SwingInfo *info;            /* 0x08 */
    GsCoord *coords;         /* 0x0c */
    char pad0010[0x21d8 - 0x10];
    int kind;                   /* 0x21d8 */
} SwingObject;

extern CharaParam gCharaParam[39];

static __inline__ float swing_dot3(const float *a, const float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

#define FRAME_PARITY (*(int *)0x70003ffc)

void swing_object(SwingObject *obj)
{
    SVec move;
    SVec target;
    SVec rest;
    SVec origin;
    SVec dir;
    SwingParam *param;
    GsCoord *coord;
    float limit;
    float dist;
    int i;

    if (obj->kind != 0)
        return;
    param = gCharaParam[obj->info->chara].swing;
    for (i = 0; i < 2; i++, param++) {
        limit = param->limit;
        if (limit == 0.0f)
            continue;
        coord = &obj->coords[41 + i];
        origin[0] = coord->workm[FRAME_PARITY][3][0];
        origin[1] = coord->workm[FRAME_PARITY][3][1];
        origin[2] = coord->workm[FRAME_PARITY][3][2];
        ee_vu0_apply_matrix(rest, coord->parent->workm[FRAME_PARITY], param->offset);
        ee_vsub_xyzw(dir, rest, origin);
        ee_vu0_normalize3(dir, dir);
        ee_vscale_xyzw(move, dir, param->scale);
        move[1] += param->lift;
        ee_vadd_xyzw(target, move, origin);
        ee_vsub_xyzw(move, target, rest);
        dist = ee_vu0_sqrt(swing_dot3(move, move));
        if (limit < dist) {
            float rest_y = rest[1];
            float x = limit * move[0];
            float y = limit * move[1];
            float z = limit * move[2];
            x = ee_div_s(x, dist);
            y = ee_div_s(y, dist);
            z = ee_div_s(z, dist);
            target[0] = rest[0] + x;
            target[1] = rest_y + y;
            target[2] = rest[2] + z;
        }
        coord->workm[FRAME_PARITY][3][0] = target[0];
        coord->workm[FRAME_PARITY][3][1] = target[1];
        coord->workm[FRAME_PARITY][3][2] = target[2];
    }
}
