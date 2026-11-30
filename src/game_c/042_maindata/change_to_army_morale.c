#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
#include "042_maindata.h"

void change_to_army_morale(int side, int index, int morale)
{
    Army *army = &maindata.army[side][index];
    GroupInfo *group;
    int leader, kind, level, name;

    if (!army->inactive) {
        group = &group_info[side][army->leader];
        leader = army->leader;
        kind = group->data->appear;
        if (kind != 1 && kind != 2 && kind != 4) {
            level = army->morale / 100;
            army->morale = morale;
            if ((short)morale >= 900) {
                army->morale = 899;
            } else if ((short)morale <= 0) {
                army->morale = 1;
            }
            if (!side) {
                /* CPU ONLY MESSAGES (0x2575ec): the player's own army reports its morale too */
                if (MOD_PICK(CPU_MESSAGES, leader != maindata.leader, 1)) {
                    name = group->data->name;
                    level = army->morale / 100 - level;
                    if (level > 0)
                        set_situation_data(25, name, 0, group->x, group->z);
                    else if (level < 0)
                        set_situation_data(39, name, 0, group->x, group->z);
                }
            } else {
                name = group->data->name;
                level = army->morale / 100 - level;
                if (level > 0)
                    set_situation_data(48, name, 0, group->x, group->z);
                else if (level < 0)
                    set_situation_data(16, name, 0, group->x, group->z);
            }
        }
    }
}
