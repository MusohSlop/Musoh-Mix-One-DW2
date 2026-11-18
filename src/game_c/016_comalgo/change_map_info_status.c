typedef struct {
    unsigned char departures[2], arrivals[2], count[2], any, status;
    signed char groups[2];
    unsigned char units[2];
    unsigned int mask;
} MapInfo;
extern MapInfo map_info[16][16];
extern unsigned char field_wall_data[33][33];
void change_map_info_status(void)
{
    int i, j;
    MapInfo (*const rows)[16] = map_info;
    unsigned char *const grid = (unsigned char *)&field_wall_data;

    for (i = 0; i < 16;) {
        int next = i + 1;
        MapInfo *cells = rows[i];
        int row = (i << 1) + 1;
        unsigned char *row_span = grid + row * (sizeof(field_wall_data[0]) - 1);
        for (j = 0; j < 16; j++) {
            MapInfo *m = &cells[j];
            unsigned char *w = (row_span + (row + 1)) + (j << 1);
            if (!(*w & 4)) {
                if (!m->groups[0]) {
                    if (!m->groups[1]) m->status = 3;
                    else { m->status = 1; *w = (*w & 0xef) | 0x20; }
                } else {
                    if (!m->groups[1]) { m->status = 0; *w = (*w & 0xdf) | 0x10; }
                    else { m->status = 2; *w |= 0x30; }
                }
            }
        }
        i = next;
    }
}
