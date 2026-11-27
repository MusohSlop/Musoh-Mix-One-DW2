#include "066_gameflow.h"

void engi_time_calc(void)
{
    int frames = maindata.engi_frames;
    int secs, csec, sec, min;

    maindata.csec = GAMEFLOW_CSEC(frames);
    secs = frames / GAMEFLOW_FPS;
    maindata.sec = secs % 60;
    maindata.min = secs / 60;
    csec = maindata.csec + maindata.total_csec;
    sec = maindata.sec + (maindata.total_sec + csec / 100);
    maindata.total_csec = csec % 100;
    min = maindata.min + (maindata.total_min + sec / 60);
    maindata.total_sec = sec % 60;
    maindata.total_min = min;
    if (min >= 1000) {
        maindata.total_min = 999;
        maindata.total_sec = 59;
        maindata.total_csec = 99;
    }
}
