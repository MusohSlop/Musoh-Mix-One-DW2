#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "071_gagedisp.h"
#include "field_slots.h"   /* EVERY UNIT DRAWN: a slot of up to 16 bits (DW2_SLOT: the byte on the PS2) */

extern GdMainData maindata;
extern GdGroup *unit_group;
extern GdGroupEntry group_info[2][255];
extern int GdEnNameID, GdEnModelID, GdEnTeamID, GdEnUnitID, GdEnGroupeID, GdEnDispFlag;
extern int GdEnMaxLenNow, GdEnLifeLenNow, GdEnLifeLenTimer, GdEnCorpsNameID, GdEnCorpsMorale;
extern void GDISP_ClearEnemy(void);
extern int abs(int);

void GDISP_MoveEnemy(void)
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    GdUnit *player = DW2_MAIN_UNIT(GdUnit, maindata.dw2_player_off);
#else
    GdUnit *player = maindata.player;
#endif
    GdUnit *unit = 0;
    int show = 0;

    if (player->group < 145 && player->index < 9) {
        GdGroup *group = &unit_group[DW2_SLOT(player->group)];

        unit = &group->units[player->index];
        if (unit->active && unit->team == 1) {
            if (abs(player->x - unit->x) < 2) {
                if (abs(player->y - unit->y) < 2) {
                    if (maindata.side == group->side)
                        show = 1;
                }
            }
        }
    }
    if (!show) {
        GDISP_ClearEnemy();
        return;
    }
    {
        int max, life, team_id, bound, tmp;

        GdEnNameID = unit->name;
        max = unit->max < 2 ? 1 : unit->max;
        GdEnModelID = unit->model;
        life = max < unit->life ? max : unit->life;
        team_id = unit->team_id;
        if (life <= -1)
            life = 0;
        GdEnMaxLenNow = max;
        GdEnTeamID = team_id;
        tmp = unit->unit_id;
        if (tmp != GdEnUnitID || DW2_SLOT(unit->group_id) != GdEnGroupeID) {
            GdEnUnitID = tmp;
            GdEnGroupeID = DW2_SLOT(unit->group_id);
            bound = unit->max < unit->life_back ? unit->max : unit->life_back;
            GdEnLifeLenTimer = (bound - life) * 2;
        } else {
            bound = GdEnLifeLenNow;
            if (bound != life) {
                if (unit->max < bound)
                    bound = unit->max;
                tmp = GdEnLifeLenTimer;
                tmp += (bound - life) * 2;
                GdEnLifeLenTimer = tmp;
            }
        }
        if (GdEnLifeLenTimer < 0)
            GdEnLifeLenTimer = 0;
        if (GdEnLifeLenTimer > 0)
            GdEnLifeLenTimer--;
        GdEnLifeLenNow = life;
        {
            int team = unit->team;
            int corps_offset = unit->corps * (int)sizeof(GdCorps);
            int corps_side_offset = team * (int)sizeof(maindata.corps[0]);
            const GdCorps *corps = (const GdCorps *)((const unsigned char *)&maindata
                + (corps_offset + corps_side_offset));
            int side_offset = team * (int)sizeof(group_info[0]);
            int leader_offset = corps->leader * (int)sizeof(GdGroupEntry);
            const GdGroupEntry *leader = (const GdGroupEntry *)((const unsigned char *)&group_info
                + (leader_offset + side_offset));
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            GdEnCorpsNameID = DW2_REL(leader->info)->name;
#else
            GdEnCorpsNameID = leader->info->name;
#endif
        }
        {
            int morale = maindata.corps[unit->team][unit->corps].morale;
            GdEnDispFlag = 1;
            GdEnCorpsMorale = morale;
        }
    }
}
