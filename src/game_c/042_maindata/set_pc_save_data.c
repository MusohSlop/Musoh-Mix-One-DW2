typedef struct Record32 {
    long long word[4];
} Record32;

typedef struct PcSave {
    unsigned short count;
    unsigned char character;
    unsigned char level;
    int score;
    int time;
    int pad;
    Record32 record;
} PcSave;

typedef struct MainData {
    unsigned char pad0[15828];
    int character;
    int level;
    unsigned short count;
    unsigned char pad1[6];
    int score;
    int bonus;
    unsigned char pad2[24];
    int time;
    unsigned char pad3[8];
    Record32 record;
} MainData;

extern MainData maindata;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memcpy(void *, const void *, __SIZE_TYPE__);
#else
extern void *memcpy(void *, const void *, unsigned int);
#endif

static __inline__ int clamp(int v, int lo, int hi)
{
    if (v > hi)
        v = hi;
    return v < lo ? lo : v;
}

void set_pc_save_data(PcSave *save)
{
    int score;

    save->count = maindata.count;
    save->character = maindata.character;
    save->level = maindata.level;
    save->character = maindata.character;
    score = maindata.bonus + maindata.score;
    save->score = clamp(score, 0, 99999);
    save->time = maindata.time;
    memcpy(&save->record, &maindata.record, sizeof(Record32));
}
