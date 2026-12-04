#include "frame_parity.h"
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

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct SwingObject { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    char pad0000[8];
    SwingInfo *info;            /* 0x08 */
    GsCoord *coords;         /* 0x0c */
    char pad0010[0]; void *dw2_p10[4]; char dw2_pad0010_20[16]; char dw2_a30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad0010_30[896]; char dw2_a3b0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad0010_3b0[3760]; void *dw2_p1260[2]; char dw2_pad0010_1268[8]; char dw2_a1270[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad0010_1270[3760]; void *dw2_p2120[2]; char dw2_pad0010_2128[8]; char dw2_a2130[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad0010_2130[24]; void *dw2_p2148; char dw2_pad0010_214c[28]; void *dw2_p2168; char dw2_pad0010_216c[28]; void *dw2_p2188; char dw2_pad0010_218c[28]; void *dw2_p21a8; char dw2_pad0010_21ac[20]; char dw2_a21c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad0010_21c0[4]; char dw2_a21c4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad0010_21c4[20];
    int kind;                   /* 0x21d8 */
} SwingObject;
#else
typedef struct SwingObject {
    char pad0000[8];
    SwingInfo *info;            /* 0x08 */
    GsCoord *coords;         /* 0x0c */
    char pad0010[0x21d8 - 0x10];
    int kind;                   /* 0x21d8 */
} SwingObject;
#endif

extern CharaParam gCharaParam[39];

#define FRAME_PARITY (DW2_FRAME_PARITY)

void swing_object(SwingObject *obj)
{
    /* The original re-reads every element of move: each square loads its operand twice and the
       clamp reloads them after the square root, so the vector is volatile. */
    volatile SVec move;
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
        dist = ee_vu0_sqrt(move[0] * move[0] + move[1] * move[1] + move[2] * move[2]);
        if (limit < dist) {
            target[0] = rest[0] + limit * move[0] / dist;
            target[1] = rest[1] + limit * move[1] / dist;
            target[2] = rest[2] + limit * move[2] / dist;
        }
        coord->workm[FRAME_PARITY][3][0] = target[0];
        coord->workm[FRAME_PARITY][3][1] = target[1];
        coord->workm[FRAME_PARITY][3][2] = target[2];
    }
}
