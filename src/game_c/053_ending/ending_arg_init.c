#include "053_ending.h"

/* Officer record of the game status (0x50 bytes). */
typedef struct EndingOfficer {
    int score;
    int member[19];
} EndingOfficer;

/* Game status, only the part read by the ending. */
typedef struct EndingStatus {
    unsigned char gap0[0x15f0];
    unsigned char character;        /* 0x15f0 */
    unsigned char gap15f1[3];
    unsigned char flag[3];          /* 0x15f4 */
    unsigned char gap15f7;
    int kills[5];                   /* 0x15f8 */
    unsigned char gap160c[0x60];
    EndingOfficer officer[5];       /* 0x166c */
} EndingStatus;

extern EndingStatus gstatus;
extern signed char e_jinbutsu_kuni[];
extern unsigned e_kunshu_num[];

void ending_arg_init(void)
{
    unsigned char character;
    int i;

    character = gstatus.character % 28;
    ecp->character = character;
    ecp->kingdom = e_jinbutsu_kuni[character] % 3;
    ecp->leader = e_kunshu_num[ecp->kingdom] % 28;
    if (character == 15)
        ecp->leader = character;
    ecp->kills = 0;
    ecp->score = 0;
    for (i = 0; i < 5; i++) {
        int score = gstatus.officer[i].score;

        ecp->officer_score[i] = score;
        ecp->kills += score;
        ecp->score += gstatus.kills[i];
    }
    for (i = 0; i < 19; i++)
        if (gstatus.officer[0].member[i] == 12)
            break;
    ecp->flag[0] = i < 19;
    if (ecp->kingdom == 0) {
        for (i = 0; i < 19; i++)
            if (gstatus.officer[1].member[i] == 51)
                break;
        ecp->flag[1] = i < 19;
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
        ecp->flag[5] = gstatus.flag[1] ? 3 : 0;
        if (ecp->character != 2) {
            int successor = ecp->flag[5] + 1;
            if (ecp->character == 14)
                ecp->flag[5] = successor;
        } else {
            ecp->flag[5] += 2;
        }
    } else {
        ecp->flag[5] = 0;
    }
    if (ecp->kingdom == 2)
        ecp->flag[6] = gstatus.flag[2] != 0;
    else
        ecp->flag[6] = 0;
}
