extern struct {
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

void Mc2InitWorkBuffer(void)
{
    if (!Mc2Data.work) Mc2Data.work = memalign(64,26624);
}
