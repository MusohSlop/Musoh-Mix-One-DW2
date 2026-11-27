extern int g_fBgmEnable;
extern struct { int flags,number,loop,volume; } gBgmReq;
extern int koeiAdsAlloc(int,int,int,int);
extern void koeiAdsStop(int);
extern void koeiAdsFree(int);
extern int koeiAdsGetRemoteStatus(void);
extern void koeiAdsGetStatus(int);
extern int giKoeiAdsStatus;
int kSndWrapBGMswitch(int enabled)
{
    if (enabled) {
        if (!g_fBgmEnable) {
            int result=koeiAdsAlloc(1,0x5010,0x800,0x20);
            if (result<0) return result;
        }
    } else {
        if (g_fBgmEnable) {
            gBgmReq.flags=0;
            koeiAdsStop(1);
            koeiAdsFree(1);
        }
    }
    g_fBgmEnable=enabled;
    return 0;
}
int kSndWrapBGMstatus(void)
{
    int flags;
    if (koeiAdsGetRemoteStatus()==-1) flags=0x80;
    else { koeiAdsGetStatus(0); flags=0; }
    flags |= giKoeiAdsStatus & 1;
    if (giKoeiAdsStatus & 0x20) flags |= 2;
    if (giKoeiAdsStatus & 2) flags |= 4;
    if (giKoeiAdsStatus & 0x40) flags |= 8;
    if (giKoeiAdsStatus & 4) flags |= 0x20;
    if (giKoeiAdsStatus & 0x80) flags |= 0x40;
    return flags;
}
extern void KPutsPlconClear(int);
extern void KPutsStandard(void);
extern void KWindowSize(int,int);
extern void KWindowPos(int,int);
extern void KWindowSetCentering(int);
#include "region.h"
#if DW2_REGION >= DW2_REGION_US
extern void KWindowMojiSize(int size, int pitch);   /* US: second (pitch) argument */
#define OEMP_MOJI_SIZE() KWindowMojiSize(14, 12)
#define IYN_MOJI_SIZE() KWindowMojiSize(16, 20)
#else
extern void KWindowMojiSize(int size);
#define OEMP_MOJI_SIZE() KWindowMojiSize(12)
#define IYN_MOJI_SIZE() KWindowMojiSize(20)
#endif
#if DW2_REGION >= DW2_REGION_FR
#undef OEMP_MOJI_SIZE
#define OEMP_MOJI_SIZE() KWindowMojiSize(12, 12)   /* FR/DE: 12-dot pitch, wider row (as OptionEditSubWindow) */
#endif
#if DW2_REGION >= DW2_REGION_EU
#define IYN_H0 60
#define IYN_Y1 72
#define IYN0_MOJI_SIZE() KWindowMojiSize(12, 20)
#else
#define IYN_H0 40
#define IYN_Y1 52
#define IYN0_MOJI_SIZE() IYN_MOJI_SIZE()
#endif
extern void KPuts(const char*);
extern const char *cote_msg[9];
#if DW2_REGION == DW2_REGION_FR
#define OEMP_W 96
#elif DW2_REGION == DW2_REGION_DE
#define OEMP_W 132
#else
#define OEMP_W 84
#endif
void OptionEditMessagePutSub(int slot, int message, int x, int y)
{
    KPutsPlconClear(slot);
    KPutsStandard();
    KWindowSize(OEMP_W,12);
    KWindowPos(x,y);
    KWindowSetCentering(1);
    OEMP_MOJI_SIZE();
    KPuts(cote_msg[message]);
}
extern struct { unsigned char prefix[0x1224];int x,y; } *iyncp;
void InpYNKPutsEria(int mode)
{
    switch (mode) {
    case 0:
        KPutsStandard();
        KWindowSize(200,IYN_H0);
        KWindowPos(iyncp->x+24,iyncp->y+12);
        KWindowSetCentering(1);
        IYN0_MOJI_SIZE();
        break;
    case 1:
        KPutsStandard();
        KWindowSize(200,24);
        KWindowPos(iyncp->x+24,iyncp->y+IYN_Y1);
        KWindowSetCentering(1);
        IYN_MOJI_SIZE();
        break;
    }
}
