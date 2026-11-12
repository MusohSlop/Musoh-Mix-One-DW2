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

static __inline__ void clear_args(int*first,int*second){int i;for(i=0;i<5;i++){first[i]=0;second[i]=0;}}
void Mc2ArgStartInit(void)
{
    int i;
    Mc2Data.state = 0;
    Mc2Data.field2c = 0;
    clear_args(Mc2Data.first,Mc2Data.second);
    Mc2Data.free_true = 0;
}
