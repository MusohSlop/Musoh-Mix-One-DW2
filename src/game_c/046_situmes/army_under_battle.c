#include "046_situmes.h"

void army_under_battle(SituGroupInfo *group, int target)
{
    SituGroupInfo *enemy;
    SituArmy *army;

    if (group->side == 0 && group->index == maindata.leader)
        return;
    if (group->side == 1 && target == maindata.leader)
        return;
    army = &maindata.army[group->side][group->army];
    enemy = &group_info[group->side ^ 1][target];
    if (maindata.army[enemy->side][enemy->army].inactive)
        return;
    if ((army->engaged >> enemy->army) & 1)
        return;
    army->engaged |= 1 << enemy->army;
}
