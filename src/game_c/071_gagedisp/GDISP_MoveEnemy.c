#include "071_gagedisp.h"

extern GdMainData maindata;
extern GdGroup *unit_group;
extern GdGroupInfo group_info[];
extern int GdEnNameID, GdEnModelID, GdEnTeamID, GdEnUnitID, GdEnGroupeID, GdEnDispFlag;
extern int GdEnMaxLenNow, GdEnLifeLenNow, GdEnLifeLenTimer, GdEnCorpsNameID, GdEnCorpsMorale;
extern void GDISP_ClearEnemy(void);

void GDISP_MoveEnemy(void)
{
    GdUnit *player = maindata.player;
    GdUnit *unit = 0;
    int show = 0;

    if (player->group < 145 && player->index < 9) {
        GdGroup *group = &unit_group[player->group];

        unit = &group->units[player->index];
        if (unit->active && unit->team == 1) {
            int dx = player->x - unit->x;
            int dy;

            if (dx < 0)
                dx = -dx;
            if (dx < 2) {
                dy = player->y - unit->y;
                if (dy < 0)
                    dy = -dy;
                if (dy < 2) {
                    show = unit->team;
                    if (maindata.side != group->side)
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
        short raw = unit->max;
        short max, life;

        GdEnNameID = unit->name;
        max = raw < 2 ? 1 : raw;
        GdEnModelID = unit->model;
        life = max < unit->life ? max : unit->life;
        GdEnMaxLenNow = max;
        GdEnTeamID = unit->team_id;
        if (life <= -1)
            life = 0;
        if (unit->unit_id != GdEnUnitID || unit->group_id != GdEnGroupeID) {
            short back;

            GdEnUnitID = unit->unit_id;
            back = unit->life_back;
            GdEnGroupeID = unit->group_id;
            if (raw < back)
                back = unit->max;
            GdEnLifeLenTimer = (back - life) * 2;
        } else if (GdEnLifeLenNow != life) {
            GdEnLifeLenTimer += ((raw < GdEnLifeLenNow ? raw : GdEnLifeLenNow) - life) * 2;
        }
        if (GdEnLifeLenTimer < 0)
            GdEnLifeLenTimer = 0;
        if (GdEnLifeLenTimer > 0)
            GdEnLifeLenTimer--;
        GdEnLifeLenNow = life;
        GdEnCorpsNameID = group_info[unit->team].entry[maindata.corps[unit->team][unit->corps].leader].info->name;
        GdEnDispFlag = 1;
        GdEnCorpsMorale = maindata.corps[unit->team][unit->corps].morale;
    }
}
