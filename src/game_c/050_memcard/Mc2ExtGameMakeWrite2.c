/* US-only (SLUS_200.79 0x28bcc0): legacy slot_C28 Mc2ExtGameMakeWrite writing 0x2c800 bytes. */
#include "region.h"

#if DW2_REGION >= DW2_REGION_US
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_card.h"

int Mc2ExtGameMakeWrite2(int step)
{
    return dw2_card_write(step, Mc2Data.work, MC2_WORK_BYTES);
}
#else
/* Mc2Data: the audited volatile object of include/050_memcard.h, in slot_C28's shape (work at US 0x64). */
extern volatile struct {
    int state,pending,retries,command,result,port,slot,type,free,formatted;
    int handle;
    unsigned char pad2c[0x38];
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

#define WriteResult() GetMemoryCardResult()
int Mc2ExtGameMakeWrite2(int step)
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
            result=sceMcWrite(Mc2Data.handle,Mc2Data.work,0x2c800);
            if (!result) break;
        } while (i<2);
        if (result) {
            Mc2Data.state+=2;
            Mc2Data.result=-11;
        } else Mc2Data.state++;
        break;
    case 1:
        if (SyncMemoryCard()==1) {
            if (WriteResult()<0 && Mc2Data.retries<2) {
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
#endif
#endif
