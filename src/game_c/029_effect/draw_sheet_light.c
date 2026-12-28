#include "ee_macros.h"
#include "029_effect.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#include "dw2_wide_clip.h"
#endif
extern int gGameMode;
extern sceVu0FMATRIX ViewRotMatForEffLight;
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
static __inline__ void vertex_stq(Sheet *sheet, SheetVertexList *p, int n, float q)
{
    p->vertex[n].s = sheet->uv[n * 2] * q;
    p->vertex[n].t = sheet->uv[n * 2 + 1] * q;
    p->vertex[n].q = q;
}

void draw_sheet_light(Sheet *sheet, int index)
{
    sceVu0FMATRIX world;
    int iv0[4] __attribute__((aligned(16)));
    int iv1[4] __attribute__((aligned(16)));
    static sceVu0FVECTOR minv = { 1728.0f, SHEET_CLIP_YMIN, 0.0f, 64.0f };
    static sceVu0FVECTOR maxv = { 2368.0f, SHEET_CLIP_YMAX, 0.0f, 12000.0f };
    SheetPacket *packet;
    sceVif1Packet *pk;
    SheetVertexList *body;
    float q;
    u32 alpha;

    pk = &gVif1Packet[index];
    packet = &sheet->packet[index];
    body = &packet->body;
    if (gGameMode & 2) return;
    sceVu0TransMatrix(world, ViewRotMatForEffLight, sheet->position.v);
    sceVu0ScaleVector(world[0], ViewRotMatForEffLight[0], sheet->scale[0]);
    sceVu0ScaleVector(world[1], ViewRotMatForEffLight[1], sheet->scale[1]);
    sceVu0ScaleVector(world[2], ViewRotMatForEffLight[2], sheet->scale[2]);
    sceVu0MulMatrix(world, GsWSMATRIX, world);
    if (sceVu0ClipAll(minv, maxv, GsWSMATRIX, sheet->position.v, 1)) return;
    project_fog_vertex(iv0, world, sheet->corner[0]);
    q = project_fog_vertex(iv1, world, sheet->corner[3]);
    alpha = fptoui((float)sheet->state[3] * (float)iv0[3] * 0.003921560011804104f);
    vertex_xyzf(body, 0, iv0[0], iv0[1], (u16)iv0[2], (unsigned char)iv0[3]);
    vertex_xyzf(body, 1, iv0[0], iv1[1], (u16)iv0[2], (unsigned char)iv0[3]);
    vertex_xyzf(body, 2, iv1[0], iv0[1], (u16)iv0[2], (unsigned char)iv0[3]);
    vertex_xyzf(body, 3, iv1[0], iv1[1], (u16)iv1[2], (unsigned char)iv1[3]);
    vertex_alpha(body, 0, alpha);
    vertex_stq(sheet, body, 0, q);
    vertex_alpha(body, 1, alpha);
    vertex_stq(sheet, body, 1, q);
    vertex_alpha(body, 2, alpha);
    vertex_stq(sheet, body, 2, q);
    vertex_alpha(body, 3, alpha);
    vertex_stq(sheet, body, 3, q);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    d2s_ref_env(pk, SheetAlphaADD1, 4);
    d2s_ref_env(pk, TestReg, 1);
    d2s_ref_env(pk, EffDimxRegD, 1);
    d2s_ref_env(pk, Tex1RegOn, 1);
    d2s_ref_env(pk, &sheet->clamp, 1);
    d2s_ref_sheet(pk, packet);
#else
    sceVif1PkRef(pk, SheetAlphaADD1, 6, 0, 0, 0);
    sceVif1PkRef(pk, TestReg, 3, 0, 0, 0);
    sceVif1PkRef(pk, EffDimxRegD, 3, 0, 0, 0);
    sceVif1PkRef(pk, Tex1RegOn, 3, 0, 0, 0);
    sceVif1PkRef(pk, &sheet->clamp, 3, 0, 0, 0);
    sceVif1PkRef(pk, packet, 9, 0, 0, 0);
#endif
}
