#include "region.h"
/* EU (SLES_500.57): the icon file written is 4 bytes shorter. */
#if DW2_REGION >= DW2_REGION_EU
#define MC2_ICO_WRITE_SIZE 0x18388
#elif DW2_REGION >= DW2_REGION_US
#define MC2_ICO_WRITE_SIZE 0x1838c
#else
#define MC2_ICO_WRITE_SIZE 0x1838c
#endif
/* Migrated from legacy slot_C28 (docs/wf/migrate.py) for the US guards: the US Mc2Data keeps one
   more save file (work at 0x64, include/050_memcard.h), Mc2ExtSysMakeWrite sets us_extra[1] = 2 once
   icon.sys is written, and the game write is 8192 bytes (JP 0x6800). */
#include "region.h"

#if DW2_REGION >= DW2_REGION_US
#define GAME_WRITE_BYTES 8192
#else
#define GAME_WRITE_BYTES 0x6800
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_card.h"

int Mc2ExtSysMakeWrite(int step)
{
    return dw2_card_write(step, &icon_sys, DW2_CARD_ICON_SYS_BYTES);
}

int Mc2ExtIcoMakeWrite(int step)
{
    return dw2_card_write(step, Mc2Data.work, MC2_ICO_WRITE_SIZE);
}

int Mc2ExtGameMakeWrite(int step)
{
    return dw2_card_write(step, Mc2Data.work, DW2_CARD_PRIMARY_BYTES);
}
#else
extern volatile struct {
    int state,pending,retries,command,result,port,slot,type,free,formatted;
    int handle;
#if DW2_REGION >= DW2_REGION_US
    unsigned char pad2c[0x38];
    void *work;
    unsigned char pad68[0x3c];
    int us_extra[2];
#else
    unsigned char pad2c[0x30];
    void *work;
    unsigned char tail[0x38];
#endif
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
#define ICON_IMAGE icon_sys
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
            result=sceMcWrite(Mc2Data.handle,ICON_IMAGE,964);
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
#if DW2_REGION >= DW2_REGION_US
                Mc2Data.us_extra[1]=2;
#endif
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
            result=sceMcWrite(Mc2Data.handle,Mc2Data.work,MC2_ICO_WRITE_SIZE);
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
            result=sceMcWrite(Mc2Data.handle,Mc2Data.work,GAME_WRITE_BYTES);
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
