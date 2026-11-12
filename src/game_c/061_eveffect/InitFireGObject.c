#include "ee_macros.h"
#include "061_eveffect.h"

void InitFireGObject(ShipPart *gobj, int type)
{
    EffectMatrix work;
    EffectVector base;
    EffectVector pos;
    EffectVector *src;
    SplashSheet *sheet;
    float w;
    float width = 400.0f, height = 800.0f;
    int num, r;

    if (type < 0)
        return;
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
        if (w == 2.0f) {
            width = 100.0f;
            height = 180.0f;
            set_sheet_obj(sheet, &base, width, height, FIRE1_TEX, 255);
        } else {
            set_sheet_obj(sheet, &base, width, height, FIRE1_TEX, w != 1.0f ? 160 : 96);
        }
        set_fog_sheet_obj(sheet);
        sheet->f170[5] = 0.0f;
        sheet->f170[13] = 0.0f;
        sheet->f170[1] += sheet->f170[1];
        sheet->f170[9] += sheet->f170[9];
        sheet->update = ExecFireGObjectOne;
        if (w == 1.0f)
            sheet->draw = DrawFireRotateOne4;
        else if (w == sheet->f170[5])
            sheet->draw = DrawFireRotateOne1;
        else
            sheet->draw = DrawFireTorch;
        pos.v[3] = 0.0f;
        sceVu0ApplyMatrix(&sheet->velocity, work, &pos);
        sheet->velocity.v[3] = 0.0f;
        sheet->part = gobj;
        sheet->f170[16] = 0.0f;
        sheet->rotation = 0.0f;
        sheet->f1f4 = 1;
        r = rand();
        sheet->life = 1;
        sheet->start = 0;
        sheet->end = 32;
        sheet->delay = 0;
        sheet->tick = 0;
        sheet->width = 32;
        sheet->height = 32;
        sheet->frame = r % 32;
    }
    gobj->flags |= 0x800000;
}
