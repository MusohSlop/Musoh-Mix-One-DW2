#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
typedef unsigned char u8;
typedef unsigned short u16;

enum { GROUPS_PER_SIDE = 255, NO_TARGET = 255, CELL_SIZE = 5000, NO_DIRECTION = 8 };

typedef struct { u8 x, z; } FieldPoint;
typedef union {
    FieldPoint point;
    u16 packed;
} FieldCell;

typedef struct {
    u8 pad0[5];
    u8 destination, base;
    u8 pad7[11];
    u8 order, appearance, pad14, target;
    u8 pad16[10];
} GroupDef;

typedef struct {
    float position[2], previous[2], target[2], angle;
    u8 direction, next_direction;
    FieldCell from, fallback, destination, next;
    u8 unit_count, subcell;
    short timer, hp, current_hp, max_hp;
    u8 side, move, wait, killer, index, slot, field_flags, locked, target_index, inactive;
    u8 army, kills;
    short timer2, total_kills;
    int score;
    u8 pad44[6], route_failed, level;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL32(GroupDef) definition;
#else
    GroupDef *definition;
#endif
} Group;

extern Group group_info[2][GROUPS_PER_SIDE];
extern u8 field_wall_data[33][33];
extern int fptosi(float);
extern int get_shortest_root(FieldPoint *, FieldPoint *, FieldPoint *, u8 *, u8);

static __inline__ u8 wall_at(int x, int z)
{
    return field_wall_data[x * 2 + 1][z * 2 + 1];
}
#define WALL(point) wall_at((point).x, (point).z)
static __inline__ int wall_i(int x, int z)
{
    return field_wall_data[x * 2 + 1][z * 2 + 1];
}
#define WALLI(point) wall_i((point).x, (point).z)
#define WALLQ(point) field_wall_data[(point).x * 2 + 1][(point).z * 2 + 1]

static __inline__ void copy_point(FieldPoint *to, const FieldPoint *from)
{
    to->x = from->x;
    to->z = from->z;
}

static __inline__ int route_direction(int *delta)
{
    int direction;
    if (delta[0] == 0) {
        if (delta[1] == 0)
            direction = NO_DIRECTION;
        else if (delta[1] > 0)
            direction = 0;
        else
            direction = 4;
    } else if (delta[0] > 0) {
        direction = 2;
        if (delta[1] != 0)
            direction = delta[1] > 0 ? 1 : 3;
    } else {
        direction = 6;
        if (delta[1] != 0)
            direction = delta[1] > 0 ? 7 : 5;
    }
    return direction;
}

static __inline__ u8 flags_of(Group *g)
{
    return g->field_flags;
}

void get_next_field(Group *group)
{
    FieldPoint point;
    int delta[2];
    Group *target;
    int direction;
    int other;
    int never;
    int nb;

    nb = 0;
    if (group->move == 4) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        point.x = DW2_REL(group->definition)->base >> 4;
#else
        point.x = group->definition->base >> 4;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        point.z = DW2_REL(group->definition)->base & 15;
#else
        point.z = group->definition->base & 15;
#endif
        if ((WALL(point) & flags_of(group)) && group->fallback.packed)
            copy_point(&point, &group->fallback.point);
    } else if (group->locked) {
        other = group->side ^ 1;
        target = &group_info[other][group->target_index];
        if (target->fallback.packed) {
            copy_point(&point, &target->fallback.point);
        } else if (group->fallback.packed) {
            copy_point(&point, &group->fallback.point);
        } else {
            copy_point(&point, &target->from.point);
        }
    } else if (group->target_index != NO_TARGET) {
        other = group->side ^ 1;
        point.x = group_info[other][group->target_index].from.point.x;
        point.z = group_info[other][group->target_index].from.point.z;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    } else if (DW2_REL(group->definition)->order == 3) {
#else
    } else if (group->definition->order == 3) {
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        point.x = group_info[group->side][DW2_REL(group->definition)->target].from.point.x;
#else
        point.x = group_info[group->side][group->definition->target].from.point.x;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        point.z = group_info[group->side][DW2_REL(group->definition)->target].from.point.z;
#else
        point.z = group_info[group->side][group->definition->target].from.point.z;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        group->next_direction = group_info[group->side][DW2_REL(group->definition)->target].direction;
#else
        group->next_direction = group_info[group->side][group->definition->target].direction;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        if (group_info[group->side][DW2_REL(group->definition)->target].field_flags != group->field_flags &&
#else
        if (group_info[group->side][group->definition->target].field_flags != group->field_flags &&
#endif
            group->fallback.packed)
            copy_point(&point, &group->fallback.point);
    } else if (group->wait == 0) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        point.x = DW2_REL(group->definition)->destination >> 4;
#else
        point.x = group->definition->destination >> 4;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        point.z = DW2_REL(group->definition)->destination & 15;
#else
        point.z = group->definition->destination & 15;
#endif
        if ((WALL(point) & flags_of(group)) && group->fallback.packed)
            copy_point(&point, &group->fallback.point);
    } else {
        other = group->side ^ 1;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        target = &group_info[other][DW2_REL(group->definition)->target];
#else
        target = &group_info[other][group->definition->target];
#endif
        point.x = fptosi(target->position[0]) / CELL_SIZE;
        point.z = fptosi(target->position[1]) / CELL_SIZE;
    again2: /* FAKEMATCH: the original has a block boundary here at gcse time, so its flags load starts a block
               (antloc for 2.95 PRE), the else-if load below becomes redundant and reads the PRE register t3.
               The never goto gives this label a use, so cse1 starts a fresh block here and keeps the nb test;
               the nb test survives cse1, gcse and loop; cse2 folds it once the label is unused. */
        if (nb)
            return;
        if (target->field_flags & group->field_flags) {
            if (group->route_failed && target->fallback.packed)
                copy_point(&point, &group->fallback.point);
        } else {
            if (group->field_flags & 1) {
                if (target->fallback.packed) {
                    copy_point(&point, &target->fallback.point);
                    never = 0;
                    if (never)
                        goto again2;
                }
            } else if (group->fallback.packed) {
                copy_point(&point, &group->fallback.point);
            }
        }
    }

    if (WALLQ(group->destination.point) & group->field_flags) {
        if (group->destination.packed == group->from.packed && (WALLQ(group->destination.point) & 8)) {
            if (flags_of(group) == 1)
                group->field_flags = 2;
            else
                group->field_flags = 1;
        } else if (group->fallback.packed) {
            copy_point(&point, &group->fallback.point);
        }
    } else if (WALLQ(point) & group->field_flags) {
        if (group->destination.packed == group->from.packed && (WALLQ(group->destination.point) & 8)) {
            if (flags_of(group) == 1)
                group->field_flags = 2;
            else
                group->field_flags = 1;
        } else if (WALLQ(point) & 8) {
            copy_point(&group->fallback.point, &point);
        } else if (group->fallback.packed) {
            copy_point(&point, &group->fallback.point);
        }
    }

    {
        FieldPoint *from = &group->destination.point;
        FieldPoint *next = &group->next.point;
        if (!get_shortest_root(from, &point, next, &group->next_direction, group->field_flags))
            group->route_failed = 1;
        delta[1] = next->z - from->z;
        delta[0] = group->next.point.x - group->destination.point.x;
        direction = route_direction(delta);
        if (direction != NO_DIRECTION)
            group->direction = direction;
    }
}
