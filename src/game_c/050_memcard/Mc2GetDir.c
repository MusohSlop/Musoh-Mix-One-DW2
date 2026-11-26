/* Migrated from legacy slot_C27 (docs/wf/migrate.py) for the US guards: sceMcGetDir lists 6 entries (JP 5). */
#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#define MC_FILES 6
#else
#define MC_FILES 5
#endif
extern volatile struct {  /* FAKEMATCH: legacy volatile (migrate.py copy, JP shape kept) */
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
extern int sceMcFormat(int,int);
extern int sceMcChdir(int,int,const char*,char*);
extern int sceMcMkdir(int,int,const char*);
extern int sceMcOpen(int,int,const char*,int);
extern int sceMcSeek(int,int,int);
extern int sceMcClose(int);
extern int sceMcGetDir(int,int,const char*,int,int,void*);
extern char *dirlistname;
extern unsigned char mc_file[MC_FILES*64];

int Mc2Chdir(int step,const char *path)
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
            result=sceMcChdir(Mc2Data.port,Mc2Data.slot,path,0);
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

int Mc2Mkdir(int step,const char *path)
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
            result=sceMcMkdir(Mc2Data.port,Mc2Data.slot,path);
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

int Mc2Seek(int step,int offset,int mode)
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
            result=sceMcSeek(Mc2Data.handle,offset,mode);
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

int Mc2GetDir(int step)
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
            result=sceMcGetDir(Mc2Data.port,Mc2Data.slot,dirlistname,0,MC_FILES,mc_file);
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
