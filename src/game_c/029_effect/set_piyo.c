#include "ee_macros.h"
#include "029_effect.h"

void set_piyo(Sheet *sheet)
{
    float angle = sheet->phase;

    sheet->position.v[0] = sheet->anchor.v[0] + ee_vu0_cos(angle) * 25.0f;
    sheet->position.v[1] = sheet->anchor.v[1] - 25.0f;
    sheet->position.v[2] = sheet->anchor.v[2] + ee_vu0_sin(angle) * 25.0f;
    sheet->position.v[3] = 1.0f;
    angle += 0.20943741500377655f;
    sheet->phase = angle;
    if (angle > 3.1415927410125732f) {
        sheet->phase = angle - 6.2831854820251465f;
    } else if (angle < -3.1415927410125732f) {
        sheet->phase = angle + 6.2831854820251465f;
    }
    if (sheet->state[3] > 10) {
        sheet->state[3] -= 10;
    } else {
        sheet->state[3] = 0;
    }
    if (sheet->state[6] > 12) {
        UnlinkList(sheet);
        return;
    }
    sheet->state[6]++;
}
