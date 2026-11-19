#include "071_gagedisp.h"

extern GdMainData maindata;
extern GdGroup *unit_group;
extern GdGroupEntry group_info[2][255];
extern int GdEnNameID, GdEnModelID, GdEnTeamID, GdEnUnitID, GdEnGroupeID, GdEnDispFlag;
extern int GdEnMaxLenNow, GdEnLifeLenNow, GdEnLifeLenTimer, GdEnCorpsNameID, GdEnCorpsMorale;
extern void GDISP_ClearEnemy(void);
extern int abs(int);

void GDISP_MoveEnemy(void)
{
    GdUnit *player = maindata.player;
    GdUnit *unit = 0;
    int show = 0;
    unsigned char team;

    if (player->group < 145 && player->index < 9) {
        GdGroup *group = &unit_group[player->group];

        unit = &group->units[player->index];
        if (unit->active && (team = unit->team) == 1) {
            if (abs(player->x - unit->x) < 2) {
                if (abs(player->y - unit->y) < 2) {
                    int side = group->side;
                    show = team;
                    if (maindata.side != side)
                        show = 0;
                }
            }
        }
    }
    if (!show) {
        GDISP_ClearEnemy();
        return;
    }
    {
        int max, life, team_id, bound;

        GdEnNameID = unit->name;
        max = unit->max < 2 ? 1 : unit->max;
        GdEnModelID = unit->model;
        life = max < unit->life ? max : unit->life;
        team_id = unit->team_id;
        if (life <= -1)
            life = 0;
        GdEnMaxLenNow = max;
        GdEnTeamID = team_id;
        if (unit->unit_id != GdEnUnitID || unit->group_id != GdEnGroupeID) {
            GdEnUnitID = unit->unit_id;
            GdEnGroupeID = unit->group_id;
            bound = unit->max < unit->life_back ? unit->max : unit->life_back;
            GdEnLifeLenTimer = (bound - life) * 2;
        } else {
            bound = GdEnLifeLenNow;
            if (bound != life) {
                if (unit->max < bound)
                    bound = unit->max;
                GdEnLifeLenTimer += (bound - life) * 2;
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
            GdEnCorpsNameID = leader->info->name;
        }
        {
            int morale = maindata.corps[unit->team][unit->corps].morale;
            GdEnDispFlag = 1;
            GdEnCorpsMorale = morale;
        }
    }
}
