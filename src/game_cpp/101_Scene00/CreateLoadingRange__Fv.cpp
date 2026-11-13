/* Scene00.cpp: CreateLoadingRange merges the used SDF entries of the four bUse* tables into
   contiguous load ranges and allocates the arena that holds them.
   The size is read through a reference (an INDIRECT_REF MEM without the in-struct flag): that read
   may alias g_nLoadRangeNum, so loop.c keeps the counter in memory as the original does. */

struct SSdfInfo {
    int offset;             /* sector */
    int size;               /* sectors */
};

struct SLoadTable {
    int *use;
    int num;
    SSdfInfo *info;
    int pad;
};

extern "C" void *memalign(unsigned int align, unsigned int size);

extern int bUseTexture[];
extern int bUseModel[];
extern int bUseMotion[];
extern int bUseUserData[];
extern SSdfInfo g_sdfTexInfo[];
extern SSdfInfo g_sdfModelInfo[];
extern SSdfInfo g_sdfMotionInfo[];
extern SSdfInfo g_sdfUserDataInfo[];
extern SSdfInfo g_sdfRange[];
extern int g_nLoadRangeNum;
extern void *g_pArena;
extern void *g_pCurrentArena;

bool CreateLoadingRange()
{
    SLoadTable table[4] = {
        { bUseTexture, 57, g_sdfTexInfo },
        { bUseModel, 87, g_sdfModelInfo },
        { bUseMotion, 318, g_sdfMotionInfo },
        { bUseUserData, 22, g_sdfUserDataInfo },
    };
    int total = 0;
    int run = 0;
    int gap = 1;
    int i, j;

    g_nLoadRangeNum = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < table[i].num; j++) {
            if (table[i].use[j] == 0) {
                if (gap == 0)
                    g_nLoadRangeNum++;
                gap++;
                run = 0;
            } else {
                const SSdfInfo *info = &table[i].info[j];
                const int &size = info->size;

                if (run == 0) {
                    g_sdfRange[g_nLoadRangeNum].offset = info->offset;
                    g_sdfRange[g_nLoadRangeNum].size = size;
                } else
                    g_sdfRange[g_nLoadRangeNum].size += size;
                gap = 0;
                run++;
                total += size << 11;
            }
        }
    }
    g_nLoadRangeNum++;
    g_pArena = memalign(16, total);
    if (g_pArena == 0)
        return false;
    g_pCurrentArena = g_pArena;
    return true;
}
