#include "026_unitalgo.h"

typedef struct {
    float x, z;
} BlockPosition;

typedef struct {
    signed char x, z;
} BlockCoord;

extern struct {
    unsigned char prefix[0x3e30];
    Unit *player;
} maindata;

static __inline__ float block_distance_squared(const Unit *player, const BlockPosition *center)
{
    float dx = player->pos[0] - center->x;
    float dz = player->pos[2] - center->z;

    return dx * dx + dz * dz;
}

int can_put_block(Group *group, int mode, int group_flags)
{
    BlockCoord point, base, current;
    BlockPosition target;
    int found = 0, index, i;
    const Unit *player;

    (void)group_flags;
    if (!mode) {
        current.x = fptosi(group->px) / 1000;
        current.z = fptosi(group->pz) / 1000;
        if (block_data[current.x][current.z] & 8) {
            base.x = current.x / 5 * 5;
            base.z = current.z / 5 * 5;
            index = current.x % 5 * 5 + current.z % 5;
            player = maindata.player;
            for (i = 0; i < 25; i++) {
                index = (index + 1) % 25;
                point.x = base.x + index / 5;
                point.z = base.z + index % 5;
                if (block_data[point.x][point.z] & 8)
                    continue;
                target.x = point.x * 1000.0f + 500.0f;
                target.z = point.z * 1000.0f + 500.0f;
                if (block_distance_squared(player, &target) > 25000000.0f) {
                    group->px = target.x;
                    group->pz = target.z;
                    found = 1;
                    break;
                }
            }
        } else {
            group->px = current.x * 1000.0f + 500.0f;
            group->pz = current.z * 1000.0f + 500.0f;
            found = 1;
        }
        if (!found) {
            base.x = current.x / 5 * 5;
            base.z = current.z / 5 * 5;
            index = current.x % 5 * 5 + current.z % 5;
            player = maindata.player;
            for (i = 0; i < 25; i++) {
                index = (index + 1) % 25;
                point.x = base.x + index / 5;
                point.z = base.z + index % 5;
                if (block_data[point.x][point.z] & 8)
                    continue;
                target.x = point.x * 1000.0f + 500.0f;
                target.z = point.z * 1000.0f + 500.0f;
                if (block_distance_squared(player, &target) > 6250000.0) {
                    group->px = target.x;
                    group->pz = target.z;
                    break;
                }
            }
        }
    } else {
        found = 1;
    }
    return found;
}
