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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void KWindowMojiSize(unsigned int,unsigned int);   /* as defined */
#define KWindowMojiSize(a) (KWindowMojiSize)(a,0)   /* the second as the port passed it */
#else
extern void KWindowMojiSize(int);
#endif
extern void KPuts(const char*);
extern const char *cote_msg[9];
void OptionEditMessagePutSub(int slot, int message, int x, int y)
{
    KPutsPlconClear(slot);
    KPutsStandard();
    KWindowSize(84,12);
    KWindowPos(x,y);
    KWindowSetCentering(1);
    KWindowMojiSize(12);
    KPuts(cote_msg[message]);
}
extern struct { unsigned char prefix[0x1224];int x,y; } *iyncp;
void InpYNKPutsEria(int mode)
{
    switch (mode) {
    case 0:
        KPutsStandard();
        KWindowSize(200,40);
        KWindowPos(iyncp->x+24,iyncp->y+12);
        KWindowSetCentering(1);
        KWindowMojiSize(20);
        break;
    case 1:
        KPutsStandard();
        KWindowSize(200,24);
        KWindowPos(iyncp->x+24,iyncp->y+52);
        KWindowSetCentering(1);
        KWindowMojiSize(20);
        break;
    }
}
