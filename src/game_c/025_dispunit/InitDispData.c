/* dispunit.c: InitDispData */
typedef struct DisplayListEntry { void *object; int sort; unsigned char unknown[8]; } DisplayListEntry;
extern DisplayListEntry gDispList[64];
extern int gDispListCnt;
extern int gMaxDispCnt;
extern int gMaxDispUnitGame[];
extern char gModelData[];
extern void init_stage_model(int, int, int, int, int);
extern void init_stage_motion(int, int, int);
extern void InitDispBuffer(void *);

void InitDispData(int mode, int stage, int option)
{
    int count = gMaxDispUnitGame[stage];
    int i, max;
    DisplayListEntry *entry;

    if (count < 0)
        count = 0;
    max = count < 29 ? count : 28;
    gMaxDispCnt = max;
    init_stage_model(mode, stage, option, count, max);
    init_stage_motion(mode, stage, option);
    InitDispBuffer(gModelData);
    entry = gDispList;
    for (i = 63; i >= 0; i--) {
        entry->object = 0;
        entry->sort = 0;
        entry++;
    }
    gDispListCnt = 0;
}
