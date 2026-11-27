#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define DW2_RES_V 256
#else
#define DW2_RES_V 216
#endif
#if DW2_REGION >= DW2_REGION_EU
#define DW2_DISP_HB 328
#else
#define DW2_DISP_HB 266
#endif
#include "003_system.h"
void SetDisplaySizeH(int height)
{
    int i, dy, dby;
    Config *config;
    height = height / 2 * 2;
    config = gpDBuffPtr;
    dy = DW2_DISP_HB - height;
    dby = (DW2_RES_V - height) / 2;
    height = height * 2 - 1;
    for (i = 0; i < 2; i++) {
        config[i].dh = height;
        config[i].dy = dy;
        config[i].dby = dby;
    }
}
