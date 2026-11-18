struct Point { unsigned char x, z; };

extern unsigned char field_wall_data[33][33];
int check_wall(struct Point *from, struct Point *to, unsigned char mask)
{
    unsigned char w[2];
    unsigned char c, ty;
    int x, z;
    int result = 0;
    if (to->x != from->x || to->z != from->z) {
        if (to->x >= 16 || to->z >= 16) {
            result = 1;
        } else {
            ty = to->z;
            c = field_wall_data[to->x * 2 + 1][to->z * 2 + 1];
            if ((c & mask) && !(c & 8)) {
                result = 1;
            } else {
                x = from->x * 2;
                w[0] = x + 1;
                if (from->x < to->x) w[0] = x + 2;
                else if (to->x < from->x) w[0] = x;
                z = from->z * 2;
                w[1] = z + 1;
                if (from->z < ty) w[1] = z + 2;
                else if (ty < from->z) w[1] = z;
                c = field_wall_data[w[0]][w[1]];
                if ((c & mask) && !(c & 8)) result = 1;
            }
        }
    }
    return result;
}
