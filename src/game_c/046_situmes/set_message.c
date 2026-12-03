#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "046_situmes.h"


typedef struct SituText { char text[256]; } SituText;
typedef struct SituPair { int a, b; } SituPair;
typedef struct SituSave {
    SituText text;
    SituPoint pos;
    SituPair extra;
} __attribute__((aligned(8))) SituSave;

extern SituSave situ_save_data[SITU_SAVES];
extern unsigned char situ_mes_data[][6];
extern char *situation_message[];
extern char *point_name[];
extern char *chara_name[];
extern char *name_table[];
extern int sprintf(char *, const char *, ...);
extern void change_to_army_morale(int side, int army, int morale);
extern void scenario_kill_group_3_4(int side);
extern void scenario_apear_army(int side, int army, int appear);
extern void scenario_treason(int side, int army);
extern void scenario_power_up(int side, int army, int kind);
extern void SetMobjEventFlag(int);
extern void ResetMobjEventFlag(int);
extern void scenario_game_clear(void);
extern void scenario_game_over(void);
extern void set_situation_minimap(int, SituPoint *);
extern void start_event(int, SituGroupInfo *, int);
extern void KPutsStandard(void);
#if DW2_REGION >= DW2_REGION_US
extern void KWindowMojiSize(int, int);   /* glyph size, pitch */
#else
extern void KWindowMojiSize(int);
#endif
extern void KWindowSetCentering(int);
extern int KPutsR2L(char *, int);
extern void KPutsBCol(int, int);
extern void KPutsSeatCaution(int, int);

static __inline__ void situ_kill_area(int side, int area0, int area1)
{
    SituGroupInfo *group = group_info[side];
    int x0 = area0 >> 4, y0 = area0 & 15, x1 = area1 >> 4, y1 = area1 & 15;
    int i;

    for (i = 0; i < 255; i++, group++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        if (!group->hidden && DW2_REL(group->data)->state == 6 && group->map_x >= x0 && group->map_x <= x1
#else
        if (!group->hidden && group->data->state == 6 && group->map_x >= x0 && group->map_x <= x1
#endif
            && group->map_y >= y0 && group->map_y <= y1)
            scenario_kill_group_one(group);
    }
}

static __inline__ void situ_wake_army(int side, int army, int guard)
{
    SituGroupInfo *group = group_info[side];
    int i;

    for (i = 0; i < 255; i++, group++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        if (group->hidden && (unsigned int)(DW2_REL(group->data)->kind - 1) < 2 && group->army == army) {
#else
        if (group->hidden && (unsigned int)(group->data->kind - 1) < 2 && group->army == army) {
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            DW2_REL(group->data)->kind = 1;
#else
            group->data->kind = 1;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            DW2_REL(group->data)->guard = guard;
#else
            group->data->guard = guard;
#endif
        }
    }
}

static __inline__ void CopyPoint(SituPoint *dest, SituPoint *src) { *dest = *src; }
static __inline__ void CopyPair(SituPair *dest, SituPair *src) { *dest = *src; }

static __inline__ void SaveSituation(char *text, SituPoint *pos, SituPair *extra)
{
    int i;
    for (i = SITU_SAVES - 1; i > 0; i--)
        *(situ_save_data + i) = *(situ_save_data + i - 1);
    situ_save_data[0].text = *(SituText *)text;
    CopyPoint(&situ_save_data[0].pos, pos);
    CopyPair(&situ_save_data[0].extra, extra);
}

int set_message(int line)
{
    SituPoint pos;
    SituPair extra;
    SituGroupInfo *group;
    int id, timer, kind, color, type, i, j, ret;

    id = (unsigned short)situation_data.id[0];
    kind = situation_data.kind[0];
    timer = situation_data.timer[0];
    ret = line;
    extra.a = 0;
    extra.b = 0;
    if (id == 237) {
        change_to_army_morale(0, kind, timer);
    } else if (id == 238) {
        change_to_army_morale(1, kind, timer);
    } else if (id == 239) {
        change_army_morale(0, kind, timer);
    } else if (id == 240) {
        change_army_morale(1, kind, timer);
    } else if (id == 241) {
        change_total_morale(kind, timer);
    } else if (id == 242) {
        scenario_kill_group_3_4(kind);
    } else if (id == 243) {
        situ_kill_area(0, kind, timer);
    } else if (id == 244) {
        situ_kill_area(1, kind, timer);
    } else if (id == 245) {
        SituGroupInfo *group = group_info[kind];
        int i;


        for (i = 0; i < 255; i++, group++) {
            if (!group->hidden && group->army == timer)
                scenario_kill_group_one(group);
        }
    } else if (id == 246) {
        scenario_apear_army(kind, timer, 1);
    } else if (id == 247) {
        scenario_apear_army(kind, timer, 2);
    } else if (id == 249) {
        scenario_treason(kind, timer);
    } else if (id == 250) {
        SituGroupInfo *group = group_info[kind];
        int i;


        for (i = 0; i < 255; i++, group++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            if (!group->hidden && group->army == timer && DW2_REL(group->data)->cell)
#else
            if (!group->hidden && group->army == timer && group->data->cell)
#endif
                group->mode = 4;
        }
    } else if (id == 251) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        DW2_REL(group_info[kind][timer].data)->appear = 3;
#else
        group_info[kind][timer].data->appear = 3;
#endif
        group_info[kind][timer].alert = 0;
    } else if (id == 252) {
        situ_wake_army(0, kind, timer);
    } else if (id == 253) {
        situ_wake_army(1, kind, timer);
    } else if (id == 254) {
        scenario_power_up(kind, timer, 0);
    } else if (id == 255) {
        scenario_power_up(kind, timer, 1);
    } else if (id == 256) {
        scenario_power_up(kind, timer, 2);
    } else if (id == 257) {
        scenario_power_up(kind, timer, 3);
    } else if (id == 258) {
        scenario_power_up(kind, timer, 4);
    } else if (id == 259) {
        if (kind == 1)
            SetMobjEventFlag(timer & 0xff);
        else
            ResetMobjEventFlag(timer & 0xff);
    } else if (id == 260) {
        algo_buff.flag[kind] = timer;
    } else if (id == 261) {
        *(int *)&maindata.pad3e68[0x24] = kind;
    } else if (id == 262) {
        field_wall_data[kind][timer] &= 3;
    } else if (id == 263) {
        scenario_game_clear();
    } else if (id == 264) {
        scenario_game_over();
    } else if (id >= 265) {
        set_situation_minimap(1, &situation_data.point[0][0]);
        start_event(id - 265, &group_info[kind][timer], 16);
    } else {
        set_situation_minimap(1, &situation_data.point[0][0]);
        situation_data.show = 150;
        color = situ_mes_data[id][0];
        if (situ_mes_data[id][2] != 13)
            msSeOn(8, situ_mes_data[id][2], 127, 64, 60);
        switch (situ_mes_data[id][1]) {
        case 0:
            if (situ_mes_data[id][4] == 1) {
                if ((timer == 14 && (kind == 1 || kind == 2)) || (timer == 1 && kind == 2))
                    sprintf(SITU_NAME, name_table[0]);
                else if (timer == 2 && (kind == 1 || kind == 14))
                    sprintf(SITU_NAME, name_table[1]);
                else if (timer == 11 && kind == 3)
                    sprintf(SITU_NAME, name_table[2]);
                else if (timer == 3 && kind == 21)
                    sprintf(SITU_NAME, name_table[3]);
                else if (unit_data_table[kind][1] <= unit_data_table[timer][1])
                    sprintf(SITU_NAME, name_table[4], chara_name[timer]);
                else
                    sprintf(SITU_NAME, chara_name[timer]);
                sprintf(SITU_TEXT, situation_message[id], chara_name[kind], SITU_NAME);
            } else {
                sprintf(SITU_TEXT, situation_message[id], chara_name[kind], chara_name[timer]);
            }
            break;
        case 1:
            sprintf(SITU_TEXT, situation_message[id], point_name[timer]);
            break;
        case 2:
            sprintf(SITU_TEXT, situation_message[id], chara_name[kind], timer / 50 * 50);
            break;
        }
        if (situ_mes_data[id][5] == 1) {
            int i;

            pos.x = situation_data.point[0][0].x;
            pos.z = situation_data.point[0][0].z;
            SaveSituation(SITU_TEXT, &pos, &extra);
        }
        KPutsStandard();
        if (situ_mes_data[id][3])
#if DW2_REGION >= DW2_REGION_US
            KWindowMojiSize(situ_mes_data[id][3] * 16 / 28, situ_mes_data[id][3]);
#else
            KWindowMojiSize(situ_mes_data[id][3]);
#endif
        KWindowSetCentering(1);
        ret = KPutsR2L(SITU_TEXT, line);
        KPutsBCol(ret >> 8, color);
        if (color == 0 || color == 4)
            KPutsSeatCaution(0, 0);
        else
            KPutsSeatCaution(0, 30);
    }
    situation_data.last = (unsigned short)situation_data.id[0];
    for (i = 0; i < situation_data.count - 1; i++) {
        situation_data.id[i] = situation_data.id[i + 1];
        situation_data.kind[i] = situation_data.kind[i + 1];
        situation_data.timer[i] = situation_data.timer[i + 1];
        for (j = 0; j < 8; j++) {
            situation_data.point[i][j].x = situation_data.point[i + 1][j].x;
            situation_data.point[i][j].z = situation_data.point[i + 1][j].z;
        }
    }
    situation_data.count--;
    situation_data.id[situation_data.count] = 236;
    for (j = 0; j < 8; j++) {
        situation_data.point[situation_data.count][j].x = 0;
        situation_data.point[situation_data.count][j].z = 0;
    }
    return ret;
}
