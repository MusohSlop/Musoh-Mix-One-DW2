#include "042_maindata.h"

/* The 28 saved player records end at the clear flags. */
typedef struct SavedStatus {
    unsigned char prefix[0x17b0];
    StageRecord record[28];
} SavedStatus;
#define SAVED_PLAYER_RECORDS (((SavedStatus *)&gstatus)->record)
#define OFFICER_STAT_OFFSET ((unsigned long)&((GameStatus *)0)->kill[0].w0)

#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define TICKS_PER_SEC 50   /* EU: 50 Hz play clock */
#else
#define TICKS_PER_SEC 60
#endif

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
    for (i = 0; i < maindata.b3e93; i++) {
        maindata.w3de4 += gstatus.score[i];
        maindata.w3e08 += *(const int *)((const unsigned char *)&gstatus + OFFICER_STAT_OFFSET
                                         + i * (int)sizeof(gstatus.kill[0]));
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
        sec = t / TICKS_PER_SEC;
        frac = (t % TICKS_PER_SEC) * 100 / TICKS_PER_SEC + centi;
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
    clock[0] = minute;
    clock[1] = second;
    clock[2] = centi;
    {
        int *q = &maindata.w3e34;
        int *p = &gstatus.w15f4;
        *q = *p;
        return ((unsigned char *)p)[-2];
    }
}
