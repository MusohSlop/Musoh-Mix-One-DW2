#include "ee_macros.h"
#include "029_effect.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#include "dw2_wide_clip.h"
#endif

static __inline__ float project_fog_vertex(int *iv, sceVu0FMATRIX world, float *position)
{
    sceVu0FVECTOR v;
    float q;
    sceVu0ApplyMatrix(v, world, position);
    q = 1.0f / v[3];
    sceVu0ScaleVector(v, v, q);
    v[3] = Fog_inf.a + Fog_inf.b * q;
    if (v[3] > 255.0f) v[3] = 255.0f;
    else if (v[3] < 0.0f) v[3] = 0.0f;
    v[2] *= 0.0625f;
    v[3] *= 0.0625f;
    sceVu0FTOI4Vector(iv, v);
    return q;
}
static __inline__ void vertex_alpha(SheetVertexList *p, int n, u32 alpha)
{
    p->vertex[n].color = (p->vertex[n].color & 0xffffff) | (alpha << 24);
    p->vertex[n].q = 1.0f;
}
static __inline__ void vertex_xyzf(SheetVertexList *p, int n, u16 x, u16 y, u32 z, u32 fog)
{
    p->vertex[n].x = x;
    p->vertex[n].y = y;
    p->vertex[n].z = (z & 0xffffff) | (fog << 24);
}
struct SheetReg { u32 vif[4]; u64 tag[2]; u64 data, address; };
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the sheet (029_effect.h): the list node's pointers named, the data 16-aligned at 0x20 on x86-64 */
typedef struct SheetInfo { unsigned char prefix[8]; void *dw2_next, *dw2_prev; char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_prefix10[0x1b0]; float st[4][2]; } SheetInfo;
#else
typedef struct SheetInfo { unsigned char prefix[0x1c0]; float st[4][2]; } SheetInfo;
#endif
static __inline__ void vertex_stq(SheetInfo *sheet, SheetVertexList *p, int n, float q)
{
    p->vertex[n].s = sheet->st[n][0] * q;
    p->vertex[n].t = sheet->st[n][1] * q;
    p->vertex[n].q = q;
}

void draw_sheet(Sheet *sheet, int index)
{
    sceVu0FMATRIX world;
    int iv[4] __attribute__((aligned(16)));
    static sceVu0FVECTOR minv = { 1728.0f, SHEET_CLIP_YMIN, 0.0f, 64.0f };
    static sceVu0FVECTOR maxv = { 2368.0f, SHEET_CLIP_YMAX, 0.0f, 12000.0f };
    SheetPacket *packet;
    SheetVertexList *body;
    int i;
    sceVif1Packet *pk;
    float q;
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
        q = project_fog_vertex(iv, world, sheet->corner[i]);
        if (sheet->state[3] < 256)
            vertex_alpha(body, i, fptoui((float)sheet->state[3] * (float)iv[3] * 0.003921560011804104f));
        vertex_xyzf(body, i, iv[0], iv[1], (u16)iv[2], (unsigned char)iv[3]);
        vertex_stq((SheetInfo *)sheet, body, i, q);
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    switch (sheet->state[0]) {
    case 1:
        d2s_ref_env(pk, SheetAlphaADD1, 4);
        break;
    case 2:
        d2s_ref_env(pk, SheetAlphaADD2, 4);
        break;
    case 3:
        d2s_ref_env(pk, SheetAlphaSUB, 4);
        break;
    case 0:
        d2s_ref_env(pk, SheetAlphaOff, 4);
        break;
    }
    size = 3;
    if (sheet->state[0] == 0) {
        d2s_ref_env(pk, TestRegNoAlpha, 1);
    } else {
        d2s_ref_env(pk, TestReg, 1);
    }
    switch (sheet->state[1]) {
    case 0:
        d2s_ref_env(pk, EffDimxReg, 1);
        break;
    case 1:
        d2s_ref_env(pk, EffDimxRegD, 1);
        break;
    case 2:
    default:
        ((struct SheetReg *)RetDimxReg)->data = gDither[index];
        d2s_ref_env(pk, RetDimxReg, 1);
        break;
    }
    switch (sheet->state[4]) {
    case 0:
    default:
        d2s_ref_env(pk, Tex1RegOn, 1);
        break;
    case 1:
        d2s_ref_env(pk, Tex1RegOff, 1);
        break;
    }
    d2s_ref_env(pk, &sheet->clamp, 1);
    d2s_ref_sheet(pk, packet);
#else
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
    case 2:
    default:
        ((struct SheetReg *)RetDimxReg)->data = gDither[index];
        sceVif1PkRef(pk, RetDimxReg, size, 0, 0, 0);
        break;
    }
    switch (sheet->state[4]) {
    case 0:
    default:
        sceVif1PkRef(pk, Tex1RegOn, size, 0, 0, 0);
        break;
    case 1:
        sceVif1PkRef(pk, Tex1RegOff, size, 0, 0, 0);
        break;
    }
    sceVif1PkRef(pk, &sheet->clamp, size, 0, 0, 0);
    sceVif1PkRef(pk, packet, 9, 0, 0, 0);
#endif
}
