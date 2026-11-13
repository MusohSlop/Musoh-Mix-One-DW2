typedef struct { char pad[7]; char status; char a; char b; char pad2[6]; } MapInfo;
extern MapInfo map_info[16][16];
extern unsigned char field_wall_data[33][33];
void change_map_info_status(void)
{
    int i, j, y;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            unsigned char *w = &field_wall_data[(i << 1) + 1][(j << 1) + 1];
            MapInfo *m = &map_info[i][j];
            if (!(*w & 4)) {
                if (!m->a) {
                    if (!m->b) m->status = 3;
                    else { m->status = 1; *w = (*w & 0xef) | 0x20; }
                } else {
                    if (!m->b) { m->status = 0; *w = (*w & 0xdf) | 0x10; }
                    else { m->status = 2; *w |= 0x30; }
                }
            }
        }
    }
}
