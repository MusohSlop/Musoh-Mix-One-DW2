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
extern int sceMcWrite(int,void*,int);
extern int sceMcRead(int,void*,int);
extern int Mc2GetMcResult(void);
int Mc2Write(int step,void *buffer,int size)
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
            result=sceMcWrite(Mc2Data.handle,buffer,size);
            if (!result) break;
        } while (i<2);
        if (result) {
            Mc2Data.state+=2;
            Mc2Data.result=-11;
        } else Mc2Data.state++;
        break;
    case 1:
        if (SyncMemoryCard()==1) {
            if (Mc2GetMcResult()<0 && Mc2Data.retries<2) {
                Mc2Data.retries++;
                Mc2Data.state--;
            } else {
                Mc2Data.retries=0;
                Mc2Data.state++;
            }
        }
        break;
    case 2: break;
    }
    return result;
}

int Mc2Read(int step,void *buffer,int size)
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
            result=sceMcRead(Mc2Data.handle,buffer,size);
            if (!result) break;
        } while (i<2);
        if (result) {
            Mc2Data.state+=2;
            Mc2Data.result=-11;
        } else Mc2Data.state++;
        break;
    case 1:
        if (SyncMemoryCard()==1) {
            if (Mc2GetMcResult()<0 && Mc2Data.retries<2) {
                Mc2Data.retries++;
                Mc2Data.state--;
            } else {
                Mc2Data.retries=0;
                Mc2Data.state++;
            }
        }
        break;
    case 2: break;
    }
    return result;
}
