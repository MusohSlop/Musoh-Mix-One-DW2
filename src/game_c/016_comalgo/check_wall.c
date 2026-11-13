extern unsigned char field_wall_data[33][33];
int check_wall(unsigned char *from, unsigned char *to, unsigned char mask)
{
    unsigned char w[2];
    unsigned char c, ty;
    int x;
    int result = 0;
    if (to[0] != from[0] || to[1] != from[1]) {
        if (to[0] >= 16 || to[1] >= 16) {
            result = 1;
        } else {
            ty = to[1];
            c = field_wall_data[to[0] * 2 + 1][to[1] * 2 + 1];
            if ((c & mask) && !(c & 8)) {
                result = 1;
            } else {
                x = from[0] * 2;
                w[0] = x + 1;
                if (from[0] < to[0]) w[0] = x + 2;
                else if (to[0] < from[0]) w[0] = x;
                x = from[1] * 2;
                w[1] = x + 1;
                if (from[1] < ty) w[1] = x + 2;
                else if (ty < from[1]) w[1] = x;
                c = field_wall_data[w[0]][w[1]];
                if ((c & mask) && !(c & 8)) result = 1;
            }
        }
    }
    return result;
}
