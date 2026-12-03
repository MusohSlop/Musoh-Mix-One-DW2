#include "026_unitalgo.h"

typedef struct {
    float x, z;
} BlockPosition;

typedef struct {
    signed char x, z;
} BlockCoord;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
extern struct {
    unsigned char prefix[0x3e30];
    int dw2_player_off;             /* the player's Unit (DW2_MAIN_UNIT) */
} maindata;
#else
extern struct {
    unsigned char prefix[0x3e30];
    Unit *player;
} maindata;
#endif

int can_put_block(Group *group, int mode, int group_flags)
{
    BlockCoord point, base, current;
    BlockPosition target;
    int found = 0, index, i;
    const Unit *player;
    float dx, dz;

    (void)group_flags;
    if (!mode) {
        current.x = fptosi(group->px) / 1000;
        current.z = fptosi(group->pz) / 1000;
        if (block_data[current.x][current.z] & 8) {
            base.x = current.x / 5 * 5;
            base.z = current.z / 5 * 5;
            index = current.x % 5 * 5 + current.z % 5;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            player = DW2_MAIN_UNIT(Unit, maindata.dw2_player_off);
#else
            player = maindata.player;
#endif
            for (i = 0; i < 25; i++) {
                index = (index + 1) % 25;
                point.x = base.x + index / 5;
                point.z = base.z + index % 5;
                if (block_data[point.x][point.z] & 8)
                    continue;
                target.x = point.x * 1000.0f + 500.0f;
                target.z = point.z * 1000.0f + 500.0f;
                dx = player->pos[0] - target.x;
                dz = player->pos[2] - target.z;
                if (dx * dx + dz * dz > 25000000.0f) {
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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            player = DW2_MAIN_UNIT(Unit, maindata.dw2_player_off);
#else
            player = maindata.player;
#endif
            for (i = 0; i < 25; i++) {
                index = (index + 1) % 25;
                point.x = base.x + index / 5;
                point.z = base.z + index % 5;
                if (block_data[point.x][point.z] & 8)
                    continue;
                target.x = point.x * 1000.0f + 500.0f;
                target.z = point.z * 1000.0f + 500.0f;
                dx = player->pos[0] - target.x;
                dz = player->pos[2] - target.z;
                if (dx * dx + dz * dz > 6250000.0) {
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
