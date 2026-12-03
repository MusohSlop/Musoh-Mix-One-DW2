#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "042_maindata.h"

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the address in an integer as wide as a pointer (unsigned int on the 32-bit PC, as before) */
static inline int leader_appearance(const Army *army, int side)
{
    int group_offset = army->leader * (int)sizeof(GroupInfo);
    int side_offset = side * (int)sizeof(group_info[0]);
    __UINTPTR_TYPE__ group_address = (__UINTPTR_TYPE__)&group_info + group_offset;
    const GroupInfo *leader = (const GroupInfo *)(side_offset + group_address);

    return DW2_REL(leader->data)->appear;
}
#else
static inline int leader_appearance(const Army *army, int side)
{
    int group_offset = army->leader * (int)sizeof(GroupInfo);
    int side_offset = side * (int)sizeof(group_info[0]);
    unsigned int group_address = (unsigned int)&group_info + group_offset;
    const GroupInfo *leader = (const GroupInfo *)(side_offset + group_address);

    return leader->data->appear;
}
#endif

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
