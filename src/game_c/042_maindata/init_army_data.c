#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "042_maindata.h"
#include "region.h"

#if DW2_PAL
enum { ARMY_TIME_PENDING = 300000 }; /* 50 Hz: 100 min */
#else
enum { ARMY_TIME_PENDING = 360000 };
#endif

void init_army_data(int side, int index, int leader)
{
    Army *army = &maindata.army[side][index];
    int i;
    unsigned char appearance;

    if (maindata.swap == 0) {
        army->morale = scenario_data[maindata.scenario].morale[side][index];
    } else {
        army->morale = scenario_data[maindata.scenario].morale[side ^ 1][index];
    }
    if (side == 1) {
        if (maindata.level == 1) {
            army->morale = army->morale + army->bonus;
        } else if (maindata.level == 2) {
            unsigned short morale = army->morale;
            morale += 100;
            army->morale = morale + army->bonus;
        }
    }
    for (i = 0; i < (int)(sizeof(army->state) / sizeof(army->state[0])); i++) {
        army->state[i] = 0;
        army->soldier[i] = 0;
    }
    army->deadtime = ARMY_TIME_PENDING;
    {
        int leader_offset = leader * (int)sizeof(GroupInfo);
        int side_offset = side * (int)sizeof(group_info[0]);
        const GroupInfo *group = (const GroupInfo *)((const unsigned char *)&group_info
                                                     + (leader_offset + side_offset));
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        appearance = DW2_REL(group->data)->appear;
#else
        appearance = group->data->appear;
#endif
    }
    if ((appearance != 1 && appearance != 2 && appearance != 4)
        || (side == 0 && leader == maindata.leader)) {
        army->appeared = 0;
    } else {
        army->appeared = ARMY_TIME_PENDING;
    }
    army->leader = leader;
    army->kind = 2;
    army->inactive = 0;
    army->w26c = 0;
    army->w27c = 0;
    army->w280 = 0;
    army->w25c = 0;
    army->contact = 0;
    army->engaged = 0;
    army->w268 = 0;
    maindata.alive[side]++;
}
