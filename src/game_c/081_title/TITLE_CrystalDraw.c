#include "ee_macros.h"
#include "081_title.h"

#define PI2 6.2831855f

void TITLE_CrystalDraw(void)
{
    TVec4 fade = {4.0f, 4.0f, 4.0f, 0.0f};
    float level;
    int i, select;

    if (TitleCrystalDisp == TITLE_CRYSTAL_OFF) {
        for (i = 0; i < 3; i++)
            CRYSTAL_ClearCrystal(i);
        return;
    }
    TitleCrystalTimer++;
    if (TitleCrystalTimer >= 32)
        TitleCrystalTimer %= 32;
    if (TitleCrystalTimer < 16)
        level = TitleCrystalTimer;
    else
        level = 32 - TitleCrystalTimer;
    select = TitleCrystalSelect;
    for (i = 0; i < 3; i++) {
        if (i == select) {
            TitleCrystalCol[i][0] = 255.0f - level * 0.0f / 16.0f;
            TitleCrystalCol[i][1] = 255.0f - level * 52.0f / 16.0f;
            TitleCrystalCol[i][2] = 255.0f - level * 32.0f / 16.0f;
        } else {
            ee_vsub_xyzw(TitleCrystalCol[i], TitleCrystalCol[i], fade);
            if (TitleCrystalCol[i][0] < 160.0f)
                TitleCrystalCol[i][0] = 160.0f;
            if (TitleCrystalCol[i][1] < 200.0f)
                TitleCrystalCol[i][1] = 200.0f;
            if (TitleCrystalCol[i][2] < 208.0f)
                TitleCrystalCol[i][2] = 208.0f;
        }
    }
    ee_vsub_xyzw(TitleCrystalRot, TitleCrystalRot, TitleCrystalDefRot);
    if (TitleCrystalRot[0] < 0.0f)
        TitleCrystalRot[0] += PI2;
    if (TitleCrystalRot[1] < 0.0f)
        TitleCrystalRot[1] += PI2;
    if (TitleCrystalRot[2] < 0.0f)
        TitleCrystalRot[2] += PI2;
    for (i = 0; i < 3; i++) {
        if (TitleCrystalOnOff[i]) {
            if (TitleCrystalDisp == 0)
                CRYSTAL_SetCrystal(i, i, TitleCrystalPos[i], TitleCrystalRot, TitleCrystalCol[i]);
#if DW2_REGION >= DW2_REGION_US
            else if (TitleCrystalDisp == 1)
                CRYSTAL_SetCrystal(i, i + 3, TitleCrystalPos[i], TitleCrystalRot, TitleCrystalCol[i]);
            else
                CRYSTAL_SetCrystal(i, i + 5, TitleCrystalPos[i], TitleCrystalRot, TitleCrystalCol[i]);
#else
            else
                CRYSTAL_SetCrystal(i, i + 3, TitleCrystalPos[i], TitleCrystalRot, TitleCrystalCol[i]);
#endif
        } else
            CRYSTAL_ClearCrystal(i);
    }
    CRYSTAL_Draw();
}
