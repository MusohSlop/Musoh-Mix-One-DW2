#include "ee_macros.h"
#include "061_eveffect.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#include "dw2_wide_clip.h"
#endif

extern unsigned char *g_pFalls;

static __inline__ float project_fog_vertex(int *iv, EffectMatrix work, EffectVector *position)
{
    EffectVector v;
    float q, fog;
    sceVu0ApplyMatrix(&v, work, position);
    q = 1.0f / v.v[3];
    sceVu0ScaleVector(&v, &v, q);
    fog = Fog_inf.base + Fog_inf.scale * q;
    if (fog > 255.0f)
        fog = 255.0f;
    else if (fog < 0.0f)
        fog = 0.0f;
    v.v[3] = fog * 0.0625f;
    sceVu0FTOI4Vector(iv, &v);
    return q;
}

void DrawFireRotateOne1(SplashSheet *sheet, int buf)
{
    static EffectVector vMin = {{1688.0f, 1936.0f, 0.0f, 64.0f}};
    static EffectVector vMax = {{2408.0f, 4096.0f, 0.0f, 5000.0f}};
    EffectMatrix view;
    EffectMatrix screen;
    EffectMatrix work;
    unsigned char *falls;
    int iv[4];
    void *pk;
    SheetPacket *packet;
    SheetVertices *vertices;
    float q;
    int i;

    if (sceVu0ClipAll(&vMin, &vMax, GsWSMATRIX, &sheet->position, 1))
        return;
    falls = g_pFalls;
    if (falls == 0)
        return;
    pk = gVif1Packet + buf * 32;
    packet = SHEET_PACKET(sheet, buf);
    vertices = &packet->v;
    ee_unit_matrix(work);
    ee_vu0_rot_matrix_z(work, work, sheet->rotation);
    ee_vu0_rot_matrix_y(work, work, ViewRotForEffect[1]);
    sceVu0TransMatrix(work, work, &sheet->position);
    sceVu0MulMatrix(view, GsWSMATRIX, work);
    sceVu0TransMatrix(screen, work, (EffectVector *)(falls + 0x240));
    sceVu0MulMatrix(screen, GsWSMATRIX, screen);
    sceVu0MulMatrix(screen, screen, (float (*)[4])sheet->f170);
    for (i = 0; i < 4; i++)
        sceVu0DivVectorXYZ((EffectVector *)screen[i], (EffectVector *)screen[i], screen[i][3]);
    if (sceVu0ClipScreen3((EffectVector *)screen[0], (EffectVector *)screen[1], (EffectVector *)screen[2]))
        return;
    if (sceVu0ClipScreen((EffectVector *)screen[3]))
        return;
    for (i = 0; i < 4; i++) {
        q = project_fog_vertex(iv, view, (EffectVector *)&sheet->f170[i * 4]);
        SHEET_VERTEXsetAlpha(vertices, i, (unsigned char)((unsigned int)(sheet->alpha * iv[3]) >> 8));
        SHEET_VERTEXsetXYZF(vertices, i, iv[0], iv[1], (unsigned short)(unsigned int)screen[i][2], (unsigned char)iv[3]);
        SHEET_VERTEXsetSTQ(sheet, vertices, i, q);
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    d2s_ref_env(pk, SheetAlphaADD1, 4);
    d2s_ref_env(pk, TestReg, 1);
    d2s_ref_env(pk, EffDimxReg, 1);
    d2s_ref_env(pk, Tex1RegOn, 1);
    d2s_ref_env(pk, SHEET_PACKET(sheet, 2), 1);
    d2s_ref_sheet(pk, packet);
#else
    sceVif1PkRef(pk, SheetAlphaADD1, 6, 0, 0, 0);
    sceVif1PkRef(pk, TestReg, 3, 0, 0, 0);
    sceVif1PkRef(pk, EffDimxReg, 3, 0, 0, 0);
    sceVif1PkRef(pk, Tex1RegOn, 3, 0, 0, 0);
    sceVif1PkRef(pk, SHEET_PACKET(sheet, 2), 3, 0, 0, 0);
    sceVif1PkRef(pk, packet, 9, 0, 0, 0);
#endif
}
