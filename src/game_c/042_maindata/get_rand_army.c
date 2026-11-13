#include "042_maindata.h"

int get_rand_army(int side, int army)
{
    int i, count, n, result, kind, pick;
    Army *a;

    count = 0;
    for (i = 0; i < maindata.alive[side]; i++) {
        a = &maindata.army[side][i];
        if (a->inactive) {
            continue;
        }
        kind = group_info[side][a->leader].data->appear;
        if (kind == 4 || kind == 2 || kind == 1) {
            continue;
        }
        if (army != i) {
            count++;
        }
    }
    n = 0;
    result = army;
    if (count > 0) {
        pick = rand() % count;
        for (i = 0; i < 12; i++) {
            a = &maindata.army[side][i];
            if (a->inactive) {
                continue;
            }
            kind = group_info[side][a->leader].data->appear;
            if (kind == 4 || kind == 2 || kind == 1) {
                continue;
            }
            if (army == i) {
                continue;
            }
            if (n == pick) {
                result = n;
                break;
            }
            n++;
        }
    }
    return result;
}
