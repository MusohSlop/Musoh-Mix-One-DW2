#include "042_maindata.h"

static inline int leader_appearance(const Army *army, int side)
{
    int group_offset = army->leader * (int)sizeof(GroupInfo);
    int side_offset = side * (int)sizeof(group_info[0]);
    const unsigned char *group_origin = (const unsigned char *)&group_info + group_offset;
    const GroupInfo *leader = (const GroupInfo *)(group_origin + side_offset);

    return leader->data->appear;
}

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
        kind = leader_appearance(a, side);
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
            kind = leader_appearance(a, side);
            if (kind == 4 || kind == 2 || kind == 1) {
                continue;
            }
            if (army == i) {
                continue;
            }
            if (n == pick) {
                /* The original returns the eligible ordinal. */
                result = n;
                break;
            }
            n++;
        }
    }
    return result;
}
