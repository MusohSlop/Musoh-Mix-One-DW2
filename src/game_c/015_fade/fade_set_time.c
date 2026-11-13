#include "015_fade.h"

int fade_set_time(void)
{
    int end;

    if (fade_data[0]) {
        fade_data[0]--;
        end = 0;
    } else {
        end = 1;
    }
    return end;
}
