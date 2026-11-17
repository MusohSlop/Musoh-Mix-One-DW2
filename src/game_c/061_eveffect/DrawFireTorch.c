#include "ee_macros.h"
#include "061_eveffect.h"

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

void DrawFireTorch(SplashSheet *sheet, int buf)
{
    static EffectVector vMin = {{1688.0f, 1936.0f, 0.0f, 64.0f}};
    static EffectVector vMax = {{2408.0f, 4096.0f, 0.0f, 5000.0f}};
    EffectMatrix screen;
    EffectMatrix work;
    int iv[4];
    void *pk;
    SheetPacket *packet;
    SheetVertices *vertices;
    float q;
    int i;
    float *w, *depth;
    EffectVector *row;
    EffectVector *row1, *row2;

    if (sceVu0ClipAll(&vMin, &vMax, GsWSMATRIX, &sheet->position, 1))
        return;
    pk = gVif1Packet + buf * 32;
    packet = SHEET_PACKET(sheet, buf);
    vertices = &packet->v;
    ee_unit_matrix(work);
    ee_vu0_rot_matrix_y(work, work, ViewRotForEffect[1]);
    sceVu0TransMatrix(work, work, &sheet->position);
    sceVu0MulMatrix(work, GsWSMATRIX, work);
    sceVu0MulMatrix(screen, work, (float (*)[4])sheet->f170);
    row1 = (EffectVector *)screen[1];
    row2 = (EffectVector *)screen[2];
    row = (EffectVector *)screen;
    w = &screen[0][3];
    for (i = 3; i >= 0; i--, row++, w += 4)
        sceVu0DivVectorXYZ(row, row, *w);
    if (sceVu0ClipScreen3((EffectVector *)screen[0], row1, row2))
        return;
    if (sceVu0ClipScreen((EffectVector *)screen[3]))
        return;
    for (i = 0, depth = &screen[0][2]; i < 4; i++, depth += 4) {
        q = project_fog_vertex(iv, work, (EffectVector *)&sheet->f170[i * 4]);
        SHEET_VERTEXsetAlpha(vertices, i, (unsigned char)((unsigned int)(sheet->alpha * iv[3]) >> 8));
        SHEET_VERTEXsetXYZF(vertices, i, iv[0], iv[1], (unsigned short)(unsigned int)*depth, (unsigned char)iv[3]);
        SHEET_VERTEXsetSTQ(sheet, vertices, i, q);
    }
    sceVif1PkRef(pk, SheetAlphaADD1, 6, 0, 0, 0);
    sceVif1PkRef(pk, TestReg, 3, 0, 0, 0);
    sceVif1PkRef(pk, EffDimxReg, 3, 0, 0, 0);
    sceVif1PkRef(pk, Tex1RegOn, 3, 0, 0, 0);
    sceVif1PkRef(pk, SHEET_PACKET(sheet, 2), 3, 0, 0, 0);
    sceVif1PkRef(pk, packet, 9, 0, 0, 0);
}
