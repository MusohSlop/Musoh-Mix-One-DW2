#include "ee_macros.h"
#include "061_eveffect.h"

void ExecEvFireShipOne(SplashSheet *sheet)
{
    ShipPart *part;
    ShipModel *model;
    unsigned int index;
    EffectMatrix work;
    EffectVector offset;

    if (!g_pEvSplashShipObj || !g_bEventNow)
        goto unlink;
    index = sheet->fade_count;
    model = g_pEvSplashShipObj->model;
    if (g_cShipIdx[index] != (signed char)index || !model)
        goto unlink;
    part = model->parts[index];
    if (!part || part->id != sheet->unused200) {
    unlink:
        UnlinkList(sheet);
        return;
    }
    sheet->part = part;
    sheet->tick++;
    if (sheet->tick >= sheet->delay) {
        index = sheet->frame + 1;
        if (index >= sheet->end)
            index = sheet->start;
        sheet->frame = index;
        Setsheet_objST(sheet);
        sheet->tick = 0;
    }
    ee_unit_matrix(work);
    ee_vu0_rot_matrix_y(work, work, part->rotation.v[1] + 3.1415927410125732f);
    sceVu0ApplyMatrix(&offset, work, &sheet->velocity);
    ee_vadd_xyzw(&sheet->position, &part->position, &offset);
    if ((sheet->life & 0xf) == sheet->mode)
        InitEvFireSmokeShipOne(&sheet->position, 2, 112, 3);
    if ((sheet->life & 0x1f) == sheet->mode + 5)
        InitEvFireSmokeShipOne(&sheet->position, 3, 48, 2);
    sheet->life++;
}
