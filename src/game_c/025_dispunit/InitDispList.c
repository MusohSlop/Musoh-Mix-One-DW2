typedef struct DisplayListEntry { void *object; int sort; unsigned char unknown[8]; } DisplayListEntry;
extern DisplayListEntry gDispList[64];
extern int gDispListCnt;

void InitDispList(void)
{
    int i;
    DisplayListEntry *entry = gDispList;

    for (i = 63; i >= 0; i--) {
        entry->object = 0;
        entry->sort = 0;
        entry++;
    }
    gDispListCnt = 0;
}
