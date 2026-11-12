#include "ee_macros.h"
#include "081_title.h"

void TITLE_CrystalInOut(int disp, int in)
{
    int i, frame, sum;
    float t;

    TitleCrystalDisp = disp;
    if (disp == 0) {
        for (i = 0; i < 3; i++)
            TitleCrystalOnOff[i] = 1;
    } else {
        for (i = 0; i < 2; i++)
            TitleCrystalOnOff[i] = 1;
        TitleCrystalOnOff[2] = 0;
    }
    for (frame = 0; frame < 31; frame++) {
        sum = 0;
        if (in) {
            for (i = 0; i < 30 - frame; i++)
                sum += i;
        } else {
            for (i = 0; i < frame; i++)
                sum += i;
        }
        t = sum;
        if (disp == 0) {
            for (i = 0; i < 3; i++) {
                float angle = i * 2.0943952f + 5.2359881f + t * 0.0062831854f;
                TitleCrystalPos[i][0] = ee_vu0_sin(angle) * 120.0f;
                TitleCrystalPos[i][1] = ee_vu0_cos(angle) * -120.0f;
                TitleCrystalPos[i][2] = t * 25.0f;
                TitleCrystalPos[i][3] = 1.0f;
            }
        } else {
            for (i = 0; i < 2; i++) {
                float angle = i * 3.1415927f + 1.5707964f + t * 0.0062831854f;
                TitleCrystalPos[i][0] = ee_vu0_sin(angle) * -120.0f;
                TitleCrystalPos[i][1] = ee_vu0_cos(angle) * -120.0f;
                TitleCrystalPos[i][2] = t * 25.0f;
                TitleCrystalPos[i][3] = 1.0f;
            }
        }
        TITLE_VSync();
    }
    if (!in) {
        TitleCrystalDisp = 2;
        for (i = 0; i < 3; i++)
            TitleCrystalOnOff[i] = 0;
    }
}
