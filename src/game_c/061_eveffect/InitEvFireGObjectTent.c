#include "ee_macros.h"
#include "061_eveffect.h"

void InitEvFireGObjectTent(ShipPart *gobj, signed char type)
{
    EffectMatrix work;
    EffectVector base;
    EffectVector pos;
    EffectVector *src;
    SplashSheet *sheet;
    float w;
    int num;

    ee_unit_matrix(work);
    ee_vu0_rot_matrix_y(work, work, gobj->rotation.v[1]);
    ee_copy16(&base, &gobj->position);
    src = &g_avFireGObjPos[g_ushFireGObjPosOffset[type]];
    num = g_uchFireGObjPosNum[type];
    for (; num > 0; num--) {
        sheet = getList(2);
        if (!sheet)
            return;
        ee_copy16(&pos, src++);
        w = pos.v[3];
        pos.v[3] = 0.0f;
        sceVu0ApplyMatrix(&pos, work, &pos);
        ee_vadd_xyzw(&pos, &pos, &base);
        set_sheet_obj(sheet, &pos, 400.0f, 800.0f, FIRE1_TEX, w == 0.0f ? 160 : 96);
        set_fog_sheet_obj(sheet);
        sheet->f170[5] = 0.0f;
        sheet->f170[13] = 0.0f;
        sheet->f170[1] += sheet->f170[1];
        sheet->f170[9] += sheet->f170[9];
        sheet->update = ExecEvFireGObjectTent;
        sheet->draw = w == 0.0f ? DrawFireRotateOne1 : DrawFireRotateOne4;
        sheet->f170[16] = 0.0f;
        sheet->rotation = 0.0f;
        sheet->f1f4 = 1;
        sheet->mode = 1;
        sheet->frame = rand() % 30;
        sheet->delay = 3;
        sheet->start = 0;
        sheet->end = 32;
        sheet->tick = 0;
        sheet->width = 32;
        sheet->height = 32;
        Setsheet_objST(sheet);
        sheet->life = 1;
    }
}
