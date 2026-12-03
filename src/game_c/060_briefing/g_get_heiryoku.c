/* briefing.c: g_get_heiryoku (troop strength of a general's army) */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "region.h"
typedef unsigned char u8;

typedef struct GroupDef {
    u8 pad0[14];
    u8 soldiers;            /* 0x0e */
} GroupDef;
typedef struct GroupInfo {
    u8 pad0[38];
    u8 soldiers;            /* 0x26 */
    u8 pad27[58 - 39];
    u8 leader;              /* 0x3a */
    u8 pad3b[76 - 59];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL32(GroupDef) def;          /* 0x4c */
#else
    GroupDef *def;          /* 0x4c */
#endif
} GroupInfo;
typedef struct General {
    u8 pad0[0x258];
    int group;              /* 0x258 */
    u8 pad25c[0x290 - 0x25c];
} General;
typedef struct MainData {
    General general[2][12];
} MainData;

extern MainData maindata;
extern GroupInfo group_info[2][255];
extern int check_on_game(int side, int general);

int g_get_heiryoku(int side, int general, int mode)
{
    int group = (&maindata.general[0][0] + general + side * 12)->group;
    int total, leader, i;
    GroupInfo *info;

#if DW2_REGION >= DW2_REGION_US
    /* SLUS_200.79 counts the current soldiers only; mode is unused */
    total = (&group_info[0][0] + group + side * 255)->soldiers;
#else
    if (mode == 0)
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        total = DW2_REL((&group_info[0][0] + group + side * 255)->def)->soldiers;
#else
        total = (&group_info[0][0] + group + side * 255)->def->soldiers;
#endif
    else
        total = (&group_info[0][0] + group + side * 255)->soldiers;
#endif
    leader = 12;
    for (i = 0; i < 12; i++) {
        if (check_on_game(side, i) > 0 && (&maindata.general[0][0] + i + side * 12)->group == group) {
            leader = i;
            break;
        }
    }
    for (i = 0; i < 255; i++) {
        if (i == group)
            continue;
        info = &group_info[side][i];
#if DW2_REGION >= DW2_REGION_US
        if (info->leader == leader)
            total += info->soldiers;
#else
        if (mode == 0) {
            if (info->leader == leader)
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                total += DW2_REL(info->def)->soldiers;
#else
                total += info->def->soldiers;
#endif
        } else if (info->leader == leader) {
            total += info->soldiers;
        }
#endif
    }
    return total;
}
