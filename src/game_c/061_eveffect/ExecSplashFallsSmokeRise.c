#include "ee_macros.h"
#include "061_eveffect.h"
#include "region.h"
/* Hand-made copy of the SDK record slot-E/E439_riseorder.c, so the European build can take a region guard:
   SLES_500.57 (50 Hz) ends the rising smoke after DW2_FRAMES(60) = 50 frames. */
void ExecSplashFallsSmokeRise(SplashSheet *sheet)
{
    unsigned int life = sheet->life, alpha;
    if (life > DW2_FRAMES(60) || !(alpha = sheet->alpha)) {
        UnlinkList(sheet);
        return;
    }
    sdk_scale_xyz(&sheet->scale, &sheet->scale, 1.0399999618530273f);
    sheet->position.v[1] -= 10.0f;
    sheet->alpha = alpha - 1;
    sheet->life = life + 1;
}
