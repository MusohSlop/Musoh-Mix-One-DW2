typedef struct FieldPoint {
    unsigned char x, z;
} FieldPoint;

typedef struct GroupGoal {
    float x, z, old_x, old_z, target_x, target_z;
    unsigned char gap[10];
    FieldPoint goal;
    unsigned char gap2[3];
    unsigned char goal_index;
} GroupGoal;

extern unsigned char field_wall_data[33][33];
extern unsigned char block_data[80][80];

void get_opposite_player_base_point(GroupGoal *group, const FieldPoint *point)
{
    FieldPoint start, base, pos;
    int delta[2], orientation = 0, found;

    base.x = point->x * 5;
    base.z = point->z * 5;
    if (!(field_wall_data[point->x * 2][point->z * 2 + 1] & 1)) {
        start.x = 4;
        delta[0] = -1;
        start.z = 2;
        delta[1] = 1;
    } else if (!(field_wall_data[point->x * 2 + 1][point->z * 2] & 1)) {
        start.x = 2;
        delta[0] = 1;
        start.z = 4;
        delta[1] = -1;
        orientation = 1;
    } else if (!(field_wall_data[point->x * 2 + 2][point->z * 2 + 1] & 1)) {
        start.x = 0;
        delta[0] = 1;
        start.z = 2;
        delta[1] = 1;
    } else {
        start.x = 2;
        delta[0] = 1;
        start.z = 0;
        delta[1] = 1;
        orientation = 1;
    }

    found = 0;
    if (orientation) {
        int i, j;
        pos.z = start.z;
        for (i = 0; i < 5; i++) {
            pos.x = start.x;
            for (j = 0; j < 5; j++) {
                if (!(block_data[base.x + pos.x][base.z + pos.z] & 1)) {
                    found = 1;
                    break;
                }
                pos.x = (pos.x + delta[0]) % 5;
            }
            if (found)
                break;
            pos.z += delta[1];
        }
    } else {
        int i, j;
        pos.x = start.x;
        for (i = 0; i < 5; i++) {
            pos.z = start.z;
            for (j = 0; j < 5; j++) {
                if (!(block_data[base.x + pos.x][base.z + pos.z] & 1)) {
                    found = 1;
                    break;
                }
                pos.z = (pos.z + delta[1]) % 5;
            }
            if (found)
                break;
            pos.x += delta[0];
        }
    }
    if (found) {
        group->goal_index = pos.x * 5 + pos.z;
        group->goal.x = point->x;
        group->goal.z = point->z;
        group->target_x = (base.x + pos.x) * 1000.0f + 500.0f;
        group->target_z = (base.z + pos.z) * 1000.0f + 500.0f;
    }
}
