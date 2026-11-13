#include "ee_macros.h"
#include "016_comalgo.h"

int search_target_point(float *position, unsigned char *cell, ComVec *out, unsigned short *exclude,
                        unsigned short *chosen, int mask)
{
    ComVec point;
    int step, result = 0, count, index, i, start;
    unsigned short n;

    if (rand() & 1) {
        step = -1;
        count = map_target_index[cell[0]][cell[1]].count;
        start = map_target_index[cell[0]][cell[1]].first + count - 1;
    } else {
        step = 1;
        count = map_target_index[cell[0]][cell[1]].count;
        start = map_target_index[cell[0]][cell[1]].first;
    }
    i = 0;
    if (count) {
        index = start;
        do {
        n = index;
        if (map_target_data[n].x || map_target_data[n].y) {
            if (n != exclude[0] && n != exclude[1]) {
                int failed = 1;
                if (n != 640) {
                    point.f[0] = map_target_data[n].x * 100;
                    point.f[2] = map_target_data[n].y * 100;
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
