extern volatile struct {
    int state,pending,retries,command,result,port,slot,type,free,formatted;
    int handle;
    unsigned char pad2c[0x30];
    void *work;
    unsigned char tail[0x38];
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
extern int Mc2GetMcType(void);
extern unsigned char icon_sys[964];
static __inline__ int GetMemoryCardResult(void)
{
    int result;
    switch (Mc2GetMcType()) {
    case 1: case 3: result=-11; break;
    case 0: case 2: result=Mc2Data.result; break;
    default: result=Mc2Data.result; break;
    }
    return result;
}

int Mc2ExtSysMakeWrite(int step)
{
    int i;
    int result=0;
    switch (step) {
    case 0:
        Mc2Data.pending=0;
        Mc2Data.command=0;
        Mc2Data.result=-10;
        i=0;
        do {
            i++;
            result=sceMcWrite(Mc2Data.handle,icon_sys,964);
            if (!result) break;
        } while (i<2);
        if (result) {
            Mc2Data.state+=2;
            Mc2Data.result=-11;
        } else Mc2Data.state++;
        break;
    case 1:
        if (SyncMemoryCard()==1) {
            if (GetMemoryCardResult()<0 && Mc2Data.retries<2) {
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

int Mc2ExtIcoMakeWrite(int step)
{
    int i;
    int result=0;
    switch (step) {
    case 0:
        Mc2Data.pending=0;
        Mc2Data.command=0;
        Mc2Data.result=-10;
        i=0;
        do {
            i++;
            result=sceMcWrite(Mc2Data.handle,Mc2Data.work,0x1838c);
            if (!result) break;
        } while (i<2);
        if (result) {
            Mc2Data.state+=2;
            Mc2Data.result=-11;
        } else Mc2Data.state++;
        break;
    case 1:
        if (SyncMemoryCard()==1) {
            if (GetMemoryCardResult()<0 && Mc2Data.retries<2) {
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

int Mc2ExtGameMakeWrite(int step)
{
    int i;
    int result=0;
    switch (step) {
    case 0:
        Mc2Data.pending=0;
        Mc2Data.command=0;
        Mc2Data.result=-10;
        i=0;
        do {
            i++;
            result=sceMcWrite(Mc2Data.handle,Mc2Data.work,0x6800);
            if (!result) break;
        } while (i<2);
        if (result) {
            Mc2Data.state+=2;
            Mc2Data.result=-11;
        } else Mc2Data.state++;
        break;
    case 1:
        if (SyncMemoryCard()==1) {
            if (GetMemoryCardResult()<0 && Mc2Data.retries<2) {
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
