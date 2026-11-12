#include "ee_macros.h"
#include "029_effect.h"

void init_thunder(const Vector *position)
{
    Sheet *sheet;
    SheetPacket *packet;
    unsigned int i;
    float angle;

    sheet = getList(2);
    if (sheet) {
        set_sheet_obj(sheet, position, EF02_TEX, 80, 128.0f, 32.0f);
        sheet->state[5] = 0;
        for (i = 0, packet = sheet->packet; i < 2; i++, packet++) {
            if (packet->body.texture) {
                packet->body.prim = 636;
            } else {
                packet->body.prim = 620;
            }
        }
        sheet->state[10] = 8;
        sheet->state[11] = 8;
        sheet->state[12] = 16;
        sheet->state[15] = 128;
        sheet->state[16] = 32;
        sheet->state[13] = 0;
        sheet->state[14] = 0;
        ee_copy16_split(&sheet->anchor, position);
        angle = rand() * (1.0f / 2147483648.0f) * 6.2831854820251465f;
        sheet->phase = angle;
        if (angle > 3.1415927410125732f) {
            sheet->phase = angle - 6.2831854820251465f;
        } else if (angle < -3.1415927410125732f) {
            sheet->phase = angle + 6.2831854820251465f;
        }
        sheet->length = 64.0f;
        thunder_pos(sheet);
        sheet->update = set_thunder;
        sheet->draw = draw_sheet;
    }
}
