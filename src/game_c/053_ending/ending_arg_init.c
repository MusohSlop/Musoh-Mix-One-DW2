#include "053_ending.h"

enum {
    ENDING_CHARACTER_COUNT = 28,
    ENDING_KINGDOM_COUNT = 3,
    OFFICER_SLOTS = 5,
    OFFICER_MEMBER_COUNT = 19
};

/* Officer record of the game status (0x50 bytes). */
typedef struct EndingOfficer {
    int score;
    int member[OFFICER_MEMBER_COUNT];
} EndingOfficer;

/* Game status, only the part read by the ending. */
typedef struct EndingStatus {
    unsigned char gap0[0x15f0];
    unsigned char character;        /* 0x15f0 */
    unsigned char gap15f1[3];
    unsigned char flag[3];          /* 0x15f4 */
    unsigned char gap15f7;
    int kills[OFFICER_SLOTS];                   /* 0x15f8 */
    unsigned char gap160c[0x60];
    EndingOfficer officer[OFFICER_SLOTS];       /* 0x166c */
} EndingStatus;

extern EndingStatus gstatus;
extern signed char e_jinbutsu_kuni[ENDING_CHARACTER_COUNT];
extern unsigned e_kunshu_num[ENDING_KINGDOM_COUNT];

void ending_arg_init(void)
{
    unsigned char character;
    int i;

    character = gstatus.character % ENDING_CHARACTER_COUNT;
    ecp->character = character;
    ecp->kingdom = e_jinbutsu_kuni[character] % ENDING_KINGDOM_COUNT;
    ecp->leader = e_kunshu_num[ecp->kingdom] % ENDING_CHARACTER_COUNT;
    if (character == 15)
        ecp->leader = character;
    ecp->kills = 0;
    ecp->score = 0;
    for (i = 0; i < OFFICER_SLOTS; i++) {
        int score = gstatus.officer[i].score;

        ecp->officer_score[i] = score;
        ecp->kills += score;
        ecp->score += gstatus.kills[i];
    }
    for (i = 0; i < OFFICER_MEMBER_COUNT; i++)
        if (gstatus.officer[0].member[i] == 12)
            break;
    ecp->flag[0] = i < OFFICER_MEMBER_COUNT;
    if (ecp->kingdom == 0) {
        for (i = 0; i < OFFICER_MEMBER_COUNT; i++)
            if (gstatus.officer[1].member[i] == 51)
                break;
        ecp->flag[1] = i < OFFICER_MEMBER_COUNT;
    } else {
        ecp->flag[1] = 0;
    }
    if (ecp->kingdom == 0)
        ecp->flag[2] = gstatus.flag[0];
    else
        ecp->flag[2] = 0;
    if (ecp->kingdom == 1) {
        ecp->flag[3] = gstatus.flag[0] ? 2 : 0;
        if (ecp->character == 6)
            ecp->flag[3]++;
    } else {
        ecp->flag[3] = 0;
    }
    if (ecp->kingdom == 1)
        ecp->flag[4] = ecp->character == 15;
    else
        ecp->flag[4] = 0;
    if (ecp->kingdom == 2) {
        int base_flag = gstatus.flag[1] ? 3 : 0;
        int ending_character = ecp->character;
        ecp->flag[5] = base_flag;
        if (ending_character != 2) {
            if (ending_character == 14)
                ecp->flag[5] = base_flag + 1;
            else
                ecp->flag[5] = base_flag;
        } else {
            ecp->flag[5] = base_flag + 2;
        }
    } else {
        ecp->flag[5] = 0;
    }
    if (ecp->kingdom == 2)
        ecp->flag[6] = gstatus.flag[2] != 0;
    else
        ecp->flag[6] = 0;
}
