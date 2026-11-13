#include "042_maindata.h"

void init_maindata_for_algo(void)
{
    int i, j, k;
    Army *army;

    maindata.total[0] = 10000;
    maindata.total[1] = 10000;
    maindata.time = 0;
    maindata.w3e6c = 0;
    maindata.w3e68 = 0;
    maindata.isolation_timer = 0;
    for (k = 19; k >= 0; k--) {
        maindata.rate[k] = 256;
    }
    maindata.w3dec = 0;
    maindata.w3df0 = 0;
    maindata.w3df4 = 0;
    maindata.w3df8 = 0;
    maindata.w3de0 = 0;
    maindata.w3dcc = 0;
    maindata.w3dd0 = 0;
    maindata.w3e0c = 0;
    maindata.w3dfc = 0;
    army = &maindata.army[0][0];
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 12; j++, army++) {
            army->leader = 255;
            army->inactive = 1;
            army->deadtime = 0;
        }
        maindata.alive[i] = 0;
    }
}
