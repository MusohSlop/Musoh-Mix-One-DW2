#include "003_system.h"
void SetDisplaySizeH(int height)
{
    int i, dy, dby;
    Config *config;
    height = height / 2 * 2;
    config = gpDBuffPtr;
    dy = 266 - height;
    dby = (216 - height) / 2;
    height = height * 2 - 1;
    for (i = 0; i < 2; i++) {
        config[i].dh = height;
        config[i].dy = dy;
        config[i].dby = dby;
    }
}
