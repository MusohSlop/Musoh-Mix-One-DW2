#include "ee_macros.h"
#include "029_effect.h"

static __inline__ void sheet_xyzf(SheetVertex *vertex, u16 x, u16 y, u16 z, unsigned char fog)
{
    vertex->x = x;
    vertex->y = y;
    vertex->z = (z & 0xffffff) | (fog << 24);
}

void draw_sheet(Sheet *sheet, int index)
{
    sceVu0FMATRIX world;
    int iv[4] __attribute__((aligned(16)));
    sceVu0FVECTOR v;
    static sceVu0FVECTOR minv = { 1728.0f, 1936.0f, 0.0f, 64.0f };
    static sceVu0FVECTOR maxv = { 2368.0f, 2160.0f, 0.0f, 12000.0f };
    sceVif1Packet *pk;
    SheetPacket *packet;
    SheetVertexList *body;
    float q, f;
    int i;
    u32 size;

    pk = &gVif1Packet[index];
    packet = &sheet->packet[index];
    body = &packet->body;
    ee_unit_matrix(world);
    ee_vu0_rot_matrix_z(world, world, sheet->rotation.v[2]);
    switch (sheet->state[2]) {
    case 0:
        ee_vu0_rot_matrix_x(world, world, ViewRotForEffect[0]);
        ee_vu0_rot_matrix_y(world, world, sheet->rotation.v[1]);
        break;
    case 1:
        ee_vu0_rot_matrix_x(world, world, sheet->rotation.v[0]);
        ee_vu0_rot_matrix_y(world, world, ViewRotForEffect[1]);
        break;
    case 2:
    case 3:
        ee_vu0_rot_matrix_x(world, world, ViewRotForEffect[0]);
        ee_vu0_rot_matrix_y(world, world, ViewRotForEffect[1]);
        break;
    case 4:
    default:
        ee_vu0_rot_matrix_x(world, world, sheet->rotation.v[0]);
        ee_vu0_rot_matrix_y(world, world, sheet->rotation.v[1]);
        break;
    }
    sceVu0TransMatrix(world, world, sheet->position.v);
    sceVu0ScaleVector(world[0], world[0], sheet->scale[0]);
    sceVu0ScaleVector(world[1], world[1], sheet->scale[1]);
    sceVu0ScaleVector(world[2], world[2], sheet->scale[2]);
    sceVu0MulMatrix(world, GsWSMATRIX, world);
    if (sceVu0ClipAll(minv, maxv, world, sheet->corner[0], 4)) {
        if (sceVu0ClipAll(minv, maxv, GsWSMATRIX, sheet->position.v, 1)) {
            return;
        }
    }
    for (i = 0; i < 4; i++) {
        sceVu0ApplyMatrix(v, world, sheet->corner[i]);
        q = ee_div_s(1.0f, v[3]);
        sceVu0ScaleVector(v, v, q);
        f = Fog_inf.a + Fog_inf.b * q;
        v[3] = f;
        if (f > 255.0f) {
            v[3] = 255.0f;
        } else if (f < 0.0f) {
            v[3] = 0.0f;
        }
        v[2] *= 0.0625f;
        v[3] *= 0.0625f;
        sceVu0FTOI4Vector(iv, v);
        if (sheet->state[3] < 256) {
            body->vertex[i].color = (body->vertex[i].color & 0xffffff) |
                (fptoui((float)sheet->state[3] * (float)iv[3] * 0.003921560011804104f) << 24);
            body->vertex[i].q = 1.0f;
        }
        body->vertex[i].s = sheet->uv[i * 2] * q;
        sheet_xyzf(&body->vertex[i], iv[0], iv[1], iv[2], iv[3]);
        body->vertex[i].t = sheet->uv[i * 2 + 1] * q;
        body->vertex[i].q = q;
    }
    switch (sheet->state[0]) {
    case 1:
        sceVif1PkRef(pk, SheetAlphaADD1, 6, 0, 0, 0);
        break;
    case 2:
        sceVif1PkRef(pk, SheetAlphaADD2, 6, 0, 0, 0);
        break;
    case 3:
        sceVif1PkRef(pk, SheetAlphaSUB, 6, 0, 0, 0);
        break;
    case 0:
        sceVif1PkRef(pk, SheetAlphaOff, 6, 0, 0, 0);
        break;
    }
    size = 3;
    if (sheet->state[0] == 0) {
        sceVif1PkRef(pk, TestRegNoAlpha, size, 0, 0, 0);
    } else {
        sceVif1PkRef(pk, TestReg, size, 0, 0, 0);
    }
    switch (sheet->state[1]) {
    case 0:
        sceVif1PkRef(pk, EffDimxReg, size, 0, 0, 0);
        break;
    case 1:
        sceVif1PkRef(pk, EffDimxRegD, size, 0, 0, 0);
        break;
    default:
        ((u64 *)RetDimxReg)[4] = gDither[index];
        sceVif1PkRef(pk, RetDimxReg, size, 0, 0, 0);
        break;
    }
    switch (sheet->state[4]) {
    case 1:
        sceVif1PkRef(pk, Tex1RegOff, size, 0, 0, 0);
        break;
    default:
        sceVif1PkRef(pk, Tex1RegOn, size, 0, 0, 0);
        break;
    }
    sceVif1PkRef(pk, &sheet->clamp, size, 0, 0, 0);
    sceVif1PkRef(pk, packet, 9, 0, 0, 0);
}
