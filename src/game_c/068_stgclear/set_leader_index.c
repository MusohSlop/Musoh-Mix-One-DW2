#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "region.h"
#if DW2_REGION == DW2_REGION_FR
#define CL0_GROW 0x120 /* France: the Clear0 work area before the replay matrices is 288 B larger */
#elif DW2_REGION == DW2_REGION_DE
#define CL0_GROW 0x900 /* Germany: 2304 B larger */
#else
#define CL0_GROW 0
#endif
/* Europe runs at 50 Hz: frame counts are x5/6 there. */
#if DW2_PAL
#define FR(n) ((n)*5/6)
#else
#define FR(n) (n)
#endif
#include "042_maindata.h"

typedef float ReplayVector[4] __attribute__((aligned(16)));
typedef float ReplayMatrix[4][4] __attribute__((aligned(16)));

struct Clear0 {
    char prefix[0x7ab0 + CL0_GROW];
    ReplayMatrix matrix[54];
    ReplayVector rotation[54], position[54];
    ReplayMatrix light_matrix[54];
    float scale[54];
    int state, x, y, time, has_player, counts[2];
    int replay_index[2][12], leader_handles[2][12], indices[2][12];
};
extern struct Clear0 *cl0buf;

static inline const GroupInfo *get_group(int side, int index)
{
    return (const GroupInfo *)((const unsigned char *)&group_info +
        (side * sizeof(group_info[0]) + index * sizeof(struct GroupInfo)));
}

void set_leader_index(int army, int time)
{
    int leader_count = 0, replay_slot = 0;
    int i;

    for (i = 0; i < cl0buf->counts[army]; i++) {
        const Army *entry = &maindata.army[army][cl0buf->replay_index[army][replay_slot]];
        cl0buf->indices[army][replay_slot] = -1;
        if (army != 1) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            if (!DW2_REL(get_group(army, entry->leader)->data)->side && maindata.leader >= 251)
#else
            if (!get_group(army, entry->leader)->data->side && maindata.leader >= 251)
#endif
                goto next;
            if (cl0buf->replay_index[army][replay_slot] >= 11)
                goto next;
        }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        if (entry->appeared / FR(1800) <= time && DW2_REL(get_group(army, entry->leader)->data)->appear != 4)
#else
        if (entry->appeared / FR(1800) <= time && get_group(army, entry->leader)->data->appear != 4)
#endif
            cl0buf->indices[army][replay_slot] = leader_count++;
    next:
        if (++replay_slot >= 12)
            break;
    }
    cl0buf->counts[army] = replay_slot;
}
