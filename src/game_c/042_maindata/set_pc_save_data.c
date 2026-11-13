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

void set_pc_save_data(PcSave *save)
{
    int score;

    save->count = maindata.count;
    save->character = maindata.character;
    save->level = maindata.level;
    save->character = maindata.character;
    score = maindata.bonus + maindata.score;
    score = score > 99999 ? 99999 : score;
    save->score = score > -1 ? score : 0;
    save->time = maindata.time;
    save->record = maindata.record;
}
