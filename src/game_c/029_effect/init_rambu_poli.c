#include "ee_macros.h"
#include "029_effect.h"

void init_rambu_poli(const Vector *position, unsigned int type)
{
    Sheet *sheet;
    SheetPacket *packet;
    SheetVertexList *body;
    unsigned int i, j;
    float r2, r3;
    float angle;
    u16 r, g, b;

    sheet = getList(2);
    if (sheet) {
        set_sheet_obj(sheet, position, 128.0f, 32.0f, 0, 300);
        sheet->state[5] = 0;
        for (i = 0; i < 2; i++) {
            packet = &sheet->packet[i];
            if (packet->body.texture) {
                packet->body.prim = 636;
            } else {
                packet->body.prim = 620;
            }
        }
        sheet->state[1] = 1;
        switch (type) {
        case 0:
            r = 51; g = 153; b = 255;
            break;
        case 1:
            r = 255; g = 118; b = 25;
            break;
        case 2:
            r = 96; g = 255; b = 74;
            break;
        case 3:
            r = 163; g = 92; b = 255;
            break;
        case 4:
            r = 106; g = 234; b = 255;
            break;
        case 5:
        default:
            r = 255; g = 255; b = 80;
            break;
        }
        r2 = rand() * (1.0f / 2147483648.0f);
        r3 = rand() * (1.0f / 2147483648.0f);
        for (j = 0; j < 2; j++) {
            body = &sheet->packet[j].body;
            body->vertex[0].color = sheet_rgba(255, 255, 255, 32);
            body->vertex[0].q = 1.0f;
            body->vertex[1].color = sheet_rgba(255, 255, 255, 32);
            body->vertex[1].q = 1.0f;
            if (r2 > 0.5f) {
                body->vertex[2].color = sheet_rgba(r, g, b, 0);
                body->vertex[2].q = 1.0f;
            } else {
                body->vertex[2].color = sheet_rgba(255, 192, 255, 0);
                body->vertex[2].q = 1.0f;
            }
            if (r3 > 0.5f) {
                body->vertex[2].color = sheet_rgba(r, g, b, 0);
                body->vertex[2].q = 1.0f;
            } else {
                body->vertex[3].color = sheet_rgba(255, 192, 255, 0);
                body->vertex[3].q = 1.0f;
            }
        }
        sheet->corner[0][0] = 0.0f;
        sheet->corner[0][1] = -1.0f;
        sheet->corner[0][2] = 0.0f;
        sheet->corner[0][3] = 1.0f;
        sheet->corner[1][0] = 0.0f;
        sheet->corner[1][1] = 1.0f;
        sheet->corner[1][2] = 0.0f;
        sheet->corner[1][3] = 1.0f;
        sheet->corner[2][0] = 300.0f;
        sheet->corner[2][1] = -30.0f;
        sheet->corner[2][2] = 0.0f;
        sheet->corner[2][3] = 1.0f;
        sheet->corner[3][0] = 300.0f;
        sheet->corner[3][1] = 30.0f;
        sheet->corner[3][2] = 0.0f;
        sheet->corner[3][3] = 1.0f;
        ee_copy16(&sheet->anchor, position);
        sheet->phase = rand() * (1.0f / 2147483648.0f) * -6.2831854820251465f;
        sheet->speed = rand() * (1.0f / 2147483648.0f) * 0.09424778074026108f;
        angle = sheet->phase;
        if (angle > 3.1415927410125732f) {
            sheet->phase = angle - 6.2831854820251465f;
        } else if (angle < -3.1415927410125732f) {
            sheet->phase = angle + 6.2831854820251465f;
        }
        sheet->length = 4.0f;
        thunder_pos(sheet);
        sheet->update = set_rambu_poli;
        sheet->draw = draw_sheet;
    }
}
