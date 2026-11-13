#include "ee_macros.h"
#include "029_effect.h"

void set_ef_smoke(Sheet *sheet);

void init_ef_smoke(float *position, float size, u16 r, u16 g, u16 b, u16 a)
{
    Sheet *sheet;
    SheetPacket *packet;
    unsigned int i, j;
    u32 color;

    sheet = getList(2);
    if (sheet) {
        set_sheet_obj(sheet, (Vector *)position, size, size, SMOKE1_TEX, a);
        sheet->state[5] = 0;
        for (i = 0, packet = sheet->packet; i < 2; i++, packet++) {
            if (packet->body.texture) {
                packet->body.prim = 636;
            } else {
                packet->body.prim = 620;
            }
        }
        sheet->state[0] = 2;
        color = sheet_rgba(r, g, b, a);
        for (j = 0; j < 2; j++) {
            packet = &sheet->packet[j];
            packet->body.vertex[0].color = color;
            packet->body.vertex[0].q = 1.0f;
            packet->body.vertex[1].color = color;
            packet->body.vertex[1].q = 1.0f;
            packet->body.vertex[2].color = color;
            packet->body.vertex[2].q = 1.0f;
            packet->body.vertex[3].color = color;
            packet->body.vertex[3].q = 1.0f;
        }
        sheet->state[10] = 32;
        sheet->state[11] = 32;
        sheet->state[12] = 64;
        sheet->state[13] = 0;
        sheet->state[14] = 0;
        sheet->state[16] = 32;
        sheet->state[15] = 32;
        sheet->phase = a * 0.125f;
        sheet->update = set_ef_smoke;
        sheet->draw = draw_sheet;
    }
}
