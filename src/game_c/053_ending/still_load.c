#include "053_ending.h"

extern int e_bin_num[];
extern int e_kuni_binnum[][6];
extern int edcdofs[];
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
    for (i = 1; i < 7; i++)
        ecp->still_data[i] = still_read(e_kuni_binnum[ecp->kingdom][i - 1] + 24);
    ecp->still_data[7] = still_read(bin + 38);
}
