#include "ee_macros.h"
#include "016_comalgo.h"

typedef unsigned char U8;
typedef unsigned short U16;

enum {
    NO_TARGET_POINT = sizeof(map_target_data) / sizeof(map_target_data[0]),
    TARGET_WORLD_SCALE = 100, FIELD_CELL_SIZE = 5000,
    DEFAULT_COLLISION_MASK = 22, FLAG_1_COLLISION_MASK = 38
};

extern U8 field_wall_data[33][33];
extern int fptosi(float);
extern int check_wall_and_breakable(U8 *from, U8 *to, int mode, U8 flags, U8 break_flags);
extern int search_target_point(float *position, U8 *cell, ComVec *out,
                               U16 *history, U16 *index, int collision);
extern int search_around_ud_target(float *position, ComVec *out, U8 flags,
                                   U16 *index, U16 history[2], int mode, int collision);

static __inline__ int close_to_previous(ComVec *position, U16 index)
{
    float delta[2];
    int result = 0;
    delta[0] = map_target_data[index].x * TARGET_WORLD_SCALE - position->f[0];
    delta[1] = map_target_data[index].y * TARGET_WORLD_SCALE - position->f[2];
    if (delta[0] * delta[0] + delta[1] * delta[1] < 2500.0f)
        result = 1;
    return result;
}

static __inline__ int valid_previous(ComVec *position, U16 index,
                                     ComVec *previous, int collision)
{
    ComVec temp;
    temp.f[0] = map_target_data[index].x * TARGET_WORLD_SCALE;
    temp.f[2] = map_target_data[index].y * TARGET_WORLD_SCALE;
    if (collision & CollisionDetectUnitLine(position->f, temp.f, 0))
        return 0;
    sdk_copy16(previous, &temp);
    return 1;
}

void get_target_unit(ComVec *position, ComVec *target, ComVec *out,
                     U8 flags, U16 *index, U16 *history, U8 mask, int mode)
{
    U8 from[2], dest[2], hybrid[2];
    ComVec previous;
    int collision = DEFAULT_COLLISION_MASK, found = 0, invalid, from_z;

    if (flags == 1)
        collision = FLAG_1_COLLISION_MASK;
    if (!(collision & CollisionDetectUnitLine(position->f, target->f, 0))) {
        sdk_copy16(out, target);
        found = 1;
    }
    if (!found) {
        U16 check_index = *index;
        invalid = 1;
        if (check_index != NO_TARGET_POINT && valid_previous(position, check_index, &previous, collision))
            invalid = 0;
        if (!invalid) {
            if (!close_to_previous(position, *index)) {
                sdk_copy16(out, &previous);
                found = 1;
            } else {
                history[1] = history[0];
                history[0] = *index;
                *index = NO_TARGET_POINT;
            }
        }
        if (!found) {
            from[0] = fptosi(position->f[0]) / FIELD_CELL_SIZE;
            from_z = fptosi(position->f[2]) / FIELD_CELL_SIZE;
            from[1] = from_z;
            dest[0] = fptosi(target->f[0]) / FIELD_CELL_SIZE;
            dest[1] = fptosi(target->f[2]) / FIELD_CELL_SIZE;
            {
                int difference = dest[1] - from[1];
                if (difference < 0)
                    difference = -difference;
                if (dest[0] != from[0] && difference != 0) {
                    hybrid[1] = from_z;
                    hybrid[0] = dest[0];
                    if (check_wall_and_breakable(from, hybrid, mode, flags, mask) ||
                        check_wall_and_breakable(hybrid, dest, mode, flags, mask)) {
                        hybrid[0] = from[0];
                        hybrid[1] = dest[1];
                        if (!check_wall_and_breakable(from, hybrid, mode, flags, mask) &&
                            !check_wall_and_breakable(hybrid, dest, mode, flags, mask)) {
                            dest[0] = hybrid[0];
                            dest[1] = hybrid[1];
                        }
                    } else {
                        dest[0] = hybrid[0];
                        dest[1] = hybrid[1];
                    }
                }
            }
            if (!(flags & mask)) {
                if (!(field_wall_data[from[0] * 2 + 1][from[1] * 2 + 1] & 8)) {
                    if (search_around_ud_target(position->f, out, flags, index, history, mode, collision))
                        return;
                    found = 0;
                    if (search_target_point(position->f, from, out, history, index, collision))
                        found = 1;
                    if (found)
                        return;
                    if (from[0] != dest[0] || from[1] != dest[1]) {
                        found = 0;
                        if (search_target_point(position->f, dest, out, history, index, collision))
                            found = 1;
                    }
                } else {
                    found = 0;
                    if (search_target_point(position->f, from, out, history, index, collision))
                        found = 1;
                }
            } else {
                if ((from[0] != dest[0] || from[1] != dest[1]) &&
                    search_target_point(position->f, dest, out, history, index, collision)) {
                    found = 1;
                } else {
                    found = 0;
                    if (search_target_point(position->f, from, out, history, index, collision))
                        found = 1;
                }
            }
            if (!found) {
                U16 previous_index;
                if (search_around_ud_target(position->f, out, flags, index, history, mode, collision))
                    return;
                sdk_copy16(out, target);
                previous_index = *index;
                if (previous_index != NO_TARGET_POINT) {
                    history[1] = NO_TARGET_POINT;
                    *index = NO_TARGET_POINT;
                } else {
                    *index = previous_index;
                    history[1] = previous_index;
                    history[0] = previous_index;
                }
            }
        }
    }
}
