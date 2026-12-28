#include "ee_macros.h"
#include "061_eveffect.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#include "dw2_wide_clip.h"
#endif

extern unsigned char *g_pFalls;
extern float sheetRotTransPersLow(int *, const EffectMatrix, const float *);
extern void sceVif1PkCnt(void *, int), sceVif1PkAlign(void *, int, int);
extern void sceVif1PkAddDataN(void *, unsigned int *, unsigned int);
extern unsigned int *sceVif1PkTerminate(void *);

typedef union FireProjection {
    int word[4];
    struct {
        int x, y, z, fog;
    } fixed;
} FireProjection __attribute__((aligned(16)));

void DrawFireRotateOne4(SplashSheet *sheet, int buf)
{
    static EffectVector vMin = {{1688.0f, 1936.0f, 0.0f, 64.0f}};
    static EffectVector vMax = {{2408.0f, 4096.0f, 0.0f, 5000.0f}};
    EffectMatrix view;
    EffectMatrix screen;
    EffectMatrix work;
    EffectMatrix world;
    EffectVector center;
    FireProjection projected;
    void *pk;
    EffectVector *position = &sheet->position;
    SplashSheet *falls;
    SheetPacket *packet;
    SheetVertices *vertices;
    float q;
    int i, j;

    if (sceVu0ClipAll(&vMin, &vMax, GsWSMATRIX, position, 1))
        return;
    falls = (SplashSheet *)g_pFalls;
    if (falls == 0)
        return;
    ee_copy16(&center, &falls->direction);
    pk = gVif1Packet + buf * 32;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    d2s_ref_env(pk, SheetAlphaADD1, 4);
    d2s_ref_env(pk, TestReg, 1);
    d2s_ref_env(pk, EffDimxReg, 1);
    d2s_ref_env(pk, Tex1RegOn, 1);
    d2s_ref_env(pk, SHEET_PACKET(sheet, 2), 1);
    ee_unit_matrix(work);
    sceVu0TransMatrix(world, work, position);
    sceVu0MulMatrix(world, GsWSMATRIX, world);
    ee_vu0_rot_matrix_z(work, work, sheet->rotation);
    ee_vu0_rot_matrix_y(work, work, 0.39269909f);
    packet = SHEET_PACKET(sheet, buf);
    vertices = &packet->v;
    for (j = 3; j >= 0;) {
        sceVu0MulMatrix(view, world, work);
        sceVu0TransMatrix(screen, work, &falls->direction);
        sceVu0MulMatrix(screen, world, screen);
        sceVu0MulMatrix(screen, screen, (float (*)[4])sheet->f170);
        for (i = 0; i < 4; i++)
            sceVu0DivVectorXYZ((EffectVector *)screen[i], (EffectVector *)screen[i], screen[i][3]);
        if (sceVu0ClipScreen3((EffectVector *)screen[0], (EffectVector *)screen[1], (EffectVector *)screen[2]) == 0
            && sceVu0ClipScreen((EffectVector *)screen[3]) == 0) {
            for (i = 0; i < 4; i++) {
                unsigned int alpha;

                q = sheetRotTransPersLow(projected.word, view, &sheet->f170[i * 4]);
                alpha = (unsigned int)sheet->alpha * projected.fixed.fog;
                SHEET_VERTEXsetAlpha(vertices, i, (unsigned char)(alpha >> 8));
                SHEET_VERTEXsetXYZF(vertices, i, (unsigned short)projected.fixed.x, (unsigned short)projected.fixed.y,
                                    (unsigned short)(unsigned int)screen[i][2], (unsigned char)projected.fixed.fog);
                SHEET_VERTEXsetSTQ(sheet, vertices, i, q);
            }
            d2s_ref_sheet(pk, packet);   /* (a copy of the sheet as it is now: each flame) */
        }
        --j;
        ee_vu0_rot_matrix_y(work, work, 0.78539819f);
    }
#else
    sceVif1PkRef(pk, SheetAlphaADD1, 6, 0, 0, 0);
    sceVif1PkRef(pk, TestReg, 3, 0, 0, 0);
    sceVif1PkRef(pk, EffDimxReg, 3, 0, 0, 0);
    sceVif1PkRef(pk, Tex1RegOn, 3, 0, 0, 0);
    sceVif1PkRef(pk, SHEET_PACKET(sheet, 2), 3, 0, 0, 0);
    sceVif1PkCnt(pk, 0);
    sceVif1PkAlign(pk, 2, 0);
    ee_unit_matrix(work);
    sceVu0TransMatrix(world, work, position);
    sceVu0MulMatrix(world, GsWSMATRIX, world);
    ee_vu0_rot_matrix_z(work, work, sheet->rotation);
    ee_vu0_rot_matrix_y(work, work, 0.39269909f);
    packet = SHEET_PACKET(sheet, buf);
    vertices = &packet->v;
    for (j = 3; j >= 0;) {
        sceVu0MulMatrix(view, world, work);
        sceVu0TransMatrix(screen, work, &falls->direction);
        sceVu0MulMatrix(screen, world, screen);
        sceVu0MulMatrix(screen, screen, (float (*)[4])sheet->f170);
        for (i = 0; i < 4; i++)
            sceVu0DivVectorXYZ((EffectVector *)screen[i], (EffectVector *)screen[i], screen[i][3]);
        if (sceVu0ClipScreen3((EffectVector *)screen[0], (EffectVector *)screen[1], (EffectVector *)screen[2]) == 0
            && sceVu0ClipScreen((EffectVector *)screen[3]) == 0) {
            for (i = 0; i < 4; i++) {
                unsigned int alpha;

                q = sheetRotTransPersLow(projected.word, view, &sheet->f170[i * 4]);
                alpha = (unsigned int)sheet->alpha * projected.fixed.fog;
                SHEET_VERTEXsetAlpha(vertices, i, (unsigned char)(alpha >> 8));
                SHEET_VERTEXsetXYZF(vertices, i, (unsigned short)projected.fixed.x, (unsigned short)projected.fixed.y,
                                    (unsigned short)(unsigned int)screen[i][2], (unsigned char)projected.fixed.fog);
                SHEET_VERTEXsetSTQ(sheet, vertices, i, q);
            }
            sceVif1PkAddDataN(pk, (unsigned int *)packet, sizeof(*packet) / sizeof(unsigned int));
        }
        --j;
        ee_vu0_rot_matrix_y(work, work, 0.78539819f);
    }
    sceVif1PkTerminate(pk);
#endif
}
