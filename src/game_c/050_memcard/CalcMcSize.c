#include "050_memcard.h"

enum {
    FIRST_SAVE_FILE = 2,
    DIRECTORY_ENTRIES = MC2_FILES,
    DIRECTORY_OVERHEAD = 4,
    CLUSTER_BYTES = 1024
};

static __inline__ int SameName(const char *a, const char *b)
{
    int same = 1;
    unsigned int i = 0;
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

static __inline__ int CalcResult(void)
{
    int result;
    switch (Mc2GetMcType()) {
    case 0:
        result = Mc2Data.result;
        break;
    case 1:
        result = -11;
        break;
    case 2:
        result = Mc2Data.result;
        break;
    case 3:
        result = -11;
        break;
    default:
        result = Mc2Data.result;
        break;
    }
    return result;
}

int CalcMcSize(void)
{
    unsigned int i, j;
    int free;
    for (i = FIRST_SAVE_FILE; i < DIRECTORY_ENTRIES; i++) {
        Mc2Data.first[i] = 0;
        /* FAKEMATCH: an unqualified store here lets reorg move it into the delay slot of the jump to the loop test */
        ((int *)Mc2Data.second)[i] = 0;
        for (j = 0; j < (CalcResult() < DIRECTORY_ENTRIES + 1 ? CalcResult() : DIRECTORY_ENTRIES); j++) {
            const char *expected = fchkname[i];
            if (SameName((mc_file + j)->name, expected)) {
                Mc2Data.first[i] = 1;
                Mc2Data.second[i] = (mc_file + j)->size;
                break;
            }
        }
    }
    free = Mc2Data.free;
    if (Mc2Data.add_directory) free += DIRECTORY_OVERHEAD;
    for (i = FIRST_SAVE_FILE; i < DIRECTORY_ENTRIES; i++) {
        if (Mc2Data.first[i]) free += (Mc2Data.second[i] + CLUSTER_BYTES - 1) / CLUSTER_BYTES;
    }
    Mc2Data.free_true = free;
    return free;
}
