#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "ee_macros.h"

typedef struct Leader {
    unsigned char pad[0x12];
    unsigned char state;
    unsigned char kind;
} Leader;

typedef struct Group {
    unsigned char pad[0x18];
    float angle;
    unsigned char heading, pad1;
    unsigned short pos[2];
    unsigned short pos2[3];
    short stamina;
    unsigned char pad2[7];
    unsigned char state, pad3, target;
    unsigned char pad4[2];
    unsigned char direction, pad5[21];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL32(Leader) leader;
#else
    Leader *leader;
#endif
} Group;

extern int check_base_pos(Group *group);
extern int get_move_target(Group *group, void *target, int mode);
extern int move_base(Group *group, void *position, int mode);
extern int check_near_group_detour(Group *group, int side, unsigned char *target, unsigned char *out, int mode, float radius);
extern int move_to_target(Group *group, int direction);

void common_algo_retreat(Group *g, int side)
{
    unsigned char out[2];
    float angle;
    float radius;

    g->stamina -= 4;
    if (check_base_pos(g)) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        if (DW2_REL(g->leader)->kind == 3) {
#else
        if (g->leader->kind == 3) {
#endif
            g->stamina = 0;
            g->state = 0;
        } else {
            angle = ee_div_s((float)g->heading * 45.0f * 3.1415927f, 180.0f);
            if (angle > 3.1415927f) {
                angle -= 6.2831855f;
            } else if (angle <= -3.1415927f) {
                angle += 6.2831855f;
            }
            g->angle = angle;
            radius = 9000000.0f;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            if (DW2_REL(g->leader)->state == 8) {
#else
            if (g->leader->state == 8) {
#endif
                radius = 2250000.0f;
            }
            if (check_near_group_detour(g, side, &g->target, out, 0, radius) && out[0] == 255) {
                g->state = 1;
                g->stamina = 0;
            }
        }
    } else {
        if (!get_move_target(g, (unsigned char *)g + 0x10, 0)) {
            move_base(g, g->pos, 0);
            g->stamina = 0;
            g->state = 0;
        } else {
            move_to_target(g, g->direction);
        }
    }
    if (g->stamina <= 0) {
        g->stamina = 0;
        g->state = 0;
    }
}
