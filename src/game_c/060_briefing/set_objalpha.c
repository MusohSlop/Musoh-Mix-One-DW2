/* briefing.c: set_objalpha */
#define BRI_LAYOUT_ONLY
#include "060_briefing.h"
typedef struct BriefingBuf {
    unsigned char pad0[0x6468 + BRI_MID + BRI_BASE];
    float gen_alpha[24];        /* 0x6468: per-general marker alpha */
    float obj_alpha[30];        /* 0x64c8 */
    unsigned char pad6540[0x6674 - 0x6540];
    int select[2];              /* 0x6674 */
    unsigned char pad667c[0x6720 - 0x667c - BRI_MID + BRI_TAIL];
    int state[24];              /* 0x6720 */
    unsigned char pad6780[0x69b8 - 0x6780];
    int group[24];              /* 0x69b8: group_info index per general */
} BriefingBuf;

typedef struct GroupInfo {
    unsigned char pad0[52];
    unsigned char dead;         /* 0x34 */
    unsigned char pad35[80 - 53];
} GroupInfo;

extern BriefingBuf *brbuf;
extern GroupInfo group_info[2][255];

void set_objalpha(int mode)
{
    int i, j;

    switch (mode) {
    case 0:
        for (j = 29; j >= 0; j--)
            brbuf->obj_alpha[29 - j] = 128.0f;
    case 1:
        for (j = 23; j >= 0; j--)
            brbuf->gen_alpha[j] = 128.0f;
        break;
    case 2:
        for (j = 29; j >= 0; j--)
            brbuf->obj_alpha[29 - j] = 24.0f;
        for (i = 0; i < 2; i++) {
            brbuf->select[i] = -1;
            for (j = 0; j < 12; j++) {
                if (brbuf->state[i * 12 + j] > 0) {
                    if (!(&group_info[0][0] + brbuf->group[i * 12 + j] + i * 255)->dead) {
                        brbuf->select[i] = i * 12 + j;
                        brbuf->gen_alpha[i * 12 + j] = 128.0f;
                    } else {
                        brbuf->gen_alpha[i * 12 + j] = 24.0f;
                    }
                }
            }
        }
        break;
    }
}
