/* US-only (SLUS_200.79 0x267bf0): the Japanese build has no scenario_load_stage_status. Restores a
   loaded stage's fires, wind, ship and objects from the scenario flags in algo_buff. */
#include "046_situmes.h"

#if DW2_REGION >= DW2_REGION_US
extern void g_InitStgEfctWind(void);
extern void g_InitStgEfctFire(void);
extern void start_fire_gobject(int id);
extern void g_EventShowShip(int type, int show, int create);
extern void g_EventShowObject(int a, int b, int c);

void scenario_load_stage_status(void)
{
    int i;

    switch (maindata.mode) {
    case 0:
        if (!maindata.area && algo_buff.flag[8] && !algo_buff.flag[9])
            g_InitStgEfctWind();
        break;
    case 2:
        if ((!maindata.area && algo_buff.flag[8]) || (maindata.area && algo_buff.flag[11])) {
            start_fire_gobject(14);
            start_fire_gobject(15);
            g_InitStgEfctFire();
        }
        if (!maindata.area && algo_buff.flag[16]) {
            for (i = 7; i < 14; i++)
                g_EventShowObject(i, 1, 0);
        } else {
            for (i = 7; i < 14; i++)
                g_EventShowObject(i, 0, 0);
        }
        break;
    case 4:
        if (!maindata.area ? algo_buff.flag[10] : algo_buff.flag[6]) {
            start_fire_gobject(9);
            start_fire_gobject(11);
            g_InitStgEfctFire();
        }
        break;
    case 5:
        if (algo_buff.flag[8])
            g_EventShowShip(5, 1, 0);
        break;
    case 6:
        if (!maindata.area ? algo_buff.flag[11] : algo_buff.flag[5]) {
            start_fire_gobject(2);
            start_fire_gobject(5);
            g_InitStgEfctFire();
        }
        break;
    case 7:
        break;
    }
}
#endif
