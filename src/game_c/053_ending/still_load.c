#include "053_ending.h"

enum {
    STILL_BASE_SECTOR = 0xf26a,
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

static __inline__ void *still_read(int n)
{
    int offset = edcdofs[n];

    return sec_read(offset + STILL_BASE_SECTOR, edcdofs[n + 1] - offset);
}

void still_load(void)
{
    int bin = e_bin_num[ecp->character];
    unsigned i;
    void *image;

    image = still_read(bin);
    ecp->still_data[OPENING_STILL_SLOT] = image;
    for (i = FIRST_KINGDOM_SLOT; i < CLOSING_STILL_SLOT; i++) {
        unsigned offset_in_table = ecp->kingdom * sizeof(EndingSceneFiles) + (i - FIRST_KINGDOM_SLOT) * sizeof(int);
        const int *file_number = (const int *)((const unsigned char *)&e_kuni_binnum + offset_in_table);
        int file = *file_number;
        int next_file = file + (FIRST_KINGDOM_FILE + 1);
        int current_file = file + FIRST_KINGDOM_FILE;
        int offset = edcdofs[current_file];
        int sector_count = edcdofs[next_file] - offset;
        image = sec_read(offset + STILL_BASE_SECTOR, sector_count);
        ecp->still_data[i] = image;
    }
    image = still_read(bin + FIRST_CLOSING_FILE);
    ecp->still_data[CLOSING_STILL_SLOT] = image;
}
