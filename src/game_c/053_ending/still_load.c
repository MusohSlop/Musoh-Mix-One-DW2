#include "053_ending.h"

extern int e_bin_num[];
typedef struct EndingSceneFiles { int bin[6]; } EndingSceneFiles;
extern EndingSceneFiles e_kuni_binnum[3];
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
    for (i = 1; i < 7; i++) {
        const EndingSceneFiles *files = &e_kuni_binnum[ecp->kingdom];
        int file = files->bin[i - 1];
        void *image = still_read(file + 24);
        ecp->still_data[i] = image;
    }
    ecp->still_data[7] = still_read(bin + 38);
}
