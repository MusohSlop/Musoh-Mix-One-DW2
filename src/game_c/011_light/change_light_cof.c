#include "ee_macros.h"
#include "011_light.h"

void change_light_cof(int flag, float *cof)
{
    sceVu0FVECTOR scale = { 1.2f, 1.2f, 1.2f, 1.0f };

    if (flag & 8) {
        ee_copy16(Light_cof[3], cof);
    }
    if (flag & 2) {
        ee_copy16(Light_cof[1], cof);
    }
    if (flag & 4) {
        ee_copy16(Light_cof[2], cof);
    }
    if (flag == 1) {
        ee_copy16_split(Light_cof[0], cof);
    } else if (flag & 1) {
        sceVu0MulVector(Light_cof[0], scale, cof);
    }
    set_cof2light(flag);
}
