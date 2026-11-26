#include "053_ending.h"

enum {
    STILL_BASE_SECTOR = ENDING_STILL_SECTOR,
    OPENING_STILL_SLOT = 0,
    FIRST_KINGDOM_SLOT = 1,
    KINGDOM_STILL_COUNT = 6,
    CLOSING_STILL_SLOT = FIRST_KINGDOM_SLOT + KINGDOM_STILL_COUNT,
    FIRST_KINGDOM_FILE = 24,
    FIRST_CLOSING_FILE = 38
};

extern int e_bin_num[28];
typedef struct EndingSceneFiles { int bin[KINGDOM_STILL_COUNT]; } EndingSceneFiles;
extern EndingSceneFiles e_kuni_binnum[3];
extern int edcdofs[63];
extern void *sec_read(int sector, int count);

void still_load(void)
{
    int bin = e_bin_num[ecp->character];
    unsigned i;
    void *image;
    int offset, n; /* one file index and one offset shared by all three reads */

    n = bin;
    offset = edcdofs[n];
    image = sec_read(offset + STILL_BASE_SECTOR, edcdofs[n + 1] - offset);
    ecp->still_data[OPENING_STILL_SLOT] = image;
    for (i = FIRST_KINGDOM_SLOT; i < CLOSING_STILL_SLOT; i++) {
        unsigned offset_in_table = ecp->kingdom * sizeof(EndingSceneFiles) + (i - FIRST_KINGDOM_SLOT) * sizeof(int);
        const int *file_number = (const int *)((const unsigned char *)&e_kuni_binnum + offset_in_table);
        n = *file_number + FIRST_KINGDOM_FILE;
        offset = edcdofs[n];
        image = sec_read(offset + STILL_BASE_SECTOR, edcdofs[n + 1] - offset);
        ecp->still_data[i] = image;
    }
    n = bin + FIRST_CLOSING_FILE;
    offset = edcdofs[n];
    image = sec_read(offset + STILL_BASE_SECTOR, edcdofs[n + 1] - offset);
    ecp->still_data[CLOSING_STILL_SLOT] = image;
}
