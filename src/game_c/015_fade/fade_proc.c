#include "015_fade.h"
extern void fade_set_alpha(void *pk, int id);

int fade_proc(void *pk, int id)
{
    int end;

    if (fade_data[0]) {
        fade_data[0]--;
        end = 0;
    } else {
        end = 1;
    }
    fade_set_alpha(pk, id);
    return end;
}
