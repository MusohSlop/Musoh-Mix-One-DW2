#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
typedef struct { unsigned char pad[18], kind; } BcData;
typedef struct { unsigned char x, z; } BcCell;
typedef struct { float x, z; } BcPosition;

enum { CELL_BLOCKS = 5, BLOCKS_PER_CELL = CELL_BLOCKS * CELL_BLOCKS };
typedef struct {
    BcPosition position;        /* 0x00 */
    float pad08[2];
    BcPosition target;          /* 0x10 */
    char pad18[6];
    BcCell from;                /* 0x1e */
    char pad20[2];
    BcCell destination;         /* 0x22 */
    char pad24[3];
    unsigned char destination_block; /* 0x27 */
    char pad28[14];
    unsigned char block_mask;   /* 0x36 */
    char pad37[21];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL32(BcData) data;               /* 0x4c */
#else
    BcData *data;               /* 0x4c */
#endif
} BcUnit;
extern unsigned char block_data[80][80];

void set_from_unit_block_check(BcUnit *g)
{
    int i, flag, mask, m;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (DW2_REL(g->data)->kind == 4) return;
#else
    if (g->data->kind == 4) return;
#endif
    m = g->block_mask;
    flag = 1;
    for (i = 0; i < BLOCKS_PER_CELL; i++) {
        if (!(block_data[g->from.x * CELL_BLOCKS + i / CELL_BLOCKS][g->from.z * CELL_BLOCKS + i % CELL_BLOCKS] & g->block_mask)) {
            flag = 0;
            break;
        }
    }
    if (!flag) return;
    mask = (m & 1) ? 2 : 1;
    flag = 1;
    for (i = 0; i < BLOCKS_PER_CELL; i++) {
        if (!(block_data[g->from.x * CELL_BLOCKS + i / CELL_BLOCKS][g->from.z * CELL_BLOCKS + i % CELL_BLOCKS] & mask)) {
            flag = 0;
            break;
        }
    }
    if (flag) return;
    if (block_data[g->destination.x * CELL_BLOCKS + g->destination_block / CELL_BLOCKS][g->destination.z * CELL_BLOCKS + g->destination_block % CELL_BLOCKS] & 1) g->block_mask = 1;
    else g->block_mask = 2;
    g->position.x = g->target.x;
    g->position.z = g->target.z;
}
