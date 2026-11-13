#include "046_situmes.h"
extern void scenario_meet_dead(void);
extern void scenario_open_door(void);
extern void scenario_koukin_allies(void);
extern void scenario_koukin_enemy(void);
extern void scenario_koroukan_allies(void);
extern void scenario_koroukan_enemy(void);
extern void scenario_kanto_allies(void);
extern void scenario_kanto_enemy(void);
extern void scenario_chouhan_allies(void);
extern void scenario_chouhan_enemy(void);
extern void scenario_sekiheki_go(void);
extern void scenario_sekiheki_gi(void);
extern void scenario_gappi_go(void);
extern void scenario_gappi_gi(void);
extern void scenario_iryou_go(void);
extern void scenario_iryou_shoku(void);
extern void scenario_gojougen_shoku(void);
extern void scenario_gojougen_gi(void);

void scenario_happen(void)
{
    situation_data.event = 0;
    scenario_meet_dead();
    scenario_open_door();
    switch (maindata.mode) {
    case 0:
        if (maindata.area == 0)
            scenario_koukin_allies();
        else
            scenario_koukin_enemy();
        break;
    case 1:
        if (maindata.area == 0)
            scenario_koroukan_allies();
        else
            scenario_koroukan_enemy();
        break;
    case 2:
        if (maindata.area == 0)
            scenario_kanto_allies();
        else
            scenario_kanto_enemy();
        break;
    case 3:
        if (maindata.area == 0)
            scenario_chouhan_allies();
        else
            scenario_chouhan_enemy();
        break;
    case 4:
        if (maindata.area == 0)
            scenario_sekiheki_go();
        else
            scenario_sekiheki_gi();
        break;
    case 5:
        if (maindata.area == 0)
            scenario_gappi_go();
        else
            scenario_gappi_gi();
        break;
    case 6:
        if (maindata.area == 0)
            scenario_iryou_go();
        else
            scenario_iryou_shoku();
        break;
    case 7:
        if (maindata.area == 0)
            scenario_gojougen_shoku();
        else
            scenario_gojougen_gi();
        break;
    }
}
