#include "ee_macros.h"
#include "081_title.h"

void TITLE_CrystalDecide(int disp)
{
    int i, frame, sum, select;
    float t, radius, angle;

    for (frame = 0; frame < 31; frame++) {
        sum = 0;
        for (i = 0; i < frame; i++)
            sum += i;
        t = sum;
        select = TitleCrystalSelect;
        if (disp == 0) {
            for (i = 0; i < 3; i++) {
                angle = i * 2.0943952f + 5.2359881f;
                if (i != select) {
                    TitleCrystalPos[i][0] = ee_vu0_sin(angle) * 120.0f;
                    TitleCrystalPos[i][1] = ee_vu0_cos(angle) * -120.0f;
                    TitleCrystalPos[i][2] = t * 25.0f;
                    TitleCrystalPos[i][3] = 1.0f;
                } else {
                    radius = ee_div_s((30 - frame) * 120.0f, 30.0f);
                    TitleCrystalPos[i][0] = radius * ee_vu0_sin(angle);
                    TitleCrystalPos[i][1] = -radius * ee_vu0_cos(angle);
                    TitleCrystalPos[i][2] = 0.0f;
                    TitleCrystalPos[i][3] = 1.0f;
                }
            }
        } else {
            for (i = 0; i < 2; i++) {
                angle = i * 3.1415927f + 1.5707964f;
                if (i != select) {
                    TitleCrystalPos[i][0] = ee_vu0_sin(angle) * -120.0f;
                    TitleCrystalPos[i][1] = ee_vu0_cos(angle) * -120.0f;
                    TitleCrystalPos[i][2] = t * 25.0f;
                    TitleCrystalPos[i][3] = 1.0f;
                } else {
                    radius = ee_div_s((30 - frame) * 120.0f, 30.0f);
                    TitleCrystalPos[i][0] = -radius * ee_vu0_sin(angle);
                    TitleCrystalPos[i][1] = -radius * ee_vu0_cos(angle);
                    TitleCrystalPos[i][2] = 0.0f;
                    TitleCrystalPos[i][3] = 1.0f;
                }
            }
        }
        TITLE_VSync();
    }
    for (i = 0; i < 3; i++) {
        if (i == TitleCrystalSelect)
            TitleCrystalOnOff[i] = 1;
        else
            TitleCrystalOnOff[i] = 0;
    }
}
