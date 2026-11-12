#include "ee_macros.h"
#include "029_effect.h"

void set_rambu_poli(Sheet *sheet, int n)
{
    float angle;
    SheetPacket *packet;

    angle = sheet->phase + sheet->speed;
    sheet->phase = angle;
    if (angle > 3.1415927410125732f) {
        sheet->phase = angle - 6.2831854820251465f;
    } else if (angle < -3.1415927410125732f) {
        sheet->phase = angle + 6.2831854820251465f;
    }
    thunder_pos(sheet);
    if (sheet->state[6] >= 11) {
        packet = &sheet->packet[n];
        packet->body.vertex[0].color = sheet_rgba(255, 255, 255, 32 - (sheet->state[6] - 10) * 3);
        packet->body.vertex[0].q = 1.0f;
        packet->body.vertex[1].color = sheet_rgba(255, 255, 255, 32 - (sheet->state[6] - 10) * 3);
        packet->body.vertex[1].q = 1.0f;
    }
    if (sheet->state[6] > 20) {
        UnlinkList(sheet);
    } else {
        sheet->state[6]++;
    }
}
