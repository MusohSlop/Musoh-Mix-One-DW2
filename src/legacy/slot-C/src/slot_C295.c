extern volatile struct {
    int state;
    int field04,field08,field0c,field10,field14,field18;
    int type,free,field24,field28,field2c;
    int first[5];
    int second[5];
    int free_true;
    void *work;
    int field60;
    int message;
    int rest[12];
} Mc2Data;
extern void *memalign(unsigned int,unsigned int);
extern void MusouMCardKPuts(void);

int MMcSaveEnd(int result)
{
    Mc2Data.state = 81;
    switch (result) {
    case 0: case 1:
        return 0;
    case 2: case 3: case 4: case 5:
        Mc2Data.message = 11;
        MusouMCardKPuts();
        return 1;
    default:
        return 0;
    }
}
