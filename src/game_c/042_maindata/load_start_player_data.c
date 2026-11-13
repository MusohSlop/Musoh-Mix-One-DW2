#include "042_maindata.h"

int load_start_player_data(int *clock)
{
    int i, n, t, sec, frac, total, minute, second, centi;
    StageRecord *record;

    maindata.map = gstatus.map;
    maindata.b3e93 = gstatus.count;
    maindata.w3de4 = 0;
    maindata.w3e08 = 0;
    maindata.w3ddc = gstatus.record[maindata.map].kills;
    maindata.w3dd4 = gstatus.record[maindata.map].level;
    maindata.w3dd8 = gstatus.record[maindata.map].b3;
    if (maindata.b3e93) {
        int sum = 0, kills = 0;
        for (i = 0; i < maindata.b3e93; i++) {
            sum += gstatus.score[i];
            kills += gstatus.kill[i].w0;
        }
        maindata.w3de4 = sum;
        maindata.w3e08 = kills;
    }
    maindata.w3e00 = 0;
    record = &gstatus.record[maindata.map];
    maindata.w3de8 = record->score - maindata.w3de4;
    maindata.w3e04 = record->w8;
    maindata.extra = record->extra;
    minute = 0;
    second = 0;
    centi = 0;
    for (i = 0; i < maindata.b3e93; i++) {
        t = gstatus.time[i];
        sec = t / 60;
        frac = (t % 60) * 100 / 60 + centi;
        total = sec % 60 + second + frac / 100;
        minute += total / 60;
        second = total % 60;
        minute += sec / 60 % 60;
        centi = frac % 100;
        if (minute >= 1000) {
            minute = 999;
            second = 59;
            centi = 99;
        }
    }
    clock[2] = centi;
    clock[0] = minute;
    clock[1] = second;
    maindata.w3e34 = gstatus.w15f4;
    return gstatus.player;
}
