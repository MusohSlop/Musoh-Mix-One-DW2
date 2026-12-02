#include "ee_macros.h"
#include "061_eveffect.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#endif

void DrawEventFogOne(SplashSheet *sheet, int buf)
{
    EffectMatrix work;
    int out[4];
    SheetPacket *packet = SHEET_PACKET(sheet, buf);
    void *pk = gVif1Packet + buf * 32;
    SheetVertices *vertices = &packet->v;
    float q;
    int i;

    ee_unit_matrix(work);
    ee_vu0_rot_matrix_z(work, work, sheet->rotation);
    ee_vu0_rot_matrix_x(work, work, ViewRotForEffect[0]);
    ee_vu0_rot_matrix_y(work, work, ViewRotForEffect[1]);
    sceVu0TransMatrix(work, work, &sheet->position);
    sceVu0MulMatrix(work, GsWSMATRIX, work);
    for (i = 0; i < 4; i++) {
        q = sheetRotTransPers(out, work, &sheet->f170[i * 4]);
        SHEET_VERTEXsetAlpha(vertices, i,
                             (unsigned char)(unsigned int)((float)(unsigned int)(sheet->alpha * out[3]) * 0.003921560011804104f));
        SHEET_VERTEXsetXYZF(vertices, i, out[0], out[1], (unsigned short)out[2], (unsigned char)out[3]);
        SHEET_VERTEXsetSTQ(sheet, vertices, i, q);
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    d2s_ref_env(pk, SheetAlphaADD2, 4);
    d2s_ref_env(pk, TestReg, 1);
    d2s_ref_env(pk, Tex1RegOn, 1);
    d2s_ref_env(pk, SHEET_PACKET(sheet, 2), 1);
    d2s_ref_env(pk, sheet->f1f2 != 2 ? EffDimxRegD : EffDimxReg, 1);
    d2s_ref_sheet(pk, packet);
#else
    sceVif1PkRef(pk, SheetAlphaADD2, 6, 0, 0, 0);
    sceVif1PkRef(pk, TestReg, 3, 0, 0, 0);
    sceVif1PkRef(pk, Tex1RegOn, 3, 0, 0, 0);
    sceVif1PkRef(pk, SHEET_PACKET(sheet, 2), 3, 0, 0, 0);
    sceVif1PkRef(pk, sheet->f1f2 != 2 ? EffDimxRegD : EffDimxReg, 3, 0, 0, 0);
    sceVif1PkRef(pk, packet, 9, 0, 0, 0);
#endif
}
