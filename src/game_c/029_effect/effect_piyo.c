#include "ee_macros.h"
#include "029_effect.h"

void effect_piyo(const Vector *position)
{
    Sheet *sheet;
    float size = 12.0f;
    SheetPacket *packet;
    unsigned int i;

    if (rand() * (1.0f / 2147483648.0f) < 0.1f) {
        return;
    }
    if (rand() * (1.0f / 2147483648.0f) < 0.1f) {
        return;
    }
    sheet = getList(2);
    if (!sheet) {
        return;
    }
    set_sheet_obj(sheet, position, size, size, PIYO_TEX, 128);
    sheet->state[5] = 0;
    for (i = 0, packet = sheet->packet; i < 2; i++, packet++) {
        if (packet->body.texture) {
            packet->body.prim = 636;
        } else {
            packet->body.prim = 620;
        }
    }
    sheet->state[0] = 0;
    sheet->uv[0] = 0.001953125f;
    sheet->uv[1] = 0.126953125f;
    sheet->uv[2] = 0.001953125f;
    sheet->uv[3] = 0.248046875f;
    sheet->uv[4] = 0.123046875f;
    sheet->uv[5] = 0.126953125f;
    sheet->uv[6] = 0.123046875f;
    sheet->uv[7] = 0.248046875f;
    sheet->phase = rand() * 6.2831854820251465f * (1.0f / 2147483648.0f);
    ee_copy16(&sheet->anchor, position);
    sheet->update = set_piyo;
    sheet->draw = draw_sheet;
}
