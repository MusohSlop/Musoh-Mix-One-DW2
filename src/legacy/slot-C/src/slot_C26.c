extern volatile struct {
    int state,pending,retries,command,result,port,slot,type,free,formatted;
    int handle;
    unsigned char rest[108];
} Mc2Data;
extern int sceMcGetInfo(int,int,int*,int*,int*);
extern int sceMcSync(int,int*,int*);
static __inline__ int SyncMemoryCard(void)
{
    int result=sceMcSync(1,&Mc2Data.command,&Mc2Data.result);
    if (!Mc2Data.pending) {
        if (result==1) Mc2Data.pending=result;
    }
    return result;
}
int Mc2GetInfo(int step)
{
    int result=0;
    int i;
    switch (step) {
    case 0:
        Mc2Data.pending=0;
        Mc2Data.command=0;
        Mc2Data.result=-10;
        i=0;
        do {
            i++;
            result=sceMcGetInfo(Mc2Data.port,Mc2Data.slot,&Mc2Data.type,&Mc2Data.free,&Mc2Data.formatted);
            if (!result) break;
        } while (i<2);
        if (result) {
            Mc2Data.state+=2;
            Mc2Data.result=-11;
        } else Mc2Data.state++;
        break;
    case 1:
        if (SyncMemoryCard()==1) {
            Mc2Data.retries=0;
            Mc2Data.state++;
        }
        break;
    case 2: break;
    }
    return result;
}
