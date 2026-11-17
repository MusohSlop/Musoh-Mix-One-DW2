#include "042_maindata.h"

int get_rand_army(int side, int army)
{
    int i, count, n, result, kind, pick;
    Army *a;

    count = 0;
    for (n = 0; n < maindata.alive[side]; n++) {
        a = &maindata.army[side][n];
        if (a->inactive) {
            continue;
        }
        {
            int group_offset = a->leader * (int)sizeof(GroupInfo);
            int side_offset = side * (int)sizeof(group_info[0]);
            const unsigned char *group_origin = (const unsigned char *)&group_info + group_offset;

            kind = ((const GroupInfo *)(group_origin + side_offset))->data->appear;
        }
        if (kind == 4 || kind == 2 || kind == 1) {
            continue;
        }
        if (army != n) {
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
            kind = ((GroupInfo *)((unsigned char *)&group_info
                               + a->leader * sizeof(GroupInfo)
                               + side * sizeof(group_info[0])))->data->appear;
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
