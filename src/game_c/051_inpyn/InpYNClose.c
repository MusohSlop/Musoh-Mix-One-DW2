#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#define IYN_NO_TEXT 128   /* US: "no text window" KPuts handle */
#else
#define IYN_NO_TEXT 256
#endif
typedef struct {
    unsigned char prefix[0x1100];
    int state,field04,field08,result,pending,timer;
    unsigned char gap[0x100];
    int first,second,field1220;
} InputYesNo;
extern InputYesNo *iyncp;
extern void KPutsPlconClear(int);
extern int g_fMonoral,g_iBgmVolume;
extern struct { unsigned int flags; int number,loop,volume; } gBgmReq;
extern void koeiAdsSetVolume(int,int);
extern void kesSndHSynSetOutputMode(int,int);
extern struct {
    unsigned char prefix[0x60];
    int monoral,bgm,se;
    unsigned char pad[0x1574];
    int display_x,display_y;
    unsigned char rest[0x9b8];
} gstatus;
extern void kSndWrapSetOutputMode(int);
extern int Kajyuu(int,int,int,int);
extern int kSndWrapBGMvolume(int);
extern void msSeSetVolume(int);
extern void SetDisplayPosition(int,int);

void InpYNClose(void)
{
    if (iyncp->state == 1 || iyncp->state == 2) {
        KPutsPlconClear(iyncp->first);
        KPutsPlconClear(iyncp->second);
        iyncp->state = 3;
        iyncp->first = IYN_NO_TEXT;
        iyncp->second = IYN_NO_TEXT;
        iyncp->field1220 = 0;
        iyncp->timer = 0;

    }
    iyncp->pending = 0;
}

void InpYnReset(void)
{
    if (iyncp->state == 1 || iyncp->state == 2) {
        KPutsPlconClear(iyncp->first);
        KPutsPlconClear(iyncp->second);
        iyncp->state = 3;
        iyncp->first = IYN_NO_TEXT;
        iyncp->second = IYN_NO_TEXT;
        iyncp->field1220 = 0;
        iyncp->timer = 0;

    }
    iyncp->pending = 0;
    iyncp->state = 0;
    iyncp->field1220 = 0;

}
