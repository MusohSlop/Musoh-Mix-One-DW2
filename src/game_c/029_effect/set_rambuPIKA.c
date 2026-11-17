#include "ee_macros.h"
#include "029_effect.h"

void set_rambuPIKA(Sheet *sheet)
{
    sceVu0FVECTOR shrink = { 0.08f, 0.08f, 0.08f, 0.0f };
    float angle;
    union { short signed_value; u16 unsigned_value; } count;

    angle = sheet->rotation.v[2] + 0.01745329238474369f;
    sheet->rotation.v[2] = angle;
    if (angle > 3.1415927410125732f) {
        sheet->rotation.v[2] = angle - 6.2831854820251465f;
    } else if (angle < -3.1415927410125732f) {
        sheet->rotation.v[2] = angle + 6.2831854820251465f;
    }
    count.unsigned_value = sheet->state[6];
    if (count.unsigned_value < 12) {
        ee_vsub_xyzw(sheet->scale, sheet->scale, shrink);
    }
    if (count.unsigned_value >= 19) {
        if (sheet->state[3] > 16) {
            sheet->state[3] -= 16;
        } else {
            sheet->state[3] = 0;
        }
    }
    if (count.unsigned_value >= 35) {
        UnlinkList(sheet);
    } else {
        sheet->state[6] = count.signed_value + 1;
    }
}
