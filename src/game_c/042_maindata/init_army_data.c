#include "042_maindata.h"

void init_army_data(int side, int index, int leader)
{
    Army *army = &maindata.army[side][index];
    int i, kind;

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
    for (i = 0; i < 200; i++) {
        army->state[i] = 0;
        army->soldier[i] = 0;
    }
    army->deadtime = 360000;
    {
        int leader_offset = leader * (int)sizeof(GroupInfo);
        int side_offset = side * (int)sizeof(group_info[0]);
        kind = ((GroupInfo *)((unsigned char *)&group_info + (leader_offset + side_offset)))->data->appear;
    }
    if (kind == 1 || kind == 2 || kind == 4) {
        if (side == 0 && leader == maindata.leader) {
            army->appeared = 0;
        } else {
            army->appeared = 360000;
        }
    } else {
        army->appeared = 0;
    }
    army->leader = leader;
    army->kind = 2;
    army->engaged = 0;
    army->w268 = 0;
    army->inactive = 0;
    army->w26c = 0;
    army->w27c = 0;
    army->w280 = 0;
    army->w25c = 0;
    army->contact = 0;
    maindata.alive[side]++;
}
