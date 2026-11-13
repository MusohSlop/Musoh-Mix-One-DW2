typedef struct { unsigned char pad[18], kind; } BcData;
typedef struct {
    float x, z;                 /* 0x00 */
    float pad08[2];
    float target_x, target_z;   /* 0x10 */
    char pad18[6];
    unsigned char block[2];     /* 0x1e */
    char pad20[2];
    unsigned char target_block[2]; /* 0x22 */
    char pad24[3];
    unsigned char cell;         /* 0x27 */
    char pad28[14];
    unsigned char mask;         /* 0x36 */
    char pad37[21];
    BcData *data;               /* 0x4c */
} BcUnit;
extern unsigned char block_data[80][80];
void set_from_unit_block_check(BcUnit *g)
{
    int i, flag, mask, m;
    if (g->data->kind == 4) return;
    m = g->mask;
    mask = m;
    flag = 1;
    for (i = 0; i < 25; i++) {
        if (!(block_data[g->block[0] * 5 + i / 5][g->block[1] * 5 + i % 5] & mask)) {
            flag = 0;
            break;
        }
    }
    if (!flag) return;
    mask = (m & 1) ? 2 : 1;
    flag = 1;
    for (i = 0; i < 25; i++) {
        if (!(block_data[g->block[0] * 5 + i / 5][g->block[1] * 5 + i % 5] & mask)) {
            flag = 0;
            break;
        }
    }
    if (flag) return;
    if (block_data[g->target_block[0] * 5 + g->cell / 5][g->target_block[1] * 5 + g->cell % 5] & 1) g->mask = 1;
    else g->mask = 2;
    g->x = g->target_x;
    g->z = g->target_z;
}
