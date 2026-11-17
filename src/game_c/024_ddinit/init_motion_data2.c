#include "024_ddinit.h"

void init_motion_data2(Motion *motion, int player)
{
    char *frame = motion->data;
    char *base = frame + (int)(*(u32 *)frame + 4) / 4 * 16;
    int *entry = (int *)motion->moves;
    int i;

    for (i = 0; i < motion->count; i++, entry += 4) {
        int index = entry[1];
        int j;
        u32 *size;

        if (index >= 128)
            index -= 23;
        if (entry[0] & 0x100000) {
            frame = gCommonMotion.data;
            if (index >= 26)
                index = 0;
            size = (u32 *)frame + 1;
            frame += (*(u32 *)frame + 4) / 4 * 16;
        } else if (player && index >= 100 && index < 105) {
            size = (u32 *)((char *)gPlayerMotion + 4);
            frame = (char *)gPlayerMotion + 32;
            index -= 100;
        } else {
            frame = base;
            size = (u32 *)motion->data + 1;
        }
        for (j = 0; j < index; j++)
            frame += size[j] / 4 * 4;
        if (((int *)frame)[1] == 0)
            frame = base;
        entry[1] = (int)(frame + 4);
    }
}
