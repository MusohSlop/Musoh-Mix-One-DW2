#include "053_ending.h"

extern int e_bin_num[28];
typedef struct EndingSceneFiles { int bin[6]; } EndingSceneFiles;
extern EndingSceneFiles e_kuni_binnum[3];
extern int edcdofs[63];
extern void *sec_read(int sector, int count);

static __inline__ void *still_read(int n)
{
    int offset = edcdofs[n];

    return sec_read(offset + 0xf26a, edcdofs[n + 1] - offset);
}

void still_load(void)
{
    int bin = e_bin_num[ecp->character];
    unsigned i;

    ecp->still_data[0] = still_read(bin);
    for (i = 1; i < 7; i++) {
        unsigned offset_in_table = ecp->kingdom * sizeof(EndingSceneFiles) + (i - 1) * sizeof(int);
        const int *file_number = (const int *)((const unsigned char *)&e_kuni_binnum + offset_in_table);
        int file = *file_number;
        int next_file = file + 25;
        int current_file = file + 24;
        int offset = edcdofs[current_file];
        void *image = sec_read(offset + 0xf26a, edcdofs[next_file] - offset);
        ecp->still_data[i] = image;
    }
    ecp->still_data[7] = still_read(bin + 38);
}
