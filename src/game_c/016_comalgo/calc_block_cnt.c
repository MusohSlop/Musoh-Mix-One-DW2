typedef unsigned char u8;

enum {
    FIELD_CELLS = 16, WALL_GRID_SIZE = 33, BLOCKS_PER_CELL = 5,
    BLOCK_GRID_SIZE = FIELD_CELLS * BLOCKS_PER_CELL,
    SIDE_0_BLOCKED = 0x01, SIDE_1_BLOCKED = 0x02, BOTH_SIDES_BLOCKED = 0x80,
    SPECIAL_CELL = 0x08
};

struct MapCell {
    signed char departures[2], arrivals[2];
    signed char capacity[2], any_capacity;
    u8 status;
    signed char groups[2];
    u8 units[2];
    unsigned int mask;
};

extern struct MapCell map_info[FIELD_CELLS * FIELD_CELLS];
extern u8 block_data[BLOCK_GRID_SIZE][BLOCK_GRID_SIZE];
extern u8 field_wall_data[WALL_GRID_SIZE][WALL_GRID_SIZE];

static __inline__ void count_available(u8 *block, int special, int flags[2],
                                      int *count0, int *count1)
{
    flags[0] = 0;
    flags[1] = 0;
    if (special) {
        unsigned int value = *block;
        if (!(value & SIDE_0_BLOCKED) || !(value & SIDE_1_BLOCKED) ||
            !(value & BOTH_SIDES_BLOCKED)) {
            ++*count0;
            ++*count1;
            flags[0] = 1;
            flags[1] = 1;
        }
    } else {
        if (!(*block & (SIDE_0_BLOCKED | BOTH_SIDES_BLOCKED))) {
            flags[0] = 1;
            ++*count0;
        }
        if (!(*block & (SIDE_1_BLOCKED | BOTH_SIDES_BLOCKED))) {
            flags[1] = 1;
            ++*count1;
        }
    }
}

void calc_block_cnt(void)
{
    int row, column;
    for (row = 0; row < FIELD_CELLS; ++row) {
        for (column = 0; column < FIELD_CELLS; ++column) {
            int count0 = 0, count1 = 0, any = 0, inner_row;
            int special = field_wall_data[row * 2 + 1][column * 2 + 1] & SPECIAL_CELL;
            u8 *column_base = (u8 *)&block_data + column * (BLOCKS_PER_CELL - 1);
            for (inner_row = 0; inner_row < BLOCKS_PER_CELL; ++inner_row) {
                int block_offset = (row * BLOCKS_PER_CELL + inner_row) * (int)sizeof(block_data[0]) + column;
                u8 *block = column_base + block_offset;
                int remaining;
                for (remaining = BLOCKS_PER_CELL - 1; remaining >= 0; --remaining, ++block) {
                    int flags[2];
                    flags[0] = 0;
                    flags[1] = 0;
                    if (special) {
                        unsigned int value = *block;
                        if (!(value & SIDE_0_BLOCKED))
                            goto available;
                        if (!(value & SIDE_1_BLOCKED))
                            goto available;
                        if (value & BOTH_SIDES_BLOCKED)
                            goto tested;
                    available:
                        ++count0;
                        ++count1;
                        flags[0] = 1;
                        flags[1] = 1;
                    } else {
                        unsigned int value = *block;
                        if (!(value & (SIDE_0_BLOCKED | BOTH_SIDES_BLOCKED))) {
                            flags[0] = 1;
                            ++count0;
                        }
                        if (!(*block & (SIDE_1_BLOCKED | BOTH_SIDES_BLOCKED))) {
                            flags[1] = 1;
                            ++count1;
                        }
                    }
                tested:
                    if (flags[0] || flags[1])
                        ++any;
                }
            }
            {
                struct MapCell *cell = &map_info[row * FIELD_CELLS + column];
                cell->capacity[0] = count0;
                cell->capacity[1] = count1;
                cell->any_capacity = any;
            }
        }
    }
}
