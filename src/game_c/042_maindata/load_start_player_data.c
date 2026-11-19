#include "042_maindata.h"

/* The 28 saved player records end at the clear flags. */
typedef struct SavedStatus {
    unsigned char prefix[0x17b0];
    StageRecord record[28];
} SavedStatus;
#define SAVED_PLAYER_RECORDS (((SavedStatus *)&gstatus)->record)
#define OFFICER_STAT_OFFSET ((unsigned long)&((GameStatus *)0)->kill[0].w0)

int load_start_player_data(int *clock)
{
    int i, t, sec, frac, total, minute, second, centi;

    maindata.b3e93 = gstatus.count;
    maindata.map = gstatus.map;
    maindata.w3ddc = SAVED_PLAYER_RECORDS[maindata.map].kills;
    maindata.w3dd4 = SAVED_PLAYER_RECORDS[maindata.map].level;
    maindata.w3de4 = 0;
    maindata.w3e08 = 0;
    maindata.w3dd8 = SAVED_PLAYER_RECORDS[maindata.map].b3;
    if (maindata.b3e93) {
        int sum = 0, kills = 0;
        for (i = 0; i < maindata.b3e93; i++) {
            sum += gstatus.score[i];
            kills += *(const int *)((const unsigned char *)&gstatus + OFFICER_STAT_OFFSET
                                    + i * (int)sizeof(gstatus.kill[0]));
        }
        maindata.w3e08 = kills;
        maindata.w3de4 = sum;
    }
    maindata.w3de8 = SAVED_PLAYER_RECORDS[maindata.map].score - maindata.w3de4;
    maindata.w3e00 = 0;
    maindata.w3e04 = SAVED_PLAYER_RECORDS[maindata.map].w8;
    {
        Block32 *dst = &maindata.extra;
        const Block32 *extra = &SAVED_PLAYER_RECORDS[maindata.map].extra;

        *dst = *extra;
    }
    second = 0;
    centi = 0;
    minute = 0;
    for (i = 0; i < maindata.b3e93; i++) {
        int elapsed_minutes, elapsed_seconds;

        t = gstatus.time[i];
        sec = t / 60;
        frac = (t % 60) * 100 / 60 + centi;
        elapsed_seconds = sec % 60;
        elapsed_minutes = (sec / 60) % 60;
        second += frac / 100;
        centi = frac % 100;
        total = elapsed_seconds + second;
        minute += total / 60;
        second = total % 60;
        minute += elapsed_minutes;
        if (minute >= 1000) {
            minute = 999;
            second = 59;
            centi = 99;
        }
    }
    clock[1] = second;
    clock[0] = minute;
    clock[2] = centi;
    maindata.w3e34 = gstatus.w15f4;
    return gstatus.player;
}
