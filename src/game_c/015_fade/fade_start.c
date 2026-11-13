#include "015_fade.h"

void fade_start(int time, int mode, int dir)
{
    fade_data[0] = time;
    fade_data[1] = time;
    fade_data[3] = mode;
    fade_data[2] = dir;
}
