#include "050_memcard.h"

static __inline__ int SameName(const char *a, const char *b)
{
    unsigned int i = 0;
    int same = 1;
    while (i < 32) {
        if (*b != *a) {
            same = 0;
            break;
        }
        if (!*b) break;
        i++;
        b++;
        a++;
    }
    return same;
}

int CalcMcSize(void)
{
    unsigned int i, j;
    int free;
    for (i = 2; i < 5; i++) {
        Mc2Data.first[i] = 0;
        Mc2Data.second[i] = 0;
        for (j = 0; j < (PlainResult() < 6 ? PlainResult() : 5); j++) {
            if (SameName(mc_file[j].name, fchkname[i])) {
                Mc2Data.first[i] = 1;
                Mc2Data.second[i] = mc_file[j].size;
                break;
            }
        }
    }
    free = Mc2Data.free;
    if (Mc2Data.add_directory) free += 4;
    for (i = 2; i < 5; i++) {
        if (Mc2Data.first[i]) free += (Mc2Data.second[i] + 1023) / 1024;
    }
    Mc2Data.free_true = free;
    return free;
}
