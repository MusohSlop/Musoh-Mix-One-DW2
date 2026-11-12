#include "ee_macros.h"
#include "061_eveffect.h"

void ExecEvSplashShipOne(SplashSheet *sheet)
{
    ShipPart *part;
    ShipModel *model;
    unsigned int index;

    if (!g_pEvSplashShipObj || !g_bEventNow) {
        UnlinkList(sheet);
        return;
    }
    index = sheet->fade_count;
    model = g_pEvSplashShipObj->model;
    if (g_cShipIdx[index] != (signed char)index || !model) {
        UnlinkList(sheet);
        return;
    }
    part = model->parts[index];
    if (!part || part->id != sheet->unused200) {
        UnlinkList(sheet);
        return;
    }
    sheet->tick++;
    if (sheet->tick >= sheet->delay) {
        index = sheet->frame + 1;
        if (index >= sheet->end)
            index = sheet->start;
        sheet->frame = index;
        Setsheet_objST(sheet);
        sheet->tick = 0;
    }
    ee_vadd_xyzw(&sheet->position, &part->position, &sheet->velocity);
    sheet->position.v[1] = sheet->height_override;
    sheet->rotation -= 0.0017453293548896909f;
    sheet->life++;
}
