/* briefing.c: check_on_game */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
typedef unsigned char u8;

typedef struct GroupDef {
    u8 pad0[16];
    u8 alive;               /* 0x10 */
    u8 pad11[2];
    u8 state;               /* 0x13 */
} GroupDef;
typedef struct GroupInfo {
    u8 pad0[76];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL32(GroupDef) def;          /* 0x4c */
#else
    GroupDef *def;          /* 0x4c */
#endif
} GroupInfo;
typedef struct General {
    u8 pad0[0x258];
    int group;              /* 0x258 */
    int pad25c;
    int appear;             /* 0x260 */
    int retreat;            /* 0x264 */
    u8 pad268[0x290 - 0x268];
} General;
typedef struct MainData {
    General general[2][12];
    u8 pad3d80[0x3e64 - 0x3d80];
    int time;               /* 0x3e64 */
} MainData;

extern MainData maindata;
extern GroupInfo group_info[2][255];

int check_on_game(int side, int general)
{
    int result = 5;
    int first = 11;
    int i;
    General *g;

    if (side == 0) {
        for (i = 0; i < 11; i++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            if (DW2_REL((group_info[0] + (maindata.general[0] + i)->group)->def)->alive == 0) {
#else
            if ((group_info[0] + (maindata.general[0] + i)->group)->def->alive == 0) {
#endif
                first = i;
                break;
            }
        }
    }
    if (side == 0 && first < 11 && general == 11) {
        result = 0;
    } else {
        g = &maindata.general[side][general];
        if (g->group == 255) {
            result = 0;
        } else if (maindata.time >= g->retreat) {
            result = 2;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        } else if (DW2_REL((&group_info[0][0] + g->group + side * 255)->def)->state == 4) {
#else
        } else if ((&group_info[0][0] + g->group + side * 255)->def->state == 4) {
#endif
            result = 3;
        } else if (maindata.time < g->appear) {
            result = side == 0 ? 4 : 1;
        } else if (side == 0 && general == 11) {
            if (first == 11)
                result = 6;
        }
    }
    return result;
}
