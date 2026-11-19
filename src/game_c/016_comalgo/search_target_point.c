#include "ee_macros.h"
#include "016_comalgo.h"

enum {
    NO_TARGET_POINT = sizeof(map_target_data) / sizeof(map_target_data[0]),
    TARGET_WORLD_SCALE = 100
};

int search_target_point(float *position, unsigned char *cell, ComVec *out, unsigned short *exclude,
                        unsigned short *chosen, int mask)
{
    ComVec point;
    int step, result = 0, index, i, start;
    unsigned short count, n;

    if (rand() & 1) {
        step = -1;
        count = map_target_index[cell[0]][cell[1]].count;
        start = map_target_index[cell[0]][cell[1]].first + count - 1;
    } else {
        step = 1;
        count = map_target_index[cell[0]][cell[1]].count;
        start = map_target_index[cell[0]][cell[1]].first;
    }
    /* FAKEMATCH: the triple empty do-while raises i's loop-depth weight in global-alloc so i
       outranks failed and count (original i/failed/count = s2/s3/s4). */
    do do do i = 0; while (0); while (0); while (0);
    if (count) {
        index = start;
        do {
            n = index;
            if (map_target_data[n].x || map_target_data[n].y) {
                if (n != exclude[0] && n != exclude[1]) {
                    int failed = 1;
                    if (n != NO_TARGET_POINT) {
                        point.f[0] = map_target_data[n].x * TARGET_WORLD_SCALE;
                        point.f[2] = map_target_data[n].y * TARGET_WORLD_SCALE;
                        if (!(mask & CollisionDetectUnitLine(position, point.f, 0))) {
                            ee_copy16(out, &point);
                            failed = 0;
                        }
                    }
                    if (!failed) {
                        *chosen = n;
                        result = 1;
                        break;
                    }
                }
            }
        } while (i++, index += step, i < count);
    }
    return result;
}
