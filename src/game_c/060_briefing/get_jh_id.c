/* briefing.c: get_jh_id (step to the next selectable general) */
#define BRI_LAYOUT_ONLY
#include "060_briefing.h"
typedef unsigned char u8;

typedef struct GroupDef { u8 pad0[16]; u8 alive; } GroupDef;
typedef struct GroupInfo { u8 pad0[76]; GroupDef *def; } GroupInfo;
typedef struct General { u8 pad0[0x258]; int group; u8 pad25c[0x290 - 0x25c]; } General;
typedef struct MainData {
    General general[2][12];
    u8 pad3d80[0x3e38 - 0x3d80];
    u8 debug;                   /* 0x3e38 */
} MainData;
typedef struct BriefingBuf {
    u8 pad0[0x66a8 + BRI_TAIL + BRI_BASE];
    int leader[2];              /* 0x66a8 */
} BriefingBuf;

extern BriefingBuf *brbuf;
extern MainData maindata;
extern GroupInfo group_info[2][255];
extern int check_on_game(int side, int general);

void get_jh_id(int side, int dir)
{
    int n = 0;
    int group;

    if (dir != 0)
        goto next;
    brbuf->leader[side] = -1;
    do {
next:
        n++;
        if (dir >= 0) {
            if (++brbuf->leader[side] == 12)
                brbuf->leader[side] = 0;
        } else {
            if (brbuf->leader[side] == 0)
                brbuf->leader[side] = 12;
            brbuf->leader[side]--;
        }
        if (side != 1) {
            group = (&maindata.general[0][0] + brbuf->leader[side] + side * 12)->group;
            if ((&group_info[0][0] + group + side * 255)->def->alive == 0 && maindata.debug >= 251)
                continue;
        }
        if (check_on_game(side, brbuf->leader[side]) == 5)
            return;
    } while (n < 12);
    brbuf->leader[side] = -1;
}
